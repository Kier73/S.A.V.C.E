#ifndef SAVCE_WAL_V2_H
#define SAVCE_WAL_V2_H

/*
 * SAVCE x PIX Consolidation Gate 1 -- Unified SAVCE WAL v2 Header
 *
 * Canonical 64-byte header supporting BOTH:
 *   - Legacy SAV6 64-byte fixed records (Stages 16-37 format; payload_len == 0)
 *   - Unified SAV7 v2 variable-length TLV records (64-byte header + payload_len
 *     bytes, padded to 8-byte alignment with zero bytes, SHA-256 chained
 *     prev_hash -> record_hash, atomic ftruncate + fsync crash-tail recovery)
 *
 * Zero floating-point operations. Zero mmap/shm_*. Endian-independent wire format.
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SAVCE_WAL_HEADER_SIZE     64U
#define SAVCE_WAL_ALIGN_BYTES     8U
#define SAVCE_WAL_MAX_PAYLOAD     (16U * 1024U * 1024U) /* 16 MiB safety cap */

#define SAVCE_WAL_VERSION_SAV6    6U
#define SAVCE_WAL_VERSION_SAV7    7U

/* Canonical TLV / frame record types */
typedef enum savce_wal_record_type_e {
    SAVCE_WAL_REC_LEGACY_FRAME    = 0x0001U,
    SAVCE_WAL_REC_REVISION_PIN    = 0x0010U,
    SAVCE_WAL_REC_GROUND_MORPHISM = 0x0011U,
    SAVCE_WAL_REC_OBSERVER_RETURN = 0x0012U,
    SAVCE_WAL_REC_EFFECT_RECEIPT  = 0x0013U,
    SAVCE_WAL_REC_STRUCTURAL_EDGE = 0x0014U,
    SAVCE_WAL_REC_CONFLICT_WITNESS= 0x0015U,
    SAVCE_WAL_REC_CHECKPOINT      = 0x00FFU
} savce_wal_record_type_t;

/* Verification and recovery status codes */
typedef enum savce_wal_status_e {
    SAVCE_WAL_OK                 = 0,
    SAVCE_WAL_RECOVERED_TAIL     = 1,
    SAVCE_WAL_ERR_IO             = -1,
    SAVCE_WAL_ERR_INVALID_ARG    = -2,
    SAVCE_WAL_ERR_BAD_MAGIC      = -3,
    SAVCE_WAL_ERR_BAD_VERSION    = -4,
    SAVCE_WAL_ERR_BAD_SEQ        = -5,
    SAVCE_WAL_ERR_BAD_PAYLOAD_LEN= -6,
    SAVCE_WAL_ERR_TRUNCATED_TAIL = -7,
    SAVCE_WAL_ERR_BAD_PADDING    = -8,
    SAVCE_WAL_ERR_HASH_MISMATCH  = -9
} savce_wal_status_t;

/*
 * Canonical 64-byte WAL header (little-endian wire encoding).
 *   [ 0.. 3] magic        : "SAV6" or "SAV7"
 *   [ 4.. 5] version      : 6 (SAV6) or 7 (SAV7)
 *   [ 6.. 7] record_type  : savce_wal_record_type_t
 *   [ 8..11] flags        : bitflags (zero-float)
 *   [12..15] payload_len  : 0 for SAV6; raw payload byte length for SAV7
 *   [16..23] seq          : monotonic sequence number (0, 1, 2, ...)
 *   [24..31] epoch_or_ts  : logical epoch / monotonic timestamp
 *   [32..63] record_hash  : SHA-256(prev_hash[32] || hdr_wire[0..31] || payload[0..payload_len-1])
 */
typedef struct savce_wal_header_s {
    uint8_t  magic[4];
    uint16_t version;
    uint16_t record_type;
    uint32_t flags;
    uint32_t payload_len;
    uint64_t seq;
    uint64_t epoch_or_ts;
    uint8_t  record_hash[32];
} savce_wal_header_t;

_Static_assert(sizeof(savce_wal_header_t) == SAVCE_WAL_HEADER_SIZE,
               "savce_wal_header_t must be exactly 64 bytes");

typedef struct savce_wal_verify_result_s {
    int32_t  status;
    uint32_t reserved0;
    uint64_t total_records;
    uint64_t sav6_records;
    uint64_t sav7_records;
    uint64_t original_bytes;
    uint64_t valid_bytes;
    uint64_t truncated_tail_bytes;
    int64_t  first_bad_seq;
    uint8_t  head_hash[32];
} savce_wal_verify_result_t;

/* Align a payload length up to an 8-byte boundary. */
static inline uint64_t savce_wal_align8(uint64_t n) {
    return (n + 7ULL) & ~7ULL;
}

/* Pure buffer / wire-format API (freestanding, available on all 4 ISAs incl. wasm32) */
void savce_wal_header_encode(const savce_wal_header_t *hdr, uint8_t out[SAVCE_WAL_HEADER_SIZE]);
void savce_wal_header_decode(const uint8_t in[SAVCE_WAL_HEADER_SIZE], savce_wal_header_t *hdr);

void savce_wal_compute_record_hash(const uint8_t prev_hash[32],
                                   const savce_wal_header_t *hdr,
                                   const uint8_t *payload,
                                   uint32_t payload_len,
                                   uint8_t out_hash[32]);

int savce_wal_verify_buffer(const uint8_t *buf,
                            size_t buf_len,
                            savce_wal_verify_result_t *res);

const char *savce_wal_status_str(int32_t status);

/* POSIX file-descriptor API (non-wasm32; zero mmap, zero shm_*) */
#if !defined(__wasm__)

typedef struct savce_wal_writer_s {
    int      fd;
    uint32_t reserved0;
    uint64_t next_seq;
    uint64_t byte_offset;
    uint8_t  head_hash[32];
} savce_wal_writer_t;

int savce_wal_writer_open(savce_wal_writer_t *w, const char *path, int create_truncate);
int savce_wal_writer_append_sav6(savce_wal_writer_t *w,
                                 uint16_t record_type,
                                 uint32_t flags,
                                 uint64_t epoch_or_ts);
int savce_wal_writer_append_sav7(savce_wal_writer_t *w,
                                 uint16_t record_type,
                                 uint32_t flags,
                                 uint64_t epoch_or_ts,
                                 const uint8_t *payload,
                                 uint32_t payload_len);
int savce_wal_writer_sync(savce_wal_writer_t *w);
int savce_wal_writer_close(savce_wal_writer_t *w);

int savce_wal_verify_fd(int fd, savce_wal_verify_result_t *res);
int savce_wal_verify_path(const char *path, savce_wal_verify_result_t *res);

/*
 * Atomic crash-tail recovery:
 * Walks the log from byte 0, finds the last valid SHA-256-chained record,
 * and if trailing incomplete/corrupt tail bytes exist, executes ftruncate(fd, valid_bytes)
 * followed by fsync(fd).
 */
int savce_wal_recover_fd(int fd, savce_wal_verify_result_t *res);
int savce_wal_recover_path(const char *path, savce_wal_verify_result_t *res);

#endif /* !defined(__wasm__) */

#ifdef __cplusplus
}
#endif

#endif /* SAVCE_WAL_V2_H */
