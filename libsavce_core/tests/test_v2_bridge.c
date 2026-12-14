/*
 * Unified SAVCE v2 Bridge & 4-Library Zero-Float Integration Test
 *
 * Exercises:
 *   1. M1 eg2_runtime: Online-Softmax monoid permutation invariance + GroundABI Kleene-3 observer return
 *   2. M2 vipc_transport: 32-byte F2-syndrome + CRC32C framing of GroundABI savce_effect_receipt_t + tamper rejection
 *   3. M3 vlk_compactor: 128-step SAV7 WAL fold into VL-K quotient epoch + 0-bit replay parity + SAV7 WAL append
 *   4. M4 istar_holonomy: 120-element I* group axioms + 2I-Feistel exact inverse + SAV7 WAL witness append
 *   5. libsavce_core savce_wal_v2: End-to-end SHA-256 chain verification over combined v2 records
 */

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "savce_v2_bridge.h"

int main(void) {
    savce_revision_pin_t pin;
    memset(&pin, 0, sizeof(pin));
    pin.source_revision = 46ULL;
    pin.high_water_epoch = 20261213ULL;
    for (uint32_t i = 0; i < 32U; ++i) {
        pin.etag_hash[i] = (uint8_t)(0xA0U + i);
        pin.ground_digest[i] = (uint8_t)(0x50U + i);
        pin.intention_digest[i] = (uint8_t)(0x10U + i);
    }

    /* 1. M1 eg2_runtime -> GroundABI Kleene-3 observer return */
    int32_t emb[8] = { 65536, 16384, -8192, 4096, 0, 0, 0, 0 };
    savce_observer_return_t obs_ret;
    if (savce_v2_eg2_observer_return(1ULL, 7ULL, &pin, emb, 8U, 32768, 2048, &obs_ret) != 0) {
        fprintf(stderr, "FAIL: savce_v2_eg2_observer_return\n");
        return 1;
    }
    if (obs_ret.predicate_value != (uint8_t)SAVCE_KLEENE_TRUE || obs_ret.confidence_ppm == 0U) {
        fprintf(stderr, "FAIL: unexpected Kleene-3 result %u conf=%u\n",
                (unsigned)obs_ret.predicate_value, (unsigned)obs_ret.confidence_ppm);
        return 1;
    }

    /* 2. M2 vipc_transport -> GroundABI savce_effect_receipt_t */
    savce_effect_receipt_t rcpt;
    memset(&rcpt, 0, sizeof(rcpt));
    rcpt.action_id = 42ULL;
    rcpt.lifecycle_state = (uint32_t)SAVCE_LIFECYCLE_VERIFIED;
    rcpt.effect_status = (uint32_t)SAVCE_EFFECT_COMMITTED;
    rcpt.pin = pin;
    rcpt.predicted_class = 1U;
    rcpt.observed_class = 1U;
    rcpt.residual_ppm = 0U;
    savce_bitset256_set(&rcpt.localized_experts, 73U);
    savce_effect_receipt_compute_hash(&rcpt, rcpt.receipt_sha256);
    if (savce_effect_receipt_verify_hash(&rcpt) != 1 || savce_effect_is_committed(&rcpt) != 1U) {
        fprintf(stderr, "FAIL: effect receipt hash/commit check\n");
        return 1;
    }

    vipc_header_t vhdr, vhdr_rx;
    uint8_t vpayload[sizeof(savce_effect_receipt_t)];
    uint8_t raw_hdr[32];
    if (savce_v2_vipc_wrap_effect_receipt(&rcpt, 1ULL, &vhdr, vpayload) != VIPC_OK) {
        fprintf(stderr, "FAIL: savce_v2_vipc_wrap_effect_receipt\n");
        return 1;
    }
    vipc_header_serialize(&vhdr, raw_hdr);
    vipc_session_t sess;
    vipc_session_init(&sess, savce_v2_etag_pin_from_revision(&pin));
    if (vipc_verify_frame(&sess, raw_hdr, vpayload, sizeof(vpayload), &vhdr_rx) != VIPC_OK) {
        fprintf(stderr, "FAIL: vipc_verify_frame clean frame\n");
        return 1;
    }
    /* Single-bit tamper must fail F2 syndrome or CRC32C */
    vpayload[17] ^= 0x01U;
    if (vipc_verify_frame(&sess, raw_hdr, vpayload, sizeof(vpayload), &vhdr_rx) == VIPC_OK) {
        fprintf(stderr, "FAIL: vipc_verify_frame accepted tampered payload\n");
        return 1;
    }

    /* 3. M3 vlk_compactor -> 128-step fold + exact replay + SAV7 WAL append */
    vlk_state_t st_full, st_comp;
    vlk_state_init(&st_full, 0x5A7CE002ULL);
    vlk_state_init(&st_comp, 0x5A7CE002ULL);
    sav7_wal_record_t recs[128];
    for (uint64_t i = 0; i < 128ULL; ++i) {
        uint32_t page_id = 0U;
        sav7_cow_delta_t deltas[SAV7_DELTAS_PER_RECORD];
        vlk_generate_synthetic_deltas(i, 0x5A7CE002ULL, &page_id, deltas);
        if (vlk_wal_step_apply(&st_full, i, page_id, deltas, SAV7_DELTAS_PER_RECORD, &recs[i]) != VLK_OK) {
            fprintf(stderr, "FAIL: vlk_wal_step_apply at %llu\n", (unsigned long long)i);
            return 1;
        }
    }
    uint8_t zero_parent[VLK_HASH_LEN];
    memset(zero_parent, 0, sizeof(zero_parent));
    vlk_quotient_epoch_t qepoch;
    if (vlk_epoch_fold_wal(1ULL, recs, 128U, zero_parent, &qepoch) != VLK_OK) {
        fprintf(stderr, "FAIL: vlk_epoch_fold_wal\n");
        return 1;
    }
    if (vlk_epoch_replay_single(&st_comp, &qepoch, zero_parent) != VLK_OK ||
        memcmp(st_full.state_digest, st_comp.state_digest, VLK_HASH_LEN) != 0) {
        fprintf(stderr, "FAIL: vlk_epoch replay digest mismatch\n");
        return 1;
    }

    /* 4. M4 istar_holonomy -> axioms + 2I-Feistel rollback + SAV7 WAL witness */
    istar_init();
    IStarAxiomReport rep = istar_verify_axioms();
    if (!rep.all_passed) {
        fprintf(stderr, "FAIL: istar_verify_axioms\n");
        return 1;
    }
    const uint8_t trace[4] = { 1U, 3U, 7U, 11U };
    uint64_t h8 = syscall_trace_holonomy(trace, 4U);
    IStarFeistelState f0 = { h8, istar8_inv(h8) };
    IStarFeistelState f1 = istar_feistel_forward(f0, 0x123456789ABCDEF0ULL);
    IStarFeistelState f2 = istar_feistel_inverse(f1, 0x123456789ABCDEF0ULL);
    if (f2.left != f0.left || f2.right != f0.right) {
        fprintf(stderr, "FAIL: 2I-Feistel inverse mismatch\n");
        return 1;
    }

    /* 5. Write unified SAV7 WAL and verify hash chain */
    const char *wal_path = "/tmp/savce_v2_bridge_test.wal";
    savce_wal_writer_t w;
    if (savce_wal_writer_open(&w, wal_path, 1) != SAVCE_WAL_OK) {
        fprintf(stderr, "FAIL: savce_wal_writer_open\n");
        return 1;
    }
    if (savce_v2_wal_append_vlk_epoch(&w, 1001ULL, &qepoch) != SAVCE_WAL_OK ||
        savce_v2_wal_append_istar_witness(&w, 1002ULL, &pin, h8, f1, 0U) != SAVCE_WAL_OK) {
        fprintf(stderr, "FAIL: savce_v2_wal_append\n");
        savce_wal_writer_close(&w);
        return 1;
    }
    savce_wal_writer_close(&w);

    savce_wal_verify_result_t vres;
    if (savce_wal_verify_path(wal_path, &vres) != SAVCE_WAL_OK || vres.sav7_records != 2ULL) {
        fprintf(stderr, "FAIL: savce_wal_verify_path status=%d recs=%llu\n",
                vres.status, (unsigned long long)vres.sav7_records);
        return 1;
    }
    unlink(wal_path);

    /* 6. Phase 3B (#64 #1/#4 + #79): Kleene-3 <-> vl.triad.K3 + conflict_h1 bijection */
    if (savce_kleene3_to_vl_k3(SAVCE_KLEENE_FALSE) != SAVCE_VL_K3_FALSE ||
        savce_kleene3_to_vl_k3(SAVCE_KLEENE_TRUE) != SAVCE_VL_K3_TRUE ||
        savce_kleene3_to_vl_k3(SAVCE_KLEENE_UNKNOWN) != SAVCE_VL_K3_UNKNOWN ||
        savce_kleene3_to_vl_k3(99U) != SAVCE_VL_K3_UNKNOWN) {
        fprintf(stderr, "FAIL: savce_kleene3_to_vl_k3 mapping\n");
        return 1;
    }
    if (savce_vl_k3_to_kleene3(SAVCE_VL_K3_FALSE) != SAVCE_KLEENE_FALSE ||
        savce_vl_k3_to_kleene3(SAVCE_VL_K3_UNKNOWN) != SAVCE_KLEENE_UNKNOWN ||
        savce_vl_k3_to_kleene3(SAVCE_VL_K3_TRUE) != SAVCE_KLEENE_TRUE) {
        fprintf(stderr, "FAIL: savce_vl_k3_to_kleene3 inverse\n");
        return 1;
    }
    uint8_t parsed_k3 = 255U;
    if (strcmp(savce_vl_k3_to_str(SAVCE_VL_K3_TRUE), "true") != 0 ||
        savce_vl_k3_from_str("true", &parsed_k3) != 0 || parsed_k3 != SAVCE_VL_K3_TRUE ||
        savce_vl_k3_from_str("TRUE", &parsed_k3) != 0 || parsed_k3 != SAVCE_VL_K3_TRUE ||
        savce_vl_k3_from_str("unknown", &parsed_k3) != 0 || parsed_k3 != SAVCE_VL_K3_UNKNOWN ||
        savce_vl_k3_from_str("UNKNOWN", &parsed_k3) != 0 || parsed_k3 != SAVCE_VL_K3_UNKNOWN ||
        savce_vl_k3_from_str("indeterminate", &parsed_k3) != 0 || parsed_k3 != SAVCE_VL_K3_UNKNOWN ||
        savce_vl_k3_from_str("INDETERMINATE", &parsed_k3) != 0 || parsed_k3 != SAVCE_VL_K3_UNKNOWN ||
        savce_vl_k3_from_str("false", &parsed_k3) != 0 || parsed_k3 != SAVCE_VL_K3_FALSE ||
        savce_vl_k3_from_str("FALSE", &parsed_k3) != 0 || parsed_k3 != SAVCE_VL_K3_FALSE ||
        savce_vl_k3_from_str("bogus", &parsed_k3) == 0) {
        fprintf(stderr, "FAIL: savce_vl_k3 string roundtrip\n");
        return 1;
    }
    /* Exhaustive 4-valued B^2 injectivity check (OperationalLTS.toKleene3WithConflict_injective) */
    for (uint8_t s = 0U; s <= 1U; ++s) {
        for (uint8_t r = 0U; r <= 1U; ++r) {
            savce_vl_evidence4_t ev = savce_vl_evidence4_from_bits(s, r);
            uint8_t s_out = 9U, r_out = 9U;
            if (savce_vl_evidence4_to_bits(ev, &s_out, &r_out) != 0 || s_out != s || r_out != r) {
                fprintf(stderr, "FAIL: evidence4 roundtrip for (%u,%u)\n", (unsigned)s, (unsigned)r);
                return 1;
            }
        }
    }
    /* Observer return with Sheaf H^1 conflict must force vl_k3=UNKNOWN, conflict_h1=1 */
    savce_vl_evidence4_t ev_ok = savce_observer_return_to_vl_evidence4(&obs_ret, 0U);
    savce_vl_evidence4_t ev_conf = savce_observer_return_to_vl_evidence4(&obs_ret, 1U);
    if (ev_ok.vl_k3 != SAVCE_VL_K3_TRUE || ev_ok.conflict_h1 != 0U ||
        ev_conf.vl_k3 != SAVCE_VL_K3_UNKNOWN || ev_conf.conflict_h1 != 1U) {
        fprintf(stderr, "FAIL: observer_return_to_vl_evidence4 conflict handling\n");
        return 1;
    }
    /* Reject invalid pair outside im(Phi): (TRUE, conflict_h1=1) */
    savce_vl_evidence4_t bad_ev = { (uint8_t)SAVCE_VL_K3_TRUE, 1U, { 0U, 0U } };
    uint8_t bs = 0U, br = 0U;
    if (savce_vl_evidence4_to_bits(bad_ev, &bs, &br) == 0) {
        fprintf(stderr, "FAIL: accepted invalid (TRUE, conflict_h1=1)\n");
        return 1;
    }

    /* 7. Phase 3B (#64 #5): savce_revision_pin_t <-> FileVisor RevisionPin bridge */
    uint8_t parsed_str = 255U;
    if (strcmp(savce_pin_strength_to_str(SAVCE_PIN_STRENGTH_STRONG), "strong") != 0 ||
        savce_pin_strength_from_str("strong", &parsed_str) != 0 || parsed_str != SAVCE_PIN_STRENGTH_STRONG ||
        savce_pin_strength_from_str("weak", &parsed_str) != 0 || parsed_str != SAVCE_PIN_STRENGTH_WEAK ||
        savce_pin_strength_from_str("unknown", &parsed_str) != 0 || parsed_str != SAVCE_PIN_STRENGTH_UNKNOWN ||
        savce_pin_strength_from_str("invalid", &parsed_str) == 0) {
        fprintf(stderr, "FAIL: savce_pin_strength string roundtrip\n");
        return 1;
    }
    savce_filevisor_pin_bridge_t fv_strong, fv_weak;
    if (savce_filevisor_pin_build(
            "https://example.org/model.eg2ext", "rev-46",
            SAVCE_PIN_STRENGTH_STRONG, "\"etag-strong-46\"",
            1073741824ULL, 1U, 1797206400ULL, 1U,
            pin.source_revision, pin.high_water_epoch,
            pin.ground_digest, pin.intention_digest, &fv_strong) != 0) {
        fprintf(stderr, "FAIL: savce_filevisor_pin_build strong\n");
        return 1;
    }
    if (savce_filevisor_pin_is_strong_verified(&fv_strong) != 1 ||
        savce_filevisor_pin_matches_savce(&fv_strong, &fv_strong.savce_pin) != 1) {
        fprintf(stderr, "FAIL: strong FileVisor pin verification\n");
        return 1;
    }
    if (savce_filevisor_pin_build(
            "https://example.org/model.eg2ext", "rev-46",
            SAVCE_PIN_STRENGTH_WEAK, "W/\"etag-weak-46\"",
            0ULL, 0U, 0ULL, 0U,
            pin.source_revision, pin.high_water_epoch,
            pin.ground_digest, pin.intention_digest, &fv_weak) != 0 ||
        savce_filevisor_pin_is_strong_verified(&fv_weak) != 0) {
        fprintf(stderr, "FAIL: weak FileVisor pin must not pass strong verification\n");
        return 1;
    }
    uint8_t h_strong[32], h_weak[32];
    savce_filevisor_pin_hash(&fv_strong, h_strong);
    savce_filevisor_pin_hash(&fv_weak, h_weak);
    if (savce_sha256_ct_equal(h_strong, h_weak) != 0) {
        fprintf(stderr, "FAIL: distinct FileVisor pins produced identical hash\n");
        return 1;
    }

    printf("[V2 BRIDGE PASS] eg2_runtime + vipc_transport + vlk_compactor + istar_holonomy + K3/Evidence4 + FileVisor RevisionPin unified over SAV7 WAL + GroundABI (2/2 records verified).\n");
    return 0;
}
