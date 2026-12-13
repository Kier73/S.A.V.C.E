#ifndef SAVCE_GROUND_ABI_H
#define SAVCE_GROUND_ABI_H

/*
 * SAVCE x PIX Consolidation Gate 1 -- Canonical Zero-Float Ground ABI
 * Shared across transport, observers, inquiry planner, structural memory,
 * CoW trainer, and action lifecycle.
 *
 * Strictly zero floating-point types. All fractions use fixed-point ppm
 * (parts per million, 0..1000000). All bitmasks use savce_bitset256_t
 * (256-bit multi-word) rather than 64-bit masks.
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SAVCE_GROUND_ABI_VERSION 1U
#define SAVCE_PPM_SCALE          1000000U
#define SAVCE_BITSET256_BITS     256U
#define SAVCE_BITSET256_WORDS    4U

/* -------------------------------------------------------------------------
 * 1. savce_bitset256_t (256-bit mask: removes 64-bit mask ceiling)
 * ------------------------------------------------------------------------- */
typedef struct savce_bitset256_s {
    uint64_t words[SAVCE_BITSET256_WORDS];
} savce_bitset256_t;

_Static_assert(sizeof(savce_bitset256_t) == 32U,
               "savce_bitset256_t must be 32 bytes");

static inline void savce_bitset256_zero(savce_bitset256_t *bs) {
    bs->words[0] = 0ULL;
    bs->words[1] = 0ULL;
    bs->words[2] = 0ULL;
    bs->words[3] = 0ULL;
}

static inline void savce_bitset256_set(savce_bitset256_t *bs, uint32_t bit) {
    if (bit < SAVCE_BITSET256_BITS) {
        bs->words[bit >> 6U] |= (1ULL << (bit & 63U));
    }
}

static inline void savce_bitset256_clear(savce_bitset256_t *bs, uint32_t bit) {
    if (bit < SAVCE_BITSET256_BITS) {
        bs->words[bit >> 6U] &= ~(1ULL << (bit & 63U));
    }
}

static inline uint32_t savce_bitset256_test(const savce_bitset256_t *bs, uint32_t bit) {
    if (bit >= SAVCE_BITSET256_BITS) {
        return 0U;
    }
    return (uint32_t)((bs->words[bit >> 6U] >> (bit & 63U)) & 1ULL);
}

static inline savce_bitset256_t savce_bitset256_or(savce_bitset256_t a, savce_bitset256_t b) {
    savce_bitset256_t r;
    r.words[0] = a.words[0] | b.words[0];
    r.words[1] = a.words[1] | b.words[1];
    r.words[2] = a.words[2] | b.words[2];
    r.words[3] = a.words[3] | b.words[3];
    return r;
}

static inline savce_bitset256_t savce_bitset256_and(savce_bitset256_t a, savce_bitset256_t b) {
    savce_bitset256_t r;
    r.words[0] = a.words[0] & b.words[0];
    r.words[1] = a.words[1] & b.words[1];
    r.words[2] = a.words[2] & b.words[2];
    r.words[3] = a.words[3] & b.words[3];
    return r;
}

static inline uint32_t savce_bitset256_is_empty(const savce_bitset256_t *bs) {
    return ((bs->words[0] | bs->words[1] | bs->words[2] | bs->words[3]) == 0ULL) ? 1U : 0U;
}

static inline uint32_t savce_bitset256_equal(const savce_bitset256_t *a,
                                             const savce_bitset256_t *b) {
    uint64_t diff = (a->words[0] ^ b->words[0]) |
                    (a->words[1] ^ b->words[1]) |
                    (a->words[2] ^ b->words[2]) |
                    (a->words[3] ^ b->words[3]);
    return (diff == 0ULL) ? 1U : 0U;
}

uint32_t savce_bitset256_popcount(const savce_bitset256_t *bs);

/* -------------------------------------------------------------------------
 * 2. savce_revision_pin_t
 * ------------------------------------------------------------------------- */
typedef struct savce_revision_pin_s {
    uint64_t source_revision;
    uint64_t high_water_epoch;
    uint8_t  etag_hash[32];
    uint8_t  ground_digest[32];
    uint8_t  intention_digest[32];
} savce_revision_pin_t;

_Static_assert(sizeof(savce_revision_pin_t) == 112U,
               "savce_revision_pin_t must be 112 bytes");

/* -------------------------------------------------------------------------
 * 3. savce_ground_morphism_t
 * ------------------------------------------------------------------------- */
typedef struct savce_ground_morphism_s {
    uint64_t src_ground;
    uint64_t dst_ground;
    uint8_t  src_digest[32];
    uint8_t  dst_digest[32];
    uint8_t  witness_sha256[32];
} savce_ground_morphism_t;

_Static_assert(sizeof(savce_ground_morphism_t) == 112U,
               "savce_ground_morphism_t must be 112 bytes");

/* -------------------------------------------------------------------------
 * 4. Kleene 3-State Logic & savce_observer_return_t
 * ------------------------------------------------------------------------- */
typedef enum savce_kleene3_e {
    SAVCE_KLEENE_FALSE   = 0U,
    SAVCE_KLEENE_TRUE    = 1U,
    SAVCE_KLEENE_UNKNOWN = 2U
} savce_kleene3_t;

static inline uint8_t savce_kleene_not(uint8_t v) {
    if (v == SAVCE_KLEENE_FALSE) return SAVCE_KLEENE_TRUE;
    if (v == SAVCE_KLEENE_TRUE)  return SAVCE_KLEENE_FALSE;
    return SAVCE_KLEENE_UNKNOWN;
}

static inline uint8_t savce_kleene_and(uint8_t a, uint8_t b) {
    if (a == SAVCE_KLEENE_FALSE || b == SAVCE_KLEENE_FALSE) return SAVCE_KLEENE_FALSE;
    if (a == SAVCE_KLEENE_TRUE  && b == SAVCE_KLEENE_TRUE)  return SAVCE_KLEENE_TRUE;
    return SAVCE_KLEENE_UNKNOWN;
}

static inline uint8_t savce_kleene_or(uint8_t a, uint8_t b) {
    if (a == SAVCE_KLEENE_TRUE  || b == SAVCE_KLEENE_TRUE)  return SAVCE_KLEENE_TRUE;
    if (a == SAVCE_KLEENE_FALSE && b == SAVCE_KLEENE_FALSE) return SAVCE_KLEENE_FALSE;
    return SAVCE_KLEENE_UNKNOWN;
}

typedef struct savce_observer_return_s {
    uint64_t                observer_id;
    uint64_t                ground_id;
    uint8_t                 cert_fingerprint[32];
    uint8_t                 ed25519_pubkey[32];
    savce_revision_pin_t    pin;
    savce_ground_morphism_t morphism;
    uint8_t                 predicate_value; /* savce_kleene3_t: FALSE=0, TRUE=1, UNKNOWN=2 */
    uint8_t                 reserved_pad[3];
    uint32_t                confidence_ppm;  /* 0..1000000 */
    uint8_t                 sig[64];
} savce_observer_return_t;

_Static_assert(sizeof(savce_observer_return_t) == 376U,
               "savce_observer_return_t must be 376 bytes");

/* -------------------------------------------------------------------------
 * 5. Action Lifecycle & savce_effect_receipt_t
 * ------------------------------------------------------------------------- */
typedef enum savce_lifecycle_state_e {
    SAVCE_LIFECYCLE_PROPOSED   = 0U,
    SAVCE_LIFECYCLE_AUTHORIZED = 1U,
    SAVCE_LIFECYCLE_DISPATCHED = 2U,
    SAVCE_LIFECYCLE_EXECUTED   = 3U,
    SAVCE_LIFECYCLE_VERIFIED   = 4U,
    SAVCE_LIFECYCLE_ABORTED    = 5U
} savce_lifecycle_state_t;

typedef enum savce_effect_status_e {
    SAVCE_EFFECT_UNKNOWN     = 0U,
    SAVCE_EFFECT_PENDING     = 1U,
    SAVCE_EFFECT_COMMITTED   = 2U,
    SAVCE_EFFECT_ROLLED_BACK = 3U,
    SAVCE_EFFECT_FAILED      = 4U
} savce_effect_status_t;

typedef struct savce_effect_receipt_s {
    uint64_t             action_id;
    uint32_t             lifecycle_state;   /* savce_lifecycle_state_t */
    uint32_t             effect_status;     /* savce_effect_status_t */
    savce_revision_pin_t pin;
    uint32_t             predicted_class;
    uint32_t             observed_class;
    uint32_t             residual_ppm;
    uint32_t             reserved0;
    savce_bitset256_t    localized_experts; /* 256-bit expert mask */
    uint8_t              receipt_sha256[32];
} savce_effect_receipt_t;

_Static_assert(sizeof(savce_effect_receipt_t) == 208U,
               "savce_effect_receipt_t must be 208 bytes");

/*
 * Strictly derive effect_committed from signed effect_status == SAVCE_EFFECT_COMMITTED.
 * Never hardcoded.
 */
static inline uint8_t savce_effect_is_committed(const savce_effect_receipt_t *receipt) {
    if (receipt == NULL) {
        return 0U;
    }
    return (receipt->effect_status == (uint32_t)SAVCE_EFFECT_COMMITTED) ? 1U : 0U;
}

/* -------------------------------------------------------------------------
 * 6. Structural Memory: savce_conflict_witness_t & savce_structural_edge_t
 * ------------------------------------------------------------------------- */
typedef enum savce_edge_status_e {
    SAVCE_EDGE_HYPOTHESIS    = 0U,
    SAVCE_EDGE_AUTHORITATIVE = 1U,
    SAVCE_EDGE_CONFLICT      = 2U
} savce_edge_status_t;

typedef struct savce_conflict_witness_s {
    uint8_t              witness_a[32];
    uint8_t              witness_b[32];
    uint32_t             status;    /* savce_edge_status_t: HYPOTHESIS/AUTHORITATIVE/CONFLICT */
    uint32_t             reserved0;
    savce_revision_pin_t pin;
} savce_conflict_witness_t;

_Static_assert(sizeof(savce_conflict_witness_t) == 184U,
               "savce_conflict_witness_t must be 184 bytes");

typedef struct savce_structural_edge_s {
    uint64_t                 src_node;
    uint64_t                 dst_node;
    uint32_t                 relation_type;
    uint32_t                 status;    /* savce_edge_status_t: HYPOTHESIS/AUTHORITATIVE/CONFLICT */
    uint32_t                 weight_ppm;
    uint32_t                 reserved0;
    uint8_t                  witness_a[32];
    uint8_t                  witness_b[32];
    savce_revision_pin_t     pin;
} savce_structural_edge_t;

_Static_assert(sizeof(savce_structural_edge_t) == 208U,
               "savce_structural_edge_t must be 208 bytes");

/* Canonical deterministic hashing helpers (endian-independent, zero-float) */
void savce_revision_pin_hash(const savce_revision_pin_t *pin, uint8_t out[32]);
void savce_ground_morphism_hash(const savce_ground_morphism_t *m, uint8_t out[32]);
void savce_effect_receipt_compute_hash(const savce_effect_receipt_t *r, uint8_t out[32]);
int  savce_effect_receipt_verify_hash(const savce_effect_receipt_t *r);

#ifdef __cplusplus
}
#endif

#endif /* SAVCE_GROUND_ABI_H */
