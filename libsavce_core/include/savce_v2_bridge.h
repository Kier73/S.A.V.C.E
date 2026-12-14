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
