/*
 * SAVCE v2 Unified Bridge Implementation
 * Strictly zero floating-point types or instructions.
 */

#include "savce_v2_bridge.h"

#include <string.h>

static void store_u32_le(uint8_t *dst, uint32_t v) {
    dst[0] = (uint8_t)(v & 0xFFU);
    dst[1] = (uint8_t)((v >> 8U) & 0xFFU);
    dst[2] = (uint8_t)((v >> 16U) & 0xFFU);
    dst[3] = (uint8_t)((v >> 24U) & 0xFFU);
}

static void store_u64_le(uint8_t *dst, uint64_t v) {
    dst[0] = (uint8_t)(v & 0xFFULL);
    dst[1] = (uint8_t)((v >> 8U) & 0xFFULL);
    dst[2] = (uint8_t)((v >> 16U) & 0xFFULL);
    dst[3] = (uint8_t)((v >> 24U) & 0xFFULL);
    dst[4] = (uint8_t)((v >> 32U) & 0xFFULL);
    dst[5] = (uint8_t)((v >> 40U) & 0xFFULL);
    dst[6] = (uint8_t)((v >> 48U) & 0xFFULL);
    dst[7] = (uint8_t)((v >> 56U) & 0xFFULL);
}

static uint64_t load_u64_le(const uint8_t *src) {
    return ((uint64_t)src[0]) |
           ((uint64_t)src[1] << 8U) |
           ((uint64_t)src[2] << 16U) |
           ((uint64_t)src[3] << 24U) |
           ((uint64_t)src[4] << 32U) |
           ((uint64_t)src[5] << 40U) |
           ((uint64_t)src[6] << 48U) |
           ((uint64_t)src[7] << 56U);
}

uint64_t savce_v2_etag_pin_from_revision(const savce_revision_pin_t *pin) {
    if (pin == NULL) {
        return 0ULL;
    }
    return load_u64_le(pin->etag_hash);
}

vipc_status_t savce_v2_vipc_wrap_effect_receipt(
    const savce_effect_receipt_t *rcpt,
    uint64_t monotonic_nonce,
    vipc_header_t *hdr_out,
    uint8_t payload_out[sizeof(savce_effect_receipt_t)]
) {
    uint64_t etag_pin;
    if (rcpt == NULL || hdr_out == NULL || payload_out == NULL) {
        return VIPC_ERR_INVALID_ARG;
    }
    memcpy(payload_out, rcpt, sizeof(savce_effect_receipt_t));
    etag_pin = savce_v2_etag_pin_from_revision(&rcpt->pin);
    return vipc_build_header(
        hdr_out,
        VIPC_FLAG_CHECKPOINT,
        VIPC_MSG_DATA,
        monotonic_nonce,
        etag_pin,
        payload_out,
        (uint16_t)sizeof(savce_effect_receipt_t)
    );
}

int savce_v2_eg2_observer_return(
    uint64_t observer_id,
    uint64_t ground_id,
    const savce_revision_pin_t *pin,
    const int32_t *embedding_q16,
    uint32_t dim,
    int32_t threshold_q16,
    int32_t margin_q16,
    savce_observer_return_t *out_ret
) {
    int32_t norm_buf[EG2_MAX_MONOID_DIM];
    uint8_t wire_emb[EG2_MAX_MONOID_DIM * 4U];
    int64_t score_q16;
    uint32_t i;
    int64_t dist_q16;
    uint64_t conf_ppm;

    if (pin == NULL || embedding_q16 == NULL || out_ret == NULL ||
        dim == 0U || dim > EG2_MAX_MONOID_DIM || margin_q16 < 0) {
        return -1;
    }

    eg2_l2_normalize_q16(embedding_q16, norm_buf, dim);
    for (i = 0U; i < dim; ++i) {
        store_u32_le(wire_emb + (size_t)i * 4U, (uint32_t)norm_buf[i]);
    }

    memset(out_ret, 0, sizeof(*out_ret));
    out_ret->observer_id = observer_id;
    out_ret->ground_id = ground_id;
    out_ret->pin = *pin;

    savce_sha256_oneshot(wire_emb, (size_t)dim * 4U, out_ret->cert_fingerprint);
    savce_revision_pin_hash(pin, out_ret->morphism.src_digest);
    memcpy(out_ret->morphism.dst_digest, out_ret->cert_fingerprint, 32U);
    out_ret->morphism.src_ground = ground_id;
    out_ret->morphism.dst_ground = ground_id;
    savce_ground_morphism_hash(&out_ret->morphism, out_ret->morphism.witness_sha256);

    score_q16 = (int64_t)norm_buf[0];
    if (score_q16 > (int64_t)threshold_q16 + (int64_t)margin_q16) {
        out_ret->predicate_value = (uint8_t)SAVCE_KLEENE_TRUE;
        dist_q16 = score_q16 - (int64_t)threshold_q16;
    } else if (score_q16 < (int64_t)threshold_q16 - (int64_t)margin_q16) {
        out_ret->predicate_value = (uint8_t)SAVCE_KLEENE_FALSE;
        dist_q16 = (int64_t)threshold_q16 - score_q16;
    } else {
        out_ret->predicate_value = (uint8_t)SAVCE_KLEENE_UNKNOWN;
        dist_q16 = 0;
    }

    conf_ppm = ((uint64_t)dist_q16 * (uint64_t)SAVCE_PPM_SCALE) / (uint64_t)EG2_Q16_ONE;
    if (conf_ppm > (uint64_t)SAVCE_PPM_SCALE) {
        conf_ppm = (uint64_t)SAVCE_PPM_SCALE;
    }
    out_ret->confidence_ppm = (uint32_t)conf_ppm;
    return 0;
}

int savce_v2_encode_istar_witness(
    const savce_revision_pin_t *pin,
    uint64_t holonomy8,
    IStarFeistelState feistel,
    uint8_t trapped,
    uint8_t out_buf[SAVCE_V2_ISTAR_WITNESS_BYTES]
) {
    uint8_t pin_digest[32];
    if (pin == NULL || out_buf == NULL) {
        return -1;
    }
    memset(out_buf, 0, SAVCE_V2_ISTAR_WITNESS_BYTES);
    memcpy(out_buf, pin, sizeof(savce_revision_pin_t)); /* 112 bytes */
    store_u64_le(out_buf + 112U, holonomy8);
    store_u64_le(out_buf + 120U, feistel.left);
    store_u64_le(out_buf + 128U, feistel.right);
    out_buf[136U] = trapped ? 1U : 0U;
    savce_revision_pin_hash(pin, pin_digest);
    memcpy(out_buf + 137U, pin_digest, 7U);
    return 0;
}

#if !defined(__wasm__)

int savce_v2_wal_append_vlk_epoch(
    savce_wal_writer_t *w,
    uint64_t epoch_or_ts,
    const vlk_quotient_epoch_t *epoch
) {
    uint8_t buf[VLK_QUOTIENT_BYTES];
    if (w == NULL || epoch == NULL) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }
    if (vlk_epoch_verify_hash(epoch) != VLK_OK) {
        return SAVCE_WAL_ERR_HASH_MISMATCH;
    }
    if (vlk_epoch_serialize(epoch, buf) != VLK_OK) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }
    return savce_wal_writer_append_sav7(
        w,
        (uint16_t)SAVCE_WAL_REC_VLK_QUOTIENT,
        0U,
        epoch_or_ts,
        buf,
        (uint32_t)VLK_QUOTIENT_BYTES
    );
}

int savce_v2_wal_append_istar_witness(
    savce_wal_writer_t *w,
    uint64_t epoch_or_ts,
    const savce_revision_pin_t *pin,
    uint64_t holonomy8,
    IStarFeistelState feistel,
    uint8_t trapped
) {
    uint8_t buf[SAVCE_V2_ISTAR_WITNESS_BYTES];
    if (w == NULL || pin == NULL) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }
    if (savce_v2_encode_istar_witness(pin, holonomy8, feistel, trapped, buf) != 0) {
        return SAVCE_WAL_ERR_INVALID_ARG;
    }
    return savce_wal_writer_append_sav7(
        w,
        (uint16_t)SAVCE_WAL_REC_ISTAR_HOLONOMY,
        trapped ? 1U : 0U,
        epoch_or_ts,
        buf,
        (uint32_t)SAVCE_V2_ISTAR_WITNESS_BYTES
    );
}

#endif /* !defined(__wasm__) */
