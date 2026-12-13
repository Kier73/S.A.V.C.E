/*
 * SAVCE x PIX Consolidation Gate 1 -- Unified SAVCE WAL v2 Implementation
 *
 * Supports:
 *   - Legacy SAV6 64-byte fixed records (Stages 16-37 format)
 *   - Unified SAV7 v2 variable-length TLV records (64-byte header + payload_len
 *     bytes, 8-byte aligned, SHA-256 chained prev_hash -> record_hash)
 *   - Atomic ftruncate + fsync crash-tail recovery (POSIX builds)
 *
 * Zero floating-point ops, zero mmap, zero shm_*, zero heap allocations.
 */

#if !defined(__wasm__)
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#endif

#include "savce_sha256.h"
#include "savce_wal_v2.h"

static inline uint16_t get_le16(const uint8_t *p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8U));
}

static inline uint32_t get_le32(const uint8_t *p) {
    return ((uint32_t)p[0])        |
           ((uint32_t)p[1] << 8U)  |
           ((uint32_t)p[2] << 16U) |
           ((uint32_t)p[3] << 24U);
}

static inline uint64_t get_le64(const uint8_t *p) {
    return ((uint64_t)p[0])         |
           ((uint64_t)p[1] << 8U)   |
           ((uint64_t)p[2] << 16U)  |
           ((uint64_t)p[3] << 24U)  |
           ((uint64_t)p[4] << 32U)  |
           ((uint64_t)p[5] << 40U)  |
           ((uint64_t)p[6] << 48U)  |
           ((uint64_t)p[7] << 56U);
}

static inline void put_le16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)((v >> 8U) & 0xFFU);
}

static inline void put_le32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)((v >> 8U) & 0xFFU);
    p[2] = (uint8_t)((v >> 16U) & 0xFFU);
    p[3] = (uint8_t)((v >> 24U) & 0xFFU);
}

static inline void put_le64(uint8_t *p, uint64_t v) {
    p[0] = (uint8_t)(v & 0xFFULL);
    p[1] = (uint8_t)((v >> 8U) & 0xFFULL);
    p[2] = (uint8_t)((v >> 16U) & 0xFFULL);
    p[3] = (uint8_t)((v >> 24U) & 0xFFULL);
    p[4] = (uint8_t)((v >> 32U) & 0xFFULL);
    p[5] = (uint8_t)((v >> 40U) & 0xFFULL);
    p[6] = (uint8_t)((v >> 48U) & 0xFFULL);
    p[7] = (uint8_t)((v >> 56U) & 0xFFULL);
}

static void zero_bytes(uint8_t *p, size_t n) {
    size_t i;
    for (i = 0U; i < n; ++i) {
        p[i] = 0U;
    }
}

static void copy_bytes(uint8_t *dst, const uint8_t *src, size_t n) {
    size_t i;
    for (i = 0U; i < n; ++i) {
        dst[i] = src[i];
    }
}

void savce_wal_header_encode(const savce_wal_header_t *hdr, uint8_t out[SAVCE_WAL_HEADER_SIZE]) {
    out[0] = hdr->magic[0];
    out[1] = hdr->magic[1];
    out[2] = hdr->magic[2];
    out[3] = hdr->magic[3];
    put_le16(out + 4U, hdr->version);
    put_le16(out + 6U, hdr->record_type);
    put_le32(out + 8U, hdr->flags);
    put_le32(out + 12U, hdr->payload_len);
    put_le64(out + 16U, hdr->seq);
    put_le64(out + 24U, hdr->epoch_or_ts);
    copy_bytes(out + 32U, hdr->record_hash, 32U);
}

void savce_wal_header_decode(const uint8_t in[SAVCE_WAL_HEADER_SIZE], savce_wal_header_t *hdr) {
    hdr->magic[0] = in[0];
    hdr->magic[1] = in[1];
    hdr->magic[2] = in[2];
    hdr->magic[3] = in[3];
    hdr->version = get_le16(in + 4U);
    hdr->record_type = get_le16(in + 6U);
    hdr->flags = get_le32(in + 8U);
    hdr->payload_len = get_le32(in + 12U);
    hdr->seq = get_le64(in + 16U);
    hdr->epoch_or_ts = get_le64(in + 24U);
    copy_bytes(hdr->record_hash, in + 32U, 32U);
}

void savce_wal_compute_record_hash(const uint8_t prev_hash[32],
                                   const savce_wal_header_t *hdr,
                                   const uint8_t *payload,
                                   uint32_t payload_len,
                                   uint8_t out_hash[32]) {
    uint8_t wire[SAVCE_WAL_HEADER_SIZE];
    savce_sha256_ctx_t ctx;

    savce_wal_header_encode(hdr, wire);
    savce_sha256_init(&ctx);
    savce_sha256_update(&ctx, prev_hash, 32U);
    savce_sha256_update(&ctx, wire, 32U); /* Header bytes [0..31] */
    if (payload_len > 0U && payload != NULL) {
        savce_sha256_update(&ctx, payload, (size_t)payload_len);
    }
    savce_sha256_final(&ctx, out_hash);
}

static int validate_header_meta(const savce_wal_header_t *hdr,
                                uint64_t expected_seq,
                                int *is_sav6_out) {
    int is_sav6 = (hdr->magic[0] == 'S' && hdr->magic[1] == 'A' &&
                   hdr->magic[2] == 'V' && hdr->magic[3] == '6');
    int is_sav7 = (hdr->magic[0] == 'S' && hdr->magic[1] == 'A' &&
                   hdr->magic[2] == 'V' && hdr->magic[3] == '7');

    if (!is_sav6 && !is_sav7) {
        return SAVCE_WAL_ERR_BAD_MAGIC;
    }
    if (is_sav6 && hdr->version != SAVCE_WAL_VERSION_SAV6) {
        return SAVCE_WAL_ERR_BAD_VERSION;
    }
    if (is_sav7 && hdr->version != SAVCE_WAL_VERSION_SAV7) {
        return SAVCE_WAL_ERR_BAD_VERSION;
    }
    if (hdr->seq != expected_seq) {
        return SAVCE_WAL_ERR_BAD_SEQ;
    }
    if (is_sav6 && hdr->payload_len != 0U) {
        return SAVCE_WAL_ERR_BAD_PAYLOAD_LEN;
    }
    if (is_sav7 && hdr->payload_len > SAVCE_WAL_MAX_PAYLOAD) {
        return SAVCE_WAL_ERR_BAD_PAYLOAD_LEN;
    }
    *is_sav6_out = is_sav6;
    return SAVCE_WAL_OK;
}

static void init_verify_result(savce_wal_verify_result_t *res, uint64_t total_size) {
    res->status = SAVCE_WAL_OK;
    res->reserved0 = 0U;
    res->total_records = 0ULL;
    res->sav6_records = 0ULL;
    res->sav7_records = 0ULL;
    res->original_bytes = total_size;
    res->valid_bytes = 0ULL;
    res->truncated_tail_bytes = 0ULL;
    res->first_bad_seq = -1LL;
    zero_bytes(res->head_hash, 32U);
}

int savce_wal_verify_buffer(const uint8_t *buf,
                            size_t buf_len,
                            savce_wal_verify_result_t *res) {
    uint8_t prev_hash[32];
    uint8_t computed_hash[32];
    size_t offset = 0U;
    uint64_t expected_seq = 0ULL;

    if (res == NULL || (buf == NULL && buf_len > 0U)) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }

    init_verify_result(res, (uint64_t)buf_len);
    zero_bytes(prev_hash, 32U);

    while (offset < buf_len) {
        savce_wal_header_t hdr;
        int is_sav6 = 0;
        int rc;
        uint64_t aligned_payload;
        uint64_t record_total;
        size_t i;

        if (buf_len - offset < SAVCE_WAL_HEADER_SIZE) {
            res->status = SAVCE_WAL_ERR_TRUNCATED_TAIL;
            res->first_bad_seq = (int64_t)expected_seq;
            res->truncated_tail_bytes = (uint64_t)(buf_len - offset);
            return res->status;
        }

        savce_wal_header_decode(buf + offset, &hdr);
        rc = validate_header_meta(&hdr, expected_seq, &is_sav6);
        if (rc != SAVCE_WAL_OK) {
            res->status = rc;
            res->first_bad_seq = (int64_t)expected_seq;
            res->truncated_tail_bytes = (uint64_t)(buf_len - offset);
            return rc;
        }

        aligned_payload = is_sav6 ? 0ULL : savce_wal_align8((uint64_t)hdr.payload_len);
        record_total = (uint64_t)SAVCE_WAL_HEADER_SIZE + aligned_payload;

        if ((uint64_t)(buf_len - offset) < record_total) {
            res->status = SAVCE_WAL_ERR_TRUNCATED_TAIL;
            res->first_bad_seq = (int64_t)expected_seq;
            res->truncated_tail_bytes = (uint64_t)(buf_len - offset);
            return res->status;
        }

        /* Verify 8-byte alignment padding bytes are strictly zero */
        for (i = (size_t)hdr.payload_len; i < (size_t)aligned_payload; ++i) {
            if (buf[offset + SAVCE_WAL_HEADER_SIZE + i] != 0U) {
                res->status = SAVCE_WAL_ERR_BAD_PADDING;
                res->first_bad_seq = (int64_t)expected_seq;
                res->truncated_tail_bytes = (uint64_t)(buf_len - offset);
                return res->status;
            }
        }

        savce_wal_compute_record_hash(
            prev_hash,
            &hdr,
            (hdr.payload_len > 0U) ? (buf + offset + SAVCE_WAL_HEADER_SIZE) : NULL,
            hdr.payload_len,
            computed_hash);

        if (!savce_sha256_ct_equal(computed_hash, hdr.record_hash)) {
            res->status = SAVCE_WAL_ERR_HASH_MISMATCH;
            res->first_bad_seq = (int64_t)expected_seq;
            res->truncated_tail_bytes = (uint64_t)(buf_len - offset);
            return res->status;
        }

        copy_bytes(prev_hash, computed_hash, 32U);
        copy_bytes(res->head_hash, computed_hash, 32U);
        offset += (size_t)record_total;
        res->valid_bytes = (uint64_t)offset;
        res->total_records += 1ULL;
        if (is_sav6) {
            res->sav6_records += 1ULL;
        } else {
            res->sav7_records += 1ULL;
        }
        expected_seq += 1ULL;
    }

    res->status = SAVCE_WAL_OK;
    return SAVCE_WAL_OK;
}

const char *savce_wal_status_str(int32_t status) {
    switch (status) {
        case SAVCE_WAL_OK:                  return "OK";
        case SAVCE_WAL_RECOVERED_TAIL:      return "RECOVERED_TAIL";
        case SAVCE_WAL_ERR_IO:              return "IO_ERROR";
        case SAVCE_WAL_ERR_INVALID_ARG:     return "INVALID_ARG";
        case SAVCE_WAL_ERR_BAD_MAGIC:       return "BAD_MAGIC";
        case SAVCE_WAL_ERR_BAD_VERSION:     return "BAD_VERSION";
        case SAVCE_WAL_ERR_BAD_SEQ:         return "BAD_SEQ";
        case SAVCE_WAL_ERR_BAD_PAYLOAD_LEN: return "BAD_PAYLOAD_LEN";
        case SAVCE_WAL_ERR_TRUNCATED_TAIL:  return "TRUNCATED_TAIL";
        case SAVCE_WAL_ERR_BAD_PADDING:     return "BAD_PADDING";
        case SAVCE_WAL_ERR_HASH_MISMATCH:   return "HASH_MISMATCH";
        default:                            return "UNKNOWN_ERROR";
    }
}

#if !defined(__wasm__)

static int write_all_fd(int fd, const uint8_t *buf, size_t len) {
    size_t written = 0U;
    while (written < len) {
        ssize_t n = write(fd, buf + written, len - written);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            return SAVCE_WAL_ERR_IO;
        }
        if (n == 0) {
            return SAVCE_WAL_ERR_IO;
        }
        written += (size_t)n;
    }
    return SAVCE_WAL_OK;
}

static ssize_t read_exact_fd(int fd, uint8_t *buf, size_t len) {
    size_t got = 0U;
    while (got < len) {
        ssize_t n = read(fd, buf + got, len - got);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        if (n == 0) {
            break;
        }
        got += (size_t)n;
    }
    return (ssize_t)got;
}

int savce_wal_verify_fd(int fd, savce_wal_verify_result_t *res) {
    struct stat st;
    uint8_t prev_hash[32];
    uint8_t hdr_wire[SAVCE_WAL_HEADER_SIZE];
    uint8_t chunk[4096];
    uint64_t offset = 0ULL;
    uint64_t file_size;
    uint64_t expected_seq = 0ULL;

    if (fd < 0 || res == NULL) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }
    if (fstat(fd, &st) != 0) {
        return SAVCE_WAL_ERR_IO;
    }
    if (lseek(fd, 0, SEEK_SET) != 0) {
        return SAVCE_WAL_ERR_IO;
    }

    file_size = (st.st_size > 0) ? (uint64_t)st.st_size : 0ULL;
    init_verify_result(res, file_size);
    zero_bytes(prev_hash, 32U);

    while (offset < file_size) {
        savce_wal_header_t hdr;
        savce_sha256_ctx_t ctx;
        uint8_t computed_hash[32];
        int is_sav6 = 0;
        int rc;
        uint64_t aligned_payload;
        uint64_t pad_len;
        uint64_t remaining;
        ssize_t got;

        if (file_size - offset < SAVCE_WAL_HEADER_SIZE) {
            res->status = SAVCE_WAL_ERR_TRUNCATED_TAIL;
            res->first_bad_seq = (int64_t)expected_seq;
            res->truncated_tail_bytes = file_size - offset;
            return res->status;
        }

        got = read_exact_fd(fd, hdr_wire, SAVCE_WAL_HEADER_SIZE);
        if (got < 0) {
            res->status = SAVCE_WAL_ERR_IO;
            return res->status;
        }
        if ((size_t)got != SAVCE_WAL_HEADER_SIZE) {
            res->status = SAVCE_WAL_ERR_TRUNCATED_TAIL;
            res->first_bad_seq = (int64_t)expected_seq;
            res->truncated_tail_bytes = file_size - offset;
            return res->status;
        }

        savce_wal_header_decode(hdr_wire, &hdr);
        rc = validate_header_meta(&hdr, expected_seq, &is_sav6);
        if (rc != SAVCE_WAL_OK) {
            res->status = rc;
            res->first_bad_seq = (int64_t)expected_seq;
            res->truncated_tail_bytes = file_size - offset;
            return rc;
        }

        aligned_payload = is_sav6 ? 0ULL : savce_wal_align8((uint64_t)hdr.payload_len);
        pad_len = aligned_payload - (uint64_t)hdr.payload_len;

        if (file_size - offset < (uint64_t)SAVCE_WAL_HEADER_SIZE + aligned_payload) {
            res->status = SAVCE_WAL_ERR_TRUNCATED_TAIL;
            res->first_bad_seq = (int64_t)expected_seq;
            res->truncated_tail_bytes = file_size - offset;
            return res->status;
        }

        savce_sha256_init(&ctx);
        savce_sha256_update(&ctx, prev_hash, 32U);
        savce_sha256_update(&ctx, hdr_wire, 32U);

        remaining = (uint64_t)hdr.payload_len;
        while (remaining > 0ULL) {
            size_t to_read = (remaining > sizeof(chunk)) ? sizeof(chunk) : (size_t)remaining;
            got = read_exact_fd(fd, chunk, to_read);
            if (got < 0) {
                res->status = SAVCE_WAL_ERR_IO;
                return res->status;
            }
            if ((size_t)got != to_read) {
                res->status = SAVCE_WAL_ERR_TRUNCATED_TAIL;
                res->first_bad_seq = (int64_t)expected_seq;
                res->truncated_tail_bytes = file_size - offset;
                return res->status;
            }
            savce_sha256_update(&ctx, chunk, to_read);
            remaining -= (uint64_t)to_read;
        }

        if (pad_len > 0ULL) {
            uint8_t pad_buf[8];
            uint64_t i;
            got = read_exact_fd(fd, pad_buf, (size_t)pad_len);
            if (got < 0) {
                res->status = SAVCE_WAL_ERR_IO;
                return res->status;
            }
            if ((uint64_t)got != pad_len) {
                res->status = SAVCE_WAL_ERR_TRUNCATED_TAIL;
                res->first_bad_seq = (int64_t)expected_seq;
                res->truncated_tail_bytes = file_size - offset;
                return res->status;
            }
            for (i = 0ULL; i < pad_len; ++i) {
                if (pad_buf[i] != 0U) {
                    res->status = SAVCE_WAL_ERR_BAD_PADDING;
                    res->first_bad_seq = (int64_t)expected_seq;
                    res->truncated_tail_bytes = file_size - offset;
                    return res->status;
                }
            }
        }

        savce_sha256_final(&ctx, computed_hash);
        if (!savce_sha256_ct_equal(computed_hash, hdr.record_hash)) {
            res->status = SAVCE_WAL_ERR_HASH_MISMATCH;
            res->first_bad_seq = (int64_t)expected_seq;
            res->truncated_tail_bytes = file_size - offset;
            return res->status;
        }

        copy_bytes(prev_hash, computed_hash, 32U);
        copy_bytes(res->head_hash, computed_hash, 32U);
        offset += (uint64_t)SAVCE_WAL_HEADER_SIZE + aligned_payload;
        res->valid_bytes = offset;
        res->total_records += 1ULL;
        if (is_sav6) {
            res->sav6_records += 1ULL;
        } else {
            res->sav7_records += 1ULL;
        }
        expected_seq += 1ULL;
    }

    res->status = SAVCE_WAL_OK;
    return SAVCE_WAL_OK;
}

int savce_wal_verify_path(const char *path, savce_wal_verify_result_t *res) {
    int fd;
    int rc;
    if (path == NULL || res == NULL) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }
    fd = open(path, O_RDONLY);
    if (fd < 0) {
        return SAVCE_WAL_ERR_IO;
    }
    rc = savce_wal_verify_fd(fd, res);
    close(fd);
    return rc;
}

int savce_wal_recover_fd(int fd, savce_wal_verify_result_t *res) {
    int rc;
    if (fd < 0 || res == NULL) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }
    rc = savce_wal_verify_fd(fd, res);
    if (rc == SAVCE_WAL_OK) {
        return SAVCE_WAL_OK;
    }
    if (rc == SAVCE_WAL_ERR_IO || rc == SAVCE_WAL_ERR_INVALID_ARG) {
        return rc;
    }

    /* Atomic crash-tail recovery: ftruncate to last valid boundary + fsync */
    if (ftruncate(fd, (off_t)res->valid_bytes) != 0) {
        res->status = SAVCE_WAL_ERR_IO;
        return SAVCE_WAL_ERR_IO;
    }
    if (fsync(fd) != 0) {
        res->status = SAVCE_WAL_ERR_IO;
        return SAVCE_WAL_ERR_IO;
    }

    res->truncated_tail_bytes = res->original_bytes - res->valid_bytes;
    res->status = SAVCE_WAL_RECOVERED_TAIL;
    return SAVCE_WAL_RECOVERED_TAIL;
}

int savce_wal_recover_path(const char *path, savce_wal_verify_result_t *res) {
    int fd;
    int rc;
    if (path == NULL || res == NULL) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }
    fd = open(path, O_RDWR);
    if (fd < 0) {
        return SAVCE_WAL_ERR_IO;
    }
    rc = savce_wal_recover_fd(fd, res);
    close(fd);
    return rc;
}

int savce_wal_writer_open(savce_wal_writer_t *w, const char *path, int create_truncate) {
    int flags = O_RDWR | O_CREAT;
    if (w == NULL || path == NULL) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }
    if (create_truncate) {
        flags |= O_TRUNC;
    }
    w->fd = open(path, flags, 0644);
    if (w->fd < 0) {
        return SAVCE_WAL_ERR_IO;
    }
    w->reserved0 = 0U;
    w->next_seq = 0ULL;
    w->byte_offset = 0ULL;
    zero_bytes(w->head_hash, 32U);

    if (!create_truncate) {
        savce_wal_verify_result_t vr;
        int rc = savce_wal_recover_fd(w->fd, &vr);
        if (rc != SAVCE_WAL_OK && rc != SAVCE_WAL_RECOVERED_TAIL) {
            close(w->fd);
            w->fd = -1;
            return rc;
        }
        w->next_seq = vr.total_records;
        w->byte_offset = vr.valid_bytes;
        copy_bytes(w->head_hash, vr.head_hash, 32U);
        if (lseek(w->fd, (off_t)w->byte_offset, SEEK_SET) < 0) {
            close(w->fd);
            w->fd = -1;
            return SAVCE_WAL_ERR_IO;
        }
    }
    return SAVCE_WAL_OK;
}

int savce_wal_writer_append_sav6(savce_wal_writer_t *w,
                                 uint16_t record_type,
                                 uint32_t flags,
                                 uint64_t epoch_or_ts) {
    savce_wal_header_t hdr;
    uint8_t wire[SAVCE_WAL_HEADER_SIZE];
    int rc;

    if (w == NULL || w->fd < 0) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }

    hdr.magic[0] = 'S';
    hdr.magic[1] = 'A';
    hdr.magic[2] = 'V';
    hdr.magic[3] = '6';
    hdr.version = SAVCE_WAL_VERSION_SAV6;
    hdr.record_type = record_type;
    hdr.flags = flags;
    hdr.payload_len = 0U;
    hdr.seq = w->next_seq;
    hdr.epoch_or_ts = epoch_or_ts;
    zero_bytes(hdr.record_hash, 32U);

    savce_wal_compute_record_hash(w->head_hash, &hdr, NULL, 0U, hdr.record_hash);
    savce_wal_header_encode(&hdr, wire);

    rc = write_all_fd(w->fd, wire, SAVCE_WAL_HEADER_SIZE);
    if (rc != SAVCE_WAL_OK) {
        return rc;
    }

    copy_bytes(w->head_hash, hdr.record_hash, 32U);
    w->next_seq += 1ULL;
    w->byte_offset += SAVCE_WAL_HEADER_SIZE;
    return SAVCE_WAL_OK;
}

int savce_wal_writer_append_sav7(savce_wal_writer_t *w,
                                 uint16_t record_type,
                                 uint32_t flags,
                                 uint64_t epoch_or_ts,
                                 const uint8_t *payload,
                                 uint32_t payload_len) {
    savce_wal_header_t hdr;
    uint8_t wire[SAVCE_WAL_HEADER_SIZE];
    uint8_t pad_zeros[8] = {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U};
    uint64_t aligned_len;
    uint64_t pad_len;
    int rc;

    if (w == NULL || w->fd < 0 || payload_len > SAVCE_WAL_MAX_PAYLOAD ||
        (payload_len > 0U && payload == NULL)) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }

    hdr.magic[0] = 'S';
    hdr.magic[1] = 'A';
    hdr.magic[2] = 'V';
    hdr.magic[3] = '7';
    hdr.version = SAVCE_WAL_VERSION_SAV7;
    hdr.record_type = record_type;
    hdr.flags = flags;
    hdr.payload_len = payload_len;
    hdr.seq = w->next_seq;
    hdr.epoch_or_ts = epoch_or_ts;
    zero_bytes(hdr.record_hash, 32U);

    savce_wal_compute_record_hash(w->head_hash, &hdr, payload, payload_len, hdr.record_hash);
    savce_wal_header_encode(&hdr, wire);

    rc = write_all_fd(w->fd, wire, SAVCE_WAL_HEADER_SIZE);
    if (rc != SAVCE_WAL_OK) {
        return rc;
    }
    if (payload_len > 0U) {
        rc = write_all_fd(w->fd, payload, (size_t)payload_len);
        if (rc != SAVCE_WAL_OK) {
            return rc;
        }
    }

    aligned_len = savce_wal_align8((uint64_t)payload_len);
    pad_len = aligned_len - (uint64_t)payload_len;
    if (pad_len > 0ULL) {
        rc = write_all_fd(w->fd, pad_zeros, (size_t)pad_len);
        if (rc != SAVCE_WAL_OK) {
            return rc;
        }
    }

    copy_bytes(w->head_hash, hdr.record_hash, 32U);
    w->next_seq += 1ULL;
    w->byte_offset += (uint64_t)SAVCE_WAL_HEADER_SIZE + aligned_len;
    return SAVCE_WAL_OK;
}

int savce_wal_writer_sync(savce_wal_writer_t *w) {
    if (w == NULL || w->fd < 0) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }
    return (fsync(w->fd) == 0) ? SAVCE_WAL_OK : SAVCE_WAL_ERR_IO;
}

int savce_wal_writer_close(savce_wal_writer_t *w) {
    int rc;
    if (w == NULL || w->fd < 0) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }
    rc = close(w->fd);
    w->fd = -1;
    return (rc == 0) ? SAVCE_WAL_OK : SAVCE_WAL_ERR_IO;
}

#endif /* !defined(__wasm__) */
