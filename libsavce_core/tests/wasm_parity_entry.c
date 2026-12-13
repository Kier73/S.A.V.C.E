/*
 * SAVCE x PIX Consolidation Gate 1 -- Freestanding wasm32 Parity Entry
 * Compiled with clang --target=wasm32 -nostdlib (zero external imports).
 */

#include <stdint.h>
#include "savce_ground_abi.h"
#include "savce_sha256.h"
#include "savce_wal_v2.h"

static uint8_t g_parity_out[32];

static void copy32(uint8_t dst[32], const uint8_t src[32]) {
    uint32_t i;
    for (i = 0U; i < 32U; ++i) {
        dst[i] = src[i];
    }
}

__attribute__((export_name("savce_wasm_run_parity")))
uint32_t savce_wasm_run_parity(void) {
    uint8_t d_empty[32], d_abc[32], d_448[32], d_stream[32];
    uint8_t stream_buf[1024];
    uint32_t i;

    static const uint8_t V_ABC[3] = { 'a', 'b', 'c' };
    static const uint8_t V_448[56] = {
        'a','b','c','d','b','c','d','e','c','d','e','f','d','e','f','g',
        'e','f','g','h','f','g','h','i','g','h','i','j','h','i','j','k',
        'i','j','k','l','j','k','l','m','k','l','m','n','l','m','n','o',
        'm','n','o','p','n','o','p','q'
    };

    savce_sha256_oneshot(V_ABC, 0U, d_empty);
    savce_sha256_oneshot(V_ABC, 3U, d_abc);
    savce_sha256_oneshot(V_448, 56U, d_448);

    for (i = 0U; i < 1024U; ++i) {
        stream_buf[i] = (uint8_t)((i * 37U + 13U) & 0xFFU);
    }
    savce_sha256_oneshot(stream_buf, 1024U, d_stream);

    savce_bitset256_t bs;
    savce_bitset256_zero(&bs);
    savce_bitset256_set(&bs, 0U);
    savce_bitset256_set(&bs, 63U);
    savce_bitset256_set(&bs, 64U);
    savce_bitset256_set(&bs, 127U);
    savce_bitset256_set(&bs, 128U);
    savce_bitset256_set(&bs, 191U);
    savce_bitset256_set(&bs, 255U);
    if (savce_bitset256_popcount(&bs) != 7U) {
        return 0U;
    }

    savce_effect_receipt_t rec;
    {
        uint8_t *raw = (uint8_t *)(void *)&rec;
        for (i = 0U; i < (uint32_t)sizeof(rec); ++i) {
            raw[i] = 0U;
        }
    }
    rec.action_id = 9001ULL;
    rec.lifecycle_state = SAVCE_LIFECYCLE_VERIFIED;
    rec.effect_status = SAVCE_EFFECT_COMMITTED;
    rec.pin.source_revision = 42ULL;
    rec.pin.high_water_epoch = 1001ULL;
    copy32(rec.pin.etag_hash, d_abc);
    copy32(rec.pin.ground_digest, d_448);
    copy32(rec.pin.intention_digest, d_stream);
    rec.predicted_class = 3U;
    rec.observed_class = 3U;
    rec.residual_ppm = 1250U;
    rec.localized_experts = bs;
    savce_effect_receipt_compute_hash(&rec, rec.receipt_sha256);
    if (!savce_effect_receipt_verify_hash(&rec)) {
        return 0U;
    }

    savce_sha256_ctx_t pctx;
    savce_sha256_init(&pctx);
    savce_sha256_update(&pctx, d_empty, 32U);
    savce_sha256_update(&pctx, d_abc, 32U);
    savce_sha256_update(&pctx, d_448, 32U);
    savce_sha256_update(&pctx, d_stream, 32U);
    savce_sha256_update(&pctx, rec.receipt_sha256, 32U);
    savce_sha256_final(&pctx, g_parity_out);

    return (uint32_t)(uintptr_t)&g_parity_out[0];
}
