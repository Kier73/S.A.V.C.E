#define _POSIX_C_SOURCE 200809L

#include "eg2_runtime.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint64_t fnv1a_i32(const int32_t *buf, size_t n) {
    uint64_t h = 14695981039346656037ULL;
    const uint8_t *p = (const uint8_t *)buf;
    for (size_t i = 0; i < n * sizeof(int32_t); ++i) {
        h ^= (uint64_t)p[i];
        h *= 1099511628211ULL;
    }
    return h;
}

int main(int argc, char **argv) {
    const char *dir = (argc > 1) ? argv[1] : "/tmp/savce_v2_build/m1_eg2ext_engine";
    char core_path[512], vocab_path[512], lora_path[512];
    snprintf(core_path, sizeof(core_path), "%s/eg2_core.eg2ext", dir);
    snprintf(vocab_path, sizeof(vocab_path), "%s/eg2_vocab.noc006", dir);
    snprintf(lora_path, sizeof(lora_path), "%s/eg2_lora_cow.delta", dir);

    /* 1. Verify isqrt64 exactness */
    const uint64_t sq_tests[] = {0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 15ULL, 16ULL, 65536ULL, 4294967295ULL, 1000000000000ULL};
    for (size_t i = 0; i < sizeof(sq_tests) / sizeof(sq_tests[0]); ++i) {
        uint64_t n = sq_tests[i];
        uint64_t r = eg2_isqrt64(n);
        if (r * r > n || (r + 1ULL) * (r + 1ULL) <= n) {
            fprintf(stderr, "FAIL isqrt64(%llu) = %llu\n", (unsigned long long)n, (unsigned long long)r);
            return 1;
        }
    }

    /* 2. Verify all 243 5-trits/byte encodings round-trip */
    for (uint32_t b = 0; b < 243U; ++b) {
        int8_t trits[5];
        eg2_unpack_5trits((uint8_t)b, trits);
        uint32_t re = (uint32_t)(trits[0] + 1) +
                      3U * (uint32_t)(trits[1] + 1) +
                      9U * (uint32_t)(trits[2] + 1) +
                      27U * (uint32_t)(trits[3] + 1) +
                      81U * (uint32_t)(trits[4] + 1);
        if (re != b) {
            fprintf(stderr, "FAIL unpack_5trits(%u) -> %u\n", b, re);
            return 2;
        }
    }

    /* 3. Open cartridge strictly O_RDONLY + pread */
    eg2_ctx_t *ctx = eg2_open(core_path, vocab_path);
    if (!ctx) {
        fprintf(stderr, "FAIL eg2_open\n");
        return 3;
    }

    /* 4. Run Matryoshka 128/256/512/768 embeddings */
    const uint32_t tokens[4] = {2U, 42U, 1024U, 255999U};
    const uint32_t mrl_dims[4] = {128U, 256U, 512U, 768U};
    int32_t emb_128_before[128];
    int32_t emb_buf[768];
    for (int m = 0; m < 4; ++m) {
        if (eg2_forward_embed_mrl(ctx, tokens, 4U, mrl_dims[m], emb_buf) != 0) {
            fprintf(stderr, "FAIL eg2_forward_embed_mrl dim=%u\n", mrl_dims[m]);
            eg2_close(ctx);
            return 4;
        }
        if (mrl_dims[m] == 128U) {
            memcpy(emb_128_before, emb_buf, sizeof(emb_128_before));
        }
        printf("MRL_%u fnv1a=0x%016llx first4=[%d,%d,%d,%d]\n",
               mrl_dims[m],
               (unsigned long long)fnv1a_i32(emb_buf, mrl_dims[m]),
               emb_buf[0], emb_buf[1], emb_buf[2], emb_buf[3]);
    }

    /* 5. Associative (m, l, o) Online-Softmax monoid: 32 random shard permutations */
    const uint32_t N = 32U;
    const uint32_t D = 64U;
    int32_t logits[32];
    int32_t vals[32 * 64];
    uint32_t state = 0x12345678U;
    for (uint32_t i = 0; i < N; ++i) {
        state = state * 1664525U + 1013904223U;
        logits[i] = (int32_t)((state >> 16) % 655360U) - 327680; /* [-5.0, +5.0] in Q16 */
        for (uint32_t d = 0; d < D; ++d) {
            state = state * 1664525U + 1013904223U;
            vals[i * D + d] = (int32_t)((state >> 16) % 131072U) - 65536;
        }
    }
    int32_t ref_out[64];
    if (eg2_monoid_fold_permuted(logits, vals, N, D, NULL, 4U, ref_out) != 0) {
        fprintf(stderr, "FAIL monoid ref\n");
        eg2_close(ctx);
        return 5;
    }
    for (int p = 0; p < 32; ++p) {
        uint32_t perm[32];
        for (uint32_t i = 0; i < N; ++i) perm[i] = i;
        for (uint32_t i = N - 1U; i > 0U; --i) {
            state = state * 1664525U + 1013904223U;
            uint32_t j = (state >> 16) % (i + 1U);
            uint32_t tmp = perm[i]; perm[i] = perm[j]; perm[j] = tmp;
        }
        uint32_t shard_sz = (uint32_t)(1U + (p % 7));
        int32_t perm_out[64];
        if (eg2_monoid_fold_permuted(logits, vals, N, D, perm, shard_sz, perm_out) != 0) {
            fprintf(stderr, "FAIL monoid perm %d\n", p);
            eg2_close(ctx);
            return 6;
        }
        if (memcmp(ref_out, perm_out, sizeof(ref_out)) != 0) {
            fprintf(stderr, "FAIL monoid divergence on perm %d\n", p);
            eg2_close(ctx);
            return 7;
        }
    }
    printf("MONOID_32_PERMS PASS divergence_ppm=0\n");

    /* 6. Integer LoRA CoW mount -> fuse -> unmount -> zero-leak check */
    eg2_lora_overlay_t *ov = eg2_lora_mount(lora_path);
    if (!ov || eg2_lora_adapter_count(ov) < 1U) {
        fprintf(stderr, "FAIL eg2_lora_mount\n");
        eg2_close(ctx);
        return 8;
    }
    int32_t adapted_128[128];
    if (eg2_lora_apply_residual_q16(ov, 0U, emb_128_before, emb_128_before, adapted_128) != 0) {
        fprintf(stderr, "FAIL eg2_lora_apply_residual_q16\n");
        eg2_lora_unmount(ov);
        eg2_close(ctx);
        return 9;
    }
    uint64_t h_base = fnv1a_i32(emb_128_before, 128U);
    uint64_t h_lora = fnv1a_i32(adapted_128, 128U);
    eg2_lora_unmount(ov);

    int32_t emb_128_after[128];
    if (eg2_forward_embed_mrl(ctx, tokens, 4U, 128U, emb_128_after) != 0) {
        fprintf(stderr, "FAIL post-unmount embed\n");
        eg2_close(ctx);
        return 10;
    }
    uint64_t h_after = fnv1a_i32(emb_128_after, 128U);
    if (h_base != h_after || h_base == h_lora) {
        fprintf(stderr, "FAIL LoRA CoW zero-leak check: base=%llx lora=%llx after=%llx\n",
                (unsigned long long)h_base, (unsigned long long)h_lora, (unsigned long long)h_after);
        eg2_close(ctx);
        return 11;
    }
    printf("LORA_COW_ZERO_LEAK PASS base=0x%016llx lora=0x%016llx after=0x%016llx\n",
           (unsigned long long)h_base, (unsigned long long)h_lora, (unsigned long long)h_after);

    eg2_close(ctx);
    return 0;
}
