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

static void domain_sha256_str(const char *domain, const char *val, uint8_t out[32]) {
    savce_sha256_ctx_t ctx;
    uint8_t nul = 0U;
    savce_sha256_init(&ctx);
    savce_sha256_update(&ctx, (const uint8_t *)domain, strlen(domain));
    savce_sha256_update(&ctx, &nul, 1U);
    if (val != NULL) {
        savce_sha256_update(&ctx, (const uint8_t *)val, strlen(val));
    }
    savce_sha256_final(&ctx, out);
}

/* =========================================================================
 * 1. Canonical Kleene-3 <-> Virtual Layer vl.triad.K3 + conflict_h1 Bridge
 * ========================================================================= */

uint8_t savce_kleene3_to_vl_k3(uint8_t savce_k3) {
    if (savce_k3 == (uint8_t)SAVCE_KLEENE_FALSE) {
        return (uint8_t)SAVCE_VL_K3_FALSE;
    }
    if (savce_k3 == (uint8_t)SAVCE_KLEENE_TRUE) {
        return (uint8_t)SAVCE_VL_K3_TRUE;
    }
    return (uint8_t)SAVCE_VL_K3_UNKNOWN;
}

uint8_t savce_vl_k3_to_kleene3(uint8_t vl_k3) {
    if (vl_k3 == (uint8_t)SAVCE_VL_K3_FALSE) {
        return (uint8_t)SAVCE_KLEENE_FALSE;
    }
    if (vl_k3 == (uint8_t)SAVCE_VL_K3_TRUE) {
        return (uint8_t)SAVCE_KLEENE_TRUE;
    }
    return (uint8_t)SAVCE_KLEENE_UNKNOWN;
}

const char *savce_vl_k3_to_str(uint8_t vl_k3) {
    if (vl_k3 == (uint8_t)SAVCE_VL_K3_FALSE) {
        return "false";
    }
    if (vl_k3 == (uint8_t)SAVCE_VL_K3_TRUE) {
        return "true";
    }
    return "unknown";
}

static int ascii_eq_ci(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        unsigned char ca = (unsigned char)*a;
        unsigned char cb = (unsigned char)*b;
        if (ca >= 'A' && ca <= 'Z') ca = (unsigned char)(ca + ('a' - 'A'));
        if (cb >= 'A' && cb <= 'Z') cb = (unsigned char)(cb + ('a' - 'A'));
        if (ca != cb) {
            return 0;
        }
        ++a;
        ++b;
    }
    return (*a == '\0' && *b == '\0') ? 1 : 0;
}

int savce_vl_k3_from_str(const char *s, uint8_t *out_vl_k3) {
    if (s == NULL || out_vl_k3 == NULL) {
        return -1;
    }
    if (ascii_eq_ci(s, "false")) {
        *out_vl_k3 = (uint8_t)SAVCE_VL_K3_FALSE;
        return 0;
    }
    if (ascii_eq_ci(s, "unknown") || ascii_eq_ci(s, "indeterminate")) {
        *out_vl_k3 = (uint8_t)SAVCE_VL_K3_UNKNOWN;
        return 0;
    }
    if (ascii_eq_ci(s, "true")) {
        *out_vl_k3 = (uint8_t)SAVCE_VL_K3_TRUE;
        return 0;
    }
    return -1;
}

savce_vl_evidence4_t savce_kleene3_to_vl_evidence4(uint8_t savce_k3, uint8_t conflict_h1) {
    savce_vl_evidence4_t ev;
    ev.reserved[0] = 0U;
    ev.reserved[1] = 0U;
    if (conflict_h1 != 0U) {
        ev.vl_k3 = (uint8_t)SAVCE_VL_K3_UNKNOWN;
        ev.conflict_h1 = 1U;
    } else {
        ev.vl_k3 = savce_kleene3_to_vl_k3(savce_k3);
        ev.conflict_h1 = 0U;
    }
    return ev;
}

savce_vl_evidence4_t savce_vl_evidence4_from_bits(uint8_t supports, uint8_t refutes) {
    savce_vl_evidence4_t ev;
    uint8_t s = supports ? 1U : 0U;
    uint8_t r = refutes ? 1U : 0U;
    ev.reserved[0] = 0U;
    ev.reserved[1] = 0U;
    if (s && r) {
        ev.vl_k3 = (uint8_t)SAVCE_VL_K3_UNKNOWN;
        ev.conflict_h1 = 1U;
    } else if (s) {
        ev.vl_k3 = (uint8_t)SAVCE_VL_K3_TRUE;
        ev.conflict_h1 = 0U;
    } else if (r) {
        ev.vl_k3 = (uint8_t)SAVCE_VL_K3_FALSE;
        ev.conflict_h1 = 0U;
    } else {
        ev.vl_k3 = (uint8_t)SAVCE_VL_K3_UNKNOWN;
        ev.conflict_h1 = 0U;
    }
    return ev;
}

int savce_vl_evidence4_to_bits(savce_vl_evidence4_t ev, uint8_t *out_supports, uint8_t *out_refutes) {
    if (out_supports == NULL || out_refutes == NULL) {
        return -1;
    }
    if (ev.conflict_h1 != 0U) {
        if (ev.vl_k3 != (uint8_t)SAVCE_VL_K3_UNKNOWN) {
            return -1; /* outside im(Phi): conflict must carry vl_k3=UNKNOWN */
        }
        *out_supports = 1U;
        *out_refutes = 1U;
        return 0;
    }
    if (ev.vl_k3 == (uint8_t)SAVCE_VL_K3_TRUE) {
        *out_supports = 1U;
        *out_refutes = 0U;
        return 0;
    }
    if (ev.vl_k3 == (uint8_t)SAVCE_VL_K3_FALSE) {
        *out_supports = 0U;
        *out_refutes = 1U;
        return 0;
    }
    if (ev.vl_k3 == (uint8_t)SAVCE_VL_K3_UNKNOWN) {
        *out_supports = 0U;
        *out_refutes = 0U;
        return 0;
    }
    return -1;
}

savce_vl_evidence4_t savce_observer_return_to_vl_evidence4(
    const savce_observer_return_t *ret,
    uint8_t sheaf_h1_conflict
) {
    if (ret == NULL) {
        return savce_kleene3_to_vl_evidence4((uint8_t)SAVCE_KLEENE_UNKNOWN, sheaf_h1_conflict);
    }
    return savce_kleene3_to_vl_evidence4(ret->predicate_value, sheaf_h1_conflict);
}

/* =========================================================================
 * 2. savce_revision_pin_t <-> FileVisor RevisionPin Bridge
 * ========================================================================= */

const char *savce_pin_strength_to_str(uint8_t strength) {
    if (strength == (uint8_t)SAVCE_PIN_STRENGTH_STRONG) {
        return "strong";
    }
    if (strength == (uint8_t)SAVCE_PIN_STRENGTH_WEAK) {
        return "weak";
    }
    return "unknown";
}

int savce_pin_strength_from_str(const char *s, uint8_t *out_strength) {
    if (s == NULL || out_strength == NULL) {
        return -1;
    }
    if (strcmp(s, "strong") == 0) {
        *out_strength = (uint8_t)SAVCE_PIN_STRENGTH_STRONG;
        return 0;
    }
    if (strcmp(s, "weak") == 0) {
        *out_strength = (uint8_t)SAVCE_PIN_STRENGTH_WEAK;
        return 0;
    }
    if (strcmp(s, "unknown") == 0) {
        *out_strength = (uint8_t)SAVCE_PIN_STRENGTH_UNKNOWN;
        return 0;
    }
    return -1;
}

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
) {
    if (source_id == NULL || revision_id == NULL || out_bridge == NULL) {
        return -1;
    }
    if (strength > (uint8_t)SAVCE_PIN_STRENGTH_STRONG) {
        return -1;
    }
    memset(out_bridge, 0, sizeof(*out_bridge));
    out_bridge->savce_pin.source_revision = source_revision;
    out_bridge->savce_pin.high_water_epoch = high_water_epoch;
    if (etag != NULL && etag[0] != '\0') {
        domain_sha256_str("filevisor.etag", etag, out_bridge->savce_pin.etag_hash);
    }
    if (ground_digest != NULL) {
        memcpy(out_bridge->savce_pin.ground_digest, ground_digest, 32U);
    }
    if (intention_digest != NULL) {
        memcpy(out_bridge->savce_pin.intention_digest, intention_digest, 32U);
    }
    out_bridge->object_size_bytes = has_size ? object_size_bytes : 0ULL;
    out_bridge->last_modified_epoch_s = has_last_modified ? last_modified_epoch_s : 0ULL;
    out_bridge->strength = strength;
    out_bridge->has_size = has_size ? 1U : 0U;
    out_bridge->has_last_modified = has_last_modified ? 1U : 0U;
    domain_sha256_str("filevisor.source_id", source_id, out_bridge->source_id_sha256);
    domain_sha256_str("filevisor.revision_id", revision_id, out_bridge->revision_id_sha256);
    return 0;
}

int savce_filevisor_pin_is_strong_verified(const savce_filevisor_pin_bridge_t *bp) {
    uint8_t acc = 0U;
    uint32_t i;
    if (bp == NULL || bp->strength != (uint8_t)SAVCE_PIN_STRENGTH_STRONG) {
        return 0;
    }
    for (i = 0U; i < 32U; ++i) {
        acc |= bp->savce_pin.etag_hash[i];
    }
    return (acc != 0U) ? 1 : 0;
}

int savce_filevisor_pin_matches_savce(
    const savce_filevisor_pin_bridge_t *bp,
    const savce_revision_pin_t *pin
) {
    if (bp == NULL || pin == NULL) {
        return 0;
    }
    if (bp->savce_pin.source_revision != pin->source_revision ||
        bp->savce_pin.high_water_epoch != pin->high_water_epoch) {
        return 0;
    }
    if (!savce_sha256_ct_equal(bp->savce_pin.etag_hash, pin->etag_hash) ||
        !savce_sha256_ct_equal(bp->savce_pin.ground_digest, pin->ground_digest) ||
        !savce_sha256_ct_equal(bp->savce_pin.intention_digest, pin->intention_digest)) {
        return 0;
    }
    return 1;
}

void savce_filevisor_pin_hash(const savce_filevisor_pin_bridge_t *bp, uint8_t out[32]) {
    uint8_t wire[SAVCE_FILEVISOR_BRIDGE_BYTES];
    uint8_t pin_digest[32];
    savce_sha256_ctx_t ctx;
    static const uint8_t dom[] = "savce.filevisor-pin-bridge.v1";
    uint8_t nul = 0U;
    if (bp == NULL || out == NULL) {
        return;
    }
    memset(wire, 0, sizeof(wire));
    savce_revision_pin_hash(&bp->savce_pin, pin_digest);
    memcpy(wire, pin_digest, 32U);
    store_u64_le(wire + 32U, bp->object_size_bytes);
    store_u64_le(wire + 40U, bp->last_modified_epoch_s);
    wire[48U] = bp->strength;
    wire[49U] = bp->has_size;
    wire[50U] = bp->has_last_modified;
    memcpy(wire + 56U, bp->source_id_sha256, 32U);
    memcpy(wire + 88U, bp->revision_id_sha256, 32U);

    savce_sha256_init(&ctx);
    savce_sha256_update(&ctx, dom, sizeof(dom) - 1U);
    savce_sha256_update(&ctx, &nul, 1U);
    savce_sha256_update(&ctx, wire, 120U);
    savce_sha256_final(&ctx, out);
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
