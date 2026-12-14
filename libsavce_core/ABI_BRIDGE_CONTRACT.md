# SAVCE `libsavce_core` Cross-Repo ABI Bridge Contract (Phase 3B)

This document specifies the canonical zero-float C11 conversion contracts in
`libsavce_core/include/savce_v2_bridge.h` and `libsavce_core/src/savce_v2_bridge.c`
that resolve cross-repo ABI findings `#64 #1`, `#64 #4`, and `#64 #5` without
breaking SAVCE's existing 112-byte `savce_revision_pin_t` or 376-byte
`savce_observer_return_t` wire layouts.

---

## 1. Kleene $\mathcal{K}_3$ & 4-Valued `OperationalLTS` Bridge (`#64 #1`, `#79`)

### Wire Enum Disambiguation

| Semantic Value | SAVCE `savce_kleene3_t` | Virtual Layer `vl.triad.K3` (`savce_vl_k3_t`) | Canonical Wire String |
| :--- | :---: | :---: | :---: |
| False / Refuted | `0` (`SAVCE_KLEENE_FALSE`) | `0` (`SAVCE_VL_K3_FALSE`) | `"false"` |
| Unknown / Neither | `2` (`SAVCE_KLEENE_UNKNOWN`) | `1` (`SAVCE_VL_K3_UNKNOWN`) | `"unknown"` |
| True / Supported | `1` (`SAVCE_KLEENE_TRUE`) | `2` (`SAVCE_VL_K3_TRUE`) | `"true"` |

**Rule:** Never pass raw `savce_kleene3_t` integers across FFI into `The Virtual Layer`.
Always convert via `savce_kleene3_to_vl_k3()` / `savce_vl_k3_to_kleene3()` or serialize via
`savce_vl_k3_to_str()` / `savce_vl_k3_from_str()`. Any out-of-range byte fails closed to `UNKNOWN`.

### 4-Valued `Evidence` Injection ($\Phi: \mathbb{B}^2 \hookrightarrow \mathcal{K}_3 \times \mathbb{B}$)

Matching `VLMath.Core.OperationalLTS.Evidence.toKleene3WithConflict_injective` (`#79`),
`savce_vl_evidence4_t` (4 bytes) carries `(vl_k3, conflict_h1)` where `conflict_h1 = 1`
binds CellularSheaf $H^1 > 0$:

| `(supports, refutes)` | `vl_k3` (`savce_vl_k3_t`) | `conflict_h1` | Meaning |
| :---: | :---: | :---: | :--- |
| `(0, 0)` | `SAVCE_VL_K3_UNKNOWN` (`1`, `"unknown"`) | `0` | No evidence (`neither`) |
| `(1, 0)` | `SAVCE_VL_K3_TRUE` (`2`, `"true"`) | `0` | Supported |
| `(0, 1)` | `SAVCE_VL_K3_FALSE` (`0`, `"false"`) | `0` | Refuted |
| `(1, 1)` | `SAVCE_VL_K3_UNKNOWN` (`1`, `"unknown"`) | `1` | Conflict ($H^1 > 0$, blocks acceptance) |

`savce_vl_evidence4_to_bits()` rejects any pair outside $\operatorname{im}(\Phi)$
(e.g. `vl_k3 != UNKNOWN` with `conflict_h1 == 1`).

---

## 2. `savce_revision_pin_t` $\leftrightarrow$ `FileVisor` `RevisionPin` Bridge (`#64 #5`)

SAVCE's core `savce_revision_pin_t` (112 bytes) remains unchanged for backward WAL
compatibility. Full `FileVisor` / `vl.handles` metadata is carried by the 200-byte
`savce_filevisor_pin_bridge_t` envelope:

| `FileVisor` / `vl.handles` Field | `savce_filevisor_pin_bridge_t` Field | Encoding / Domain Separation |
| :--- | :--- | :--- |
| `source_id` | `source_id_sha256[32]` | `SHA-256("filevisor.source_id\0" \|\| source_id)` |
| `revision_id` | `revision_id_sha256[32]` | `SHA-256("filevisor.revision_id\0" \|\| revision_id)` |
| `strength` (`unknown`/`weak`/`strong`) | `strength` (`0`/`1`/`2`) | `savce_pin_strength_to_str()` / `savce_pin_strength_from_str()` |
| `etag` | `savce_pin.etag_hash[32]` | `SHA-256("filevisor.etag\0" \|\| etag)` |
| `size` | `object_size_bytes` + `has_size` | `uint64_t` (`0` when `has_size == 0`) |
| `last_modified` | `last_modified_epoch_s` + `has_last_modified` | integer UTC seconds (`0` when absent) |
| SAVCE core fields | `savce_pin` (`source_revision`, `high_water_epoch`, `ground_digest[32]`, `intention_digest[32]`) | Exact 112-byte `savce_revision_pin_t` |

- `savce_filevisor_pin_is_strong_verified()` enforces fail-closed strong ETag gating
  (`strength == SAVCE_PIN_STRENGTH_STRONG` and non-zero `etag_hash`).
- `savce_filevisor_pin_hash()` computes the domain-separated endian-independent digest
  `SHA-256("savce.filevisor-pin-bridge.v1\0" || canonical_120B_wire)`.
