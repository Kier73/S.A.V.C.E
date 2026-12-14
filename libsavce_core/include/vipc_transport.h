#ifndef VIPC_TRANSPORT_H
#define VIPC_TRANSPORT_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Fixed 32-byte binary vIPC envelope constants */
#define VIPC_MAGIC            ((uint16_t)0x5649u) /* 'V','I' */
#define VIPC_VERSION          ((uint8_t)1u)
#define VIPC_HEADER_SIZE      ((size_t)32u)
#define VIPC_MAX_PAYLOAD_LEN  ((uint16_t)65504u)

/* Header flags */
#define VIPC_FLAG_NONE        ((uint8_t)0x00u)
#define VIPC_FLAG_CHECKPOINT  ((uint8_t)0x01u)
#define VIPC_FLAG_RECOVERY    ((uint8_t)0x02u)

/* Message types */
#define VIPC_MSG_DATA         ((uint16_t)0x0001u)
#define VIPC_MSG_ACK          ((uint16_t)0x0002u)
#define VIPC_MSG_PING         ((uint16_t)0x0003u)
#define VIPC_MSG_CHECKPOINT   ((uint16_t)0x0004u)

/* Status / error codes */
typedef enum {
    VIPC_OK                 = 0,
    VIPC_ERR_INVALID_ARG    = -1,
    VIPC_ERR_IO             = -2,
    VIPC_ERR_EOF            = -3,
    VIPC_ERR_TRUNCATED      = -4,
    VIPC_ERR_BAD_MAGIC      = -5,
    VIPC_ERR_BAD_VERSION    = -6,
    VIPC_ERR_PAYLOAD_TOO_BIG = -7,
    VIPC_ERR_F2_SYNDROME    = -8,
    VIPC_ERR_CRC32C         = -9,
    VIPC_ERR_REPLAY_NONCE   = -10,
    VIPC_ERR_ETAG_MISMATCH  = -11,
    VIPC_ERR_CHECKPOINT_IO  = -12
} vipc_status_t;

/*
 * Exact 32-byte wire layout (little-endian):
 *   offset  0..1  : magic (2)
 *   offset  2     : version (1)
 *   offset  3     : flags (1)
 *   offset  4..5  : msg_type (2)
 *   offset  6..7  : payload_len (2)
 *   offset  8..15 : monotonic_nonce (8)
 *   offset 16..23 : etag_pin (8)
 *   offset 24..27 : f2_syndrome (4)
 *   offset 28..31 : crc32c (4)
 */
typedef struct __attribute__((packed)) {
    uint16_t magic;
    uint8_t  version;
    uint8_t  flags;
    uint16_t msg_type;
    uint16_t payload_len;
    uint64_t monotonic_nonce;
    uint64_t etag_pin;
    uint32_t f2_syndrome;
    uint32_t crc32c;
} vipc_header_t;

_Static_assert(sizeof(vipc_header_t) == 32u, "vipc_header_t must be exactly 32 bytes");

typedef struct {
    uint64_t last_accepted_nonce;
    uint64_t expected_etag_pin; /* 0 = accept any etag_pin */
    uint64_t frames_accepted;
    uint64_t frames_rejected_f2;
    uint64_t frames_rejected_crc;
    uint64_t frames_rejected_replay;
    uint64_t frames_rejected_truncated;
    uint64_t frames_rejected_header;
} vipc_session_t;

/* Pure-integer checksum and F2 affine parity syndrome primitives */
uint32_t vipc_crc32c(const uint8_t *data, size_t len, uint32_t init_crc);
uint32_t vipc_f2_affine_syndrome(const uint8_t header24[24],
                                 const uint8_t *payload,
                                 size_t payload_len);

/* Header serialization & verification (wire-order little-endian) */
void vipc_header_serialize(const vipc_header_t *hdr, uint8_t out32[32]);
void vipc_header_deserialize(const uint8_t in32[32], vipc_header_t *hdr);

/* Build a signed 32-byte header for a payload */
vipc_status_t vipc_build_header(vipc_header_t *hdr,
                                uint8_t flags,
                                uint16_t msg_type,
                                uint64_t monotonic_nonce,
                                uint64_t etag_pin,
                                const uint8_t *payload,
                                uint16_t payload_len);

/* Verify raw 32-byte header + payload against F2 syndrome, CRC32C, and session state */
vipc_status_t vipc_verify_frame(vipc_session_t *session,
                                const uint8_t raw_hdr[32],
                                const uint8_t *payload,
                                size_t payload_len,
                                vipc_header_t *hdr_out);

/* Session lifecycle and durable atomic checkpointing */
void vipc_session_init(vipc_session_t *session, uint64_t expected_etag_pin);
vipc_status_t vipc_checkpoint_save(const char *path, const vipc_session_t *session);
vipc_status_t vipc_checkpoint_load(const char *path, vipc_session_t *session);

/* POSIX Unix-domain socket transport */
int vipc_listen_unix(const char *sock_path, int backlog);
int vipc_accept_unix(int listen_fd);
int vipc_connect_unix(const char *sock_path);
void vipc_close_fd(int fd);

vipc_status_t vipc_send_frame(int fd,
                              const vipc_header_t *hdr,
                              const uint8_t *payload);

vipc_status_t vipc_recv_frame(int fd,
                              vipc_session_t *session,
                              vipc_header_t *hdr_out,
                              uint8_t *payload_buf,
                              size_t payload_cap);

#ifdef __cplusplus
}
#endif

#endif /* VIPC_TRANSPORT_H */
