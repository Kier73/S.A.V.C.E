#define _POSIX_C_SOURCE 200809L

#include "eg2_runtime.h"

#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Strictly zero floating-point types or instructions. */

struct eg2_ctx {
    int core_fd;
    int vocab_fd;
    eg2_core_header_t hdr;
    eg2_gelu_lut_entry_t geglu_lut[EG2_GEGLU_LUT_SIZE];
    int32_t *rope_sliding; /* [rope_max_pos * (head_dim_sliding/2) * 2] */
    int32_t *rope_full;    /* [rope_max_pos * (head_dim_full/2) * 2] */
    uint8_t *weights_sec;
    uint64_t weights_sec_size;
    eg2_weights_toc_t weights_toc;

    int has_vocab;
    eg2_noc006_header_t vocab_hdr;
    eg2_noc006_shard_desc_t *vocab_shards;
};

struct eg2_lora_overlay {
    int fd;
    int mounted;
    eg2_lora_header_t hdr;
    int32_t *a_mats[EG2_MAX_LORA_ADAPTERS];
    int32_t *b_mats[EG2_MAX_LORA_ADAPTERS];
    size_t a_bytes[EG2_MAX_LORA_ADAPTERS];
    size_t b_bytes[EG2_MAX_LORA_ADAPTERS];
};

static int pread_exact(int fd, void *buf, size_t count, off_t offset) {
    uint8_t *p = (uint8_t *)buf;
    size_t done = 0;
    while (done < count) {
        ssize_t r = pread(fd, p + done, count - done, offset + (off_t)done);
        if (r < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        if (r == 0) {
            return -1;
        }
        done += (size_t)r;
    }
    return 0;
}

static void secure_zero(void *ptr, size_t len) {
    volatile uint8_t *p = (volatile uint8_t *)ptr;
    for (size_t i = 0; i < len; ++i) {
        p[i] = 0;
    }
}

/* Exact 64-bit integer square root: returns floor(sqrt(n)) */
uint64_t eg2_isqrt64(uint64_t n) {
    uint64_t x = n;
    uint64_t c = 0;
    uint64_t d = (uint64_t)1ULL << 62;
    while (d > x) {
        d >>= 2;
    }
    while (d != 0) {
        if (x >= c + d) {
            x -= c + d;
            c = (c >> 1) + d;
        } else {
            c >>= 1;
        }
        d >>= 2;
    }
    return c;
}

/* 5-trits-per-byte unpack (base-3 encoding 0..242 -> {-1, 0, +1}^5) */
void eg2_unpack_5trits(uint8_t packed_byte, int8_t out_trits[5]) {
    uint32_t v = (uint32_t)packed_byte;
    if (v > 242U) {
        v = 121U; /* all zeros fallback */
    }
    for (uint32_t k = 0; k < 5U; ++k) {
        uint32_t rem = v % 3U;
        v /= 3U;
        out_trits[k] = (int8_t)((int32_t)rem - 1);
    }
}

/* Zero-multiply Add/Sub ternary GEMV with per-channel Q16 scales */
void eg2_ternary_gemv_q16(
    const uint8_t *packed_w,
    const int32_t *scales_q16,
    const int32_t *x_q16,
    int32_t *y_q16,
    uint32_t rows,
    uint32_t cols) {
    const uint32_t row_bytes = (cols + 4U) / 5U;
    for (uint32_t r = 0; r < rows; ++r) {
        const uint8_t *row_ptr = packed_w + (size_t)r * row_bytes;
        int64_t acc = 0;
        uint32_t c = 0;
        for (uint32_t b = 0; b < row_bytes; ++b) {
            int8_t trits[5];
            eg2_unpack_5trits(row_ptr[b], trits);
            for (uint32_t k = 0; k < 5U && c < cols; ++k, ++c) {
                int8_t t = trits[k];
                if (t > 0) {
                    acc += (int64_t)x_q16[c];
                } else if (t < 0) {
                    acc -= (int64_t)x_q16[c];
                }
            }
        }
        int64_t scaled = (acc * (int64_t)scales_q16[r]) >> 16;
        if (scaled > 0x7FFFFFFFLL) {
            scaled = 0x7FFFFFFFLL;
        } else if (scaled < -0x7FFFFFFFLL) {
            scaled = -0x7FFFFFFFLL;
        }
        y_q16[r] = (int32_t)scaled;
    }
}

/* Exact int64_t isqrt64 CenteredRMSNorm: y = (x / rms) * (1 + gamma) */
void eg2_centered_rms_norm_q16(
    const int32_t *x_q16,
    const int32_t *gamma_q16,
    int32_t *y_q16,
    uint32_t dim,
    uint64_t eps_q32) {
    if (dim == 0) {
        return;
    }
    uint64_t sum_sq = 0;
    for (uint32_t i = 0; i < dim; ++i) {
        int64_t v = (int64_t)x_q16[i];
        sum_sq += (uint64_t)(v * v);
    }
    uint64_t mean_sq = (sum_sq / (uint64_t)dim) + eps_q32;
    uint64_t rms_q16 = eg2_isqrt64(mean_sq);
    if (rms_q16 == 0) {
        rms_q16 = 1;
    }
    for (uint32_t i = 0; i < dim; ++i) {
        int64_t normed = ((int64_t)x_q16[i] << 16) / (int64_t)rms_q16;
        int64_t scale_q16 = (int64_t)EG2_Q16_ONE + (gamma_q16 ? (int64_t)gamma_q16[i] : 0LL);
        int64_t out_v = (normed * scale_q16) >> 16;
        if (out_v > 0x7FFFFFFFLL) {
            out_v = 0x7FFFFFFFLL;
        } else if (out_v < -0x7FFFFFFFLL) {
            out_v = -0x7FFFFFFFLL;
        }
        y_q16[i] = (int32_t)out_v;
    }
}

void eg2_l2_normalize_q16(
    const int32_t *x_q16,
    int32_t *y_q16,
    uint32_t dim) {
    if (dim == 0) {
        return;
    }
    uint64_t sum_sq = 0;
    for (uint32_t i = 0; i < dim; ++i) {
        int64_t v = (int64_t)x_q16[i];
        sum_sq += (uint64_t)(v * v);
    }
    uint64_t norm_q16 = eg2_isqrt64(sum_sq + 1ULL);
    if (norm_q16 == 0) {
        norm_q16 = 1;
    }
    for (uint32_t i = 0; i < dim; ++i) {
        int64_t out_v = ((int64_t)x_q16[i] << 16) / (int64_t)norm_q16;
        if (out_v > 0x7FFFFFFFLL) {
            out_v = 0x7FFFFFFFLL;
        } else if (out_v < -0x7FFFFFFFLL) {
            out_v = -0x7FFFFFFFLL;
        }
        y_q16[i] = (int32_t)out_v;
    }
}

/* Theorem C 256-entry piecewise-linear Q16 GeGLU LUT */
int32_t eg2_gelu_lut_q16(const eg2_ctx_t *ctx, int32_t x_q16) {
    if (x_q16 <= -524288) {
        return 0;
    }
    if (x_q16 >= 524288) {
        return x_q16;
    }
    uint32_t u = (uint32_t)(x_q16 + 524288);
    uint32_t idx = u >> 12;
    if (idx >= EG2_GEGLU_LUT_SIZE) {
        idx = EG2_GEGLU_LUT_SIZE - 1U;
    }
    uint32_t frac = u & 4095U;
    const eg2_gelu_lut_entry_t *e = &ctx->geglu_lut[idx];
    int64_t interp = ((int64_t)e->dy_q16 * (int64_t)frac) >> 12;
    return (int32_t)((int64_t)e->y0_q16 + interp);
}

void eg2_geglu_q16(
    const eg2_ctx_t *ctx,
    const int32_t *gate_q16,
    const int32_t *up_q16,
    int32_t *out_q16,
    uint32_t dim) {
    for (uint32_t i = 0; i < dim; ++i) {
        int32_t g = eg2_gelu_lut_q16(ctx, gate_q16[i]);
        out_q16[i] = (int32_t)(((int64_t)g * (int64_t)up_q16[i]) >> 16);
    }
}

/* Dual-frequency Q16 RoPE (theta=10000 sliding, theta=1000000 full) */
void eg2_rope_apply_q16(
    const eg2_ctx_t *ctx,
    int32_t *vec_q16,
    uint32_t head_dim,
    uint32_t pos,
    int is_full_attn) {
    const int32_t *table = is_full_attn ? ctx->rope_full : ctx->rope_sliding;
    uint32_t expected_dim = is_full_attn ? ctx->hdr.head_dim_full : ctx->hdr.head_dim_sliding;
    if (!table || head_dim != expected_dim || ctx->hdr.rope_max_pos == 0) {
        return;
    }
    uint32_t p = pos % ctx->hdr.rope_max_pos;
    uint32_t half = head_dim / 2U;
    const int32_t *row = table + (size_t)p * (size_t)half * 2U;
    for (uint32_t i = 0; i < half; ++i) {
        int64_t c = (int64_t)row[i * 2U + 0U];
        int64_t s = (int64_t)row[i * 2U + 1U];
        int64_t x0 = (int64_t)vec_q16[i];
        int64_t x1 = (int64_t)vec_q16[i + half];
        vec_q16[i]        = (int32_t)((x0 * c - x1 * s) >> 16);
        vec_q16[i + half] = (int32_t)((x0 * s + x1 * c) >> 16);
    }
}

/* Pure-integer 2^f in Q16 for f in [0, 65535] (exact 4th-order Horner polynomial) */
static int64_t exp2_frac_q16(uint32_t f_q16) {
    /* Coefficients of 2^x = 1 + c1*x + c2*x^2 + c3*x^3 + c4*x^4 in Q16 */
    int64_t f = (int64_t)f_q16;
    int64_t p = 728LL;
    p = 3638LL + ((p * f) >> 16);
    p = 15743LL + ((p * f) >> 16);
    p = 45426LL + ((p * f) >> 16);
    p = 65536LL + ((p * f) >> 16);
    return p;
}

/* Associative & commutative integer (m, l, o) Online-Softmax monoid over dyadic Z[1/2] */
void eg2_monoid_init(eg2_monoid_t *st, uint32_t dim) {
    st->m_max = -2147483647;
    st->m_base = 2147483647;
    st->dim = (dim <= EG2_MAX_MONOID_DIM) ? dim : EG2_MAX_MONOID_DIM;
    st->l = 0;
    for (uint32_t d = 0; d < st->dim; ++d) {
        st->o[d] = 0;
    }
}

void eg2_monoid_from_token(
    eg2_monoid_t *st,
    int32_t logit_q16,
    const int32_t *val_q16,
    uint32_t dim) {
    /* log2(e) in Q16 = round(1.4426950408889634 * 65536) = 94548 */
    const int64_t LOG2E_Q16 = 94548LL;
    int64_t s_log2 = ((int64_t)logit_q16 * LOG2E_Q16) >> 16;
    int32_t k = (int32_t)(s_log2 >> 16);
    uint32_t f = (uint32_t)(s_log2 & 0xFFFFLL);

    if (k < -24) {
        k = -24;
        f = 0;
    } else if (k > 24) {
        k = 24;
        f = 65535U;
    }

    int64_t w_q16 = exp2_frac_q16(f);
    st->m_max = k;
    st->m_base = k;
    st->dim = (dim <= EG2_MAX_MONOID_DIM) ? dim : EG2_MAX_MONOID_DIM;
    st->l = (eg2_i128_t)w_q16;
    for (uint32_t d = 0; d < st->dim; ++d) {
        st->o[d] = (eg2_i128_t)w_q16 * (eg2_i128_t)val_q16[d];
    }
}

void eg2_monoid_merge(
    const eg2_monoid_t *a,
    const eg2_monoid_t *b,
    eg2_monoid_t *out) {
    if (a->l == 0) {
        *out = *b;
        return;
    }
    if (b->l == 0) {
        *out = *a;
        return;
    }
    eg2_monoid_t res;
    res.dim = a->dim;
    res.m_max = (a->m_max >= b->m_max) ? a->m_max : b->m_max;
    res.m_base = (a->m_base <= b->m_base) ? a->m_base : b->m_base;

    uint32_t shift_a = (uint32_t)(a->m_base - res.m_base);
    uint32_t shift_b = (uint32_t)(b->m_base - res.m_base);

    res.l = (a->l << shift_a) + (b->l << shift_b);
    for (uint32_t d = 0; d < res.dim; ++d) {
        res.o[d] = (a->o[d] << shift_a) + (b->o[d] << shift_b);
    }
    *out = res;
}

void eg2_monoid_finalize(const eg2_monoid_t *st, int32_t *out_q16) {
    if (st->l == 0) {
        for (uint32_t d = 0; d < st->dim; ++d) {
            out_q16[d] = 0;
        }
        return;
    }
    for (uint32_t d = 0; d < st->dim; ++d) {
        eg2_i128_t q = st->o[d] / st->l;
        out_q16[d] = (int32_t)q;
    }
}

int eg2_monoid_fold_permuted(
    const int32_t *logits_q16,
    const int32_t *vals_q16,
    uint32_t num_tokens,
    uint32_t dim,
    const uint32_t *perm,
    uint32_t shard_size,
    int32_t *out_q16) {
    if (num_tokens == 0 || dim == 0 || dim > EG2_MAX_MONOID_DIM || shard_size == 0) {
        return -1;
    }
    eg2_monoid_t global_acc;
    eg2_monoid_init(&global_acc, dim);

    for (uint32_t start = 0; start < num_tokens; start += shard_size) {
        eg2_monoid_t shard_acc;
        eg2_monoid_init(&shard_acc, dim);
        uint32_t end = start + shard_size;
        if (end > num_tokens) {
            end = num_tokens;
        }
        for (uint32_t i = start; i < end; ++i) {
            uint32_t tok = perm ? perm[i] : i;
            eg2_monoid_t single;
            eg2_monoid_from_token(&single, logits_q16[tok], vals_q16 + (size_t)tok * dim, dim);
            eg2_monoid_merge(&shard_acc, &single, &shard_acc);
        }
        eg2_monoid_merge(&global_acc, &shard_acc, &global_acc);
    }

    eg2_monoid_finalize(&global_acc, out_q16);
    return 0;
}

static const eg2_tensor_desc_t *find_tensor(const eg2_ctx_t *ctx, const char *name) {
    for (uint32_t i = 0; i < ctx->weights_toc.num_tensors && i < EG2_MAX_TENSORS; ++i) {
        if (strncmp(ctx->weights_toc.tensors[i].name, name, 32) == 0) {
            return &ctx->weights_toc.tensors[i];
        }
    }
    return NULL;
}

eg2_ctx_t *eg2_open(const char *core_path, const char *vocab_path) {
    if (!core_path) {
        return NULL;
    }
    eg2_ctx_t *ctx = (eg2_ctx_t *)calloc(1, sizeof(eg2_ctx_t));
    if (!ctx) {
        return NULL;
    }
    ctx->core_fd = -1;
    ctx->vocab_fd = -1;

    ctx->core_fd = open(core_path, O_RDONLY);
    if (ctx->core_fd < 0) {
        eg2_close(ctx);
        return NULL;
    }

    if (pread_exact(ctx->core_fd, &ctx->hdr, sizeof(eg2_core_header_t), 0) != 0) {
        eg2_close(ctx);
        return NULL;
    }
    if (memcmp(ctx->hdr.magic, "EG2X", 4) != 0 ||
        ctx->hdr.version != 1U ||
        ctx->hdr.page_size != EG2_PAGE_SIZE ||
        ctx->hdr.num_sections < 4U) {
        eg2_close(ctx);
        return NULL;
    }

    /* Section 0: GeGLU LUT */
    if (pread_exact(ctx->core_fd, ctx->geglu_lut, sizeof(ctx->geglu_lut),
                    (off_t)ctx->hdr.sections[0].offset) != 0) {
        eg2_close(ctx);
        return NULL;
    }

    /* Section 1: RoPE Sliding */
    size_t rope_s_bytes = (size_t)ctx->hdr.rope_max_pos * (ctx->hdr.head_dim_sliding / 2U) * 2U * sizeof(int32_t);
    ctx->rope_sliding = (int32_t *)malloc(rope_s_bytes);
    if (!ctx->rope_sliding ||
        pread_exact(ctx->core_fd, ctx->rope_sliding, rope_s_bytes,
                    (off_t)ctx->hdr.sections[1].offset) != 0) {
        eg2_close(ctx);
        return NULL;
    }

    /* Section 2: RoPE Full */
    size_t rope_f_bytes = (size_t)ctx->hdr.rope_max_pos * (ctx->hdr.head_dim_full / 2U) * 2U * sizeof(int32_t);
    ctx->rope_full = (int32_t *)malloc(rope_f_bytes);
    if (!ctx->rope_full ||
        pread_exact(ctx->core_fd, ctx->rope_full, rope_f_bytes,
                    (off_t)ctx->hdr.sections[2].offset) != 0) {
        eg2_close(ctx);
        return NULL;
    }

    /* Section 3: Ternary Weights + Norms */
    ctx->weights_sec_size = ctx->hdr.sections[3].size;
    ctx->weights_sec = (uint8_t *)malloc((size_t)ctx->weights_sec_size);
    if (!ctx->weights_sec ||
        pread_exact(ctx->core_fd, ctx->weights_sec, (size_t)ctx->weights_sec_size,
                    (off_t)ctx->hdr.sections[3].offset) != 0) {
        eg2_close(ctx);
        return NULL;
    }
    memcpy(&ctx->weights_toc, ctx->weights_sec, sizeof(eg2_weights_toc_t));

    /* Optional NOC-006 vocab index */
    if (vocab_path) {
        ctx->vocab_fd = open(vocab_path, O_RDONLY);
        if (ctx->vocab_fd < 0) {
            eg2_close(ctx);
            return NULL;
        }
        if (pread_exact(ctx->vocab_fd, &ctx->vocab_hdr, sizeof(eg2_noc006_header_t), 0) != 0 ||
            memcmp(ctx->vocab_hdr.magic, "NOC6", 4) != 0) {
            eg2_close(ctx);
            return NULL;
        }
        size_t dir_bytes = (size_t)ctx->vocab_hdr.num_shards * sizeof(eg2_noc006_shard_desc_t);
        ctx->vocab_shards = (eg2_noc006_shard_desc_t *)malloc(dir_bytes);
        if (!ctx->vocab_shards ||
            pread_exact(ctx->vocab_fd, ctx->vocab_shards, dir_bytes,
                        (off_t)sizeof(eg2_noc006_header_t)) != 0) {
            eg2_close(ctx);
            return NULL;
        }
        ctx->has_vocab = 1;
    }

    return ctx;
}

void eg2_close(eg2_ctx_t *ctx) {
    if (!ctx) {
        return;
    }
    free(ctx->rope_sliding);
    free(ctx->rope_full);
    free(ctx->weights_sec);
    free(ctx->vocab_shards);
    if (ctx->core_fd >= 0) {
        close(ctx->core_fd);
    }
    if (ctx->vocab_fd >= 0) {
        close(ctx->vocab_fd);
    }
    free(ctx);
}

int eg2_vocab_lookup_q16(
    const eg2_ctx_t *ctx,
    uint32_t token_id,
    int32_t *out_q16) {
    if (!ctx || !ctx->has_vocab || !out_q16 || token_id >= ctx->vocab_hdr.vocab_size) {
        return -1;
    }
    uint32_t sid = token_id / ctx->vocab_hdr.tokens_per_shard;
    uint32_t local_idx = token_id % ctx->vocab_hdr.tokens_per_shard;
    if (sid >= ctx->vocab_hdr.num_shards || !ctx->vocab_shards[sid].is_materialized) {
        return -2;
    }
    const eg2_noc006_shard_desc_t *sd = &ctx->vocab_shards[sid];
    uint32_t rbytes = ctx->vocab_hdr.packed_row_bytes;
    uint32_t d_model = ctx->vocab_hdr.d_model;

    uint8_t packed_row[128];
    if (rbytes > sizeof(packed_row)) {
        return -3;
    }
    off_t row_off = (off_t)(sd->file_offset + (uint64_t)local_idx * (uint64_t)rbytes);
    off_t scale_off = (off_t)(sd->file_offset +
                              (uint64_t)sd->token_count * (uint64_t)rbytes +
                              (uint64_t)local_idx * sizeof(int32_t));
    int32_t scale_q16 = 0;
    if (pread_exact(ctx->vocab_fd, packed_row, rbytes, row_off) != 0 ||
        pread_exact(ctx->vocab_fd, &scale_q16, sizeof(int32_t), scale_off) != 0) {
        return -4;
    }

    uint32_t c = 0;
    for (uint32_t b = 0; b < rbytes; ++b) {
        int8_t trits[5];
        eg2_unpack_5trits(packed_row[b], trits);
        for (uint32_t k = 0; k < 5U && c < d_model; ++k, ++c) {
            if (trits[k] > 0) {
                out_q16[c] = scale_q16;
            } else if (trits[k] < 0) {
                out_q16[c] = -scale_q16;
            } else {
                out_q16[c] = 0;
            }
        }
    }
    return 0;
}

static int run_named_gemv(
    const eg2_ctx_t *ctx,
    const char *name,
    const int32_t *x_q16,
    int32_t *y_q16) {
    const eg2_tensor_desc_t *td = find_tensor(ctx, name);
    if (!td) {
        return -1;
    }
    const uint8_t *pw = ctx->weights_sec + td->packed_off;
    const int32_t *sc = (const int32_t *)(ctx->weights_sec + td->scales_off);
    eg2_ternary_gemv_q16(pw, sc, x_q16, y_q16, td->rows, td->cols);
    return 0;
}

int eg2_forward_embed_mrl(
    const eg2_ctx_t *ctx,
    const uint32_t *token_ids,
    uint32_t seq_len,
    uint32_t mrl_dim,
    int32_t *out_emb_q16) {
    if (!ctx || !token_ids || seq_len == 0 || seq_len > 64U || !out_emb_q16) {
        return -1;
    }
    if (mrl_dim != 128U && mrl_dim != 256U && mrl_dim != 512U && mrl_dim != 768U) {
        return -2;
    }
    const uint32_t d_model = ctx->hdr.d_model; /* 512 */
    const uint32_t d_inter = ctx->hdr.d_inter; /* 2048 */
    const uint32_t d_emb = ctx->hdr.d_emb;     /* 768 */
    const uint64_t eps_q32 = 4295ULL;          /* ~1e-6 in Q32 */

    const int32_t *gamma_attn = (const int32_t *)(ctx->weights_sec + ctx->weights_toc.norm_attn_off);
    const int32_t *gamma_ffn  = (const int32_t *)(ctx->weights_sec + ctx->weights_toc.norm_ffn_off);

    int32_t *h_seq = (int32_t *)calloc((size_t)seq_len * d_model, sizeof(int32_t));
    int32_t *q_seq = (int32_t *)calloc((size_t)seq_len * d_model, sizeof(int32_t));
    int32_t *k_seq = (int32_t *)calloc((size_t)seq_len * d_model, sizeof(int32_t));
    int32_t *v_seq = (int32_t *)calloc((size_t)seq_len * d_model, sizeof(int32_t));
    int32_t *norm_buf = (int32_t *)calloc(d_model, sizeof(int32_t));
    int32_t *attn_out = (int32_t *)calloc(d_model, sizeof(int32_t));
    int32_t *proj_out = (int32_t *)calloc(d_model, sizeof(int32_t));
    int32_t *gate_buf = (int32_t *)calloc(d_inter, sizeof(int32_t));
    int32_t *up_buf   = (int32_t *)calloc(d_inter, sizeof(int32_t));
    int32_t *ffn_mid  = (int32_t *)calloc(d_inter, sizeof(int32_t));
    int32_t *pooled   = (int32_t *)calloc(d_model, sizeof(int32_t));
    int32_t *emb_768  = (int32_t *)calloc(d_emb, sizeof(int32_t));

    if (!h_seq || !q_seq || !k_seq || !v_seq || !norm_buf || !attn_out ||
        !proj_out || !gate_buf || !up_buf || !ffn_mid || !pooled || !emb_768) {
        goto fail;
    }

    /* 1. Cold-shard NOC-006 vocab pread + Q/K/V projections + Dual-frequency RoPE */
    for (uint32_t t = 0; t < seq_len; ++t) {
        int32_t *ht = h_seq + (size_t)t * d_model;
        if (eg2_vocab_lookup_q16(ctx, token_ids[t], ht) != 0) {
            goto fail;
        }
        eg2_centered_rms_norm_q16(ht, gamma_attn, norm_buf, d_model, eps_q32);
        if (run_named_gemv(ctx, "w_q", norm_buf, q_seq + (size_t)t * d_model) != 0 ||
            run_named_gemv(ctx, "w_k", norm_buf, k_seq + (size_t)t * d_model) != 0 ||
            run_named_gemv(ctx, "w_v", norm_buf, v_seq + (size_t)t * d_model) != 0) {
            goto fail;
        }
        /* Apply sliding RoPE (theta=10000, head_dim=256) to first half and full RoPE (theta=1000000, head_dim=512) */
        eg2_rope_apply_q16(ctx, q_seq + (size_t)t * d_model, ctx->hdr.head_dim_sliding, t, 0);
        eg2_rope_apply_q16(ctx, k_seq + (size_t)t * d_model, ctx->hdr.head_dim_sliding, t, 0);
        eg2_rope_apply_q16(ctx, q_seq + (size_t)t * d_model, ctx->hdr.head_dim_full, t, 1);
        eg2_rope_apply_q16(ctx, k_seq + (size_t)t * d_model, ctx->hdr.head_dim_full, t, 1);
    }

    /* 2. Associative integer (m, l, o) Online-Softmax bidirectional attention + O proj + FFN GeGLU */
    const uint64_t inv_sqrt_d_q16 = (uint64_t)EG2_Q16_ONE / eg2_isqrt64((uint64_t)d_model);
    for (uint32_t t = 0; t < seq_len; ++t) {
        int32_t logits[64];
        const int32_t *qt = q_seq + (size_t)t * d_model;
        for (uint32_t s = 0; s < seq_len; ++s) {
            const int32_t *ks = k_seq + (size_t)s * d_model;
            int64_t dot = 0;
            for (uint32_t i = 0; i < d_model; ++i) {
                dot += ((int64_t)qt[i] * (int64_t)ks[i]) >> 16;
            }
            logits[s] = (int32_t)((dot * (int64_t)inv_sqrt_d_q16) >> 16);
        }
        if (eg2_monoid_fold_permuted(logits, v_seq, seq_len, d_model, NULL, 2U, attn_out) != 0) {
            goto fail;
        }
        if (run_named_gemv(ctx, "w_o", attn_out, proj_out) != 0) {
            goto fail;
        }
        int32_t *ht = h_seq + (size_t)t * d_model;
        for (uint32_t i = 0; i < d_model; ++i) {
            ht[i] = (int32_t)((int64_t)ht[i] + (int64_t)proj_out[i]);
        }

        /* FFN block with Theorem C GeGLU LUT */
        eg2_centered_rms_norm_q16(ht, gamma_ffn, norm_buf, d_model, eps_q32);
        if (run_named_gemv(ctx, "w_gate", norm_buf, gate_buf) != 0 ||
            run_named_gemv(ctx, "w_up", norm_buf, up_buf) != 0) {
            goto fail;
        }
        eg2_geglu_q16(ctx, gate_buf, up_buf, ffn_mid, d_inter);
        if (run_named_gemv(ctx, "w_down", ffn_mid, proj_out) != 0) {
            goto fail;
        }
        for (uint32_t i = 0; i < d_model; ++i) {
            ht[i] = (int32_t)((int64_t)ht[i] + (int64_t)proj_out[i]);
        }
    }

    /* 3. Mean pooling */
    for (uint32_t i = 0; i < d_model; ++i) {
        int64_t acc = 0;
        for (uint32_t t = 0; t < seq_len; ++t) {
            acc += (int64_t)h_seq[(size_t)t * d_model + i];
        }
        pooled[i] = (int32_t)(acc / (int64_t)seq_len);
    }

    /* 4. Theorem D+ absorbed projection: RMSNorm without gamma (gamma absorbed in w_proj_tilde) */
    eg2_centered_rms_norm_q16(pooled, NULL, norm_buf, d_model, eps_q32);
    if (run_named_gemv(ctx, "w_proj_tilde", norm_buf, emb_768) != 0) {
        goto fail;
    }

    /* 5. Matryoshka 128/256/512/768 slicing + exact integer L2 normalization */
    eg2_l2_normalize_q16(emb_768, out_emb_q16, mrl_dim);

    free(h_seq); free(q_seq); free(k_seq); free(v_seq);
    free(norm_buf); free(attn_out); free(proj_out);
    free(gate_buf); free(up_buf); free(ffn_mid);
    free(pooled); free(emb_768);
    return 0;

fail:
    free(h_seq); free(q_seq); free(k_seq); free(v_seq);
    free(norm_buf); free(attn_out); free(proj_out);
    free(gate_buf); free(up_buf); free(ffn_mid);
    free(pooled); free(emb_768);
    return -3;
}

/* Integer LoRA CoW overlay */
eg2_lora_overlay_t *eg2_lora_mount(const char *delta_path) {
    if (!delta_path) {
        return NULL;
    }
    eg2_lora_overlay_t *ov = (eg2_lora_overlay_t *)calloc(1, sizeof(eg2_lora_overlay_t));
    if (!ov) {
        return NULL;
    }
    ov->fd = open(delta_path, O_RDONLY);
    if (ov->fd < 0) {
        free(ov);
        return NULL;
    }
    if (pread_exact(ov->fd, &ov->hdr, sizeof(eg2_lora_header_t), 0) != 0 ||
        memcmp(ov->hdr.magic, "LCOW", 4) != 0 ||
        ov->hdr.num_adapters > EG2_MAX_LORA_ADAPTERS) {
        eg2_lora_unmount(ov);
        return NULL;
    }
    for (uint32_t i = 0; i < ov->hdr.num_adapters; ++i) {
        const eg2_lora_desc_t *d = &ov->hdr.adapters[i];
        size_t ab = (size_t)d->rank * (size_t)d->in_dim * sizeof(int32_t);
        size_t bb = (size_t)d->out_dim * (size_t)d->rank * sizeof(int32_t);
        ov->a_mats[i] = (int32_t *)malloc(ab);
        ov->b_mats[i] = (int32_t *)malloc(bb);
        ov->a_bytes[i] = ab;
        ov->b_bytes[i] = bb;
        if (!ov->a_mats[i] || !ov->b_mats[i] ||
            pread_exact(ov->fd, ov->a_mats[i], ab, (off_t)d->a_offset) != 0 ||
            pread_exact(ov->fd, ov->b_mats[i], bb, (off_t)d->b_offset) != 0) {
            eg2_lora_unmount(ov);
            return NULL;
        }
    }
    ov->mounted = 1;
    return ov;
}

uint32_t eg2_lora_adapter_count(const eg2_lora_overlay_t *ov) {
    return (ov && ov->mounted) ? ov->hdr.num_adapters : 0U;
}

int eg2_lora_get_adapter_dims(
    const eg2_lora_overlay_t *ov,
    uint32_t adapter_idx,
    uint32_t *rank,
    uint32_t *in_dim,
    uint32_t *out_dim,
    int32_t *alpha_q16) {
    if (!ov || !ov->mounted || adapter_idx >= ov->hdr.num_adapters) {
        return -1;
    }
    const eg2_lora_desc_t *d = &ov->hdr.adapters[adapter_idx];
    if (rank) *rank = d->rank;
    if (in_dim) *in_dim = d->in_dim;
    if (out_dim) *out_dim = d->out_dim;
    if (alpha_q16) *alpha_q16 = d->alpha_q16;
    return 0;
}

int eg2_lora_apply_residual_q16(
    const eg2_lora_overlay_t *ov,
    uint32_t adapter_idx,
    const int32_t *x_q16,
    const int32_t *base_y_q16,
    int32_t *y_q16) {
    if (!ov || !ov->mounted || adapter_idx >= ov->hdr.num_adapters || !x_q16 || !y_q16) {
        return -1;
    }
    const eg2_lora_desc_t *d = &ov->hdr.adapters[adapter_idx];
    const int32_t *A = ov->a_mats[adapter_idx];
    const int32_t *B = ov->b_mats[adapter_idx];

    int32_t h[64];
    if (d->rank > 64U) {
        return -2;
    }
    /* h = A(x) in Q16 */
    for (uint32_t r = 0; r < d->rank; ++r) {
        int64_t acc = 0;
        const int32_t *a_row = A + (size_t)r * d->in_dim;
        for (uint32_t j = 0; j < d->in_dim; ++j) {
            acc += ((int64_t)a_row[j] * (int64_t)x_q16[j]) >> 16;
        }
        h[r] = (int32_t)acc;
    }
    /* y = base + ((alpha_q16 * B(h)) >> 16) */
    for (uint32_t i = 0; i < d->out_dim; ++i) {
        int64_t acc = 0;
        const int32_t *b_row = B + (size_t)i * d->rank;
        for (uint32_t r = 0; r < d->rank; ++r) {
            acc += ((int64_t)b_row[r] * (int64_t)h[r]) >> 16;
        }
        int64_t delta = ((int64_t)d->alpha_q16 * acc) >> 16;
        int64_t base_v = base_y_q16 ? (int64_t)base_y_q16[i] : ((i < d->in_dim) ? (int64_t)x_q16[i] : 0LL);
        y_q16[i] = (int32_t)(base_v + delta);
    }
    return 0;
}

void eg2_lora_unmount(eg2_lora_overlay_t *ov) {
    if (!ov) {
        return;
    }
    for (uint32_t i = 0; i < EG2_MAX_LORA_ADAPTERS; ++i) {
        if (ov->a_mats[i]) {
            secure_zero(ov->a_mats[i], ov->a_bytes[i]);
            free(ov->a_mats[i]);
            ov->a_mats[i] = NULL;
        }
        if (ov->b_mats[i]) {
            secure_zero(ov->b_mats[i], ov->b_bytes[i]);
            free(ov->b_mats[i]);
            ov->b_mats[i] = NULL;
        }
    }
    if (ov->fd >= 0) {
        close(ov->fd);
        ov->fd = -1;
    }
    ov->mounted = 0;
    secure_zero(&ov->hdr, sizeof(ov->hdr));
    free(ov);
}
