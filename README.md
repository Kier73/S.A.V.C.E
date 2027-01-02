# S.A.V.C.E (Substrate Agnostic Virtual Computation Explorations)

SAVCE defines zero-float fixed-point arithmetic laws, dual-language receipt auditors, portable C11 verification primitives, and holonomy transform libraries shared across the Virtual Layer ecosystem. It inspects JSON receipts, manifests, and holonomy transform payloads, and it outputs deterministic pass/refusal audits and zero-float capability receipts.

| Field | Value |
|---|---|
| Ecosystem role | Zero-float audit standard, portable C11 verification core (`libsavce_core`), and holonomy transform library (`savce.holonomy-transform-library`). |
| Status | Verified locally (13 pytest tests pass; 57/57 receipts pass both Python and Node.js zero-float auditors; `MANIFEST.json` verified). |
| Runtime | Python >=3.10 (zero third-party dependencies), Node.js >=18 (`verifiers/audit_savce_receipts.mjs`), optional Linux GCC C11 (`-mno-sse`). |
| Verification | `python -m pytest -q && python verifiers/audit_savce_receipts.py && node verifiers/audit_savce_receipts.mjs` |
| Upstream / Downstream | `I_star` (optional) -> `V.I.P`, plus shared zero-float laws across `vDNA-Lang`, `VLD Genomic-Algebra`, and `Virtual Layer Observer`. |

## Implemented Behavior

- Enforces SAVCE Theorem T-06 raw-token JSON float rejection across all 57 repository certification and stage receipts (`39` `*final_audit_certification.json` and `18` `*_receipt.json`) in independent zero-import Python (`verifiers/audit_savce_receipts.py`) and Node.js (`verifiers/audit_savce_receipts.mjs`) auditors.
- Verifies `MANIFEST.json` domain-separated SHA-256 integrity, byte sizes, file hashes, and `contains_float: false` across all tracked repository files.
- Surfaces 27 portable zero-float C11 source/header/test and Verilog RTL files in `libsavce_core/` (`dual_auditor_v5.c`, `savce_wal_v2.c`, `savce_sha256_portable.c`, `savce_ground_abi.c`, and v2 bridge modules) with zero `float`, `double`, or `<math.h>` tokens.
- Evaluates Gate-2a polyploid zero-forgetting checks (`verifiers/gtnd_polyploid_gate2a.py`) against sibling `I_star` and `VLD Genomic-Algebra` primitives.
- Exports the 15-key zero-float capability manifest (`capabilities/savce.holonomy-transform-library.capability.json`).

## Scope and Non-Claims

- Seven non-receipt telemetry and warm-lift JSON files (`eg2_lora_mrl_bundle.json`, `eg2_tier2_koopman_hankel_table.json`, `00_specs/eg2_*_report.json`, `savce_v2_master_certification.json`) retain raw floating-point telemetry and stay separated from zero-float certification receipts.
- Compiled C11 zero-FP disassembly (`objdump`) and SHA-NI WAL throughput figures in [docs/STATUS.md](docs/STATUS.md) apply to Linux GCC builds and archived Consolidation v1 / Gate 4 receipts; they do not execute on native Windows MSVC.
- Negative certificates are preserved in [docs/STATUS.md](docs/STATUS.md): static $\mathrm{SU}(2)$ Wilson-loop probes do not bypass the $\tilde{O}(2^{n/2})$ BQP isotropic subspace bound above $n = 12$ (`T-12`), and unclipped CUSUM without held-out certification underperforms passive baselines (`T-09`).
- Precision stratification (`T-31`) confines INT4 tolerance to discrete topological channels; continuous metric NOC-002 routing requires at least INT8.

## Verification

Run the conformance test suite and both standalone zero-import receipt auditors from the repository root:

```sh
python -m pytest -q
python verifiers/audit_savce_receipts.py
node verifiers/audit_savce_receipts.mjs
```

Observed results on cold local runs:

- `python -m pytest -q`: `13 passed` (`0 failed`).
- `python verifiers/audit_savce_receipts.py`: `[AUDIT PASS] 57/57 SAVCE certification & stage receipts ... strictly zero-float (T-06)` and `MANIFEST.json verified`.
- `node verifiers/audit_savce_receipts.mjs`: `[NODE AUDIT PASS] 57/57 SAVCE certification & stage receipts strictly zero-float (T-06)` and `MANIFEST.json verified`.

Optional Linux/WSL2 portable C11 zero-float build:

```sh
gcc -O3 -std=c11 -Wall -Wextra -Werror -mno-sse -mno-sse2 -mno-mmx -mno-80387 \
  -Ilibsavce_core/include \
  libsavce_core/src/savce_sha256_portable.c \
  libsavce_core/src/savce_ground_abi.c \
  libsavce_core/src/savce_wal_v2.c \
  libsavce_core/src/dual_auditor_v5.c \
  -o dual_auditor_v5
```

## Architecture and Entrypoints

| Path | Responsibility | Primary Interface / Output |
|---|---|---|
| `verifiers/audit_savce_receipts.py` | Standalone zero-import Python T-06 receipt and `MANIFEST.json` auditor | CLI exit `0` / `[AUDIT PASS]` |
| `verifiers/audit_savce_receipts.mjs` | Standalone zero-import Node.js T-06 receipt and `MANIFEST.json` auditor | CLI exit `0` / `[NODE AUDIT PASS]` |
| `verifiers/gtnd_polyploid_gate2a.py` | Gate-2a polyploid zero-forgetting verifier bridged to `I_star` | Python module tested by `tests/` |
| `libsavce_core/` | Portable zero-float C11 ABI, SHA-256, WAL64 v2, and `dual_auditor_v5` | C11 sources and headers |
| `capabilities/` | Capability envelope for SAVCE holonomy transforms | `savce.holonomy-transform-library.capability.json` |
| `tests/` | Dual-auditor, C11 purity, capability, and Gate-2a pytest suites | `test_savce_conformance.py`, Gate-2a tests |
| `MANIFEST.json` | Canonical zero-float SHA-256 repository manifest | Verified by both auditors |
| `01_Theorem_Docs_and_Maps/` | Theorem Compendium (`T-01` through `T-31`) and substrate maps | Formal notes |
| `EG2_Workspace_Swarm_SAVCE/` | Stages 3–40, Consolidation v1, Gate 4 RTL/HW kits, and ledger | Certified archives and receipts |
| `docs/THEORY.md` | Governing mathematical laws (`T-07`, `T-14`, `T-18`–`T-30`, WAL64) | Reference documentation |
| `docs/STATUS.md` | Verified scorecard, boundaries, and negative certificates (`T-09`, `T-12`, `T-31`) | Reference documentation |

## Terminology

| Virtual Layer Term | Standard Equivalent | Meaning in This Repo |
|---|---|---|
| Zero-Float Purity (`contains_float == False`) | Exact integer / Q16.16 determinism policy | Raw-token JSON float rejection (`T-06`) and saturating ties-to-even Q16.16 arithmetic (`T-14`). |
| Zero-Import Standalone Auditor | Independent stdlib verifier | `audit_savce_receipts.py` and `audit_savce_receipts.mjs` verify all receipts and `MANIFEST.json` with zero runtime imports. |
| Sheaf $H^1$ Obstruction | Global consistency / cycle conflict detector | Exact disagreement indicator (`T-07`) emitting `STATUS_CONFLICT` and forbidding majority voting. |
| RevisionPin | Immutable version-and-content binding | Strong-ETag and content-hash tuple preventing silent remote byte drift. |
| Capability Envelope | Signed, typed cross-repo manifest | 15-key manifest exporting `savce.holonomy-transform-library`. |

## Related Repositories

- `I_star`: Optional upstream dependency (`istar.holonomy-seal-verifier`) supplying binary icosahedral group tables and `istar8_2i_u64` holonomy seals.
- `V.I.P`: Downstream consumer of `savce.holonomy-transform-library`.
- `vDNA-Lang`, `VLD Genomic-Algebra`, and `Virtual Layer Observer`: Inherit SAVCE Day-0 zero-float purity (`T-06`, `T-14`) and dual-auditor rules.
- `The Virtual Layer`: Hosts the workspace-wide conformance validator (`vl.capability_conformance`).
- Theory, full continuity log, and scorecard boundaries live in [docs/THEORY.md](docs/THEORY.md), [docs/STATUS.md](docs/STATUS.md), and [00_SAVCE_Master_Index_and_Continuity_Log.md](00_SAVCE_Master_Index_and_Continuity_Log.md).
