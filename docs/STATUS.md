# S.A.V.C.E — Verified Scorecard, Boundaries, and Negative Certificates

This document preserves the component verification scorecard and recorded empirical/negative boundaries moved out of `README.md`.

## Verified Scorecard and Boundaries

| Dimension | Status | Measured Evidence and Scope Boundaries |
|---|---|---|
| **Dual-Language Receipt Purity** | Verified locally (`verifiers/audit_savce_receipts.py` and `.mjs`) | Both zero-import Python and Node.js auditors verify **57/57** certification and stage receipts (`39` `*final_audit_certification.json` + `18` `*_receipt.json`) strictly zero-float under T-06 raw-token scanning plus `MANIFEST.json`. Boundary: 7 non-receipt telemetry/warm-lift JSON tables (`eg2_lora_mrl_bundle.json`, `eg2_tier2_koopman_hankel_table.json`, `00_specs/eg2_*_report.json`, `savce_v2_master_certification.json`) retain raw FP telemetry/weights and remain separated from certification receipts. |
| **Portable Zero-Float `libsavce_core` and v2 Stack** | Verified source locally; certified on Linux/WSL2 | 27 surfaced C11 source/header/test and Verilog RTL files (`dual_auditor_v5.c`, `savce_wal_v2.c`, `savce_sha256_{portable,shani}.c`, `savce_ground_abi.c`, plus v2 `eg2_runtime.c`, `vipc_transport.c`, `vlk_compactor.c`, `istar_holonomy.{c,v}`, `savce_v2_bridge.c`). Local check confirms `0` `float`/`double`/`<math.h>` tokens; Linux `objdump` checks confirmed `0` FP opcodes and `0` `libm` links. Archived Consolidation v1 (`6979d4c4...490`) and Gate 4 (`9872d095...e3f`) recorded `14.4M entries/s` binary SHA-NI WAL auditing on Linux hardware. |
| **Precision Stratification Floor (`T-31`)** | Empirical boundary | Discrete topological channels (`2I^3`, 600-cell $K_5$ Soft-List, 5-adic VL5Q) sustain `99.2%`–`100%` accuracy at INT4; continuous metric NOC-002 routing requires `>= INT8` under the FWHT-32 Parseval envelope (INT4 fails closed to `0%` certificates). |
| **Negative Certificates (`T-12`, `T-09` V1)** | Explicitly logged | Static $\mathrm{SU}(2)$ Wilson-loop probes and continuous $S^7$ flows do not break Bläser's $\tilde{O}(2^{n/2})$ BQP isotropic subspace wall above $n = 12$ (`T-12`). Unclipped CUSUM without held-out certification degrades below always-passive baseline (`T-09`). |

## Master Archives and Logs

- Master continuity index: [../00_SAVCE_Master_Index_and_Continuity_Log.md](../00_SAVCE_Master_Index_and_Continuity_Log.md)
- Transform discovery log: [../DISCOVERY_LOG_TRANSFORMS.md](../DISCOVERY_LOG_TRANSFORMS.md)
- Stage 3–40, Consolidation v1, and Gate 4 workspace kits: `EG2_Workspace_Swarm_SAVCE/`, `46_savce_pix_v2_eg2_swarm_build/`, `02_Exploration_Lab_Notes_and_Suites/`, `04_PIX_001_to_013_SAVCE_External_Navigation_and_Structure/`.
