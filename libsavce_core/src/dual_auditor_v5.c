/*
 * SAVCE x PIX Consolidation Gate 1 -- dual_auditor_v5
 *
 * Standalone zero-float C11 WAL auditor binary linking libsavce_core.a.
 * Independently parses and verifies both legacy SAV6 64-byte fixed logs
 * and unified SAV7 v2 variable-length TLV logs, supports atomic ftruncate +
 * fsync crash-tail recovery, and emits strict zero-float JSON.
 */

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "savce_sha256.h"
#include "savce_wal_v2.h"

static void bytes_to_hex(const uint8_t in[32], char out[65]) {
    static const char HEX[17] = "0123456789abcdef";
    uint32_t i;
    for (i = 0U; i < 32U; ++i) {
        out[i * 2U]      = HEX[(in[i] >> 4U) & 0x0FU];
        out[i * 2U + 1U] = HEX[in[i] & 0x0FU];
    }
    out[64] = '\0';
}

static const char *detect_format_str(const savce_wal_verify_result_t *r) {
    if (r->sav6_records > 0ULL && r->sav7_records > 0ULL) {
        return "MIXED_SAV6_SAV7";
    }
    if (r->sav6_records > 0ULL) {
        return "SAV6";
    }
    if (r->sav7_records > 0ULL) {
        return "SAV7";
    }
    return "EMPTY";
}

static void print_json_escaped(const char *s) {
    const unsigned char *p = (const unsigned char *)s;
    putchar('"');
    while (*p != '\0') {
        if (*p == '"' || *p == '\\') {
            putchar('\\');
            putchar((int)*p);
        } else if (*p >= 0x20U) {
            putchar((int)*p);
        }
        ++p;
    }
    putchar('"');
}

static void emit_json(const char *mode,
                      const char *path,
                      const savce_wal_verify_result_t *res) {
    char hex_hash[65];
    int is_valid = (res->status == SAVCE_WAL_OK || res->status == SAVCE_WAL_RECOVERED_TAIL);

    bytes_to_hex(res->head_hash, hex_hash);

    printf("{\n");
    printf("  \"auditor\": \"dual_auditor_v5\",\n");
    printf("  \"contains_float\": false,\n");
    printf("  \"sha256_backend\": \"%s\",\n", savce_sha256_backend_name());
    printf("  \"mode\": \"%s\",\n", mode);
    printf("  \"path\": ");
    print_json_escaped(path);
    printf(",\n");
    printf("  \"format\": \"%s\",\n", detect_format_str(res));
    printf("  \"status\": \"%s\",\n", savce_wal_status_str(res->status));
    printf("  \"status_code\": %" PRId32 ",\n", res->status);
    printf("  \"valid\": %s,\n", is_valid ? "true" : "false");
    printf("  \"total_records\": %" PRIu64 ",\n", res->total_records);
    printf("  \"sav6_records\": %" PRIu64 ",\n", res->sav6_records);
    printf("  \"sav7_records\": %" PRIu64 ",\n", res->sav7_records);
    printf("  \"original_bytes\": %" PRIu64 ",\n", res->original_bytes);
    printf("  \"valid_bytes\": %" PRIu64 ",\n", res->valid_bytes);
    printf("  \"truncated_tail_bytes\": %" PRIu64 ",\n", res->truncated_tail_bytes);
    printf("  \"first_bad_seq\": %" PRId64 ",\n", res->first_bad_seq);
    printf("  \"head_hash_hex\": \"%s\"\n", hex_hash);
    printf("}\n");
}

int main(int argc, char **argv) {
    int recover_mode = 0;
    const char *path = NULL;
    savce_wal_verify_result_t res;
    int rc;

    if (argc == 2) {
        path = argv[1];
    } else if (argc == 3 && strcmp(argv[1], "--verify") == 0) {
        recover_mode = 0;
        path = argv[2];
    } else if (argc == 3 && strcmp(argv[1], "--recover") == 0) {
        recover_mode = 1;
        path = argv[2];
    } else {
        fprintf(stderr, "Usage: %s [--verify|--recover] <wal_file>\n", argv[0]);
        return 2;
    }

    if (recover_mode) {
        rc = savce_wal_recover_path(path, &res);
        emit_json("recover", path, &res);
        return (rc == SAVCE_WAL_OK || rc == SAVCE_WAL_RECOVERED_TAIL) ? 0 : 1;
    } else {
        rc = savce_wal_verify_path(path, &res);
        emit_json("verify", path, &res);
        return (rc == SAVCE_WAL_OK) ? 0 : 1;
    }
}
