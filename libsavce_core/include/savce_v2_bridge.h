#ifndef SAVCE_V2_BRIDGE_H
#define SAVCE_V2_BRIDGE_H

/*
 * SAVCE v2 Unified Bridge ABI
 *
 * Connects the 4 certified SAVCE v2 C11 libraries:
 *   - M1: eg2_runtime.h     (.eg2ext ternary inference & Online-Softmax monoid)
 *   - M2: vipc_transport.h  (32-byte F2-syndrome + CRC32C binary IPC)
 *   - M3: vlk_compactor.h   (VL-K observable quotient epoch compactor)
 *   - M4: istar_holonomy.h  ((I*)^8 non-Abelian holonomy & 2I-Feistel envelope)
 * directly to libsavce_core's canonical SAV7 WAL (savce_wal_v2.h) and
 * GroundABI (savce_ground_abi.h).
 *
 * Strictly zero floating-point types or instructions.
 */

#include <stddef.h>
#include <stdint.h>

#include "savce_ground_abi.h"
#include "savce_sha256.h"
#include "savce_wal_v2.h"
#include "eg2_runtime.h"
#include "vipc_transport.h"
#include "vlk_compactor.h"
#include "istar_holonomy.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Canonical SAV7 TLV record types for SAVCE v2 subsystems */
#define SAVCE_WAL_REC_VLK_QUOTIENT    0x0020U
#define SAVCE_WAL_REC_ISTAR_HOLONOMY  0x0021U
#define SAVCE_WAL_REC_EG2_MONOID      0x0022U
#define SAVCE_WAL_REC_VIPC_FRAME      0x0023U

/* Canonical wire sizes for bridge payloads */
#define SAVCE_V2_ISTAR_WITNESS_BYTES  144U
#define SAVCE_V2_EG2_WITNESS_BYTES    152U
#define SAVCE_FILEVISOR_BRIDGE_BYTES  200U

/* =========================================================================
 * 1. Canonical Kleene-3 <-> Virtual Layer vl.triad.K3 + conflict_h1 Bridge
 *    Resolves #64 Finding #1 & #4 via VL-Math OperationalLTS injection (#79):
 *      Phi(supports, refutes) = (vl_k3, conflict_h1) in K3 x B
 *    SAVCE native savce_kleene3_t : FALSE=0, TRUE=1,    UNKNOWN=2
 *    Virtual Layer vl.triad.K3    : FALSE=0, UNKNOWN=1, TRUE=2
 * ========================================================================= */
typedef enum savce_vl_k3_e {
    SAVCE_VL_K3_FALSE   = 0U,
    SAVCE_VL_K3_UNKNOWN = 1U,
    SAVCE_VL_K3_TRUE    = 2U
} savce_vl_k3_t;

typedef struct savce_vl_evidence4_s {
    uint8_t vl_k3;        /* savce_vl_k3_t: FALSE=0, UNKNOWN=1, TRUE=2 */
    uint8_t conflict_h1;  /* 1 iff Sheaf H^1 > 0 / (supports=1, refutes=1) */
    uint8_t reserved[2];
} savce_vl_evidence4_t;

_Static_assert(sizeof(savce_vl_evidence4_t) == 4U,
               "savce_vl_evidence4_t must be 4 bytes");

/* Explicit fail-closed enum remappers (never pass raw uint8_t across FFI!) */
uint8_t savce_kleene3_to_vl_k3(uint8_t savce_k3);
uint8_t savce_vl_k3_to_kleene3(uint8_t vl_k3);

/* Canonical wire strings ("false" | "unknown" | "true") */
const char *savce_vl_k3_to_str(uint8_t vl_k3);
int savce_vl_k3_from_str(const char *s, uint8_t *out_vl_k3);

/* 4-valued OperationalLTS bijection: B^2 <-> im(Phi) subset of K3 x B */
savce_vl_evidence4_t savce_kleene3_to_vl_evidence4(uint8_t savce_k3, uint8_t conflict_h1);
savce_vl_evidence4_t savce_vl_evidence4_from_bits(uint8_t supports, uint8_t refutes);
int savce_vl_evidence4_to_bits(savce_vl_evidence4_t ev, uint8_t *out_supports, uint8_t *out_refutes);
savce_vl_evidence4_t savce_observer_return_to_vl_evidence4(
    const savce_observer_return_t *ret,
    uint8_t sheaf_h1_conflict
);

/* =========================================================================
 * 2. savce_revision_pin_t <-> FileVisor RevisionPin Bridge
 *    Resolves #64 Finding #5 while keeping savce_revision_pin_t 112 B intact.
 * ========================================================================= */
typedef enum savce_pin_strength_e {
    SAVCE_PIN_STRENGTH_UNKNOWN = 0U,
    SAVCE_PIN_STRENGTH_WEAK    = 1U,
    SAVCE_PIN_STRENGTH_STRONG  = 2U
} savce_pin_strength_t;

typedef struct savce_filevisor_pin_bridge_s {
    savce_revision_pin_t savce_pin;             /* 112 B canonical SAVCE pin */
    uint64_t             object_size_bytes;     /* FileVisor size (0 if !has_size) */
    uint64_t             last_modified_epoch_s; /* FileVisor UTC seconds (0 if !has_last_modified) */
    uint8_t              strength;              /* savce_pin_strength_t */
    uint8_t              has_size;              /* 0 or 1 */
    uint8_t              has_last_modified;     /* 0 or 1 */
    uint8_t              reserved[5];
    uint8_t              source_id_sha256[32];  /* SHA-256("filevisor.source_id\0" || source_id) */
    uint8_t              revision_id_sha256[32];/* SHA-256("filevisor.revision_id\0" || revision_id) */
} savce_filevisor_pin_bridge_t;

_Static_assert(sizeof(savce_filevisor_pin_bridge_t) == SAVCE_FILEVISOR_BRIDGE_BYTES,
               "savce_filevisor_pin_bridge_t must be 200 bytes");

const char *savce_pin_strength_to_str(uint8_t strength);
int savce_pin_strength_from_str(const char *s, uint8_t *out_strength);

int savce_filevisor_pin_build(
    const char *source_id,
    const char *revision_id,
    uint8_t strength,
    const char *etag,
    uint64_t object_size_bytes,
    uint8_t has_size,
    uint64_t last_modified_epoch_s,
    uint8_t has_last_modified,
    uint64_t source_revision,
    uint64_t high_water_epoch,
    const uint8_t ground_digest[32],
    const uint8_t intention_digest[32],
    savce_filevisor_pin_bridge_t *out_bridge
);

int savce_filevisor_pin_is_strong_verified(const savce_filevisor_pin_bridge_t *bp);
int savce_filevisor_pin_matches_savce(
    const savce_filevisor_pin_bridge_t *bp,
    const savce_revision_pin_t *pin
);
void savce_filevisor_pin_hash(const savce_filevisor_pin_bridge_t *bp, uint8_t out[32]);

/*
 * Derive the 64-bit little-endian vIPC etag_pin directly from a GroundABI
 * savce_revision_pin_t.etag_hash[0..7].
 */
uint64_t savce_v2_etag_pin_from_revision(const savce_revision_pin_t *pin);

/*
 * Wrap a GroundABI savce_effect_receipt_t (208 bytes) into a verified 32-byte
 * vIPC binary envelope pinned to rcpt->pin.
 */
vipc_status_t savce_v2_vipc_wrap_effect_receipt(
    const savce_effect_receipt_t *rcpt,
    uint64_t monotonic_nonce,
    vipc_header_t *hdr_out,
    uint8_t payload_out[sizeof(savce_effect_receipt_t)]
);

/*
 * Encode a deterministic Q16 embedding / Online-Softmax output into a GroundABI
 * Kleene-3 savce_observer_return_t (zero-float).
 * Uses eg2_l2_normalize_q16 + savce_sha256 for canonical witness hashing.
 * Values within [threshold_q16 - margin_q16, threshold_q16 + margin_q16] emit
 * SAVCE_KLEENE_UNKNOWN (fail-closed refusal band).
 */
int savce_v2_eg2_observer_return(
    uint64_t observer_id,
    uint64_t ground_id,
    const savce_revision_pin_t *pin,
    const int32_t *embedding_q16,
    uint32_t dim,
    int32_t threshold_q16,
    int32_t margin_q16,
    savce_observer_return_t *out_ret
);

/*
 * Encode an (I*)^8 holonomy + 2I-Feistel reversible witness bound to a
 * GroundABI savce_revision_pin_t into a canonical 144-byte buffer.
 */
int savce_v2_encode_istar_witness(
    const savce_revision_pin_t *pin,
    uint64_t holonomy8,
    IStarFeistelState feistel,
    uint8_t trapped,
    uint8_t out_buf[SAVCE_V2_ISTAR_WITNESS_BYTES]
);

#if !defined(__wasm__)

/*
 * Append a serialized 344-byte VL-K observable quotient epoch into a canonical
 * SHA-256-chained SAV7 WAL (record type SAVCE_WAL_REC_VLK_QUOTIENT).
 */
int savce_v2_wal_append_vlk_epoch(
    savce_wal_writer_t *w,
    uint64_t epoch_or_ts,
    const vlk_quotient_epoch_t *epoch
);

/*
 * Append a GroundABI-pinned (I*)^8 holonomy + 2I-Feistel witness into a
 * canonical SHA-256-chained SAV7 WAL (record type SAVCE_WAL_REC_ISTAR_HOLONOMY).
 */
int savce_v2_wal_append_istar_witness(
    savce_wal_writer_t *w,
    uint64_t epoch_or_ts,
    const savce_revision_pin_t *pin,
    uint64_t holonomy8,
    IStarFeistelState feistel,
    uint8_t trapped
);

#endif /* !defined(__wasm__) */

#ifdef __cplusplus
}
#endif

#endif /* SAVCE_V2_BRIDGE_H */
