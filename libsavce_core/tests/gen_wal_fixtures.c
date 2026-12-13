/*
 * SAVCE x PIX Consolidation Gate 1 -- WAL Fixture Generator
 *
 * Generates:
 *   1. fixtures/sav6_128.wal              : 128-frame legacy SAV6 64-byte log
 *   2. fixtures/sav7_256.wal              : 256-frame unified SAV7 v2 TLV log
 *   3. fixtures/sav7_256_corrupt_tail.wal : SAV7 256-frame + 37-byte corrupted tail
 *   4. fixtures/sav7_256_tamper_1bit.wal  : SAV7 256-frame with 1-bit flip in seq=127
 */

#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "savce_ground_abi.h"
#include "savce_sha256.h"
#include "savce_wal_v2.h"

static int copy_file_raw(const char *src_path, const char *dst_path) {
    int in_fd = open(src_path, O_RDONLY);
    int out_fd;
    uint8_t buf[4096];
    ssize_t n;
    if (in_fd < 0) return -1;
    out_fd = open(dst_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out_fd < 0) {
        close(in_fd);
        return -1;
    }
    while ((n = read(in_fd, buf, sizeof(buf))) > 0) {
        ssize_t w = write(out_fd, buf, (size_t)n);
        if (w != n) {
            close(in_fd);
            close(out_fd);
            return -1;
        }
    }
    fsync(out_fd);
    close(in_fd);
    close(out_fd);
    return 0;
}

int main(void) {
    savce_wal_writer_t w;
    uint32_t i;

    /* 1. Generate 128-frame legacy SAV6 fixture */
    if (savce_wal_writer_open(&w, "fixtures/sav6_128.wal", 1) != SAVCE_WAL_OK) {
        fprintf(stderr, "FAIL: open sav6_128.wal\n");
        return 1;
    }
    for (i = 0U; i < 128U; ++i) {
        if (savce_wal_writer_append_sav6(&w,
                                         SAVCE_WAL_REC_LEGACY_FRAME,
                                         (i & 7U),
                                         1700000000ULL + (uint64_t)i) != SAVCE_WAL_OK) {
            fprintf(stderr, "FAIL: append sav6 frame %u\n", i);
            return 1;
        }
    }
    savce_wal_writer_sync(&w);
    savce_wal_writer_close(&w);

    /* 2. Generate 256-frame unified SAV7 v2 TLV fixture */
    if (savce_wal_writer_open(&w, "fixtures/sav7_256.wal", 1) != SAVCE_WAL_OK) {
        fprintf(stderr, "FAIL: open sav7_256.wal\n");
        return 1;
    }
    uint64_t seq127_payload_offset = 0ULL;
    for (i = 0U; i < 256U; ++i) {
        uint8_t payload[96];
        uint32_t plen = 13U + (i % 73U); /* Varied lengths including non-multiples of 8 */
        uint32_t j;
        for (j = 0U; j < plen; ++j) {
            payload[j] = (uint8_t)((i * 31U + j * 17U + 5U) & 0xFFU);
        }
        if (i == 127U) {
            seq127_payload_offset = w.byte_offset + SAVCE_WAL_HEADER_SIZE + 5ULL;
        }
        uint16_t rtype = (uint16_t)(SAVCE_WAL_REC_REVISION_PIN + (i % 6U));
        if (savce_wal_writer_append_sav7(&w,
                                         rtype,
                                         (i & 0x0FU),
                                         1800000000ULL + (uint64_t)i * 10ULL,
                                         payload,
                                         plen) != SAVCE_WAL_OK) {
            fprintf(stderr, "FAIL: append sav7 frame %u\n", i);
            return 1;
        }
    }
    savce_wal_writer_sync(&w);
    savce_wal_writer_close(&w);

    /* 3. Create corrupted tail fixture (append 37-byte partial/corrupt tail) */
    if (copy_file_raw("fixtures/sav7_256.wal", "fixtures/sav7_256_corrupt_tail.wal") != 0) {
        fprintf(stderr, "FAIL: copy corrupt_tail\n");
        return 1;
    }
    {
        int fd = open("fixtures/sav7_256_corrupt_tail.wal", O_WRONLY | O_APPEND);
        uint8_t junk[37];
        for (i = 0U; i < 37U; ++i) {
            junk[i] = (uint8_t)(0xA0U + i);
        }
        /* Start with SAV7 magic to simulate mid-write crash of header */
        junk[0] = 'S'; junk[1] = 'A'; junk[2] = 'V'; junk[3] = '7';
        if (write(fd, junk, sizeof(junk)) != (ssize_t)sizeof(junk)) {
            close(fd);
            return 1;
        }
        fsync(fd);
        close(fd);
    }

    /* 4. Create 1-bit tamper fixture (flip 1 bit in seq=127 payload) */
    if (copy_file_raw("fixtures/sav7_256.wal", "fixtures/sav7_256_tamper_1bit.wal") != 0) {
        fprintf(stderr, "FAIL: copy tamper_1bit\n");
        return 1;
    }
    {
        int fd = open("fixtures/sav7_256_tamper_1bit.wal", O_RDWR);
        uint8_t b = 0U;
        if (lseek(fd, (off_t)seq127_payload_offset, SEEK_SET) < 0 ||
            read(fd, &b, 1U) != 1) {
            close(fd);
            return 1;
        }
        b ^= 0x01U; /* Exact 1-bit flip */
        if (lseek(fd, (off_t)seq127_payload_offset, SEEK_SET) < 0 ||
            write(fd, &b, 1U) != 1) {
            close(fd);
            return 1;
        }
        fsync(fd);
        close(fd);
    }

    printf("Fixtures generated successfully (seq127_tamper_offset=%llu)\n",
           (unsigned long long)seq127_payload_offset);
    return 0;
}
