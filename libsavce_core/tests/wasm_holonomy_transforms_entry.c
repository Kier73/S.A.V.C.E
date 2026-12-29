/*
 * Freestanding Zero-Import wasm32 Entry for SAVCE x I_star Holonomy Transforms.
 * Compiled with clang --target=wasm32 -O2 -std=c11 -ffreestanding -fno-builtin -nostdlib
 * and linked with wasm-ld --no-entry (WebAssembly.Module.imports(mod).length === 0).
 */
#include <stdint.h>
#include "savce_holonomy_transforms.h"

#define HT_PACKET_MAX_BYTES (24U + SAVCE_HT_MAX_STEPS * 16U + SAVCE_HT_MAX_VEC_LEN * 4U)

static uint8_t          g_ht_pkt_buf[HT_PACKET_MAX_BYTES];
static int32_t          g_ht_in_vec[SAVCE_HT_MAX_VEC_LEN];
static int32_t          g_ht_out_vec[SAVCE_HT_MAX_VEC_LEN];
static savce_ht_step_t  g_ht_steps[SAVCE_HT_MAX_STEPS];
static savce_ht_result_t g_ht_result;

static uint32_t w_rd_le32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8U) |
           ((uint32_t)p[2] << 16U) | ((uint32_t)p[3] << 24U);
}

static uint64_t w_rd_le64(const uint8_t *p) {
    return (uint64_t)w_rd_le32(p) | ((uint64_t)w_rd_le32(p + 4U) << 32U);
}

__attribute__((export_name("savce_ht_in_buf_ptr")))
uint32_t savce_ht_in_buf_ptr(void) {
    return (uint32_t)(uintptr_t)&g_ht_pkt_buf[0];
}

__attribute__((export_name("savce_ht_out_vec_ptr")))
uint32_t savce_ht_out_vec_ptr(void) {
    return (uint32_t)(uintptr_t)&g_ht_out_vec[0];
}

__attribute__((export_name("savce_ht_result_ptr")))
uint32_t savce_ht_result_ptr(void) {
    return (uint32_t)(uintptr_t)&g_ht_result;
}

__attribute__((export_name("savce_ht_exec_packet")))
uint32_t savce_ht_exec_packet(uint32_t packet_bytes) {
    if (packet_bytes < 24U || packet_bytes > HT_PACKET_MAX_BYTES) {
        g_ht_result.status = SAVCE_HT_ERR_BAD_LEN;
        return g_ht_result.status;
    }
    uint32_t vec_len = w_rd_le32(g_ht_pkt_buf + 0U);
    uint32_t step_count = w_rd_le32(g_ht_pkt_buf + 4U);
    uint32_t check_expected = w_rd_le32(g_ht_pkt_buf + 8U);
    uint64_t expected_hol = w_rd_le64(g_ht_pkt_buf + 16U);

    if (vec_len > SAVCE_HT_MAX_VEC_LEN || step_count > SAVCE_HT_MAX_STEPS) {
        g_ht_result.status = SAVCE_HT_ERR_BAD_LEN;
        return g_ht_result.status;
    }
    uint32_t needed = 24U + step_count * 16U + vec_len * 4U;
    if (packet_bytes < needed) {
        g_ht_result.status = SAVCE_HT_ERR_BAD_LEN;
        return g_ht_result.status;
    }

    uint32_t off = 24U;
    for (uint32_t s = 0U; s < step_count; ++s) {
        g_ht_steps[s].op = w_rd_le32(g_ht_pkt_buf + off);
        g_ht_steps[s].param = (int32_t)w_rd_le32(g_ht_pkt_buf + off + 4U);
        g_ht_steps[s].step_tag = w_rd_le64(g_ht_pkt_buf + off + 8U);
        off += 16U;
    }
    for (uint32_t i = 0U; i < vec_len; ++i) {
        g_ht_in_vec[i] = (int32_t)w_rd_le32(g_ht_pkt_buf + off + i * 4U);
    }

    return savce_ht_execute_chain(
        g_ht_in_vec, vec_len, g_ht_steps, step_count,
        (int)check_expected, expected_hol, g_ht_out_vec, &g_ht_result
    );
}
