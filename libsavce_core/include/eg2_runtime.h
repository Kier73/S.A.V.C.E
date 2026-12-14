#ifndef EG2_RUNTIME_H
#define EG2_RUNTIME_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define EG2_PAGE_SIZE 4096U
#define EG2_Q16_ONE 65536
#define EG2_MAX_SECTIONS 8U
#define EG2_MAX_TENSORS 16U
#define EG2_MAX_LORA_ADAPTERS 8U
#define EG2_MAX_MONOID_DIM 512U
#define EG2_GEGLU_LUT_SIZE 256U

/* Strictly zero floating-point types anywhere in this header or implementation. */

typedef struct __attribute__((packed)) {
    uint32_t id;
    uint32_t flags;
    uint64_t offset;
    uint64_t size;
    uint8_t sha256[32];
} eg2_section_desc_t;

typedef struct __attribute__((packed)) {
    char magic[4];
    uint32_t version;
    uint32_t page_size;
    uint32_t d_model;
    uint32_t d_inter;
    uint32_t d_emb;
    uint32_t num_layers;
    uint32_t num_heads;
    uint32_t num_kv_heads_sliding;
    uint32_t head_dim_sliding;
    uint32_t num_kv_heads_full;
    uint32_t head_dim_full;
    uint32_t sliding_window;
    uint32_t vocab_size;
    uint32_t layer_full_mask;
    uint32_t mrl_dims[4];
    uint32_t rope_max_pos;
    uint32_t num_sections;
    uint8_t manifest_sha256[32];
    eg2_section_desc_t sections[EG2_MAX_SECTIONS];
} eg2_core_header_t;

typedef struct __attribute__((packed)) {
    int32_t y0_q16;
    int32_t dy_q16;
} eg2_gelu_lut_entry_t;

typedef struct __attribute__((packed)) {
    char name[32];
    uint32_t rows;
    uint32_t cols;
    uint32_t packed_row_bytes;
    uint32_t flags;
    uint64_t packed_off;
    uint64_t scales_off;
} eg2_tensor_desc_t;

typedef struct __attribute__((packed)) {
    uint32_t num_tensors;
    uint32_t norm_attn_off;
    uint32_t norm_ffn_off;
    uint32_t norm_final_off;
    eg2_tensor_desc_t tensors[EG2_MAX_TENSORS];
} eg2_weights_toc_t;

typedef struct __attribute__((packed)) {
    uint32_t shard_id;
    uint32_t token_start;
    uint32_t token_count;
    uint64_t file_offset;
    uint64_t byte_size;
    uint32_t is_materialized;
    uint8_t sha256[32];
} eg2_noc006_shard_desc_t;

typedef struct __attribute__((packed)) {
    char magic[4];
    uint32_t version;
    uint32_t page_size;
    uint32_t vocab_size;
    uint32_t d_model;
    uint32_t tokens_per_shard;
    uint32_t num_shards;
    uint32_t packed_row_bytes;
    uint8_t index_sha256[32];
} eg2_noc006_header_t;

typedef struct __attribute__((packed)) {
    char name[32];
    uint32_t rank;
    uint32_t in_dim;
    uint32_t out_dim;
    int32_t alpha_q16;
    uint64_t a_offset;
    uint64_t b_offset;
    uint8_t source_sha256[32];
} eg2_lora_desc_t;

typedef struct __attribute__((packed)) {
    char magic[4];
    uint32_t version;
    uint32_t page_size;
    uint32_t num_adapters;
    uint8_t payload_sha256[32];
    eg2_lora_desc_t adapters[EG2_MAX_LORA_ADAPTERS];
} eg2_lora_header_t;

__extension__ typedef __int128 eg2_i128_t;

typedef struct {
    int32_t m_max;
    int32_t m_base;
    uint32_t dim;
    eg2_i128_t l;
    eg2_i128_t o[EG2_MAX_MONOID_DIM];
} eg2_monoid_t;

typedef struct eg2_ctx eg2_ctx_t;
typedef struct eg2_lora_overlay eg2_lora_overlay_t;

/* Lifecycle (strictly O_RDONLY + pread) */
eg2_ctx_t *eg2_open(const char *core_path, const char *vocab_path);
void eg2_close(eg2_ctx_t *ctx);

/* Core zero-float integer kernels */
void eg2_unpack_5trits(uint8_t packed_byte, int8_t out_trits[5]);
uint64_t eg2_isqrt64(uint64_t n);

void eg2_ternary_gemv_q16(
    const uint8_t *packed_w,
    const int32_t *scales_q16,
    const int32_t *x_q16,
    int32_t *y_q16,
    uint32_t rows,
    uint32_t cols);

void eg2_centered_rms_norm_q16(
    const int32_t *x_q16,
    const int32_t *gamma_q16,
    int32_t *y_q16,
    uint32_t dim,
    uint64_t eps_q32);

void eg2_l2_normalize_q16(
    const int32_t *x_q16,
    int32_t *y_q16,
    uint32_t dim);

int32_t eg2_gelu_lut_q16(const eg2_ctx_t *ctx, int32_t x_q16);

void eg2_geglu_q16(
    const eg2_ctx_t *ctx,
    const int32_t *gate_q16,
    const int32_t *up_q16,
    int32_t *out_q16,
    uint32_t dim);

void eg2_rope_apply_q16(
    const eg2_ctx_t *ctx,
    int32_t *vec_q16,
    uint32_t head_dim,
    uint32_t pos,
    int is_full_attn);

/* Associative integer (m, l, o) Online-Softmax monoid */
void eg2_monoid_init(eg2_monoid_t *st, uint32_t dim);
void eg2_monoid_from_token(
    eg2_monoid_t *st,
    int32_t logit_q16,
    const int32_t *val_q16,
    uint32_t dim);
void eg2_monoid_merge(
    const eg2_monoid_t *a,
    const eg2_monoid_t *b,
    eg2_monoid_t *out);
void eg2_monoid_finalize(const eg2_monoid_t *st, int32_t *out_q16);
int eg2_monoid_fold_permuted(
    const int32_t *logits_q16,
    const int32_t *vals_q16,
    uint32_t num_tokens,
    uint32_t dim,
    const uint32_t *perm,
    uint32_t shard_size,
    int32_t *out_q16);

/* NOC-006 cold-shard vocab lookup via pread() */
int eg2_vocab_lookup_q16(
    const eg2_ctx_t *ctx,
    uint32_t token_id,
    int32_t *out_q16);

/* End-to-end forward embedding with Matryoshka 128/256/512/768 slicing */
int eg2_forward_embed_mrl(
    const eg2_ctx_t *ctx,
    const uint32_t *token_ids,
    uint32_t seq_len,
    uint32_t mrl_dim,
    int32_t *out_emb_q16);

/* Integer LoRA CoW overlay */
eg2_lora_overlay_t *eg2_lora_mount(const char *delta_path);
uint32_t eg2_lora_adapter_count(const eg2_lora_overlay_t *ov);
int eg2_lora_get_adapter_dims(
    const eg2_lora_overlay_t *ov,
    uint32_t adapter_idx,
    uint32_t *rank,
    uint32_t *in_dim,
    uint32_t *out_dim,
    int32_t *alpha_q16);
int eg2_lora_apply_residual_q16(
    const eg2_lora_overlay_t *ov,
    uint32_t adapter_idx,
    const int32_t *x_q16,
    const int32_t *base_y_q16,
    int32_t *y_q16);
void eg2_lora_unmount(eg2_lora_overlay_t *ov);

#ifdef __cplusplus
}
#endif

#endif /* EG2_RUNTIME_H */
