#include "istar_holonomy.h"

#include <stdalign.h>
#include <stdlib.h>
#include <string.h>

alignas(64) uint8_t ISTAR_MUL[ISTAR_TABLE_DIM][ISTAR_TABLE_DIM];
alignas(64) uint8_t ISTAR_INV[ISTAR_TABLE_DIM];
IStarQuat ISTAR_ELEMS[ISTAR_ORDER];

static bool g_initialized = false;
static uint8_t g_barr_sigma = 0;
static uint8_t g_barr_alpha = 0;
static uint8_t g_barr_beta = 0;
static uint8_t g_barr_conj_a = 0;
static uint8_t g_barr_conj_b = 0;
static uint8_t g_barr_conj_ai = 0;
static uint8_t g_barr_conj_bi = 0;
static uint8_t g_barr_conj_si = 0;

static uint64_t g_syscall_gens[ISTAR_MAX_SYSCALLS];

typedef struct {
    int32_t a;
    int32_t b;
} ZPhi;

static inline ZPhi zphi_mul(ZPhi u, ZPhi v) {
    ZPhi r;
    r.a = u.a * v.a + u.b * v.b;
    r.b = u.a * v.b + u.b * v.a + u.b * v.b;
    return r;
}

static inline ZPhi zphi_add(ZPhi u, ZPhi v) {
    ZPhi r;
    r.a = u.a + v.a;
    r.b = u.b + v.b;
    return r;
}

static inline ZPhi zphi_sub(ZPhi u, ZPhi v) {
    ZPhi r;
    r.a = u.a - v.a;
    r.b = u.b - v.b;
    return r;
}

static bool quat_eq(IStarQuat a, IStarQuat b) {
    return a.w_a == b.w_a && a.w_b == b.w_b &&
           a.x_a == b.x_a && a.x_b == b.x_b &&
           a.y_a == b.y_a && a.y_b == b.y_b &&
           a.z_a == b.z_a && a.z_b == b.z_b;
}

static IStarQuat quat_mul_exact(IStarQuat q1, IStarQuat q2) {
    ZPhi w1 = {q1.w_a, q1.w_b}, x1 = {q1.x_a, q1.x_b};
    ZPhi y1 = {q1.y_a, q1.y_b}, z1 = {q1.z_a, q1.z_b};
    ZPhi w2 = {q2.w_a, q2.w_b}, x2 = {q2.x_a, q2.x_b};
    ZPhi y2 = {q2.y_a, q2.y_b}, z2 = {q2.z_a, q2.z_b};

    ZPhi w = zphi_sub(zphi_sub(zphi_sub(zphi_mul(w1, w2), zphi_mul(x1, x2)),
                               zphi_mul(y1, y2)),
                      zphi_mul(z1, z2));
    ZPhi x = zphi_sub(zphi_add(zphi_add(zphi_mul(w1, x2), zphi_mul(x1, w2)),
                               zphi_mul(y1, z2)),
                      zphi_mul(z1, y2));
    ZPhi y = zphi_add(zphi_add(zphi_sub(zphi_mul(w1, y2), zphi_mul(x1, z2)),
                               zphi_mul(y1, w2)),
                      zphi_mul(z1, x2));
    ZPhi z = zphi_add(zphi_sub(zphi_add(zphi_mul(w1, z2), zphi_mul(x1, y2)),
                               zphi_mul(y1, x2)),
                      zphi_mul(z1, w2));

    IStarQuat out;
    out.w_a = (int8_t)(w.a / 2);
    out.w_b = (int8_t)(w.b / 2);
    out.x_a = (int8_t)(x.a / 2);
    out.x_b = (int8_t)(x.b / 2);
    out.y_a = (int8_t)(y.a / 2);
    out.y_b = (int8_t)(y.b / 2);
    out.z_a = (int8_t)(z.a / 2);
    out.z_b = (int8_t)(z.b / 2);
    return out;
}

static uint8_t find_elem(IStarQuat q) {
    for (uint32_t i = 0; i < ISTAR_ORDER; ++i) {
        if (quat_eq(ISTAR_ELEMS[i], q)) {
            return (uint8_t)i;
        }
    }
    return 0xFFu;
}

static uint8_t find_conjugator(uint8_t from_elem, uint8_t to_elem) {
    for (uint32_t h = 0; h < ISTAR_ORDER; ++h) {
        uint8_t lhs = ISTAR_MUL[ISTAR_MUL[h][from_elem]][ISTAR_INV[h]];
        if (lhs == to_elem) {
            return (uint8_t)h;
        }
    }
    return 0xFFu;
}

static uint32_t elem_order(uint8_t g) {
    uint8_t x = g;
    uint32_t k = 1;
    while (x != ISTAR_IDENTITY && k <= ISTAR_ORDER) {
        x = ISTAR_MUL[x][g];
        ++k;
    }
    return k;
}

static void init_barrington_constants(void) {
    /* Find sigma of order 10 (projects to 5-cycle in A_5 = 2I/{+-1})
     * with alpha, beta, alpha^-1, beta^-1, sigma^-1 all in the same conjugacy class
     * and [alpha, beta] = alpha * beta * alpha^-1 * beta^-1 = sigma. */
    for (uint32_t s = 1; s < ISTAR_ORDER; ++s) {
        if (elem_order((uint8_t)s) != 10u) {
            continue;
        }
        uint8_t s_inv = ISTAR_INV[s];
        uint8_t c_si = find_conjugator((uint8_t)s, s_inv);
        if (c_si == 0xFFu) {
            continue;
        }
        for (uint32_t a = 1; a < ISTAR_ORDER; ++a) {
            uint8_t c_a = find_conjugator((uint8_t)s, (uint8_t)a);
            if (c_a == 0xFFu) {
                continue;
            }
            uint8_t a_inv = ISTAR_INV[a];
            uint8_t c_ai = find_conjugator((uint8_t)s, a_inv);
            if (c_ai == 0xFFu) {
                continue;
            }
            for (uint32_t b = 1; b < ISTAR_ORDER; ++b) {
                uint8_t c_b = find_conjugator((uint8_t)s, (uint8_t)b);
                if (c_b == 0xFFu) {
                    continue;
                }
                uint8_t b_inv = ISTAR_INV[b];
                uint8_t comm = ISTAR_MUL[ISTAR_MUL[ISTAR_MUL[a][b]][a_inv]][b_inv];
                if (comm == (uint8_t)s) {
                    uint8_t c_bi = find_conjugator((uint8_t)s, b_inv);
                    if (c_bi != 0xFFu) {
                        g_barr_sigma = (uint8_t)s;
                        g_barr_alpha = (uint8_t)a;
                        g_barr_beta = (uint8_t)b;
                        g_barr_conj_a = c_a;
                        g_barr_conj_b = c_b;
                        g_barr_conj_ai = c_ai;
                        g_barr_conj_bi = c_bi;
                        g_barr_conj_si = c_si;
                        return;
                    }
                }
            }
        }
    }
}

static void init_syscall_generators(void) {
    /* Map each syscall ID to an 8-lane (I*)^8 element using non-central elements (indices 2..119)
     * derived via deterministic integer splitmix64 mixing. */
    for (uint32_t sc = 0; sc < ISTAR_MAX_SYSCALLS; ++sc) {
        uint64_t x = (uint64_t)(sc + 1u) * 0x9E3779B97F4A7C15ULL;
        uint8_t lanes[8];
        for (uint32_t lane = 0; lane < 8u; ++lane) {
            x += 0x9E3779B97F4A7C15ULL;
            uint64_t z = x;
            z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
            z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
            z = z ^ (z >> 31);
            /* Pick from non-central elements [2..119] (118 elements) */
            lanes[lane] = (uint8_t)(2u + (z % 118u));
        }
        g_syscall_gens[sc] = istar8_pack(lanes);
    }
}

void istar_init(void) {
    if (g_initialized) {
        return;
    }

    uint32_t idx = 0;

    /* 1. Identity (+1) first: ((2,0), (0,0), (0,0), (0,0)) */
    ISTAR_ELEMS[idx++] = (IStarQuat){2, 0, 0, 0, 0, 0, 0, 0};

    /* 2. Remaining 7 axis unit quaternions (+-1, +-i, +-j, +-k) */
    const int8_t axis_signs[2] = {2, -2};
    for (uint32_t comp = 0; comp < 4u; ++comp) {
        for (uint32_t si = 0; si < 2u; ++si) {
            if (comp == 0u && si == 0u) {
                continue; /* identity already inserted at index 0 */
            }
            IStarQuat q = {0, 0, 0, 0, 0, 0, 0, 0};
            if (comp == 0u) q.w_a = axis_signs[si];
            if (comp == 1u) q.x_a = axis_signs[si];
            if (comp == 2u) q.y_a = axis_signs[si];
            if (comp == 3u) q.z_a = axis_signs[si];
            ISTAR_ELEMS[idx++] = q;
        }
    }

    /* 3. 16 half-integer unit quaternions (+-1/2, +-1/2, +-1/2, +-1/2) */
    for (uint32_t mask = 0; mask < 16u; ++mask) {
        IStarQuat q;
        q.w_a = (mask & 8u) ? -1 : 1; q.w_b = 0;
        q.x_a = (mask & 4u) ? -1 : 1; q.x_b = 0;
        q.y_a = (mask & 2u) ? -1 : 1; q.y_b = 0;
        q.z_a = (mask & 1u) ? -1 : 1; q.z_b = 0;
        ISTAR_ELEMS[idx++] = q;
    }

    /* 4. 96 even permutations of (0, +-1/2, +-phi/2, +-phi^-1/2) */
    static const uint8_t even_perms[12][4] = {
        {0, 1, 2, 3}, {0, 2, 3, 1}, {0, 3, 1, 2},
        {1, 0, 3, 2}, {1, 2, 0, 3}, {1, 3, 2, 0},
        {2, 0, 1, 3}, {2, 1, 3, 0}, {2, 3, 0, 1},
        {3, 0, 2, 1}, {3, 1, 0, 2}, {3, 2, 1, 0}
    };
    const int8_t signs[2] = {1, -1};
    for (uint32_t pi = 0; pi < 12u; ++pi) {
        for (uint32_t i1 = 0; i1 < 2u; ++i1) {
            for (uint32_t i2 = 0; i2 < 2u; ++i2) {
                for (uint32_t i3 = 0; i3 < 2u; ++i3) {
                    int8_t va[4] = {0, signs[i1], 0, (int8_t)(-signs[i3])};
                    int8_t vb[4] = {0, 0, signs[i2], signs[i3]};
                    int8_t oa[4] = {0, 0, 0, 0};
                    int8_t ob[4] = {0, 0, 0, 0};
                    for (uint32_t k = 0; k < 4u; ++k) {
                        uint8_t pos = even_perms[pi][k];
                        oa[pos] = va[k];
                        ob[pos] = vb[k];
                    }
                    ISTAR_ELEMS[idx++] = (IStarQuat){
                        oa[0], ob[0], oa[1], ob[1],
                        oa[2], ob[2], oa[3], ob[3]
                    };
                }
            }
        }
    }

    /* Initialize padded 128x128 table to identity for out-of-range lanes */
    memset(ISTAR_MUL, 0, sizeof(ISTAR_MUL));
    memset(ISTAR_INV, 0, sizeof(ISTAR_INV));

    for (uint32_t a = 0; a < ISTAR_ORDER; ++a) {
        for (uint32_t b = 0; b < ISTAR_ORDER; ++b) {
            IStarQuat prod = quat_mul_exact(ISTAR_ELEMS[a], ISTAR_ELEMS[b]);
            uint8_t p_idx = find_elem(prod);
            ISTAR_MUL[a][b] = p_idx;
            if (p_idx == ISTAR_IDENTITY) {
                ISTAR_INV[a] = (uint8_t)b;
            }
        }
    }

    init_barrington_constants();
    init_syscall_generators();
    g_initialized = true;
}

IStarAxiomReport istar_verify_axioms(void) {
    if (!g_initialized) {
        istar_init();
    }

    IStarAxiomReport r;
    memset(&r, 0, sizeof(r));
    r.order = ISTAR_ORDER;
    r.closure_ok = true;
    r.associativity_ok = true;
    r.unique_identity_ok = true;
    r.unique_inverse_ok = true;

    /* 1. Closure & non-Abelianness over all 120 x 120 = 14,400 pairs */
    for (uint32_t a = 0; a < ISTAR_ORDER; ++a) {
        for (uint32_t b = 0; b < ISTAR_ORDER; ++b) {
            uint8_t ab = ISTAR_MUL[a][b];
            uint8_t ba = ISTAR_MUL[b][a];
            if (ab >= ISTAR_ORDER) {
                r.closure_ok = false;
            }
            if (ab != ba) {
                ++r.non_commuting_pairs;
            }
            ++r.pairs_checked;
        }
    }
    r.non_abelian_ok = (r.non_commuting_pairs > 0u);

    /* 2. Unique identity */
    uint32_t id_count = 0;
    for (uint32_t e = 0; e < ISTAR_ORDER; ++e) {
        bool is_id = true;
        for (uint32_t x = 0; x < ISTAR_ORDER; ++x) {
            if (ISTAR_MUL[e][x] != x || ISTAR_MUL[x][e] != x) {
                is_id = false;
                break;
            }
        }
        if (is_id) {
            ++id_count;
            if (e != ISTAR_IDENTITY) {
                r.unique_identity_ok = false;
            }
        }
    }
    if (id_count != 1u) {
        r.unique_identity_ok = false;
    }

    /* 3. Unique exact inverse for all 120 elements */
    for (uint32_t a = 0; a < ISTAR_ORDER; ++a) {
        uint32_t inv_count = 0;
        uint32_t inv_found = 0xFFu;
        for (uint32_t b = 0; b < ISTAR_ORDER; ++b) {
            if (ISTAR_MUL[a][b] == ISTAR_IDENTITY && ISTAR_MUL[b][a] == ISTAR_IDENTITY) {
                ++inv_count;
                inv_found = b;
            }
        }
        if (inv_count != 1u || inv_found != ISTAR_INV[a]) {
            r.unique_inverse_ok = false;
        }
    }

    /* 4. Exhaustive associativity over all 120^3 = 1,728,000 triples */
    for (uint32_t a = 0; a < ISTAR_ORDER; ++a) {
        for (uint32_t b = 0; b < ISTAR_ORDER; ++b) {
            uint8_t ab = ISTAR_MUL[a][b];
            for (uint32_t c = 0; c < ISTAR_ORDER; ++c) {
                uint8_t bc = ISTAR_MUL[b][c];
                if (ISTAR_MUL[ab][c] != ISTAR_MUL[a][bc]) {
                    r.associativity_ok = false;
                }
                ++r.triples_checked;
            }
        }
    }

    r.all_passed = r.closure_ok && r.associativity_ok &&
                   r.unique_identity_ok && r.unique_inverse_ok &&
                   r.non_abelian_ok;
    return r;
}

uint64_t istar8_identity(void) {
    return 0ULL;
}

uint64_t istar8_pack(const uint8_t lanes[8]) {
    uint64_t s = 0;
    for (uint32_t i = 0; i < 8u; ++i) {
        s |= ((uint64_t)(lanes[i] & 0x7Fu)) << (i * 8u);
    }
    return s;
}

void istar8_unpack(uint64_t state, uint8_t lanes[8]) {
    for (uint32_t i = 0; i < 8u; ++i) {
        lanes[i] = (uint8_t)((state >> (i * 8u)) & 0x7Fu);
    }
}

uint64_t istar8_compose(uint64_t state, uint64_t step) {
    uint64_t out = 0;
    out |= (uint64_t)ISTAR_MUL[(state >>  0) & 0x7Fu][(step >>  0) & 0x7Fu] <<  0;
    out |= (uint64_t)ISTAR_MUL[(state >>  8) & 0x7Fu][(step >>  8) & 0x7Fu] <<  8;
    out |= (uint64_t)ISTAR_MUL[(state >> 16) & 0x7Fu][(step >> 16) & 0x7Fu] << 16;
    out |= (uint64_t)ISTAR_MUL[(state >> 24) & 0x7Fu][(step >> 24) & 0x7Fu] << 24;
    out |= (uint64_t)ISTAR_MUL[(state >> 32) & 0x7Fu][(step >> 32) & 0x7Fu] << 32;
    out |= (uint64_t)ISTAR_MUL[(state >> 40) & 0x7Fu][(step >> 40) & 0x7Fu] << 40;
    out |= (uint64_t)ISTAR_MUL[(state >> 48) & 0x7Fu][(step >> 48) & 0x7Fu] << 48;
    out |= (uint64_t)ISTAR_MUL[(state >> 56) & 0x7Fu][(step >> 56) & 0x7Fu] << 56;
    return out;
}

uint64_t istar8_inv(uint64_t state) {
    uint64_t out = 0;
    out |= (uint64_t)ISTAR_INV[(state >>  0) & 0x7Fu] <<  0;
    out |= (uint64_t)ISTAR_INV[(state >>  8) & 0x7Fu] <<  8;
    out |= (uint64_t)ISTAR_INV[(state >> 16) & 0x7Fu] << 16;
    out |= (uint64_t)ISTAR_INV[(state >> 24) & 0x7Fu] << 24;
    out |= (uint64_t)ISTAR_INV[(state >> 32) & 0x7Fu] << 32;
    out |= (uint64_t)ISTAR_INV[(state >> 40) & 0x7Fu] << 40;
    out |= (uint64_t)ISTAR_INV[(state >> 48) & 0x7Fu] << 48;
    out |= (uint64_t)ISTAR_INV[(state >> 56) & 0x7Fu] << 56;
    return out;
}

uint64_t istar8_round_fn(uint64_t right, uint64_t key) {
    /* Non-linear deterministic mixing from (right, key) into (I*)^8 */
    uint64_t x = right ^ (key * 0x9E3779B97F4A7C15ULL);
    uint8_t lanes[8];
    for (uint32_t i = 0; i < 8u; ++i) {
        x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
        x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
        x = x ^ (x >> 31);
        lanes[i] = (uint8_t)(x % ISTAR_ORDER);
    }
    return istar8_pack(lanes);
}

IStarFeistelState istar_feistel_forward(IStarFeistelState st, uint64_t key) {
    IStarFeistelState next;
    uint64_t f = istar8_round_fn(st.right, key);
    next.left = st.right;
    next.right = istar8_compose(st.left, f);
    return next;
}

IStarFeistelState istar_feistel_inverse(IStarFeistelState st, uint64_t key) {
    IStarFeistelState prev;
    uint64_t f = istar8_round_fn(st.left, key);
    uint64_t f_inv = istar8_inv(f);
    prev.right = st.left;
    prev.left = istar8_compose(st.right, f_inv);
    return prev;
}

/* BarringtonCompiler recursive emitter */
static void barr_conjugate_range(BarringtonProgram *prog, uint32_t start, uint32_t end, uint8_t conj) {
    uint8_t conj_inv = ISTAR_INV[conj];
    for (uint32_t i = start; i < end; ++i) {
        prog->insts[i].g_false = ISTAR_MUL[ISTAR_MUL[conj][prog->insts[i].g_false]][conj_inv];
        prog->insts[i].g_true  = ISTAR_MUL[ISTAR_MUL[conj][prog->insts[i].g_true]][conj_inv];
    }
}

static bool barr_emit(const BarringtonNode *node, BarringtonProgram *prog) {
    if (!node) {
        return false;
    }
    switch (node->kind) {
        case BARR_VAR: {
            if (prog->length >= ISTAR_MAX_BARRINGTON_INSTS) {
                return false;
            }
            prog->insts[prog->length++] = (BarringtonInst){
                .var_idx = node->var_idx,
                .g_false = ISTAR_IDENTITY,
                .g_true  = g_barr_sigma
            };
            return true;
        }
        case BARR_NOT: {
            uint32_t start = prog->length;
            if (!barr_emit(node->left, prog)) {
                return false;
            }
            uint32_t end = prog->length;
            if (end == start) {
                return false;
            }
            /* Multiply final instruction's outputs on right by sigma^-1:
             * FALSE: e * sigma^-1 = sigma^-1; TRUE: sigma * sigma^-1 = e.
             * Then conjugate entire subprogram by g_barr_conj_si so sigma^-1 -> sigma. */
            uint8_t s_inv = ISTAR_INV[g_barr_sigma];
            prog->insts[end - 1u].g_false = ISTAR_MUL[prog->insts[end - 1u].g_false][s_inv];
            prog->insts[end - 1u].g_true  = ISTAR_MUL[prog->insts[end - 1u].g_true][s_inv];
            barr_conjugate_range(prog, start, end, g_barr_conj_si);
            return true;
        }
        case BARR_AND: {
            /* Emit A^(alpha) * B^(beta) * A^(alpha^-1) * B^(beta^-1) */
            uint32_t s1 = prog->length;
            if (!barr_emit(node->left, prog)) return false;
            uint32_t e1 = prog->length;
            barr_conjugate_range(prog, s1, e1, g_barr_conj_a);

            uint32_t s2 = prog->length;
            if (!barr_emit(node->right, prog)) return false;
            uint32_t e2 = prog->length;
            barr_conjugate_range(prog, s2, e2, g_barr_conj_b);

            uint32_t s3 = prog->length;
            if (!barr_emit(node->left, prog)) return false;
            uint32_t e3 = prog->length;
            barr_conjugate_range(prog, s3, e3, g_barr_conj_ai);

            uint32_t s4 = prog->length;
            if (!barr_emit(node->right, prog)) return false;
            uint32_t e4 = prog->length;
            barr_conjugate_range(prog, s4, e4, g_barr_conj_bi);
            return true;
        }
        case BARR_OR: {
            /* De Morgan: OR(A, B) = NOT(AND(NOT(A), NOT(B))) */
            BarringtonNode na = { BARR_NOT, 0, node->left, NULL };
            BarringtonNode nb = { BARR_NOT, 0, node->right, NULL };
            BarringtonNode and_ab = { BARR_AND, 0, &na, &nb };
            BarringtonNode or_root = { BARR_NOT, 0, &and_ab, NULL };
            return barr_emit(&or_root, prog);
        }
        default:
            return false;
    }
}

bool barrington_compile(const BarringtonNode *root, BarringtonProgram *out_prog) {
    if (!g_initialized) {
        istar_init();
    }
    if (!root || !out_prog || g_barr_sigma == 0u) {
        return false;
    }
    out_prog->length = 0;
    out_prog->sigma = g_barr_sigma;
    return barr_emit(root, out_prog);
}

uint8_t barrington_eval_group(const BarringtonProgram *prog, uint32_t input_mask) {
    uint8_t acc = ISTAR_IDENTITY;
    for (uint32_t i = 0; i < prog->length; ++i) {
        uint8_t bit = (uint8_t)((input_mask >> prog->insts[i].var_idx) & 1u);
        uint8_t g = bit ? prog->insts[i].g_true : prog->insts[i].g_false;
        acc = ISTAR_MUL[acc][g];
    }
    return acc;
}

bool barrington_eval_bool(const BarringtonProgram *prog, uint32_t input_mask) {
    return barrington_eval_group(prog, input_mask) == prog->sigma;
}

static bool barr_dyn_push(BarringtonDynProgram *prog, BarringtonInst inst) {
    if (prog->length == prog->capacity) {
        size_t new_cap = prog->capacity == 0 ? 256u : prog->capacity * 2u;
        if (new_cap < prog->capacity || new_cap > ((size_t)-1) / sizeof(BarringtonInst)) {
            return false;
        }
        BarringtonInst *next = (BarringtonInst *)realloc(prog->insts, new_cap * sizeof(BarringtonInst));
        if (!next) {
            return false;
        }
        prog->insts = next;
        prog->capacity = new_cap;
    }
    prog->insts[prog->length++] = inst;
    return true;
}

static void barr_dyn_conjugate_range(BarringtonDynProgram *prog, size_t start, size_t end, uint8_t h) {
    uint8_t h_inv = ISTAR_INV[h];
    for (size_t i = start; i < end; ++i) {
        prog->insts[i].g_false = ISTAR_MUL[ISTAR_MUL[h][prog->insts[i].g_false]][h_inv];
        prog->insts[i].g_true  = ISTAR_MUL[ISTAR_MUL[h][prog->insts[i].g_true]][h_inv];
    }
}

static bool barr_dyn_emit(const BarringtonNode *node, BarringtonDynProgram *prog) {
    if (!node) {
        return false;
    }
    switch (node->kind) {
        case BARR_VAR:
            return barr_dyn_push(prog, (BarringtonInst){
                .var_idx = node->var_idx,
                .g_false = ISTAR_IDENTITY,
                .g_true  = g_barr_sigma
            });
        case BARR_NOT: {
            size_t start = prog->length;
            if (!barr_dyn_emit(node->left, prog)) return false;
            size_t end = prog->length;
            if (end == start) return false;
            uint8_t s_inv = ISTAR_INV[g_barr_sigma];
            prog->insts[end - 1u].g_false = ISTAR_MUL[prog->insts[end - 1u].g_false][s_inv];
            prog->insts[end - 1u].g_true  = ISTAR_MUL[prog->insts[end - 1u].g_true][s_inv];
            barr_dyn_conjugate_range(prog, start, end, g_barr_conj_si);
            return true;
        }
        case BARR_AND: {
            size_t s1 = prog->length;
            if (!barr_dyn_emit(node->left, prog)) return false;
            barr_dyn_conjugate_range(prog, s1, prog->length, g_barr_conj_a);

            size_t s2 = prog->length;
            if (!barr_dyn_emit(node->right, prog)) return false;
            barr_dyn_conjugate_range(prog, s2, prog->length, g_barr_conj_b);

            size_t s3 = prog->length;
            if (!barr_dyn_emit(node->left, prog)) return false;
            barr_dyn_conjugate_range(prog, s3, prog->length, g_barr_conj_ai);

            size_t s4 = prog->length;
            if (!barr_dyn_emit(node->right, prog)) return false;
            barr_dyn_conjugate_range(prog, s4, prog->length, g_barr_conj_bi);
            return true;
        }
        case BARR_OR: {
            BarringtonNode na = { BARR_NOT, 0, node->left, NULL };
            BarringtonNode nb = { BARR_NOT, 0, node->right, NULL };
            BarringtonNode and_ab = { BARR_AND, 0, &na, &nb };
            BarringtonNode or_root = { BARR_NOT, 0, &and_ab, NULL };
            return barr_dyn_emit(&or_root, prog);
        }
        default:
            return false;
    }
}

bool barrington_compile_dynamic(const BarringtonNode *root, BarringtonDynProgram *out_prog) {
    if (!g_initialized) {
        istar_init();
    }
    if (!root || !out_prog || g_barr_sigma == 0u) {
        return false;
    }
    out_prog->insts = NULL;
    out_prog->length = 0;
    out_prog->capacity = 0;
    out_prog->sigma = g_barr_sigma;
    if (!barr_dyn_emit(root, out_prog)) {
        barrington_dyn_free(out_prog);
        return false;
    }
    return true;
}

uint8_t barrington_eval_group_dynamic(
    const BarringtonDynProgram *prog,
    const uint8_t *input_bits,
    size_t n_bits
) {
    uint8_t acc = ISTAR_IDENTITY;
    if (!prog || !input_bits) {
        return acc;
    }
    for (size_t i = 0; i < prog->length; ++i) {
        size_t v = prog->insts[i].var_idx;
        uint8_t bit = (v < n_bits) ? (uint8_t)(input_bits[v] & 1u) : 0u;
        uint8_t g = bit ? prog->insts[i].g_true : prog->insts[i].g_false;
        acc = ISTAR_MUL[acc][g];
    }
    return acc;
}

bool barrington_eval_bool_dynamic(
    const BarringtonDynProgram *prog,
    const uint8_t *input_bits,
    size_t n_bits
) {
    return prog && barrington_eval_group_dynamic(prog, input_bits, n_bits) == prog->sigma;
}

void barrington_dyn_free(BarringtonDynProgram *prog) {
    if (!prog) {
        return;
    }
    free(prog->insts);
    prog->insts = NULL;
    prog->length = 0;
    prog->capacity = 0;
}

uint64_t syscall_generator(uint8_t syscall_id) {
    if (!g_initialized) {
        istar_init();
    }
    return g_syscall_gens[syscall_id % ISTAR_MAX_SYSCALLS];
}

void syscall_monitor_init(SyscallHolonomyMonitor *mon, uint64_t expected_final) {
    if (!g_initialized) {
        istar_init();
    }
    mon->state = istar8_identity();
    mon->expected_final = expected_final;
    mon->trapped = false;
    mon->step_count = 0;
}

void syscall_monitor_step(SyscallHolonomyMonitor *mon, uint8_t syscall_id) {
    if (syscall_id >= ISTAR_MAX_SYSCALLS) {
        mon->trapped = true;
        return;
    }
    mon->state = istar8_compose(mon->state, g_syscall_gens[syscall_id]);
    ++mon->step_count;
}

bool syscall_monitor_finalize(SyscallHolonomyMonitor *mon) {
    if (mon->state != mon->expected_final) {
        mon->trapped = true;
    }
    return mon->trapped;
}

uint64_t syscall_trace_holonomy(const uint8_t *trace, size_t len) {
    if (!g_initialized) {
        istar_init();
    }
    uint64_t h = istar8_identity();
    for (size_t i = 0; i < len; ++i) {
        h = istar8_compose(h, g_syscall_gens[trace[i] % ISTAR_MAX_SYSCALLS]);
    }
    return h;
}
