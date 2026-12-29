#ifndef SAVCE_HOLONOMY_TRANSFORMS_H
#define SAVCE_HOLONOMY_TRANSFORMS_H

/*
 * SAVCE x I_star Cross-Substrate Holonomy-Sealed Transformation Library (C11 Zero-Float)
 *
 * Unites:
 *   - SAVCE 4-ISA zero-float C11 core (`savce_sha256.h`, `savce_ground_abi.h`)
 *   - I_star canonical (2I)^8 non-Abelian holonomy seal (`istar8_2i_u64`,
 *     table SHA-256: 90e3d2062e8bed34f9b32c707e441c18a86d996e246a71238041dc9095a8183f)
 *
 * Strictly zero floating-point types or operations; freestanding-compatible across
 * x86_64, aarch64, riscv64, and zero-import wasm32.
 */

#include <stddef.h>
#include <stdint.h>
#include "savce_ground_abi.h"
#include "savce_sha256.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SAVCE_HT_MAX_VEC_LEN        256U
#define SAVCE_HT_MAX_STEPS          32U
#define SAVCE_HT_ISTAR_TRAP_MIN     120U
#define SAVCE_HT_TRAP_HOLONOMY      122U
#define SAVCE_HT_ISTAR8_IDENTITY    0ULL

/* Zero-float invariant-preserving transformation opcodes */
#define SAVCE_TF_SYLVESTER_FWHT     1U /* In-place Sylvester FWHT; Parseval: ||Hy||^2 = N ||x||^2 */
#define SAVCE_TF_SIGNED_PERM        2U /* Bijective signed monomial permutation; ||y||^2 = ||x||^2 */
#define SAVCE_TF_SIGNED_PERM_INV    3U /* Exact inverse of SAVCE_TF_SIGNED_PERM */
#define SAVCE_TF_FEISTEL_ARX_FWD    4U /* Exact 0-loss reversible ARX Feistel step on (x_L, x_R) */
#define SAVCE_TF_FEISTEL_ARX_REV    5U /* Exact inverse of SAVCE_TF_FEISTEL_ARX_FWD */
#define SAVCE_TF_Q16_SCALE_SAT      6U /* Exact Q16.16 ties-to-even scale with i32 saturation */
#define SAVCE_TF_BITSET256_SIGNFLIP 7U /* Self-inverse savce_bitset256_t masked sign flip; ||y||^2 = ||x||^2 */

/* Status codes */
#define SAVCE_HT_OK                 0U
#define SAVCE_HT_ERR_BAD_LEN        1U
#define SAVCE_HT_ERR_BAD_STEPS      2U
#define SAVCE_HT_ERR_BAD_OP         3U
#define SAVCE_HT_ERR_HOLONOMY_TRAP  4U

extern const uint8_t SAVCE_ISTAR_CANON_MUL[128][128];
extern const uint8_t SAVCE_ISTAR_CANON_INV[128];

typedef struct {
    uint32_t op;
    int32_t  param;
    uint64_t step_tag;
} savce_ht_step_t;

typedef struct {
    uint32_t status;
    uint32_t vec_len;
    uint32_t step_count;
    uint32_t trap_code;
    uint32_t holonomy_lo;
    uint32_t holonomy_hi;
    uint32_t defect_lo;
    uint32_t defect_hi;
    uint32_t energy_in_lo;
    uint32_t energy_in_hi;
    uint32_t energy_out_lo;
    uint32_t energy_out_hi;
    uint32_t rollback_exact;
    uint32_t adjacent_non_abelian;
    uint32_t reserved0;
    uint32_t reserved1;
    uint8_t  chain_sha256[32];
} savce_ht_result_t;

_Static_assert(sizeof(savce_ht_result_t) == 96U, "savce_ht_result_t must be 96 bytes");

/* Canonical (2I)^8 operations using I_star canonical table */
uint64_t savce_ht_istar8_mul(uint64_t a, uint64_t b);
uint64_t savce_ht_istar8_inv(uint64_t a);
uint64_t savce_ht_istar8_comm(uint64_t a, uint64_t b);
int      savce_ht_istar8_has_trap(uint64_t w);
uint64_t savce_ht_derive_step_gen(const savce_ht_step_t *step);

/* Execute holonomy-sealed transformation chain (optional expected_holonomy verification if check_expected != 0) */
uint32_t savce_ht_execute_chain(
    const int32_t *in_vec,
    uint32_t vec_len,
    const savce_ht_step_t *steps,
    uint32_t step_count,
    int check_expected,
    uint64_t expected_holonomy,
    int32_t *out_vec,
    savce_ht_result_t *res
);

#ifdef __cplusplus
}
#endif

#endif /* SAVCE_HOLONOMY_TRANSFORMS_H */
