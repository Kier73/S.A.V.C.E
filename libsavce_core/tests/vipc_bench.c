#define _POSIX_C_SOURCE 200809L

#include "vipc_transport.h"

#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define BENCH_DIR       "/tmp/savce_v2_build/m2_m4_transport_adapters"
#define BENCH_SOCK      BENCH_DIR "/vipc_bench.sock"
#define BENCH_CKPT      BENCH_DIR "/vipc_crash_recovery.ckpt"
#define BENCH_ETAG_PIN  ((uint64_t)0x5341564345563201ULL)

static uint64_t now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

/* Test A: 100% single-bit flip detection across all header & payload bits + truncation */
static int test_bit_flips(uint64_t *total_trials, uint64_t *detected, uint64_t *trunc_detected) {
    uint8_t payload[64];
    for (size_t i = 0u; i < sizeof(payload); ++i) {
        payload[i] = (uint8_t)((i * 37u + 11u) & 0xFFu);
    }

    vipc_header_t hdr;
    if (vipc_build_header(&hdr, VIPC_FLAG_NONE, VIPC_MSG_DATA,
                          1ULL, BENCH_ETAG_PIN, payload, (uint16_t)sizeof(payload)) != VIPC_OK) {
        return -1;
    }

    uint8_t raw_hdr[32];
    vipc_header_serialize(&hdr, raw_hdr);

    /* Sanity: unmodified frame must pass */
    vipc_session_t sess;
    vipc_session_init(&sess, BENCH_ETAG_PIN);
    vipc_header_t parsed;
    if (vipc_verify_frame(&sess, raw_hdr, payload, sizeof(payload), &parsed) != VIPC_OK) {
        return -1;
    }

    uint64_t trials = 0u;
    uint64_t hits = 0u;

    /* Flip every single bit in the 32-byte header (256 bits) */
    for (size_t byte_idx = 0u; byte_idx < 32u; ++byte_idx) {
        for (unsigned int bit = 0u; bit < 8u; ++bit) {
            uint8_t corrupted_hdr[32];
            memcpy(corrupted_hdr, raw_hdr, 32u);
            corrupted_hdr[byte_idx] ^= (uint8_t)(1u << bit);

            vipc_session_t s;
            vipc_session_init(&s, BENCH_ETAG_PIN);
            vipc_status_t st = vipc_verify_frame(&s, corrupted_hdr, payload, sizeof(payload), &parsed);
            trials++;
            if (st != VIPC_OK) {
                hits++;
            }
        }
    }

    /* Flip every single bit in the 64-byte payload (512 bits) */
    for (size_t byte_idx = 0u; byte_idx < sizeof(payload); ++byte_idx) {
        for (unsigned int bit = 0u; bit < 8u; ++bit) {
            uint8_t corrupted_payload[64];
            memcpy(corrupted_payload, payload, sizeof(payload));
            corrupted_payload[byte_idx] ^= (uint8_t)(1u << bit);

            vipc_session_t s;
            vipc_session_init(&s, BENCH_ETAG_PIN);
            vipc_status_t st = vipc_verify_frame(&s, raw_hdr, corrupted_payload, sizeof(payload), &parsed);
            trials++;
            if (st != VIPC_OK) {
                hits++;
            }
        }
    }

    /* Truncated payload detection */
    uint64_t t_hits = 0u;
    for (size_t tlen = 0u; tlen < sizeof(payload); tlen += 16u) {
        vipc_session_t s;
        vipc_session_init(&s, BENCH_ETAG_PIN);
        vipc_status_t st = vipc_verify_frame(&s, raw_hdr, payload, tlen, &parsed);
        if (st != VIPC_OK) {
            t_hits++;
        }
    }

    *total_trials = trials;
    *detected = hits;
    *trunc_detected = t_hits;
    return (hits == trials && t_hits == 4u) ? 0 : -1;
}

/* Test B: 100% monotonic nonce replay rejection */
static int test_replay_rejection(uint64_t *valid_accepted,
                                 uint64_t *replay_attempts,
                                 uint64_t *replay_rejected) {
    vipc_session_t sess;
    vipc_session_init(&sess, BENCH_ETAG_PIN);

    uint8_t payload[32];
    memset(payload, 0x42, sizeof(payload));

    uint64_t accepted = 0u;
    for (uint64_t n = 1u; n <= 256u; ++n) {
        vipc_header_t h;
        uint8_t raw[32];
        vipc_build_header(&h, VIPC_FLAG_NONE, VIPC_MSG_DATA, n, BENCH_ETAG_PIN, payload, 32u);
        vipc_header_serialize(&h, raw);

        vipc_header_t out;
        if (vipc_verify_frame(&sess, raw, payload, 32u, &out) == VIPC_OK) {
            accepted++;
        }
    }

    uint64_t attempts = 0u;
    uint64_t rejected = 0u;
    /* Replay all 256 previously accepted nonces + 0 */
    for (uint64_t n = 0u; n <= 256u; ++n) {
        vipc_header_t h;
        uint8_t raw[32];
        vipc_build_header(&h, VIPC_FLAG_NONE, VIPC_MSG_DATA, n, BENCH_ETAG_PIN, payload, 32u);
        vipc_header_serialize(&h, raw);

        vipc_header_t out;
        attempts++;
        if (vipc_verify_frame(&sess, raw, payload, 32u, &out) == VIPC_ERR_REPLAY_NONCE) {
            rejected++;
        }
    }

    /* Also test out-of-order replay after jumping to nonce 500 */
    {
        vipc_header_t h;
        uint8_t raw[32];
        vipc_build_header(&h, VIPC_FLAG_NONE, VIPC_MSG_DATA, 500u, BENCH_ETAG_PIN, payload, 32u);
        vipc_header_serialize(&h, raw);
        vipc_header_t out;
        if (vipc_verify_frame(&sess, raw, payload, 32u, &out) == VIPC_OK) {
            accepted++;
        }
        for (uint64_t n = 450u; n <= 500u; ++n) {
            vipc_build_header(&h, VIPC_FLAG_NONE, VIPC_MSG_DATA, n, BENCH_ETAG_PIN, payload, 32u);
            vipc_header_serialize(&h, raw);
            attempts++;
            if (vipc_verify_frame(&sess, raw, payload, 32u, &out) == VIPC_ERR_REPLAY_NONCE) {
                rejected++;
            }
        }
    }

    *valid_accepted = accepted;
    *replay_attempts = attempts;
    *replay_rejected = rejected;
    return (accepted == 257u && rejected == attempts) ? 0 : -1;
}

/* Test C: Abrupt _exit(73) child crash-recovery over Unix socket with 0 replayed frames */
static int test_crash_recovery(int *child_exit_code,
                               uint64_t *pre_crash_committed,
                               uint64_t *replayed_accepted,
                               uint64_t *replayed_rejected,
                               uint64_t *post_crash_committed) {
    unlink(BENCH_CKPT);
    int listen_fd = vipc_listen_unix(BENCH_SOCK, 8);
    if (listen_fd < 0) {
        return -1;
    }

    /* Phase 1: Child sends frames 1..50 then abruptly crashes with _exit(73) */
    pid_t pid1 = fork();
    if (pid1 < 0) {
        vipc_close_fd(listen_fd);
        return -1;
    }
    if (pid1 == 0) {
        vipc_close_fd(listen_fd);
        int cfd = vipc_connect_unix(BENCH_SOCK);
        if (cfd < 0) {
            _exit(99);
        }
        uint8_t payload[48];
        for (uint64_t n = 1u; n <= 50u; ++n) {
            memset(payload, (int)(n & 0xFFu), sizeof(payload));
            vipc_header_t h;
            vipc_build_header(&h, VIPC_FLAG_CHECKPOINT, VIPC_MSG_DATA,
                              n, BENCH_ETAG_PIN, payload, (uint16_t)sizeof(payload));
            if (vipc_send_frame(cfd, &h, payload) != VIPC_OK) {
                _exit(98);
            }
            /* Wait for ACK from server before proceeding */
            vipc_header_t ack;
            if (vipc_recv_frame(cfd, NULL, &ack, NULL, 0u) != VIPC_OK) {
                _exit(97);
            }
        }
        /* Abrupt crash without closing socket or flushing stdio */
        _exit(73);
    }

    int sfd1 = vipc_accept_unix(listen_fd);
    if (sfd1 < 0) {
        vipc_close_fd(listen_fd);
        return -1;
    }

    vipc_session_t sess1;
    vipc_session_init(&sess1, BENCH_ETAG_PIN);
    uint8_t rx_buf[256];
    for (;;) {
        vipc_header_t h;
        vipc_status_t st = vipc_recv_frame(sfd1, &sess1, &h, rx_buf, sizeof(rx_buf));
        if (st == VIPC_OK) {
            if (vipc_checkpoint_save(BENCH_CKPT, &sess1) != VIPC_OK) {
                vipc_close_fd(sfd1);
                vipc_close_fd(listen_fd);
                return -1;
            }
            vipc_header_t ack;
            vipc_build_header(&ack, VIPC_FLAG_NONE, VIPC_MSG_ACK,
                              h.monotonic_nonce, BENCH_ETAG_PIN, NULL, 0u);
            (void)vipc_send_frame(sfd1, &ack, NULL);
        } else if (st == VIPC_ERR_EOF || st == VIPC_ERR_IO) {
            break;
        } else {
            vipc_close_fd(sfd1);
            vipc_close_fd(listen_fd);
            return -1;
        }
    }
    vipc_close_fd(sfd1);

    int wstatus = 0;
    waitpid(pid1, &wstatus, 0);
    *child_exit_code = WIFEXITED(wstatus) ? WEXITSTATUS(wstatus) : -1;
    *pre_crash_committed = sess1.frames_accepted;

    /* Phase 2: Reconnect after crash; reload durable checkpoint into fresh session */
    vipc_session_t sess2;
    vipc_session_init(&sess2, 0u);
    if (vipc_checkpoint_load(BENCH_CKPT, &sess2) != VIPC_OK) {
        vipc_close_fd(listen_fd);
        return -1;
    }

    pid_t pid2 = fork();
    if (pid2 < 0) {
        vipc_close_fd(listen_fd);
        return -1;
    }
    if (pid2 == 0) {
        vipc_close_fd(listen_fd);
        int cfd = vipc_connect_unix(BENCH_SOCK);
        if (cfd < 0) {
            _exit(96);
        }
        uint8_t payload[48];
        /* Deliberately attempt to replay committed nonces 40..50, then send fresh 51..100 */
        for (uint64_t n = 40u; n <= 100u; ++n) {
            memset(payload, (int)(n & 0xFFu), sizeof(payload));
            vipc_header_t h;
            vipc_build_header(&h, VIPC_FLAG_RECOVERY, VIPC_MSG_DATA,
                              n, BENCH_ETAG_PIN, payload, (uint16_t)sizeof(payload));
            if (vipc_send_frame(cfd, &h, payload) != VIPC_OK) {
                _exit(95);
            }
        }
        vipc_close_fd(cfd);
        _exit(0);
    }

    int sfd2 = vipc_accept_unix(listen_fd);
    if (sfd2 < 0) {
        vipc_close_fd(listen_fd);
        return -1;
    }

    uint64_t replayed_ok = 0u;
    uint64_t replayed_rej = 0u;
    uint64_t fresh_ok = 0u;
    for (;;) {
        vipc_header_t h;
        vipc_status_t st = vipc_recv_frame(sfd2, &sess2, &h, rx_buf, sizeof(rx_buf));
        if (st == VIPC_OK) {
            if (h.monotonic_nonce <= 50u) {
                replayed_ok++;
            } else {
                fresh_ok++;
            }
        } else if (st == VIPC_ERR_REPLAY_NONCE) {
            replayed_rej++;
        } else if (st == VIPC_ERR_EOF) {
            break;
        } else {
            vipc_close_fd(sfd2);
            vipc_close_fd(listen_fd);
            return -1;
        }
    }
    vipc_close_fd(sfd2);
    vipc_close_fd(listen_fd);
    unlink(BENCH_SOCK);

    int wstatus2 = 0;
    waitpid(pid2, &wstatus2, 0);

    *replayed_accepted = replayed_ok;
    *replayed_rejected = replayed_rej;
    *post_crash_committed = fresh_ok;

    return (*child_exit_code == 73 &&
            *pre_crash_committed == 50u &&
            replayed_ok == 0u &&
            replayed_rej == 11u &&
            fresh_ok == 50u) ? 0 : -1;
}

/* Test D: Throughput (frames/sec) and latency (us) over POSIX Unix-domain socket */
static int test_throughput(uint64_t num_frames,
                           uint64_t payload_bytes,
                           uint64_t *elapsed_ns_out,
                           uint64_t *frames_per_sec_out,
                           uint64_t *latency_ns_out) {
    int listen_fd = vipc_listen_unix(BENCH_SOCK, 8);
    if (listen_fd < 0) {
        return -1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        vipc_close_fd(listen_fd);
        return -1;
    }
    if (pid == 0) {
        vipc_close_fd(listen_fd);
        int cfd = vipc_connect_unix(BENCH_SOCK);
        if (cfd < 0) {
            _exit(91);
        }
        uint8_t payload[256];
        memset(payload, 0xA5, sizeof(payload));
        for (uint64_t n = 1u; n <= num_frames; ++n) {
            payload[0] = (uint8_t)(n & 0xFFu);
            vipc_header_t h;
            vipc_build_header(&h, VIPC_FLAG_NONE, VIPC_MSG_DATA,
                              n, BENCH_ETAG_PIN, payload, (uint16_t)payload_bytes);
            if (vipc_send_frame(cfd, &h, payload) != VIPC_OK) {
                _exit(92);
            }
        }
        vipc_close_fd(cfd);
        _exit(0);
    }

    int sfd = vipc_accept_unix(listen_fd);
    if (sfd < 0) {
        vipc_close_fd(listen_fd);
        return -1;
    }

    vipc_session_t sess;
    vipc_session_init(&sess, BENCH_ETAG_PIN);
    uint8_t rx_buf[256];

    uint64_t t0 = now_ns();
    for (uint64_t i = 0u; i < num_frames; ++i) {
        vipc_header_t h;
        if (vipc_recv_frame(sfd, &sess, &h, rx_buf, sizeof(rx_buf)) != VIPC_OK) {
            vipc_close_fd(sfd);
            vipc_close_fd(listen_fd);
            return -1;
        }
    }
    uint64_t t1 = now_ns();

    vipc_close_fd(sfd);
    vipc_close_fd(listen_fd);
    unlink(BENCH_SOCK);

    int wstatus = 0;
    waitpid(pid, &wstatus, 0);

    uint64_t elapsed_ns = (t1 > t0) ? (t1 - t0) : 1u;
    uint64_t fps = (num_frames * 1000000000ULL) / elapsed_ns;
    uint64_t lat_ns = elapsed_ns / num_frames;

    *elapsed_ns_out = elapsed_ns;
    *frames_per_sec_out = fps;
    *latency_ns_out = lat_ns;

    return (sess.frames_accepted == num_frames) ? 0 : -1;
}

int main(void) {
    uint64_t bf_trials = 0u, bf_detected = 0u, trunc_det = 0u;
    int rc_a = test_bit_flips(&bf_trials, &bf_detected, &trunc_det);

    uint64_t rep_valid = 0u, rep_attempts = 0u, rep_rejected = 0u;
    int rc_b = test_replay_rejection(&rep_valid, &rep_attempts, &rep_rejected);

    int exit_code = 0;
    uint64_t pre_commit = 0u, rep_acc = 0u, rep_rej = 0u, post_commit = 0u;
    int rc_c = test_crash_recovery(&exit_code, &pre_commit, &rep_acc, &rep_rej, &post_commit);

    uint64_t bench_frames = 50000u;
    uint64_t bench_payload = 64u;
    uint64_t elapsed_ns = 0u, fps = 0u, lat_ns = 0u;
    int rc_d = test_throughput(bench_frames, bench_payload, &elapsed_ns, &fps, &lat_ns);

    /* Pure-integer microsecond formatting (no float/double used anywhere) */
    uint64_t lat_us_whole = lat_ns / 1000u;
    uint64_t lat_us_frac  = (lat_ns % 1000u);

    int all_pass = (rc_a == 0 && rc_b == 0 && rc_c == 0 && rc_d == 0);

    printf("{\n");
    printf("  \"header_size_bytes\": %zu,\n", sizeof(vipc_header_t));
    printf("  \"bit_flip_test\": {\"pass\": %s, \"trials\": %" PRIu64 ", \"detected\": %" PRIu64 ", \"truncated_detected\": %" PRIu64 "},\n",
           rc_a == 0 ? "true" : "false", bf_trials, bf_detected, trunc_det);
    printf("  \"replay_rejection_test\": {\"pass\": %s, \"valid_accepted\": %" PRIu64 ", \"replay_attempts\": %" PRIu64 ", \"replay_rejected\": %" PRIu64 "},\n",
           rc_b == 0 ? "true" : "false", rep_valid, rep_attempts, rep_rejected);
    printf("  \"crash_recovery_test\": {\"pass\": %s, \"child_exit_code\": %d, \"pre_crash_committed\": %" PRIu64 ", \"replayed_frames_accepted\": %" PRIu64 ", \"replayed_frames_rejected\": %" PRIu64 ", \"post_crash_committed\": %" PRIu64 "},\n",
           rc_c == 0 ? "true" : "false", exit_code, pre_commit, rep_acc, rep_rej, post_commit);
    printf("  \"throughput_bench\": {\"pass\": %s, \"frames\": %" PRIu64 ", \"payload_bytes\": %" PRIu64 ", \"elapsed_ns\": %" PRIu64 ", \"frames_per_sec\": %" PRIu64 ", \"avg_latency_ns\": %" PRIu64 ", \"avg_latency_us\": %" PRIu64 ".%03" PRIu64 "},\n",
           rc_d == 0 ? "true" : "false", bench_frames, bench_payload, elapsed_ns, fps, lat_ns, lat_us_whole, lat_us_frac);
    printf("  \"all_pass\": %s\n", all_pass ? "true" : "false");
    printf("}\n");

    return all_pass ? 0 : 1;
}
