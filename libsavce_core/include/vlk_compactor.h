#ifndef VLK_COMPACTOR_H
#define VLK_COMPACTOR_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * SAV7 Write-Ahead Log (WAL) & VL-K Observable Quotient Epoch Compactor
 * Strictly zero floating-point types or instructions.
 * Cross-ISA deterministic little-endian canonical serialization + SHA-256.
 * ============================================================================ */

#define SAV7_MAGIC              0x37564153U /* "SAV7" in little-endian */
#define SAV7_VERSION            1U
#define SAV7_DELTAS_PER_RECORD  4U
#define VLK_STATE_DIM           16U
#define VLK_FISHER_DIM          16U
#define VLK_HASH_LEN            32U

/* Return status codes */
#define VLK_OK                  0
#define VLK_ERR_NULL           -1
#define VLK_ERR_MAGIC          -2
#define VLK_ERR_RANGE          -3
#define VLK_ERR_CHAIN          -4
#define VLK_ERR_DIGEST         -5
#define VLK_ERR_EMPTY          -6

/* Single sparse integer Fisher-gated CoW delta update (12 bytes) */
typedef struct {
    uint16_t param_idx;          /* Index in [0, VLK_STATE_DIM - 1] */
    uint16_t fisher_bucket;      /* Index in [0, VLK_FISHER_DIM - 1] */
    int32_t  delta_q16;          /* Q16.16 fixed-point signed state delta */
    uint32_t fisher_contrib_q16; /* Q16.16 fixed-point Fisher diagonal update */
} sav7_cow_delta_t;

/* SAV7-compatible WAL record (168 bytes serialized) */
typedef struct {
    uint32_t         magic;                               /* SAV7_MAGIC */
    uint16_t         version;                             /* SAV7_VERSION */
    uint16_t         flags;                               /* Reserved/domain flags */
    uint64_t         step_index;                          /* Monotonic transition step */
    uint32_t         page_id;                             /* CoW page identifier */
    uint32_t         num_deltas;                          /* Active entries <= SAV7_DELTAS_PER_RECORD */
    sav7_cow_delta_t deltas[SAV7_DELTAS_PER_RECORD];      /* Sparse Fisher CoW updates */
    uint8_t          prev_state_digest[VLK_HASH_LEN];     /* Running state SHA-256 before step */
    uint8_t          state_digest[VLK_HASH_LEN];          /* Running state SHA-256 after step */
    uint8_t          record_hash[VLK_HASH_LEN];           /* SHA-256 of canonical record body */
} sav7_wal_record_t;

/* Canonical state vector (exact integer Q16) */
typedef struct {
    uint64_t step_count;
    int64_t  params_q16[VLK_STATE_DIM];
    uint32_t fisher_diag_q16[VLK_FISHER_DIM];
    uint8_t  state_digest[VLK_HASH_LEN];
} vlk_state_t;

/* VL-K Observable Quotient Epoch (344 bytes serialized) */
typedef struct {
    uint64_t epoch_id;
    uint64_t step_start;
    uint64_t step_end;
    uint8_t  state_digest[VLK_HASH_LEN];
    uint8_t  net_cow_delta_hash[VLK_HASH_LEN];
    uint32_t fisher_diag_q16[VLK_FISHER_DIM];
    int64_t  net_delta_q16[VLK_STATE_DIM];
    uint8_t  parent_quotient_hash[VLK_HASH_LEN];
    uint8_t  quotient_hash[VLK_HASH_LEN];
} vlk_quotient_epoch_t;

/* Canonical wire sizes */
#define SAV7_WAL_RECORD_BYTES   168U
#define VLK_QUOTIENT_BYTES      344U

/* SHA-256 primitives (pure integer FIPS 180-4) */
void vlk_sha256(const uint8_t *data, size_t len, uint8_t out_hash[VLK_HASH_LEN]);

/* State lifecycle & canonical digest */
void vlk_state_init(vlk_state_t *state, uint64_t seed);
void vlk_state_compute_digest(const vlk_state_t *state, uint8_t out_digest[VLK_HASH_LEN]);

/* SAV7 WAL record creation, deterministic synthesis, serialization, and replay */
int vlk_wal_step_apply(
    vlk_state_t *state,
    uint64_t step_index,
    uint32_t page_id,
    const sav7_cow_delta_t *deltas,
    uint32_t num_deltas,
    sav7_wal_record_t *out_rec
);

int vlk_wal_replay_record(vlk_state_t *state, const sav7_wal_record_t *rec);

int vlk_wal_replay_stream(
    vlk_state_t *state,
    const sav7_wal_record_t *records,
    size_t count
);

int vlk_wal_serialize(const sav7_wal_record_t *rec, uint8_t out_buf[SAV7_WAL_RECORD_BYTES]);
int vlk_wal_deserialize(const uint8_t in_buf[SAV7_WAL_RECORD_BYTES], sav7_wal_record_t *out_rec);

/* VL-K Observable Quotient Epoch algebraic fold, composition, and replay */
int vlk_epoch_fold_wal(
    uint64_t epoch_id,
    const sav7_wal_record_t *records,
    size_t count,
    const uint8_t parent_quotient_hash[VLK_HASH_LEN],
    vlk_quotient_epoch_t *out_epoch
);

int vlk_epoch_compose(
    uint64_t new_epoch_id,
    const vlk_quotient_epoch_t *left,
    const vlk_quotient_epoch_t *right,
    vlk_quotient_epoch_t *out_epoch
);

int vlk_epoch_verify_hash(const vlk_quotient_epoch_t *epoch);

int vlk_epoch_replay_single(
    vlk_state_t *state,
    const vlk_quotient_epoch_t *epoch,
    const uint8_t *expected_parent_hash
);

int vlk_epoch_replay_chain(
    vlk_state_t *state,
    const vlk_quotient_epoch_t *epochs,
    size_t count
);

int vlk_epoch_serialize(const vlk_quotient_epoch_t *epoch, uint8_t out_buf[VLK_QUOTIENT_BYTES]);
int vlk_epoch_deserialize(const uint8_t in_buf[VLK_QUOTIENT_BYTES], vlk_quotient_epoch_t *out_epoch);

/* Deterministic integer PRNG step generator (SplitMix64) for benchmarks/tests */
void vlk_generate_synthetic_deltas(
    uint64_t step_index,
    uint64_t seed,
    uint32_t *out_page_id,
    sav7_cow_delta_t out_deltas[SAV7_DELTAS_PER_RECORD]
);

#ifdef __cplusplus
}
#endif

#endif /* VLK_COMPACTOR_H */
