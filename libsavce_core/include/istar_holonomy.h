#ifndef ISTAR_HOLONOMY_H
#define ISTAR_HOLONOMY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ISTAR_ORDER 120u
#define ISTAR_TABLE_DIM 128u
#define ISTAR_IDENTITY 0u
#define ISTAR_LANES 8u
#define ISTAR_MAX_BARRINGTON_INSTS 4096u
#define ISTAR_MAX_SYSCALLS 64u

/* Exact Z[phi]/2 quaternion coordinates: each component is (a + b*phi)/2 */
typedef struct {
    int8_t w_a, w_b;
    int8_t x_a, x_b;
    int8_t y_a, y_b;
    int8_t z_a, z_b;
} IStarQuat;

/* 16 KiB L1-resident multiplication lookup table (128 x 128 = 16384 bytes) */
extern uint8_t ISTAR_MUL[ISTAR_TABLE_DIM][ISTAR_TABLE_DIM];
extern uint8_t ISTAR_INV[ISTAR_TABLE_DIM];
extern IStarQuat ISTAR_ELEMS[ISTAR_ORDER];

/* Group axiom verification report */
typedef struct {
    uint32_t order;
    uint32_t pairs_checked;
    uint32_t triples_checked;
    uint32_t non_commuting_pairs;
    bool closure_ok;
    bool associativity_ok;
    bool unique_identity_ok;
    bool unique_inverse_ok;
    bool non_abelian_ok;
    bool all_passed;
} IStarAxiomReport;

/* Initialize the exact 120-element I* = 2I group and 16 KiB lookup table */
void istar_init(void);

/* Verify all group axioms exhaustively */
IStarAxiomReport istar_verify_axioms(void);

/* Single-lane group composition and inverse */
static inline uint8_t istar_mul(uint8_t a, uint8_t b) {
    return ISTAR_MUL[a & 0x7Fu][b & 0x7Fu];
}

static inline uint8_t istar_inv(uint8_t a) {
    return ISTAR_INV[a & 0x7Fu];
}

/* 8-lane parallel (I*)^8 holonomy state operations (4.30e17 states) */
uint64_t istar8_identity(void);
uint64_t istar8_pack(const uint8_t lanes[8]);
void istar8_unpack(uint64_t state, uint8_t lanes[8]);
uint64_t istar8_compose(uint64_t state, uint64_t step);
uint64_t istar8_inv(uint64_t state);

/* 2I-Feistel reversible state envelope (128-bit = two (I*)^8 halves) */
typedef struct {
    uint64_t left;
    uint64_t right;
} IStarFeistelState;

uint64_t istar8_round_fn(uint64_t right, uint64_t key);
IStarFeistelState istar_feistel_forward(IStarFeistelState st, uint64_t key);
IStarFeistelState istar_feistel_inverse(IStarFeistelState st, uint64_t key);

/* BarringtonCompiler: bounded-depth Boolean policy -> I* branching program */
typedef enum {
    BARR_VAR = 0,
    BARR_NOT = 1,
    BARR_AND = 2,
    BARR_OR  = 3
} BarringtonNodeKind;

typedef struct BarringtonNode {
    BarringtonNodeKind kind;
    uint8_t var_idx;
    const struct BarringtonNode *left;
    const struct BarringtonNode *right;
} BarringtonNode;

typedef struct {
    uint8_t var_idx;
    uint8_t g_false;
    uint8_t g_true;
} BarringtonInst;

typedef struct {
    BarringtonInst insts[ISTAR_MAX_BARRINGTON_INSTS];
    uint32_t length;
    uint8_t sigma; /* target non-identity group element for TRUE */
} BarringtonProgram;

bool barrington_compile(const BarringtonNode *root, BarringtonProgram *out_prog);
uint8_t barrington_eval_group(const BarringtonProgram *prog, uint32_t input_mask);
bool barrington_eval_bool(const BarringtonProgram *prog, uint32_t input_mask);

/* Unbounded heap-backed Barrington program (removes ISTAR_MAX_BARRINGTON_INSTS cap) */
typedef struct {
    BarringtonInst *insts;
    size_t length;
    size_t capacity;
    uint8_t sigma;
} BarringtonDynProgram;

bool barrington_compile_dynamic(const BarringtonNode *root, BarringtonDynProgram *out_prog);
uint8_t barrington_eval_group_dynamic(
    const BarringtonDynProgram *prog,
    const uint8_t *input_bits,
    size_t n_bits
);
bool barrington_eval_bool_dynamic(
    const BarringtonDynProgram *prog,
    const uint8_t *input_bits,
    size_t n_bits
);
void barrington_dyn_free(BarringtonDynProgram *prog);

/* Syscall-trace holonomy trap enforcer */
typedef struct {
    uint64_t state;
    uint64_t expected_final;
    bool trapped;
    uint32_t step_count;
} SyscallHolonomyMonitor;

uint64_t syscall_generator(uint8_t syscall_id);
void syscall_monitor_init(SyscallHolonomyMonitor *mon, uint64_t expected_final);
void syscall_monitor_step(SyscallHolonomyMonitor *mon, uint8_t syscall_id);
bool syscall_monitor_finalize(SyscallHolonomyMonitor *mon);
uint64_t syscall_trace_holonomy(const uint8_t *trace, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* ISTAR_HOLONOMY_H */
