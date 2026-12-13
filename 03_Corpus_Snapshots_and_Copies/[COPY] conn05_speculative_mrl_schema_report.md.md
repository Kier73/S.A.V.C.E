# Cross-Corpus Connection \#5: Unified `vl.speculative-realizer.v1` Schema & MeshBroker Adapter

**Date:** December 6, 2026  
**Schema:** `vl.speculative-realizer.v1` (Schema \#21, extending VL-E Stage 14's 20 zero-import schemas)  
**Coupled Corpora:**

- **VL-E Agent Runtime Stage 14** (`verifiers/audit.py`, `verifiers/audit.mjs`, `adapters/fab16m_mesh/fabric.py`, `python/vl/daemon.py::MeshBroker`)  
- **Wave 14 Think Tank \#1** (`ecpu_thinktank_persistent_pthread_dram_v1.0.py`, `thinktank_persistent_pthread_qwen15b_specdec_20261206.json`)

## 1\. Mathematical Unification: Active-Look Precision-Narrowing

FAB-16M Matryoshka coarse-to-fine routing (`128d -> 256d`) and Wave 14 lossless speculative decoding (`Qwen2.5-0.5B-Instruct -> Qwen2.5-1.5B-Instruct`) instantiate the identical **Active-Look Precision-Narrowing** operator:

- A low-precision proposer \$\\mathcal{P}\_{\\text{coarse}}\$ of precision rank \$r\_p\$ proposes candidate set \$C\$ (`|C| = proposed_count`).  
- An exact higher-precision realizer \$\\mathcal{R}\_{\\text{fine}}\$ of precision rank \$r\_f \> r\_p\$ verifies every proposed element fail-closed (`verified_count == proposed_count`), accepting subset \$A \\subseteq C\$ (`0 <= accepted_count <= verified_count`) with zero logit divergence (`max_logit_diff_ulp == 0`, `lossless_exact === true`) and unanimous SHA-256 output parity across all participating substrates.

| Dimension | FAB-16M MRL Routing (`mrl_coarse_to_fine`) | Wave 14 SpecDec (`specdec_cross_model`) |
| :---- | :---- | :---- |
| Proposer \$\\mathcal{P}\_{\\text{coarse}}\$ | `eg2_mrl_128d` (rank `128`) | `Qwen2.5-0.5B-Instruct-Q4_G64` (rank `500`, 265.25 MiB L3-resident) |
| Realizer \$\\mathcal{R}\_{\\text{fine}}\$ | `fab16m_mrl_256d_exact` (rank `256`) | `Qwen2.5-1.5B-Instruct-Q4_G64-2T-pthread` (rank `1500`, 828.59 MiB DRAM) |
| Shared Space Digest | SHA-256 of 24-bit `16,777,216` FAB-16M space | Shared Qwen2.5 tokenizer SHA-256 `c0382117ea329cdf...` (151,936 vocab) |
| Verified Substrates | `node_wasm`, `python_exact`, `rust_native` | `ecpu_avx512_vnni`, `ecpu_pthread_1t`, `ecpu_pthread_2t_fused` |
| Exactness Invariant | Bit-identical VLKC step (`0` ULP) | `max_logit_diff = 0.0` (`0` ULP, 1T \== 2T pthread & batched VNNI) |

## 2\. Canonical Schema (`vl.speculative-realizer.v1`) & Zero-Float Design

`vl.speculative-realizer.v1` conforms strictly to `canonical-metadata-v1` (20 exact top-level ASCII keys, safe integers `|v| <= 2^53 - 1`, zero floats, domain-separated SHA-256 `domain_digest("vl.speculative-realizer.v1", body)`):

- **Zero-Float Encoding:** Acceptance rate is encoded as exact integer PPM (`acceptance_rate_ppm == (accepted_count * 1_000_000) // proposed_count`), and logit divergence as exact integer ULPs (`max_logit_diff_ulp == 0`).  
- **Cross-Language Float-Token Trap Closed:** In JavaScript, `Number.isInteger(0.0)` evaluates to `true`. Both `conn05_speculative_mrl_schema_audit_mjs.mjs` and the Stage 14 `audit.mjs` patch enforce `scanStrictJsonTokens(raw, true)` on `vl.speculative-realizer.v1`, rejecting raw JSON float tokens including `0.0`, `-0`, and scientific notation identically to Python's `parse_float` rejection.  
- **MeshBroker Realizer Adapter (`conn05_speculative_mrl_schema_mesh_adapter.py`):** Mirrors Stage 14 `daemon.py::MeshBroker` (`register_realizer`, `execute_narrowing`, `status`) with unified entry points `run_mrl_coarse_to_fine_route` and `build_specdec_receipt_from_wave14_evidence`, enforcing fail-closed refusal (`SpeculativeMeshError`) on logit mismatch, unverified draft acceptance, rank inversion, or realizer hash divergence.

## 3\. Parity Verification & Test Results

All 17 test cases were executed across **4 independent auditor binaries** (`conn05_speculative_mrl_schema_audit_py.py`, `conn05_speculative_mrl_schema_audit_mjs.mjs`, patched Stage 14 21-schema `audit_patched.py`, and patched Stage 14 21-schema `audit_patched.mjs`), plus legacy 20-schema `--selftest` regression checks and `SpeculativeMeshBrokerAdapter` fail-closed tests:

- **Stage 14 Legacy 20-Schema Selftest:** `PASS` in both `audit_patched.py` and `audit_patched.mjs` (zero regressions across all 20 existing schemas).  
- **4-Way Verdict & Canonical-JSON Parity:** **17 / 17 (100%)** exact parity across Python and Node.js.  
- **MeshBroker Adapter Lifecycle:** **5 verified** (`P01`–`P05`) and **3 fail-closed refusals** (`logit_mismatch_ulp1`, `unverified_draft_accept`, `1t_2t_parity_divergence`).

| Case ID | Expected | 4-Way Parity | Result / Receipt Digest Prefix |
| :---- | :---- | :---- | :---- |
| `P01_mrl_128d_to_256d_3way` | ACCEPT | 100% | `PASS` (`1df9090e91a8d629...`, 4/8 \= `500000` ppm) |
| `P02_specdec_wave14_K2` | ACCEPT | 100% | `PASS` (`3566f7a0f1195c0f...`, 92/196 \= `469387` ppm) |
| `P03_specdec_wave14_K3` | ACCEPT | 100% | `PASS` (`8aea814afe5b6280...`, 103/260 \= `396153` ppm) |
| `P04_specdec_wave14_K4` | ACCEPT | 100% | `PASS` (`5cb8173866c2028f...`, 105/334 \= `314371` ppm) |
| `P05_specdec_wave14_K5` | ACCEPT | 100% | `PASS` (`133607a652caa7c6...`, 108/399 \= `270676` ppm) |
| `N01_logit_mismatch_ulp_nonzero` | REJECT | 100% | REJECTED (`max_logit_diff_ulp: 1`) |
| `N02_lossless_exact_false` | REJECT | 100% | REJECTED (`lossless_exact: false`) |
| `N03_unverified_draft_accept_short_verify` | REJECT | 100% | REJECTED (`verified_count: 100 < 196`) |
| `N04_unverified_draft_accept_over_accept` | REJECT | 100% | REJECTED (`accepted_count: 197 > 196`) |
| `N05_float_leakage_fractional` | REJECT | 100% | REJECTED (`469387.5` float token) |
| `N06_float_leakage_zero_point_zero` | REJECT | 100% | REJECTED (`0.0` float token in both Py & JS) |
| `N07_schema_tampering_wrong_id` | REJECT | 100% | REJECTED (`vl.speculative-realizer.v2`) |
| `N08_schema_tampering_extra_key` | REJECT | 100% | REJECTED (extra `injected_field` key) |
| `N09_receipt_digest_tampering` | REJECT | 100% | REJECTED (digest mismatch after 1-bit flip) |
| `N10_precision_rank_inversion` | REJECT | 100% | REJECTED (`256 -> 128` rank inversion) |
| `N11_realizer_parity_divergence` | REJECT | 100% | REJECTED (`ecpu_pthread_2t_fused` hash drift) |
| `N12_acceptance_rate_ppm_forgery` | REJECT | 100% | REJECTED (`acceptance_rate_ppm` off by \+1) |

## 4\. Deliverables

All artifacts are uploaded to Google Drive folder `1NoTT6FhxLAjUrnKrMN68cEDgx-yrOO2U` under prefix `conn05_speculative_mrl_schema_`:

- `conn05_speculative_mrl_schema_spec.json` — Formal 20-key Schema \#21 specification  
- `conn05_speculative_mrl_schema_audit_py.py` — Zero-import Python auditor  
- `conn05_speculative_mrl_schema_audit_mjs.mjs` — Zero-import Node.js ESM auditor  
- `conn05_speculative_mrl_schema_stage14_patches.diff` — Unified diff patching Stage 14 `audit.py` and `audit.mjs`  
- `conn05_speculative_mrl_schema_mesh_adapter.py` — Unified `MeshBroker` Active-Look Precision-Narrowing adapter  
- `conn05_speculative_mrl_schema_parity_suite.py` — End-to-end 4-way parity test suite  
- `conn05_speculative_mrl_schema_evidence.json` — Machine-readable JSON evidence (SHA-256: `eb98558a104cd11bbfa22bcffda318fd030d3d7f4029544d3cd6cf9ea27dc9c2`)  
- `conn05_speculative_mrl_schema_report.md` — This report