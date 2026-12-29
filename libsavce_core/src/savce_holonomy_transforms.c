/*
 * SAVCE x I_star Cross-Substrate Holonomy-Sealed Transformation Library
 * Freestanding zero-float C11 (0 libc imports, 0 FP types, 4-ISA bit-exact).
 */
#include "savce_holonomy_transforms.h"

static inline void ht_zero_bytes(uint8_t *dst, size_t n) {
    for (size_t i = 0U; i < n; ++i) {
        dst[i] = 0U;
    }
}

static inline void ht_wr_le32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)((v >> 8U) & 0xFFU);
    p[2] = (uint8_t)((v >> 16U) & 0xFFU);
    p[3] = (uint8_t)((v >> 24U) & 0xFFU);
}

static inline void ht_wr_le64(uint8_t *p, uint64_t v) {
    ht_wr_le32(p, (uint32_t)(v & 0xFFFFFFFFULL));
    ht_wr_le32(p + 4U, (uint32_t)(v >> 32U));
}

static inline uint32_t ht_rd_le32(const uint8_t *p) {
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8U) |
           ((uint32_t)p[2] << 16U) |
           ((uint32_t)p[3] << 24U);
}

static inline int32_t ht_add_sat(int64_t a, int64_t b) {
    int64_t s = a + b;
    if (s > 2147483647LL) return 2147483647;
    if (s < -2147483648LL) return (-2147483647 - 1);
    return (int32_t)s;
}

static inline int32_t ht_q16_mul_tie_even(int64_t a, int64_t b) {
    int neg = (a < 0) ^ (b < 0);
    uint64_t ua = (a < 0) ? (uint64_t)(-(a + 1)) + 1ULL : (uint64_t)a;
    uint64_t ub = (b < 0) ? (uint64_t)(-(b + 1)) + 1ULL : (uint64_t)b;
    uint64_t a0 = ua & 0xFFFFFFFFULL, a1 = ua >> 32U;
    uint64_t b0 = ub & 0xFFFFFFFFULL, b1 = ub >> 32U;
    uint64_t p00 = a0 * b0;
    uint64_t p01 = a0 * b1;
    uint64_t p10 = a1 * b0;
    uint64_t p11 = a1 * b1;
    uint64_t mid = (p00 >> 32U) + (p01 & 0xFFFFFFFFULL) + (p10 & 0xFFFFFFFFULL);
    uint64_t lo = (p00 & 0xFFFFFFFFULL) | (mid << 32U);
    uint64_t hi = p11 + (p01 >> 32U) + (p10 >> 32U) + (mid >> 32U);

    uint64_t q_hi = hi >> 16U;
    uint64_t q_lo = (lo >> 16U) | (hi << 48U);
    uint32_t rem = (uint32_t)(lo & 0xFFFFU);
    if (rem > 0x8000U || (rem == 0x8000U && (q_lo & 1ULL) == 1ULL)) {
        q_lo += 1ULL;
        if (q_lo == 0ULL) q_hi += 1ULL;
    }
    if (neg) {
        if (q_hi > 0ULL || q_lo >= 2147483648ULL) return (-2147483647 - 1);
        return (int32_t)(-(int64_t)q_lo);
    }
    if (q_hi > 0ULL || q_lo >= 2147483647ULL) return 2147483647;
    return (int32_t)q_lo;
}

static inline uint32_t ht_popcnt8(uint32_t x) {
    x &= 0xFFU;
    x = (x & 0x55U) + ((x >> 1U) & 0x55U);
    x = (x & 0x33U) + ((x >> 2U) & 0x33U);
    return (x + (x >> 4U)) & 0x0FU;
}

static inline uint32_t ht_arx_f(uint32_t v, uint32_t idx, uint32_t param) {
    uint32_t x = v * 0x9E3779B1U;
    x ^= (param + idx * 0x85EBCA6BU);
    x ^= (x >> 13U);
    return x;
}

uint64_t savce_ht_istar8_mul(uint64_t a, uint64_t b) {
    uint64_t out = 0ULL;
    for (uint32_t lane = 0U; lane < 8U; ++lane) {
        uint32_t sh = lane * 8U;
        uint8_t la = (uint8_t)((a >> sh) & 0x7FU);
        uint8_t lb = (uint8_t)((b >> sh) & 0x7FU);
        out |= ((uint64_t)SAVCE_ISTAR_CANON_MUL[la][lb]) << sh;
    }
    return out;
}

uint64_t savce_ht_istar8_inv(uint64_t a) {
    uint64_t out = 0ULL;
    for (uint32_t lane = 0U; lane < 8U; ++lane) {
        uint32_t sh = lane * 8U;
        uint8_t la = (uint8_t)((a >> sh) & 0x7FU);
        out |= ((uint64_t)SAVCE_ISTAR_CANON_INV[la]) << sh;
    }
    return out;
}

uint64_t savce_ht_istar8_comm(uint64_t a, uint64_t b) {
    return savce_ht_istar8_mul(
        savce_ht_istar8_mul(a, b),
        savce_ht_istar8_mul(savce_ht_istar8_inv(a), savce_ht_istar8_inv(b))
    );
}

int savce_ht_istar8_has_trap(uint64_t w) {
    return ((((w & 0x7F7F7F7F7F7F7F7FULL) + 0x0808080808080808ULL) & 0x8080808080808080ULL) != 0ULL) ? 1 : 0;
}

uint64_t savce_ht_derive_step_gen(const savce_ht_step_t *step) {
    static const uint8_t DOMAIN[23] = {
        'i','s','t','a','r','.','h','o','l','o','n','o','m','y','-','s','t','e','p','.','v','1',0U
    };
    uint8_t msg[23 + 16];
    uint8_t digest[32];
    for (uint32_t i = 0U; i < 23U; ++i) msg[i] = DOMAIN[i];
    ht_wr_le32(msg + 23U, step->op);
    ht_wr_le32(msg + 27U, (uint32_t)step->param);
    ht_wr_le64(msg + 31U, step->step_tag);
    savce_sha256_oneshot(msg, sizeof(msg), digest);

    uint64_t out = 0ULL;
    for (uint32_t lane = 0U; lane < 8U; ++lane) {
        uint32_t w = ht_rd_le32(digest + lane * 4U);
        uint8_t g = (uint8_t)(2U + (w % 118U));
        out |= ((uint64_t)g) << (lane * 8U);
    }
    return out;
}

static uint64_t ht_energy_u64(const int32_t *vec, uint32_t n) {
    uint64_t acc = 0ULL;
    for (uint32_t i = 0U; i < n; ++i) {
        int64_t v = (int64_t)vec[i];
        acc += (uint64_t)(v * v);
    }
    return acc;
}

static uint32_t ht_apply_step(int32_t *vec, uint32_t n, const savce_ht_step_t *st) {
    int32_t tmp[SAVCE_HT_MAX_VEC_LEN];

    if (st->op == SAVCE_TF_SYLVESTER_FWHT) {
        for (uint32_t len = 1U; len < n; len <<= 1U) {
            uint32_t step = len << 1U;
            for (uint32_t i = 0U; i < n; i += step) {
                for (uint32_t j = 0U; j < len; ++j) {
                    int64_t u = (int64_t)vec[i + j];
                    int64_t v = (int64_t)vec[i + j + len];
                    vec[i + j]       = ht_add_sat(u, v);
                    vec[i + j + len] = ht_add_sat(u, -v);
                }
            }
        }
        return SAVCE_HT_OK;
    }

    if (st->op == SAVCE_TF_SIGNED_PERM) {
        uint32_t p = (uint32_t)st->param;
        uint32_t a = ((p * 2U) + 1U) & (n - 1U);
        uint32_t b = (p * 3U + 5U) & (n - 1U);
        for (uint32_t i = 0U; i < n; ++i) {
            uint32_t src = (i * a + b) & (n - 1U);
            int32_t v = vec[src];
            tmp[i] = ((ht_popcnt8(i ^ p) & 1U) != 0U) ? ht_add_sat(0LL, -(int64_t)v) : v;
        }
        for (uint32_t i = 0U; i < n; ++i) vec[i] = tmp[i];
        return SAVCE_HT_OK;
    }

    if (st->op == SAVCE_TF_SIGNED_PERM_INV) {
        uint32_t p = (uint32_t)st->param;
        uint32_t a = ((p * 2U) + 1U) & (n - 1U);
        uint32_t b = (p * 3U + 5U) & (n - 1U);
        for (uint32_t i = 0U; i < n; ++i) {
            uint32_t src = (i * a + b) & (n - 1U);
            int32_t v = vec[i];
            tmp[src] = ((ht_popcnt8(i ^ p) & 1U) != 0U) ? ht_add_sat(0LL, -(int64_t)v) : v;
        }
        for (uint32_t i = 0U; i < n; ++i) vec[i] = tmp[i];
        return SAVCE_HT_OK;
    }

    if (st->op == SAVCE_TF_FEISTEL_ARX_FWD) {
        uint32_t half = n >> 1U;
        uint32_t p = (uint32_t)st->param;
        for (uint32_t i = 0U; i < half; ++i) {
            uint32_t lv = (uint32_t)vec[i];
            uint32_t rv = (uint32_t)vec[half + i];
            tmp[i]        = (int32_t)rv;
            tmp[half + i] = (int32_t)(lv ^ ht_arx_f(rv, i, p));
        }
        for (uint32_t i = 0U; i < n; ++i) vec[i] = tmp[i];
        return SAVCE_HT_OK;
    }

    if (st->op == SAVCE_TF_FEISTEL_ARX_REV) {
        uint32_t half = n >> 1U;
        uint32_t p = (uint32_t)st->param;
        for (uint32_t i = 0U; i < half; ++i) {
            uint32_t nl = (uint32_t)vec[i];
            uint32_t nr = (uint32_t)vec[half + i];
            tmp[half + i] = (int32_t)nl;
            tmp[i]        = (int32_t)(nr ^ ht_arx_f(nl, i, p));
        }
        for (uint32_t i = 0U; i < n; ++i) vec[i] = tmp[i];
        return SAVCE_HT_OK;
    }

    if (st->op == SAVCE_TF_Q16_SCALE_SAT) {
        for (uint32_t i = 0U; i < n; ++i) {
            vec[i] = ht_q16_mul_tie_even((int64_t)vec[i], (int64_t)st->param);
        }
        return SAVCE_HT_OK;
    }

    if (st->op == SAVCE_TF_BITSET256_SIGNFLIP) {
        savce_bitset256_t mask;
        savce_bitset256_zero(&mask);
        uint32_t seed = (uint32_t)st->param ^ 0xA55A1234U;
        for (uint32_t bit = 0U; bit < n; ++bit) {
            uint32_t h = ht_arx_f(bit + 1U, bit, seed);
            if ((h & 1U) != 0U) {
                savce_bitset256_set(&mask, bit);
            }
        }
        for (uint32_t i = 0U; i < n; ++i) {
            if (savce_bitset256_test(&mask, i) != 0U) {
                vec[i] = ht_add_sat(0LL, -(int64_t)vec[i]);
            }
        }
        return SAVCE_HT_OK;
    }

    return SAVCE_HT_ERR_BAD_OP;
}

uint32_t savce_ht_execute_chain(
    const int32_t *in_vec,
    uint32_t vec_len,
    const savce_ht_step_t *steps,
    uint32_t step_count,
    int check_expected,
    uint64_t expected_holonomy,
    int32_t *out_vec,
    savce_ht_result_t *res
) {
    ht_zero_bytes((uint8_t *)(void *)res, sizeof(*res));

    if (vec_len < 2U || vec_len > SAVCE_HT_MAX_VEC_LEN || (vec_len & (vec_len - 1U)) != 0U) {
        res->status = SAVCE_HT_ERR_BAD_LEN;
        return res->status;
    }
    if (step_count == 0U || step_count > SAVCE_HT_MAX_STEPS) {
        res->status = SAVCE_HT_ERR_BAD_STEPS;
        return res->status;
    }

    for (uint32_t i = 0U; i < vec_len; ++i) {
        out_vec[i] = in_vec[i];
    }

    uint64_t energy_in = ht_energy_u64(out_vec, vec_len);
    uint64_t hol = SAVCE_HT_ISTAR8_IDENTITY;
    uint64_t gens[SAVCE_HT_MAX_STEPS];
    uint32_t adj_non_ab = 0U;

    for (uint32_t s = 0U; s < step_count; ++s) {
        uint32_t rc = ht_apply_step(out_vec, vec_len, &steps[s]);
        if (rc != SAVCE_HT_OK) {
            res->status = rc;
            res->vec_len = vec_len;
            res->step_count = s;
            return rc;
        }
        uint64_t g = savce_ht_derive_step_gen(&steps[s]);
        gens[s] = g;
        hol = savce_ht_istar8_mul(g, hol);
        if (s > 0U && savce_ht_istar8_comm(g, gens[s - 1U]) != SAVCE_HT_ISTAR8_IDENTITY) {
            adj_non_ab += 1U;
        }
    }

    /* Exact zero-copy holonomy rollback verification */
    uint64_t undo = hol;
    for (uint32_t s = step_count; s > 0U; --s) {
        undo = savce_ht_istar8_mul(savce_ht_istar8_inv(gens[s - 1U]), undo);
    }
    uint32_t rollback_ok = (undo == SAVCE_HT_ISTAR8_IDENTITY) ? 1U : 0U;

    uint64_t defect = SAVCE_HT_ISTAR8_IDENTITY;
    uint32_t trap = 0U;
    uint32_t status = SAVCE_HT_OK;
    if (savce_ht_istar8_has_trap(hol)) {
        trap = SAVCE_HT_TRAP_HOLONOMY;
        status = SAVCE_HT_ERR_HOLONOMY_TRAP;
    } else if (check_expected != 0) {
        defect = savce_ht_istar8_mul(hol, savce_ht_istar8_inv(expected_holonomy));
        if (hol != expected_holonomy || defect != SAVCE_HT_ISTAR8_IDENTITY) {
            trap = SAVCE_HT_TRAP_HOLONOMY;
            status = SAVCE_HT_ERR_HOLONOMY_TRAP;
        }
    }

    uint64_t energy_out = ht_energy_u64(out_vec, vec_len);

    static const uint8_t CHAIN_DOMAIN[28] = {
        's','a','v','c','e','.','i','s','t','a','r','.','h','o','l','o','n','o','m','y','-','c','h','a','i','n','.','v'
    };
    static const uint8_t CHAIN_DOMAIN_TAIL[3] = { '1', 0U, 0U };
    savce_sha256_ctx_t sha;
    savce_sha256_init(&sha);
    savce_sha256_update(&sha, CHAIN_DOMAIN, 28U);
    savce_sha256_update(&sha, CHAIN_DOMAIN_TAIL, 2U); /* "savce.istar.holonomy-chain.v1\0" = 30 bytes */
    uint8_t meta[32];
    ht_wr_le32(meta + 0U, vec_len);
    ht_wr_le32(meta + 4U, step_count);
    ht_wr_le64(meta + 8U, hol);
    ht_wr_le64(meta + 16U, energy_in);
    ht_wr_le64(meta + 24U, energy_out);
    savce_sha256_update(&sha, meta, 32U);
    uint8_t lane_le[4];
    for (uint32_t i = 0U; i < vec_len; ++i) {
        ht_wr_le32(lane_le, (uint32_t)out_vec[i]);
        savce_sha256_update(&sha, lane_le, 4U);
    }
    savce_sha256_final(&sha, res->chain_sha256);

    res->status = status;
    res->vec_len = vec_len;
    res->step_count = step_count;
    res->trap_code = trap;
    res->holonomy_lo = (uint32_t)(hol & 0xFFFFFFFFULL);
    res->holonomy_hi = (uint32_t)(hol >> 32U);
    res->defect_lo = (uint32_t)(defect & 0xFFFFFFFFULL);
    res->defect_hi = (uint32_t)(defect >> 32U);
    res->energy_in_lo = (uint32_t)(energy_in & 0xFFFFFFFFULL);
    res->energy_in_hi = (uint32_t)(energy_in >> 32U);
    res->energy_out_lo = (uint32_t)(energy_out & 0xFFFFFFFFULL);
    res->energy_out_hi = (uint32_t)(energy_out >> 32U);
    res->rollback_exact = rollback_ok;
    res->adjacent_non_abelian = adj_non_ab;
    return status;
}
