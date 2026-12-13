/*
 * SAVCE x PIX Consolidation Gate 1 -- Canonical Ground ABI Helpers
 * Freestanding zero-float C11 (works across x86_64, aarch64, riscv64, wasm32).
 */

#include "savce_ground_abi.h"
#include "savce_sha256.h"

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

static uint32_t popcount64_swar(uint64_t x) {
    x = x - ((x >> 1U) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2U) & 0x3333333333333333ULL);
    x = (x + (x >> 4U)) & 0x0f0f0f0f0f0f0f0fULL;
    return (uint32_t)((x * 0x0101010101010101ULL) >> 56U);
}

uint32_t savce_bitset256_popcount(const savce_bitset256_t *bs) {
    if (bs == NULL) {
        return 0U;
    }
    return popcount64_swar(bs->words[0]) +
           popcount64_swar(bs->words[1]) +
           popcount64_swar(bs->words[2]) +
           popcount64_swar(bs->words[3]);
}

void savce_revision_pin_hash(const savce_revision_pin_t *pin, uint8_t out[32]) {
    savce_sha256_ctx_t ctx;
    uint8_t hdr[16];
    put_le64(hdr + 0U, pin->source_revision);
    put_le64(hdr + 8U, pin->high_water_epoch);

    savce_sha256_init(&ctx);
    savce_sha256_update(&ctx, hdr, sizeof(hdr));
    savce_sha256_update(&ctx, pin->etag_hash, 32U);
    savce_sha256_update(&ctx, pin->ground_digest, 32U);
    savce_sha256_update(&ctx, pin->intention_digest, 32U);
    savce_sha256_final(&ctx, out);
}

void savce_ground_morphism_hash(const savce_ground_morphism_t *m, uint8_t out[32]) {
    savce_sha256_ctx_t ctx;
    uint8_t hdr[16];
    put_le64(hdr + 0U, m->src_ground);
    put_le64(hdr + 8U, m->dst_ground);

    savce_sha256_init(&ctx);
    savce_sha256_update(&ctx, hdr, sizeof(hdr));
    savce_sha256_update(&ctx, m->src_digest, 32U);
    savce_sha256_update(&ctx, m->dst_digest, 32U);
    savce_sha256_update(&ctx, m->witness_sha256, 32U);
    savce_sha256_final(&ctx, out);
}

void savce_effect_receipt_compute_hash(const savce_effect_receipt_t *r, uint8_t out[32]) {
    savce_sha256_ctx_t ctx;
    uint8_t buf[64];
    uint8_t pin_digest[32];

    savce_revision_pin_hash(&r->pin, pin_digest);

    put_le64(buf + 0U,  r->action_id);
    put_le32(buf + 8U,  r->lifecycle_state);
    put_le32(buf + 12U, r->effect_status);
    put_le32(buf + 16U, r->predicted_class);
    put_le32(buf + 20U, r->observed_class);
    put_le32(buf + 24U, r->residual_ppm);
    put_le32(buf + 28U, (uint32_t)savce_effect_is_committed(r));
    put_le64(buf + 32U, r->localized_experts.words[0]);
    put_le64(buf + 40U, r->localized_experts.words[1]);
    put_le64(buf + 48U, r->localized_experts.words[2]);
    put_le64(buf + 56U, r->localized_experts.words[3]);

    savce_sha256_init(&ctx);
    savce_sha256_update(&ctx, buf, sizeof(buf));
    savce_sha256_update(&ctx, pin_digest, 32U);
    savce_sha256_final(&ctx, out);
}

int savce_effect_receipt_verify_hash(const savce_effect_receipt_t *r) {
    uint8_t expected[32];
    if (r == NULL) {
        return 0;
    }
    savce_effect_receipt_compute_hash(r, expected);
    return savce_sha256_ct_equal(expected, r->receipt_sha256);
}
