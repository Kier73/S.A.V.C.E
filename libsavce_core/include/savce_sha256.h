#ifndef SAVCE_SHA256_H
#define SAVCE_SHA256_H

/*
 * SAVCE x PIX Consolidation Gate 1 -- Canonical Zero-Float SHA-256 ABI
 * Single shared header for SHA-NI (x86_64) and Portable C11 (x86_64, aarch64,
 * riscv64, wasm32) backends. Zero floating-point types or operations.
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SAVCE_SHA256_DIGEST_SIZE 32U
#define SAVCE_SHA256_BLOCK_SIZE  64U

typedef struct savce_sha256_ctx_s {
    uint32_t state[8];
    uint64_t total_len;
    uint32_t buf_len;
    uint32_t reserved0;
    uint8_t  buf[SAVCE_SHA256_BLOCK_SIZE];
} savce_sha256_ctx_t;

_Static_assert(sizeof(savce_sha256_ctx_t) == 112U,
               "savce_sha256_ctx_t must be exactly 112 bytes");

void savce_sha256_init(savce_sha256_ctx_t *ctx);
void savce_sha256_update(savce_sha256_ctx_t *ctx, const uint8_t *data, size_t len);
void savce_sha256_final(savce_sha256_ctx_t *ctx, uint8_t out[SAVCE_SHA256_DIGEST_SIZE]);
void savce_sha256_oneshot(const uint8_t *data, size_t len, uint8_t out[SAVCE_SHA256_DIGEST_SIZE]);

/* Constant-time 32-byte digest comparison: returns 1 if equal, 0 otherwise. */
int savce_sha256_ct_equal(const uint8_t a[SAVCE_SHA256_DIGEST_SIZE],
                          const uint8_t b[SAVCE_SHA256_DIGEST_SIZE]);

/* Returns static ASCII backend identifier ("shani" or "portable"). */
const char *savce_sha256_backend_name(void);

#ifdef __cplusplus
}
#endif

#endif /* SAVCE_SHA256_H */
