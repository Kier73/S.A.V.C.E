/*
 * SAVCE x PIX Consolidation Gate 1 -- 4-ISA Bit-Exact Parity & ABI Test
 * Zero-float C11 test harness for x86_64 (SHA-NI & Portable), aarch64, riscv64.
 */

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "savce_ground_abi.h"
#include "savce_sha256.h"
#include "savce_wal_v2.h"

static void hex_print(const uint8_t d[32]) {
    static const char H[16] = "0123456789abcdef";
    char out[65];
    uint32_t i;
    for (i = 0U; i < 32U; ++i) {
        out[i * 2U]      = H[(d[i] >> 4U) & 0x0FU];
        out[i * 2U + 1U] = H[d[i] & 0x0FU];
    }
    out[64] = '\0';
    printf("%s", out);
}

static int hex_eq(const uint8_t d[32], const char *expected_hex) {
    static const char H[16] = "0123456789abcdef";
    char out[65];
    uint32_t i;
    for (i = 0U; i < 32U; ++i) {
        out[i * 2U]      = H[(d[i] >> 4U) & 0x0FU];
        out[i * 2U + 1U] = H[d[i] & 0x0FU];
    }
    out[64] = '\0';
    return (strcmp(out, expected_hex) == 0) ? 1 : 0;
}

int main(void) {
    uint8_t d_empty[32], d_abc[32], d_448[32], d_stream[32];
    uint8_t stream_buf[1024];
    uint32_t i;

    /* 1. NIST FIPS 180-4 SHA-256 test vectors */
    savce_sha256_oneshot((const uint8_t *)"", 0U, d_empty);
    if (!hex_eq(d_empty, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855")) {
        fprintf(stderr, "FAIL: NIST empty vector mismatch\n");
        return 1;
    }

    savce_sha256_oneshot((const uint8_t *)"abc", 3U, d_abc);
    if (!hex_eq(d_abc, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")) {
        fprintf(stderr, "FAIL: NIST abc vector mismatch\n");
        return 1;
    }

    const char *v448 = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    savce_sha256_oneshot((const uint8_t *)v448, 56U, d_448);
    if (!hex_eq(d_448, "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1")) {
        fprintf(stderr, "FAIL: NIST 448-bit vector mismatch\n");
        return 1;
    }

    /* Multi-chunk streaming update test (1024 bytes) */
    for (i = 0U; i < 1024U; ++i) {
        stream_buf[i] = (uint8_t)((i * 37U + 13U) & 0xFFU);
    }
    {
        savce_sha256_ctx_t ctx;
        uint8_t d_oneshot[32];
        savce_sha256_oneshot(stream_buf, 1024U, d_oneshot);
        savce_sha256_init(&ctx);
        savce_sha256_update(&ctx, stream_buf, 17U);
        savce_sha256_update(&ctx, stream_buf + 17U, 128U);
        savce_sha256_update(&ctx, stream_buf + 145U, 63U);
        savce_sha256_update(&ctx, stream_buf + 208U, 816U);
        savce_sha256_final(&ctx, d_stream);
        if (!savce_sha256_ct_equal(d_oneshot, d_stream)) {
            fprintf(stderr, "FAIL: streaming vs oneshot mismatch\n");
            return 1;
        }
    }

    /* 2. Ground ABI checks: savce_bitset256_t (>64-bit mask), effect_committed, Kleene 3-state */
    savce_bitset256_t bs;
    savce_bitset256_zero(&bs);
    savce_bitset256_set(&bs, 0U);
    savce_bitset256_set(&bs, 63U);
    savce_bitset256_set(&bs, 64U);
    savce_bitset256_set(&bs, 127U);
    savce_bitset256_set(&bs, 128U);
    savce_bitset256_set(&bs, 191U);
    savce_bitset256_set(&bs, 255U);
    if (savce_bitset256_popcount(&bs) != 7U || !savce_bitset256_test(&bs, 255U)) {
        fprintf(stderr, "FAIL: bitset256 check failed\n");
        return 1;
    }

    savce_effect_receipt_t rec;
    memset(&rec, 0, sizeof(rec));
    rec.action_id = 9001ULL;
    rec.lifecycle_state = SAVCE_LIFECYCLE_VERIFIED;
    rec.effect_status = SAVCE_EFFECT_PENDING;
    if (savce_effect_is_committed(&rec) != 0U) {
        fprintf(stderr, "FAIL: pending effect reported committed\n");
        return 1;
    }
    rec.effect_status = SAVCE_EFFECT_COMMITTED;
    if (savce_effect_is_committed(&rec) != 1U) {
        fprintf(stderr, "FAIL: committed effect not reported committed\n");
        return 1;
    }
    rec.pin.source_revision = 42ULL;
    rec.pin.high_water_epoch = 1001ULL;
    memcpy(rec.pin.etag_hash, d_abc, 32U);
    memcpy(rec.pin.ground_digest, d_448, 32U);
    memcpy(rec.pin.intention_digest, d_stream, 32U);
    rec.predicted_class = 3U;
    rec.observed_class = 3U;
    rec.residual_ppm = 1250U;
    rec.localized_experts = bs;
    savce_effect_receipt_compute_hash(&rec, rec.receipt_sha256);
    if (!savce_effect_receipt_verify_hash(&rec)) {
        fprintf(stderr, "FAIL: effect receipt hash verification failed\n");
        return 1;
    }

    /* 3. Compute canonical 4-ISA parity digest over all vectors + receipt hash */
    savce_sha256_ctx_t pctx;
    uint8_t parity_digest[32];
    savce_sha256_init(&pctx);
    savce_sha256_update(&pctx, d_empty, 32U);
    savce_sha256_update(&pctx, d_abc, 32U);
    savce_sha256_update(&pctx, d_448, 32U);
    savce_sha256_update(&pctx, d_stream, 32U);
    savce_sha256_update(&pctx, rec.receipt_sha256, 32U);
    savce_sha256_final(&pctx, parity_digest);

    printf("backend=%s parity_digest=", savce_sha256_backend_name());
    hex_print(parity_digest);
    printf("\n");
    return 0;
}
