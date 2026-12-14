#include "vlk_compactor.h"
#include <string.h>

/* ============================================================================
 * Pure-Integer Little-Endian Serialization Helpers (Zero Float)
 * ============================================================================ */

static void put_u16_le(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)((v >> 8) & 0xFFU);
}

static void put_u32_le(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)((v >> 8) & 0xFFU);
    p[2] = (uint8_t)((v >> 16) & 0xFFU);
    p[3] = (uint8_t)((v >> 24) & 0xFFU);
}

static void put_u64_le(uint8_t *p, uint64_t v) {
    p[0] = (uint8_t)(v & 0xFFULL);
    p[1] = (uint8_t)((v >> 8) & 0xFFULL);
    p[2] = (uint8_t)((v >> 16) & 0xFFULL);
    p[3] = (uint8_t)((v >> 24) & 0xFFULL);
    p[4] = (uint8_t)((v >> 32) & 0xFFULL);
    p[5] = (uint8_t)((v >> 40) & 0xFFULL);
    p[6] = (uint8_t)((v >> 48) & 0xFFULL);
    p[7] = (uint8_t)((v >> 56) & 0xFFULL);
}

static uint16_t get_u16_le(const uint8_t *p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static uint32_t get_u32_le(const uint8_t *p) {
    return (uint32_t)p[0]
         | ((uint32_t)p[1] << 8)
         | ((uint32_t)p[2] << 16)
         | ((uint32_t)p[3] << 24);
}

static uint64_t get_u64_le(const uint8_t *p) {
    return (uint64_t)p[0]
         | ((uint64_t)p[1] << 8)
         | ((uint64_t)p[2] << 16)
         | ((uint64_t)p[3] << 24)
         | ((uint64_t)p[4] << 32)
         | ((uint64_t)p[5] << 40)
         | ((uint64_t)p[6] << 48)
         | ((uint64_t)p[7] << 56);
}

/* ============================================================================
 * FIPS 180-4 SHA-256 (Pure Integer, Zero External Dependencies)
 * ============================================================================ */

static const uint32_t SHA256_K[64] = {
    0x428a2f98U, 0x71374491U, 0xb5c0fbcfU, 0xe9b5dba5U,
    0x3956c25bU, 0x59f111f1U, 0x923f82a4U, 0xab1c5ed5U,
    0xd807aa98U, 0x12835b01U, 0x243185beU, 0x550c7dc3U,
    0x72be5d74U, 0x80deb1feU, 0x9bdc06a7U, 0xc19bf174U,
    0xe49b69c1U, 0xefbe4786U, 0x0fc19dc6U, 0x240ca1ccU,
    0x2de92c6fU, 0x4a7484aaU, 0x5cb0a9dcU, 0x76f988daU,
    0x983e5152U, 0xa831c66dU, 0xb00327c8U, 0xbf597fc7U,
    0xc6e00bf3U, 0xd5a79147U, 0x06ca6351U, 0x14292967U,
    0x27b70a85U, 0x2e1b2138U, 0x4d2c6dfcU, 0x53380d13U,
    0x650a7354U, 0x766a0abbU, 0x81c2c92eU, 0x92722c85U,
    0xa2bfe8a1U, 0xa81a664bU, 0xc24b8b70U, 0xc76c51a3U,
    0xd192e819U, 0xd6990624U, 0xf40e3585U, 0x106aa070U,
    0x19a4c116U, 0x1e376c08U, 0x2748774cU, 0x34b0bcb5U,
    0x391c0cb3U, 0x4ed8aa4aU, 0x5b9cca4fU, 0x682e6ff3U,
    0x748f82eeU, 0x78a5636fU, 0x84c87814U, 0x8cc70208U,
    0x90befffaU, 0xa4506cebU, 0xbef9a3f7U, 0xc67178f2U
};

static inline uint32_t rotr32(uint32_t x, uint32_t n) {
    return (x >> n) | (x << (32U - n));
}

typedef struct {
    uint32_t state[8];
    uint64_t bitlen;
    uint8_t  buf[64];
    size_t   buflen;
} sha256_ctx_t;

static void sha256_transform(sha256_ctx_t *ctx, const uint8_t block[64]) {
    uint32_t w[64];
    for (uint32_t i = 0; i < 16U; ++i) {
        w[i] = ((uint32_t)block[i * 4U] << 24)
             | ((uint32_t)block[i * 4U + 1U] << 16)
             | ((uint32_t)block[i * 4U + 2U] << 8)
             | ((uint32_t)block[i * 4U + 3U]);
    }
    for (uint32_t i = 16U; i < 64U; ++i) {
        uint32_t s0 = rotr32(w[i - 15U], 7U) ^ rotr32(w[i - 15U], 18U) ^ (w[i - 15U] >> 3);
        uint32_t s1 = rotr32(w[i - 2U], 17U) ^ rotr32(w[i - 2U], 19U) ^ (w[i - 2U] >> 10);
        w[i] = w[i - 16U] + s0 + w[i - 7U] + s1;
    }

    uint32_t a = ctx->state[0];
    uint32_t b = ctx->state[1];
    uint32_t c = ctx->state[2];
    uint32_t d = ctx->state[3];
    uint32_t e = ctx->state[4];
    uint32_t f = ctx->state[5];
    uint32_t g = ctx->state[6];
    uint32_t h = ctx->state[7];

    for (uint32_t i = 0; i < 64U; ++i) {
        uint32_t S1 = rotr32(e, 6U) ^ rotr32(e, 11U) ^ rotr32(e, 25U);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t temp1 = h + S1 + ch + SHA256_K[i] + w[i];
        uint32_t S0 = rotr32(a, 2U) ^ rotr32(a, 13U) ^ rotr32(a, 22U);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t temp2 = S0 + maj;

        h = g;
        g = f;
        f = e;
        e = d + temp1;
        d = c;
        c = b;
        b = a;
        a = temp1 + temp2;
    }

    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
    ctx->state[4] += e;
    ctx->state[5] += f;
    ctx->state[6] += g;
    ctx->state[7] += h;
}

static void sha256_init(sha256_ctx_t *ctx) {
    ctx->state[0] = 0x6a09e667U;
    ctx->state[1] = 0xbb67ae85U;
    ctx->state[2] = 0x3c6ef372U;
    ctx->state[3] = 0xa54ff53aU;
    ctx->state[4] = 0x510e527fU;
    ctx->state[5] = 0x9b05688cU;
    ctx->state[6] = 0x1f83d9abU;
    ctx->state[7] = 0x5be0cd19U;
    ctx->bitlen = 0ULL;
    ctx->buflen = 0U;
}

static void sha256_update(sha256_ctx_t *ctx, const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; ++i) {
        ctx->buf[ctx->buflen++] = data[i];
        if (ctx->buflen == 64U) {
            sha256_transform(ctx, ctx->buf);
            ctx->bitlen += 512ULL;
            ctx->buflen = 0U;
        }
    }
}

static void sha256_final(sha256_ctx_t *ctx, uint8_t out_hash[VLK_HASH_LEN]) {
    uint64_t total_bits = ctx->bitlen + ((uint64_t)ctx->buflen * 8ULL);
    ctx->buf[ctx->buflen++] = 0x80U;
    if (ctx->buflen > 56U) {
        while (ctx->buflen < 64U) {
            ctx->buf[ctx->buflen++] = 0x00U;
        }
        sha256_transform(ctx, ctx->buf);
        ctx->buflen = 0U;
    }
    while (ctx->buflen < 56U) {
        ctx->buf[ctx->buflen++] = 0x00U;
    }
    for (uint32_t i = 0; i < 8U; ++i) {
        ctx->buf[56U + i] = (uint8_t)((total_bits >> (56U - i * 8U)) & 0xFFULL);
    }
    sha256_transform(ctx, ctx->buf);

    for (uint32_t i = 0; i < 8U; ++i) {
        out_hash[i * 4U]      = (uint8_t)((ctx->state[i] >> 24) & 0xFFU);
        out_hash[i * 4U + 1U] = (uint8_t)((ctx->state[i] >> 16) & 0xFFU);
        out_hash[i * 4U + 2U] = (uint8_t)((ctx->state[i] >> 8) & 0xFFU);
        out_hash[i * 4U + 3U] = (uint8_t)(ctx->state[i] & 0xFFU);
    }
}

void vlk_sha256(const uint8_t *data, size_t len, uint8_t out_hash[VLK_HASH_LEN]) {
    sha256_ctx_t ctx;
    sha256_init(&ctx);
    if (data != NULL && len > 0U) {
        sha256_update(&ctx, data, len);
    }
    sha256_final(&ctx, out_hash);
}

/* ============================================================================
 * SplitMix64 Deterministic Integer PRNG (Zero Float)
 * ============================================================================ */

static uint64_t splitmix64_next(uint64_t *x) {
    uint64_t z = (*x += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

/* ============================================================================
 * State Lifecycle & Canonical Hashing
 * ============================================================================ */

void vlk_state_compute_digest(const vlk_state_t *state, uint8_t out_digest[VLK_HASH_LEN]) {
    /* Canonical layout: "VLK_STATE_V1" (12) + step_count (8) + params_q16 (128) + fisher_diag_q16 (64) = 212 bytes */
    uint8_t buf[212];
    memcpy(buf, "VLK_STATE_V1", 12U);
    put_u64_le(buf + 12U, state->step_count);
    for (uint32_t i = 0; i < VLK_STATE_DIM; ++i) {
        put_u64_le(buf + 20U + i * 8U, (uint64_t)state->params_q16[i]);
    }
    for (uint32_t i = 0; i < VLK_FISHER_DIM; ++i) {
        put_u32_le(buf + 148U + i * 4U, state->fisher_diag_q16[i]);
    }
    vlk_sha256(buf, sizeof(buf), out_digest);
}

void vlk_state_init(vlk_state_t *state, uint64_t seed) {
    if (state == NULL) {
        return;
    }
    memset(state, 0, sizeof(*state));
    uint64_t rng = seed ^ 0x53415637564c4b33ULL; /* "SAV7VLK3" */
    for (uint32_t i = 0; i < VLK_STATE_DIM; ++i) {
        int64_t v = (int64_t)(splitmix64_next(&rng) & 0xFFFFFULL) - 524288LL;
        state->params_q16[i] = v;
    }
    for (uint32_t i = 0; i < VLK_FISHER_DIM; ++i) {
        state->fisher_diag_q16[i] = 65536U; /* 1.0 in Q16.16 */
    }
    state->step_count = 0ULL;
    vlk_state_compute_digest(state, state->state_digest);
}

/* ============================================================================
 * Net CoW Delta Hash & Quotient Hash Helpers
 * ============================================================================ */

static void compute_net_cow_delta_hash(
    const int64_t net_delta_q16[VLK_STATE_DIM],
    uint8_t out_hash[VLK_HASH_LEN]
) {
    /* "VLK_COW_V1" (10) + 16 * 8 (128) = 138 bytes */
    uint8_t buf[138];
    memcpy(buf, "VLK_COW_V1", 10U);
    for (uint32_t i = 0; i < VLK_STATE_DIM; ++i) {
        put_u64_le(buf + 10U + i * 8U, (uint64_t)net_delta_q16[i]);
    }
    vlk_sha256(buf, sizeof(buf), out_hash);
}

static void compute_quotient_hash(
    const vlk_quotient_epoch_t *epoch,
    uint8_t out_hash[VLK_HASH_LEN]
) {
    /* "VLK_EPOCH_V1" (12) + epoch_id (8) + step_start (8) + step_end (8)
     * + state_digest (32) + net_cow_delta_hash (32) + fisher_diag_q16 (64)
     * + parent_quotient_hash (32) = 196 bytes */
    uint8_t buf[196];
    size_t off = 0U;
    memcpy(buf + off, "VLK_EPOCH_V1", 12U); off += 12U;
    put_u64_le(buf + off, epoch->epoch_id); off += 8U;
    put_u64_le(buf + off, epoch->step_start); off += 8U;
    put_u64_le(buf + off, epoch->step_end); off += 8U;
    memcpy(buf + off, epoch->state_digest, VLK_HASH_LEN); off += VLK_HASH_LEN;
    memcpy(buf + off, epoch->net_cow_delta_hash, VLK_HASH_LEN); off += VLK_HASH_LEN;
    for (uint32_t i = 0; i < VLK_FISHER_DIM; ++i) {
        put_u32_le(buf + off, epoch->fisher_diag_q16[i]);
        off += 4U;
    }
    memcpy(buf + off, epoch->parent_quotient_hash, VLK_HASH_LEN); off += VLK_HASH_LEN;
    vlk_sha256(buf, off, out_hash);
}

static void compute_wal_record_hash(
    const sav7_wal_record_t *rec,
    uint8_t out_hash[VLK_HASH_LEN]
) {
    /* Canonical first 136 bytes of serialized WAL record (everything before record_hash) */
    uint8_t buf[SAV7_WAL_RECORD_BYTES - VLK_HASH_LEN];
    size_t off = 0U;
    put_u32_le(buf + off, rec->magic); off += 4U;
    put_u16_le(buf + off, rec->version); off += 2U;
    put_u16_le(buf + off, rec->flags); off += 2U;
    put_u64_le(buf + off, rec->step_index); off += 8U;
    put_u32_le(buf + off, rec->page_id); off += 4U;
    put_u32_le(buf + off, rec->num_deltas); off += 4U;
    for (uint32_t i = 0; i < SAV7_DELTAS_PER_RECORD; ++i) {
        put_u16_le(buf + off, rec->deltas[i].param_idx); off += 2U;
        put_u16_le(buf + off, rec->deltas[i].fisher_bucket); off += 2U;
        put_u32_le(buf + off, (uint32_t)rec->deltas[i].delta_q16); off += 4U;
        put_u32_le(buf + off, rec->deltas[i].fisher_contrib_q16); off += 4U;
    }
    memcpy(buf + off, rec->prev_state_digest, VLK_HASH_LEN); off += VLK_HASH_LEN;
    memcpy(buf + off, rec->state_digest, VLK_HASH_LEN); off += VLK_HASH_LEN;
    vlk_sha256(buf, off, out_hash);
}

/* ============================================================================
 * SAV7 WAL Record Application, Replay, and Wire Serialization
 * ============================================================================ */

int vlk_wal_step_apply(
    vlk_state_t *state,
    uint64_t step_index,
    uint32_t page_id,
    const sav7_cow_delta_t *deltas,
    uint32_t num_deltas,
    sav7_wal_record_t *out_rec
) {
    if (state == NULL || out_rec == NULL) {
        return VLK_ERR_NULL;
    }
    if (num_deltas > SAV7_DELTAS_PER_RECORD) {
        return VLK_ERR_RANGE;
    }
    if (num_deltas > 0U && deltas == NULL) {
        return VLK_ERR_NULL;
    }

    memset(out_rec, 0, sizeof(*out_rec));
    out_rec->magic = SAV7_MAGIC;
    out_rec->version = SAV7_VERSION;
    out_rec->flags = 0U;
    out_rec->step_index = step_index;
    out_rec->page_id = page_id;
    out_rec->num_deltas = num_deltas;
    memcpy(out_rec->prev_state_digest, state->state_digest, VLK_HASH_LEN);

    for (uint32_t i = 0; i < num_deltas; ++i) {
        uint16_t pidx = deltas[i].param_idx;
        uint16_t fidx = deltas[i].fisher_bucket;
        if (pidx >= VLK_STATE_DIM || fidx >= VLK_FISHER_DIM) {
            return VLK_ERR_RANGE;
        }
        out_rec->deltas[i] = deltas[i];
        state->params_q16[pidx] += (int64_t)deltas[i].delta_q16;
        state->fisher_diag_q16[fidx] += deltas[i].fisher_contrib_q16;
    }

    state->step_count += 1ULL;
    vlk_state_compute_digest(state, state->state_digest);
    memcpy(out_rec->state_digest, state->state_digest, VLK_HASH_LEN);
    compute_wal_record_hash(out_rec, out_rec->record_hash);
    return VLK_OK;
}

int vlk_wal_replay_record(vlk_state_t *state, const sav7_wal_record_t *rec) {
    if (state == NULL || rec == NULL) {
        return VLK_ERR_NULL;
    }
    if (rec->magic != SAV7_MAGIC || rec->version != SAV7_VERSION) {
        return VLK_ERR_MAGIC;
    }
    if (rec->num_deltas > SAV7_DELTAS_PER_RECORD) {
        return VLK_ERR_RANGE;
    }

    /* Verify record integrity hash */
    uint8_t check_hash[VLK_HASH_LEN];
    compute_wal_record_hash(rec, check_hash);
    if (memcmp(check_hash, rec->record_hash, VLK_HASH_LEN) != 0) {
        return VLK_ERR_DIGEST;
    }

    /* Verify pre-step state hash chain */
    if (memcmp(state->state_digest, rec->prev_state_digest, VLK_HASH_LEN) != 0) {
        return VLK_ERR_CHAIN;
    }

    for (uint32_t i = 0; i < rec->num_deltas; ++i) {
        uint16_t pidx = rec->deltas[i].param_idx;
        uint16_t fidx = rec->deltas[i].fisher_bucket;
        if (pidx >= VLK_STATE_DIM || fidx >= VLK_FISHER_DIM) {
            return VLK_ERR_RANGE;
        }
        state->params_q16[pidx] += (int64_t)rec->deltas[i].delta_q16;
        state->fisher_diag_q16[fidx] += rec->deltas[i].fisher_contrib_q16;
    }

    state->step_count += 1ULL;
    vlk_state_compute_digest(state, state->state_digest);

    if (memcmp(state->state_digest, rec->state_digest, VLK_HASH_LEN) != 0) {
        return VLK_ERR_DIGEST;
    }
    return VLK_OK;
}

int vlk_wal_replay_stream(
    vlk_state_t *state,
    const sav7_wal_record_t *records,
    size_t count
) {
    if (state == NULL || (count > 0U && records == NULL)) {
        return VLK_ERR_NULL;
    }
    for (size_t i = 0; i < count; ++i) {
        int rc = vlk_wal_replay_record(state, &records[i]);
        if (rc != VLK_OK) {
            return rc;
        }
    }
    return VLK_OK;
}

int vlk_wal_serialize(const sav7_wal_record_t *rec, uint8_t out_buf[SAV7_WAL_RECORD_BYTES]) {
    if (rec == NULL || out_buf == NULL) {
        return VLK_ERR_NULL;
    }
    size_t off = 0U;
    put_u32_le(out_buf + off, rec->magic); off += 4U;
    put_u16_le(out_buf + off, rec->version); off += 2U;
    put_u16_le(out_buf + off, rec->flags); off += 2U;
    put_u64_le(out_buf + off, rec->step_index); off += 8U;
    put_u32_le(out_buf + off, rec->page_id); off += 4U;
    put_u32_le(out_buf + off, rec->num_deltas); off += 4U;
    for (uint32_t i = 0; i < SAV7_DELTAS_PER_RECORD; ++i) {
        put_u16_le(out_buf + off, rec->deltas[i].param_idx); off += 2U;
        put_u16_le(out_buf + off, rec->deltas[i].fisher_bucket); off += 2U;
        put_u32_le(out_buf + off, (uint32_t)rec->deltas[i].delta_q16); off += 4U;
        put_u32_le(out_buf + off, rec->deltas[i].fisher_contrib_q16); off += 4U;
    }
    memcpy(out_buf + off, rec->prev_state_digest, VLK_HASH_LEN); off += VLK_HASH_LEN;
    memcpy(out_buf + off, rec->state_digest, VLK_HASH_LEN); off += VLK_HASH_LEN;
    memcpy(out_buf + off, rec->record_hash, VLK_HASH_LEN); off += VLK_HASH_LEN;
    return (off == SAV7_WAL_RECORD_BYTES) ? VLK_OK : VLK_ERR_RANGE;
}

int vlk_wal_deserialize(const uint8_t in_buf[SAV7_WAL_RECORD_BYTES], sav7_wal_record_t *out_rec) {
    if (in_buf == NULL || out_rec == NULL) {
        return VLK_ERR_NULL;
    }
    size_t off = 0U;
    out_rec->magic = get_u32_le(in_buf + off); off += 4U;
    out_rec->version = get_u16_le(in_buf + off); off += 2U;
    out_rec->flags = get_u16_le(in_buf + off); off += 2U;
    out_rec->step_index = get_u64_le(in_buf + off); off += 8U;
    out_rec->page_id = get_u32_le(in_buf + off); off += 4U;
    out_rec->num_deltas = get_u32_le(in_buf + off); off += 4U;
    for (uint32_t i = 0; i < SAV7_DELTAS_PER_RECORD; ++i) {
        out_rec->deltas[i].param_idx = get_u16_le(in_buf + off); off += 2U;
        out_rec->deltas[i].fisher_bucket = get_u16_le(in_buf + off); off += 2U;
        out_rec->deltas[i].delta_q16 = (int32_t)get_u32_le(in_buf + off); off += 4U;
        out_rec->deltas[i].fisher_contrib_q16 = get_u32_le(in_buf + off); off += 4U;
    }
    memcpy(out_rec->prev_state_digest, in_buf + off, VLK_HASH_LEN); off += VLK_HASH_LEN;
    memcpy(out_rec->state_digest, in_buf + off, VLK_HASH_LEN); off += VLK_HASH_LEN;
    memcpy(out_rec->record_hash, in_buf + off, VLK_HASH_LEN); off += VLK_HASH_LEN;
    if (out_rec->magic != SAV7_MAGIC || out_rec->version != SAV7_VERSION) {
        return VLK_ERR_MAGIC;
    }
    return VLK_OK;
}

/* ============================================================================
 * VL-K Observable Quotient Epoch Algebraic Fold & Associative Composition
 * ============================================================================ */

int vlk_epoch_fold_wal(
    uint64_t epoch_id,
    const sav7_wal_record_t *records,
    size_t count,
    const uint8_t parent_quotient_hash[VLK_HASH_LEN],
    vlk_quotient_epoch_t *out_epoch
) {
    if (records == NULL || out_epoch == NULL) {
        return VLK_ERR_NULL;
    }
    if (count == 0U) {
        return VLK_ERR_EMPTY;
    }

    memset(out_epoch, 0, sizeof(*out_epoch));
    out_epoch->epoch_id = epoch_id;
    out_epoch->step_start = records[0].step_index;
    out_epoch->step_end = records[count - 1U].step_index;

    for (size_t i = 0; i < count; ++i) {
        const sav7_wal_record_t *r = &records[i];
        if (r->magic != SAV7_MAGIC || r->version != SAV7_VERSION) {
            return VLK_ERR_MAGIC;
        }
        if (r->num_deltas > SAV7_DELTAS_PER_RECORD) {
            return VLK_ERR_RANGE;
        }
        if (i > 0U) {
            if (r->step_index != records[i - 1U].step_index + 1ULL) {
                return VLK_ERR_CHAIN;
            }
            if (memcmp(r->prev_state_digest, records[i - 1U].state_digest, VLK_HASH_LEN) != 0) {
                return VLK_ERR_CHAIN;
            }
        }

        uint8_t check_hash[VLK_HASH_LEN];
        compute_wal_record_hash(r, check_hash);
        if (memcmp(check_hash, r->record_hash, VLK_HASH_LEN) != 0) {
            return VLK_ERR_DIGEST;
        }

        for (uint32_t d = 0; d < r->num_deltas; ++d) {
            uint16_t pidx = r->deltas[d].param_idx;
            uint16_t fidx = r->deltas[d].fisher_bucket;
            if (pidx >= VLK_STATE_DIM || fidx >= VLK_FISHER_DIM) {
                return VLK_ERR_RANGE;
            }
            out_epoch->net_delta_q16[pidx] += (int64_t)r->deltas[d].delta_q16;
            out_epoch->fisher_diag_q16[fidx] += r->deltas[d].fisher_contrib_q16;
        }
    }

    memcpy(out_epoch->state_digest, records[count - 1U].state_digest, VLK_HASH_LEN);
    compute_net_cow_delta_hash(out_epoch->net_delta_q16, out_epoch->net_cow_delta_hash);

    if (parent_quotient_hash != NULL) {
        memcpy(out_epoch->parent_quotient_hash, parent_quotient_hash, VLK_HASH_LEN);
    } else {
        memset(out_epoch->parent_quotient_hash, 0, VLK_HASH_LEN);
    }

    compute_quotient_hash(out_epoch, out_epoch->quotient_hash);
    return VLK_OK;
}

int vlk_epoch_verify_hash(const vlk_quotient_epoch_t *epoch) {
    if (epoch == NULL) {
        return VLK_ERR_NULL;
    }
    uint8_t expected_cow[VLK_HASH_LEN];
    compute_net_cow_delta_hash(epoch->net_delta_q16, expected_cow);
    if (memcmp(expected_cow, epoch->net_cow_delta_hash, VLK_HASH_LEN) != 0) {
        return VLK_ERR_DIGEST;
    }

    uint8_t expected_q[VLK_HASH_LEN];
    compute_quotient_hash(epoch, expected_q);
    if (memcmp(expected_q, epoch->quotient_hash, VLK_HASH_LEN) != 0) {
        return VLK_ERR_DIGEST;
    }
    return VLK_OK;
}

int vlk_epoch_compose(
    uint64_t new_epoch_id,
    const vlk_quotient_epoch_t *left,
    const vlk_quotient_epoch_t *right,
    vlk_quotient_epoch_t *out_epoch
) {
    if (left == NULL || right == NULL || out_epoch == NULL) {
        return VLK_ERR_NULL;
    }
    if (vlk_epoch_verify_hash(left) != VLK_OK || vlk_epoch_verify_hash(right) != VLK_OK) {
        return VLK_ERR_DIGEST;
    }
    if (left->step_end + 1ULL != right->step_start) {
        return VLK_ERR_CHAIN;
    }

    vlk_quotient_epoch_t tmp;
    memset(&tmp, 0, sizeof(tmp));
    tmp.epoch_id = new_epoch_id;
    tmp.step_start = left->step_start;
    tmp.step_end = right->step_end;
    memcpy(tmp.state_digest, right->state_digest, VLK_HASH_LEN);
    memcpy(tmp.parent_quotient_hash, left->parent_quotient_hash, VLK_HASH_LEN);

    for (uint32_t i = 0; i < VLK_STATE_DIM; ++i) {
        tmp.net_delta_q16[i] = left->net_delta_q16[i] + right->net_delta_q16[i];
    }
    for (uint32_t i = 0; i < VLK_FISHER_DIM; ++i) {
        tmp.fisher_diag_q16[i] = left->fisher_diag_q16[i] + right->fisher_diag_q16[i];
    }

    compute_net_cow_delta_hash(tmp.net_delta_q16, tmp.net_cow_delta_hash);
    compute_quotient_hash(&tmp, tmp.quotient_hash);

    *out_epoch = tmp;
    return VLK_OK;
}

int vlk_epoch_replay_single(
    vlk_state_t *state,
    const vlk_quotient_epoch_t *epoch,
    const uint8_t *expected_parent_hash
) {
    if (state == NULL || epoch == NULL) {
        return VLK_ERR_NULL;
    }
    int rc = vlk_epoch_verify_hash(epoch);
    if (rc != VLK_OK) {
        return rc;
    }
    if (expected_parent_hash != NULL) {
        if (memcmp(epoch->parent_quotient_hash, expected_parent_hash, VLK_HASH_LEN) != 0) {
            return VLK_ERR_CHAIN;
        }
    }
    if (epoch->step_end < epoch->step_start) {
        return VLK_ERR_RANGE;
    }

    for (uint32_t i = 0; i < VLK_STATE_DIM; ++i) {
        state->params_q16[i] += epoch->net_delta_q16[i];
    }
    for (uint32_t i = 0; i < VLK_FISHER_DIM; ++i) {
        state->fisher_diag_q16[i] += epoch->fisher_diag_q16[i];
    }

    state->step_count += (epoch->step_end - epoch->step_start) + 1ULL;
    vlk_state_compute_digest(state, state->state_digest);

    if (memcmp(state->state_digest, epoch->state_digest, VLK_HASH_LEN) != 0) {
        return VLK_ERR_DIGEST;
    }
    return VLK_OK;
}

int vlk_epoch_replay_chain(
    vlk_state_t *state,
    const vlk_quotient_epoch_t *epochs,
    size_t count
) {
    if (state == NULL || (count > 0U && epochs == NULL)) {
        return VLK_ERR_NULL;
    }
    uint8_t zero_hash[VLK_HASH_LEN];
    memset(zero_hash, 0, sizeof(zero_hash));
    const uint8_t *expected_parent = zero_hash;

    for (size_t i = 0; i < count; ++i) {
        int rc = vlk_epoch_replay_single(state, &epochs[i], expected_parent);
        if (rc != VLK_OK) {
            return rc;
        }
        expected_parent = epochs[i].quotient_hash;
    }
    return VLK_OK;
}

int vlk_epoch_serialize(const vlk_quotient_epoch_t *epoch, uint8_t out_buf[VLK_QUOTIENT_BYTES]) {
    if (epoch == NULL || out_buf == NULL) {
        return VLK_ERR_NULL;
    }
    size_t off = 0U;
    put_u64_le(out_buf + off, epoch->epoch_id); off += 8U;
    put_u64_le(out_buf + off, epoch->step_start); off += 8U;
    put_u64_le(out_buf + off, epoch->step_end); off += 8U;
    memcpy(out_buf + off, epoch->state_digest, VLK_HASH_LEN); off += VLK_HASH_LEN;
    memcpy(out_buf + off, epoch->net_cow_delta_hash, VLK_HASH_LEN); off += VLK_HASH_LEN;
    for (uint32_t i = 0; i < VLK_FISHER_DIM; ++i) {
        put_u32_le(out_buf + off, epoch->fisher_diag_q16[i]); off += 4U;
    }
    for (uint32_t i = 0; i < VLK_STATE_DIM; ++i) {
        put_u64_le(out_buf + off, (uint64_t)epoch->net_delta_q16[i]); off += 8U;
    }
    memcpy(out_buf + off, epoch->parent_quotient_hash, VLK_HASH_LEN); off += VLK_HASH_LEN;
    memcpy(out_buf + off, epoch->quotient_hash, VLK_HASH_LEN); off += VLK_HASH_LEN;
    return (off == VLK_QUOTIENT_BYTES) ? VLK_OK : VLK_ERR_RANGE;
}

int vlk_epoch_deserialize(const uint8_t in_buf[VLK_QUOTIENT_BYTES], vlk_quotient_epoch_t *out_epoch) {
    if (in_buf == NULL || out_epoch == NULL) {
        return VLK_ERR_NULL;
    }
    size_t off = 0U;
    out_epoch->epoch_id = get_u64_le(in_buf + off); off += 8U;
    out_epoch->step_start = get_u64_le(in_buf + off); off += 8U;
    out_epoch->step_end = get_u64_le(in_buf + off); off += 8U;
    memcpy(out_epoch->state_digest, in_buf + off, VLK_HASH_LEN); off += VLK_HASH_LEN;
    memcpy(out_epoch->net_cow_delta_hash, in_buf + off, VLK_HASH_LEN); off += VLK_HASH_LEN;
    for (uint32_t i = 0; i < VLK_FISHER_DIM; ++i) {
        out_epoch->fisher_diag_q16[i] = get_u32_le(in_buf + off); off += 4U;
    }
    for (uint32_t i = 0; i < VLK_STATE_DIM; ++i) {
        out_epoch->net_delta_q16[i] = (int64_t)get_u64_le(in_buf + off); off += 8U;
    }
    memcpy(out_epoch->parent_quotient_hash, in_buf + off, VLK_HASH_LEN); off += VLK_HASH_LEN;
    memcpy(out_epoch->quotient_hash, in_buf + off, VLK_HASH_LEN); off += VLK_HASH_LEN;
    return vlk_epoch_verify_hash(out_epoch);
}

/* ============================================================================
 * Deterministic Synthetic Sparse Fisher CoW Delta Generator (Zero Float)
 * ============================================================================ */

void vlk_generate_synthetic_deltas(
    uint64_t step_index,
    uint64_t seed,
    uint32_t *out_page_id,
    sav7_cow_delta_t out_deltas[SAV7_DELTAS_PER_RECORD]
) {
    uint64_t rng = seed ^ (step_index * 0x9e3779b97f4a7c15ULL);
    if (out_page_id != NULL) {
        *out_page_id = (uint32_t)(splitmix64_next(&rng) & 0x3FFULL);
    }
    if (out_deltas == NULL) {
        return;
    }
    for (uint32_t i = 0; i < SAV7_DELTAS_PER_RECORD; ++i) {
        uint64_t r = splitmix64_next(&rng);
        out_deltas[i].param_idx = (uint16_t)(r & (VLK_STATE_DIM - 1U));
        out_deltas[i].fisher_bucket = (uint16_t)((r >> 8) & (VLK_FISHER_DIM - 1U));
        /* Signed Q16 delta in [-32768, +32767] */
        out_deltas[i].delta_q16 = (int32_t)((int64_t)((r >> 16) & 0xFFFFULL) - 32768LL);
        /* Positive Q16 Fisher diagonal contribution in [1, 4096] */
        out_deltas[i].fisher_contrib_q16 = (uint32_t)(((r >> 32) & 0xFFFULL) + 1ULL);
    }
}
