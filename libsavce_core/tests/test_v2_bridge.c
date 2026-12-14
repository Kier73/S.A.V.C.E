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

    printf("[V2 BRIDGE PASS] eg2_runtime + vipc_transport + vlk_compactor + istar_holonomy unified over SAV7 WAL + GroundABI (2/2 records verified).\n");
    return 0;
}
