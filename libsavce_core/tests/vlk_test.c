#include "vlk_compactor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_STEPS      10240U
#define NUM_EPOCHS       32U
#define STEPS_PER_EPOCH  (TOTAL_STEPS / NUM_EPOCHS)
#define TEST_SEED        0x20261212ULL

static void print_hex(const uint8_t hash[VLK_HASH_LEN]) {
    static const char HEX[] = "0123456789abcdef";
    for (uint32_t i = 0; i < VLK_HASH_LEN; ++i) {
        putchar(HEX[(hash[i] >> 4) & 0x0FU]);
        putchar(HEX[hash[i] & 0x0FU]);
    }
}

static int verify_sha256_fips(void) {
    /* SHA-256("abc") = ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad */
    static const uint8_t expected_abc[32] = {
        0xba, 0x78, 0x16, 0xbf, 0x8f, 0x01, 0xcf, 0xea,
        0x41, 0x41, 0x40, 0xde, 0x5d, 0xae, 0x22, 0x23,
        0xb0, 0x03, 0x61, 0xa3, 0x96, 0x17, 0x7a, 0x9c,
        0xb4, 0x10, 0xff, 0x61, 0xf2, 0x00, 0x15, 0xad
    };
    /* SHA-256("") = e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855 */
    static const uint8_t expected_empty[32] = {
        0xe3, 0xb0, 0xc4, 0x42, 0x98, 0xfc, 0x1c, 0x14,
        0x9a, 0xfb, 0xf4, 0xc8, 0x99, 0x6f, 0xb9, 0x24,
        0x27, 0xae, 0x41, 0xe4, 0x64, 0x9b, 0x93, 0x4c,
        0xa4, 0x95, 0x99, 0x1b, 0x78, 0x52, 0xb8, 0x55
    };
    uint8_t digest[32];

    vlk_sha256((const uint8_t *)"abc", 3U, digest);
    if (memcmp(digest, expected_abc, 32U) != 0) {
        fprintf(stderr, "FAIL: SHA-256('abc') mismatch\n");
        return -1;
    }

    vlk_sha256((const uint8_t *)"", 0U, digest);
    if (memcmp(digest, expected_empty, 32U) != 0) {
        fprintf(stderr, "FAIL: SHA-256('') mismatch\n");
        return -1;
    }
    return 0;
}

int main(void) {
    if (verify_sha256_fips() != 0) {
        return 1;
    }

    sav7_wal_record_t *wal = (sav7_wal_record_t *)calloc(TOTAL_STEPS, sizeof(sav7_wal_record_t));
    vlk_quotient_epoch_t *epochs = (vlk_quotient_epoch_t *)calloc(NUM_EPOCHS, sizeof(vlk_quotient_epoch_t));
    if (wal == NULL || epochs == NULL) {
        fprintf(stderr, "FAIL: out of memory\n");
        free(wal);
        free(epochs);
        return 1;
    }

    /* 1. Generate 10,240 raw SAV7 WAL transitions */
    vlk_state_t live_state;
    vlk_state_init(&live_state, TEST_SEED);

    for (uint64_t step = 0ULL; step < TOTAL_STEPS; ++step) {
        uint32_t page_id = 0U;
        sav7_cow_delta_t deltas[SAV7_DELTAS_PER_RECORD];
        vlk_generate_synthetic_deltas(step, TEST_SEED, &page_id, deltas);

        int rc = vlk_wal_step_apply(&live_state, step, page_id, deltas, SAV7_DELTAS_PER_RECORD, &wal[step]);
        if (rc != VLK_OK) {
            fprintf(stderr, "FAIL: vlk_wal_step_apply failed at step %llu (rc=%d)\n",
                    (unsigned long long)step, rc);
            free(wal);
            free(epochs);
            return 1;
        }
    }

    /* 2. Verify SAV7 wire serialization round-trip on sample records */
    uint8_t wal_wire[SAV7_WAL_RECORD_BYTES];
    sav7_wal_record_t wal_rt;
    if (vlk_wal_serialize(&wal[TOTAL_STEPS - 1U], wal_wire) != VLK_OK ||
        vlk_wal_deserialize(wal_wire, &wal_rt) != VLK_OK ||
        memcmp(&wal_rt, &wal[TOTAL_STEPS - 1U], sizeof(sav7_wal_record_t)) != 0) {
        fprintf(stderr, "FAIL: SAV7 WAL serialization round-trip mismatch\n");
        free(wal);
        free(epochs);
        return 1;
    }

    /* 3. Fold raw WAL segments into 32 VL-K Observable Quotient Epochs */
    uint8_t parent_hash[VLK_HASH_LEN];
    memset(parent_hash, 0, sizeof(parent_hash));

    for (uint64_t e = 0ULL; e < NUM_EPOCHS; ++e) {
        size_t start = (size_t)(e * STEPS_PER_EPOCH);
        int rc = vlk_epoch_fold_wal(e, &wal[start], STEPS_PER_EPOCH, parent_hash, &epochs[e]);
        if (rc != VLK_OK) {
            fprintf(stderr, "FAIL: vlk_epoch_fold_wal failed at epoch %llu (rc=%d)\n",
                    (unsigned long long)e, rc);
            free(wal);
            free(epochs);
            return 1;
        }
        /* Round-trip serialize/deserialize check */
        uint8_t ep_wire[VLK_QUOTIENT_BYTES];
        vlk_quotient_epoch_t ep_rt;
        if (vlk_epoch_serialize(&epochs[e], ep_wire) != VLK_OK ||
            vlk_epoch_deserialize(ep_wire, &ep_rt) != VLK_OK ||
            memcmp(&ep_rt, &epochs[e], sizeof(vlk_quotient_epoch_t)) != 0) {
            fprintf(stderr, "FAIL: VL-K epoch serialization round-trip mismatch\n");
            free(wal);
            free(epochs);
            return 1;
        }
        memcpy(parent_hash, epochs[e].quotient_hash, VLK_HASH_LEN);
    }

    /* 4. Replay all 10,240 raw WAL records from initial state */
    vlk_state_t raw_replay_state;
    vlk_state_init(&raw_replay_state, TEST_SEED);
    if (vlk_wal_replay_stream(&raw_replay_state, wal, TOTAL_STEPS) != VLK_OK) {
        fprintf(stderr, "FAIL: raw WAL replay failed\n");
        free(wal);
        free(epochs);
        return 1;
    }

    /* 5. Replay the 32 compacted VL-K quotient epochs from initial state */
    vlk_state_t epoch_replay_state;
    vlk_state_init(&epoch_replay_state, TEST_SEED);
    if (vlk_epoch_replay_chain(&epoch_replay_state, epochs, NUM_EPOCHS) != VLK_OK) {
        fprintf(stderr, "FAIL: quotient epoch chain replay failed\n");
        free(wal);
        free(epochs);
        return 1;
    }

    /* 6. Verify strict associativity: (E0 o E1) o E2 == E0 o (E1 o E2) */
    vlk_quotient_epoch_t e01, e01_2, e12, e0_12;
    if (vlk_epoch_compose(100ULL, &epochs[0], &epochs[1], &e01) != VLK_OK ||
        vlk_epoch_compose(999ULL, &e01, &epochs[2], &e01_2) != VLK_OK ||
        vlk_epoch_compose(101ULL, &epochs[1], &epochs[2], &e12) != VLK_OK ||
        vlk_epoch_compose(999ULL, &epochs[0], &e12, &e0_12) != VLK_OK) {
        fprintf(stderr, "FAIL: associative composition failed\n");
        free(wal);
        free(epochs);
        return 1;
    }
    if (memcmp(&e01_2, &e0_12, sizeof(vlk_quotient_epoch_t)) != 0) {
        fprintf(stderr, "FAIL: associativity violated: (E0 o E1) o E2 != E0 o (E1 o E2)\n");
        free(wal);
        free(epochs);
        return 1;
    }

    /* 7. Binary-tree associative reduction of all 32 epochs into 1 super-epoch */
    vlk_quotient_epoch_t level[NUM_EPOCHS];
    memcpy(level, epochs, NUM_EPOCHS * sizeof(vlk_quotient_epoch_t));
    size_t n = NUM_EPOCHS;
    uint64_t next_id = 1000ULL;
    while (n > 1U) {
        size_t half = n / 2U;
        for (size_t i = 0; i < half; ++i) {
            if (vlk_epoch_compose(next_id++, &level[2U * i], &level[2U * i + 1U], &level[i]) != VLK_OK) {
                fprintf(stderr, "FAIL: tree composition failed\n");
                free(wal);
                free(epochs);
                return 1;
            }
        }
        n = half;
    }

    vlk_state_t super_replay_state;
    vlk_state_init(&super_replay_state, TEST_SEED);
    uint8_t zero_parent[VLK_HASH_LEN];
    memset(zero_parent, 0, sizeof(zero_parent));
    if (vlk_epoch_replay_single(&super_replay_state, &level[0], zero_parent) != VLK_OK) {
        fprintf(stderr, "FAIL: super-epoch replay failed\n");
        free(wal);
        free(epochs);
        return 1;
    }

    /* 8. Verify 0-bit divergence across live, raw replay, epoch chain replay, and super-epoch replay */
    if (memcmp(&live_state, &raw_replay_state, sizeof(vlk_state_t)) != 0 ||
        memcmp(&live_state, &epoch_replay_state, sizeof(vlk_state_t)) != 0 ||
        memcmp(&live_state, &super_replay_state, sizeof(vlk_state_t)) != 0) {
        fprintf(stderr, "FAIL: state bit divergence detected!\n");
        free(wal);
        free(epochs);
        return 1;
    }

    /* 9. Verify 1-bit tamper detection on both WAL record and Quotient Epoch */
    sav7_wal_record_t tampered_wal = wal[0];
    tampered_wal.deltas[0].delta_q16 ^= 1;
    vlk_state_t tamper_state;
    vlk_state_init(&tamper_state, TEST_SEED);
    if (vlk_wal_replay_record(&tamper_state, &tampered_wal) == VLK_OK) {
        fprintf(stderr, "FAIL: 1-bit WAL tamper not detected!\n");
        free(wal);
        free(epochs);
        return 1;
    }

    vlk_quotient_epoch_t tampered_ep = epochs[0];
    tampered_ep.net_delta_q16[0] ^= 1LL;
    if (vlk_epoch_verify_hash(&tampered_ep) == VLK_OK) {
        fprintf(stderr, "FAIL: 1-bit epoch tamper not detected!\n");
        free(wal);
        free(epochs);
        return 1;
    }

    /* 10. Compute exact integer compaction ratio (in hundredths, zero float) */
    uint64_t raw_bytes = (uint64_t)TOTAL_STEPS * (uint64_t)SAV7_WAL_RECORD_BYTES;
    uint64_t compacted_bytes = (uint64_t)NUM_EPOCHS * (uint64_t)VLK_QUOTIENT_BYTES;
    uint64_t ratio_x100 = (raw_bytes * 100ULL) / compacted_bytes;

    if (ratio_x100 < 2000ULL) {
        fprintf(stderr, "FAIL: compaction ratio below 20x\n");
        free(wal);
        free(epochs);
        return 1;
    }

    printf("VLK_TEST_PASS\n");
    printf("total_steps=%u\n", TOTAL_STEPS);
    printf("num_epochs=%u\n", NUM_EPOCHS);
    printf("steps_per_epoch=%u\n", STEPS_PER_EPOCH);
    printf("raw_wal_bytes=%llu\n", (unsigned long long)raw_bytes);
    printf("compacted_epoch_bytes=%llu\n", (unsigned long long)compacted_bytes);
    printf("compaction_ratio=%llu.%02llux\n",
           (unsigned long long)(ratio_x100 / 100ULL),
           (unsigned long long)(ratio_x100 % 100ULL));
    printf("final_state_digest=");
    print_hex(live_state.state_digest);
    printf("\n");
    printf("final_quotient_hash=");
    print_hex(epochs[NUM_EPOCHS - 1U].quotient_hash);
    printf("\n");
    printf("super_epoch_quotient_hash=");
    print_hex(level[0].quotient_hash);
    printf("\n");
    printf("associativity_verified=1\n");
    printf("bit_divergence=0\n");
    printf("tamper_detection_verified=1\n");

    free(wal);
    free(epochs);
    return 0;
}
