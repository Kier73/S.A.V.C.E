#define _POSIX_C_SOURCE 200809L
#include "istar_holonomy.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static uint64_t now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static uint64_t xorshift64(uint64_t *state) {
    uint64_t x = *state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    *state = x;
    return x;
}

int main(void) {
    istar_init();

    /* 1. Verify table size == 16 KiB */
    size_t table_bytes = sizeof(ISTAR_MUL);
    if (table_bytes != 16384u) {
        fprintf(stderr, "FAIL: ISTAR_MUL size is %zu, expected 16384\n", table_bytes);
        return 1;
    }

    /* 2. Exhaustive group axiom verification */
    IStarAxiomReport rep = istar_verify_axioms();
    if (!rep.all_passed || rep.pairs_checked != 14400u ||
        rep.triples_checked != 1728000u || rep.non_commuting_pairs != 13320u) {
        fprintf(stderr, "FAIL: Group axiom check failed! pairs=%u triples=%u non_comm=%u\n",
                rep.pairs_checked, rep.triples_checked, rep.non_commuting_pairs);
        return 1;
    }

    /* 3. 8-lane (I*)^8 composition & 2I-Feistel reversibility check */
    uint64_t rng = 0xCAFEBABE12345678ULL;
    for (uint32_t i = 0; i < 1000u; ++i) {
        uint8_t la[8], lb[8];
        for (uint32_t k = 0; k < 8u; ++k) {
            la[k] = (uint8_t)(xorshift64(&rng) % ISTAR_ORDER);
            lb[k] = (uint8_t)(xorshift64(&rng) % ISTAR_ORDER);
        }
        uint64_t sa = istar8_pack(la);
        uint64_t sb = istar8_pack(lb);
        if (istar8_compose(sa, istar8_inv(sa)) != istar8_identity()) {
            fprintf(stderr, "FAIL: 8-lane inverse failed\n");
            return 1;
        }
        IStarFeistelState st0 = {sa, sb};
        uint64_t key = xorshift64(&rng);
        IStarFeistelState st1 = istar_feistel_forward(st0, key);
        IStarFeistelState st_back = istar_feistel_inverse(st1, key);
        if (st_back.left != st0.left || st_back.right != st0.right) {
            fprintf(stderr, "FAIL: 2I-Feistel inverse failed\n");
            return 1;
        }
    }

    /* 4. BarringtonCompiler verification on 4-variable policy:
     *    P(x0, x1, x2, x3) = (x0 AND (x1 OR x3)) AND (NOT x2) */
    BarringtonNode v0 = {BARR_VAR, 0, NULL, NULL};
    BarringtonNode v1 = {BARR_VAR, 1, NULL, NULL};
    BarringtonNode v2 = {BARR_VAR, 2, NULL, NULL};
    BarringtonNode v3 = {BARR_VAR, 3, NULL, NULL};
    BarringtonNode or_13 = {BARR_OR, 0, &v1, &v3};
    BarringtonNode and_0_13 = {BARR_AND, 0, &v0, &or_13};
    BarringtonNode not_2 = {BARR_NOT, 0, &v2, NULL};
    BarringtonNode policy = {BARR_AND, 0, &and_0_13, &not_2};

    BarringtonProgram prog;
    if (!barrington_compile(&policy, &prog)) {
        fprintf(stderr, "FAIL: Barrington compile failed\n");
        return 1;
    }

    uint32_t barr_passed = 0;
    for (uint32_t mask = 0; mask < 16u; ++mask) {
        bool x0 = (mask >> 0) & 1u;
        bool x1 = (mask >> 1) & 1u;
        bool x2 = (mask >> 2) & 1u;
        bool x3 = (mask >> 3) & 1u;
        bool expected = (x0 && (x1 || x3)) && (!x2);
        uint8_t g_out = barrington_eval_group(&prog, mask);
        bool actual = barrington_eval_bool(&prog, mask);
        if (actual != expected || (g_out != ISTAR_IDENTITY && g_out != prog.sigma)) {
            fprintf(stderr, "FAIL: Barrington mismatch at mask=%u\n", mask);
            return 1;
        }
        ++barr_passed;
    }

    /* 5. Syscall-trace holonomy trap enforcer:
     *    1000 valid traces (0% FP) vs 1000 unauthorized traces (100% trap) */
    static const uint8_t valid_templates[5][8] = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {1, 9, 10, 2, 11, 12, 8, 13},
        {14, 15, 1, 2, 3, 16, 17, 18},
        {20, 21, 22, 23, 24, 25, 26, 27},
        {30, 31, 32, 33, 34, 35, 36, 37}
    };
    uint64_t valid_holonomies[5];
    for (uint32_t t = 0; t < 5u; ++t) {
        valid_holonomies[t] = syscall_trace_holonomy(valid_templates[t], 8u);
    }

    uint32_t valid_total = 1000u;
    uint32_t valid_false_positives = 0u;
    for (uint32_t i = 0; i < valid_total; ++i) {
        uint32_t tpl = i % 5u;
        SyscallHolonomyMonitor mon;
        syscall_monitor_init(&mon, valid_holonomies[tpl]);
        for (uint32_t s = 0; s < 8u; ++s) {
            syscall_monitor_step(&mon, valid_templates[tpl][s]);
        }
        if (syscall_monitor_finalize(&mon)) {
            ++valid_false_positives;
        }
    }

    uint32_t unauth_total = 1000u;
    uint32_t unauth_trapped = 0u;
    for (uint32_t i = 0; i < unauth_total; ++i) {
        uint32_t tpl = i % 5u;
        uint8_t mut[9];
        memcpy(mut, valid_templates[tpl], 8u);
        size_t len = 8u;
        uint32_t attack_type = i % 4u;
        if (attack_type == 0u) {
            /* Non-Abelian adjacent transposition attack */
            uint32_t pos = (uint32_t)(xorshift64(&rng) % 7u);
            uint8_t tmp = mut[pos];
            mut[pos] = mut[pos + 1u];
            mut[pos + 1u] = tmp;
        } else if (attack_type == 1u) {
            /* Unauthorized syscall injection (e.g., execve/ptrace = 59) */
            mut[8] = 59u;
            len = 9u;
        } else if (attack_type == 2u) {
            /* Privilege escalation opcode mutation */
            uint32_t pos = (uint32_t)(xorshift64(&rng) % 8u);
            mut[pos] = (uint8_t)((mut[pos] + 1u + (xorshift64(&rng) % 60u)) % ISTAR_MAX_SYSCALLS);
        } else {
            /* Truncation / skipped closing check */
            len = 7u;
        }

        SyscallHolonomyMonitor mon;
        syscall_monitor_init(&mon, valid_holonomies[tpl]);
        for (size_t s = 0; s < len; ++s) {
            syscall_monitor_step(&mon, mut[s]);
        }
        if (syscall_monitor_finalize(&mon)) {
            ++unauth_trapped;
        }
    }

    if (valid_false_positives != 0u || unauth_trapped != unauth_total) {
        fprintf(stderr, "FAIL: Trap stats fp=%u/%u trapped=%u/%u\n",
                valid_false_positives, valid_total, unauth_trapped, unauth_total);
        return 1;
    }

    /* 6. Benchmarks (ns/op) */
    const uint64_t N_OPS = 10000000ULL;
    volatile uint8_t sink1 = 1;
    uint8_t acc1 = 7;
    uint64_t t0 = now_ns();
    for (uint64_t i = 0; i < N_OPS; ++i) {
        acc1 = istar_mul(acc1, (uint8_t)((i & 63u) + 1u));
    }
    uint64_t t1 = now_ns();
    sink1 = acc1;
    (void)sink1;
    uint64_t single_ps_per_op = ((t1 - t0) * 1000ULL) / N_OPS;

    volatile uint64_t sink8 = 0;
    uint64_t acc8 = syscall_generator(1);
    uint64_t step8 = syscall_generator(2);
    uint64_t t2 = now_ns();
    for (uint64_t i = 0; i < N_OPS; ++i) {
        acc8 = istar8_compose(acc8, step8);
    }
    uint64_t t3 = now_ns();
    sink8 = acc8;
    (void)sink8;
    uint64_t lane8_ps_per_op = ((t3 - t2) * 1000ULL) / N_OPS;

    /* 7. Emit 256 randomized trace vectors for Verilog RTL bit-exact parity test
     *    Format per line (hex, 32-bit packed):
     *    [31:24] reset_flag (1=reset to identity before op, 0=continue)
     *    [23:16] elem_in (0..119)
     *    [15:8]  expected_holonomy (0..119)
     *    [7:0]   {6'b0, check_en, expected_trap}
     *    Plus a second file with expected holonomy_out per vector for strict check. */
    FILE *vf = fopen("rtl_vectors.hex", "w");
    if (!vf) {
        fprintf(stderr, "FAIL: Cannot open rtl_vectors.hex\n");
        return 1;
    }
    uint8_t cur_h = ISTAR_IDENTITY;
    for (uint32_t i = 0; i < 256u; ++i) {
        uint8_t reset_flag = (i % 16u == 0u) ? 1u : 0u;
        if (reset_flag) {
            cur_h = ISTAR_IDENTITY;
        }
        uint8_t elem_in = (uint8_t)(xorshift64(&rng) % ISTAR_ORDER);
        cur_h = istar_mul(cur_h, elem_in);
        uint8_t check_en = (i % 4u == 3u) ? 1u : 0u;
        uint8_t inject_fault = (check_en && ((i % 8u) == 7u)) ? 1u : 0u;
        uint8_t expected_h = inject_fault ? (uint8_t)((cur_h + 1u) % ISTAR_ORDER) : cur_h;
        uint8_t expected_trap = (check_en && (cur_h != expected_h)) ? 1u : 0u;
        /* 40-bit hex line: reset_flag(8) elem_in(8) expected_h(8) ref_holonomy(8) ctrl_trap(8) */
        uint8_t ctrl = (uint8_t)((check_en << 1) | expected_trap);
        fprintf(vf, "%02x%02x%02x%02x%02x\n", reset_flag, elem_in, expected_h, cur_h, ctrl);
    }
    fclose(vf);

    /* 8. Write JSON summary for certification (strictly integer ps/op, zero float) */
    FILE *jf = fopen("m4_c_results.json", "w");
    if (jf) {
        fprintf(jf,
            "{\n"
            "  \"contains_float\": false,\n"
            "  \"table_bytes\": %zu,\n"
            "  \"group_order\": %u,\n"
            "  \"pairs_checked\": %u,\n"
            "  \"triples_checked\": %u,\n"
            "  \"non_commuting_pairs\": %u,\n"
            "  \"axioms_all_passed\": %s,\n"
            "  \"barrington_program_length\": %u,\n"
            "  \"barrington_sigma\": %u,\n"
            "  \"barrington_truth_table_passed\": %u,\n"
            "  \"barrington_truth_table_total\": 16,\n"
            "  \"syscall_valid_total\": %u,\n"
            "  \"syscall_false_positives\": %u,\n"
            "  \"syscall_unauth_total\": %u,\n"
            "  \"syscall_unauth_trapped\": %u,\n"
            "  \"bench_single_lane_ps_per_op\": %llu,\n"
            "  \"bench_8lane_ps_per_op\": %llu\n"
            "}\n",
            table_bytes, rep.order, rep.pairs_checked, rep.triples_checked,
            rep.non_commuting_pairs, rep.all_passed ? "true" : "false",
            prog.length, prog.sigma, barr_passed,
            valid_total, valid_false_positives, unauth_total, unauth_trapped,
            (unsigned long long)single_ps_per_op, (unsigned long long)lane8_ps_per_op);
        fclose(jf);
    }

    printf("M4 C11 PASS: order=%u, table=%zuB, pairs=%u, triples=%u, non_comm=%u\n",
           rep.order, table_bytes, rep.pairs_checked, rep.triples_checked, rep.non_commuting_pairs);
    printf("Barrington PASS: len=%u, sigma=%u, truth_table=%u/16\n",
           prog.length, prog.sigma, barr_passed);
    printf("Syscall Trap PASS: valid_fp=%u/%u (0%%), unauth_trap=%u/%u (100%%)\n",
           valid_false_positives, valid_total, unauth_trapped, unauth_total);
    printf("Benchmarks: single_lane=%llu ps/op, 8_lane=%llu ps/op\n",
           (unsigned long long)single_ps_per_op, (unsigned long long)lane8_ps_per_op);
    return 0;
}
