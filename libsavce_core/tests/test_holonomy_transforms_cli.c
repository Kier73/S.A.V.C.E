/*
 * Native 3-ISA (x86_64, aarch64, riscv64) Zero-Float CLI Parity Harness for
 * SAVCE x I_star Cross-Substrate Holonomy-Sealed Transformation Library.
 *
 * Binary stdin wire format (all little-endian integers):
 *   u32 vec_len | u32 step_count | u32 check_expected | u32 reserved
 *   u64 expected_holonomy
 *   step_count * (u32 op | i32 param | u64 step_tag)
 *   vec_len * i32 input_vec
 */
#include <stdint.h>
#include <stdio.h>
#include "savce_holonomy_transforms.h"

static uint32_t rd_le32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8U) |
           ((uint32_t)p[2] << 16U) | ((uint32_t)p[3] << 24U);
}

static uint64_t rd_le64(const uint8_t *p) {
    return (uint64_t)rd_le32(p) | ((uint64_t)rd_le32(p + 4U) << 32U);
}

int main(void) {
    uint8_t hdr[24];
    if (fread(hdr, 1U, 24U, stdin) != 24U) {
        fprintf(stderr, "short header\n");
        return 2;
    }
    uint32_t vec_len = rd_le32(hdr + 0U);
    uint32_t step_count = rd_le32(hdr + 4U);
    uint32_t check_expected = rd_le32(hdr + 8U);
    uint64_t expected_hol = rd_le64(hdr + 16U);

    if (vec_len > SAVCE_HT_MAX_VEC_LEN || step_count > SAVCE_HT_MAX_STEPS) {
        fprintf(stderr, "size out of range\n");
        return 3;
    }

    savce_ht_step_t steps[SAVCE_HT_MAX_STEPS];
    for (uint32_t s = 0U; s < step_count; ++s) {
        uint8_t sb[16];
        if (fread(sb, 1U, 16U, stdin) != 16U) {
            fprintf(stderr, "short step\n");
            return 4;
        }
        steps[s].op = rd_le32(sb + 0U);
        steps[s].param = (int32_t)rd_le32(sb + 4U);
        steps[s].step_tag = rd_le64(sb + 8U);
    }

    int32_t in_vec[SAVCE_HT_MAX_VEC_LEN];
    int32_t out_vec[SAVCE_HT_MAX_VEC_LEN];
    for (uint32_t i = 0U; i < vec_len; ++i) {
        uint8_t vb[4];
        if (fread(vb, 1U, 4U, stdin) != 4U) {
            fprintf(stderr, "short vec\n");
            return 5;
        }
        in_vec[i] = (int32_t)rd_le32(vb);
    }

    savce_ht_result_t res;
    uint32_t rc = savce_ht_execute_chain(
        in_vec, vec_len, steps, step_count,
        (int)check_expected, expected_hol, out_vec, &res
    );

    static const char HEXC[16] = "0123456789abcdef";
    char sha_hex[65];
    for (uint32_t i = 0U; i < 32U; ++i) {
        sha_hex[i * 2U] = HEXC[(res.chain_sha256[i] >> 4U) & 0xFU];
        sha_hex[i * 2U + 1U] = HEXC[res.chain_sha256[i] & 0xFU];
    }
    sha_hex[64] = '\0';

    printf(
        "{\"adjacent_non_abelian\":%u,\"backend\":\"%s\",\"chain_sha256\":\"%s\","
        "\"contains_float\":false,"
        "\"defect_hex\":\"%08x%08x\","
        "\"energy_in_folded\":{\"hi32\":%u,\"lo32\":%u},"
        "\"energy_out_folded\":{\"hi32\":%u,\"lo32\":%u},"
        "\"holonomy_hex\":\"%08x%08x\","
        "\"output_head4\":[%d,%d,%d,%d],"
        "\"rollback_exact\":%s,\"status\":%u,\"step_count\":%u,"
        "\"trap_code\":%u,\"vec_len\":%u}\n",
        res.adjacent_non_abelian,
        savce_sha256_backend_name(),
        sha_hex,
        res.defect_hi, res.defect_lo,
        res.energy_in_hi, res.energy_in_lo,
        res.energy_out_hi, res.energy_out_lo,
        res.holonomy_hi, res.holonomy_lo,
        (vec_len > 0U) ? out_vec[0] : 0,
        (vec_len > 1U) ? out_vec[1] : 0,
        (vec_len > 2U) ? out_vec[2] : 0,
        (vec_len > 3U) ? out_vec[3] : 0,
        res.rollback_exact ? "true" : "false",
        rc,
        res.step_count,
        res.trap_code,
        res.vec_len
    );
    return 0;
}
