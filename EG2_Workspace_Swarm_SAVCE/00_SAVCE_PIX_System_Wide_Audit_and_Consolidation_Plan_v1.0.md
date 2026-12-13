# SAVCE × PIX System-Wide Audit & Consolidation Plan (Stages 1–40 / PIX-001–014)

- **Date**: December 12, 2026  
- **Scope**: End-to-end audit of intent, verified function, unconnected runtime silos, tautological/synthetic tests, and self-imposed engineering boundaries across SAVCE Stages 1–40 and PIX-001 through PIX-014.

## 1\. Executive Assessment: Intent vs. Function vs. Verified Capability

Across 40 stages of SAVCE and 14 explorations of PIX, the project has built reproducible, zero-float C11 primitives across arithmetic determinism, `HTTP 206` range paging, multi-observer mTLS authentication, Sheaf \$H^1\$ conflict preservation, Moore/Hopcroft transition-congruence minimization, WAL64 crash-tail truncation, and sparse Copy-on-Write (CoW) weight overlays.

However, rapid stage-by-stage progression created **four structural liabilities** that must be consolidated before any further feature expansion:

1. **Four Unconnected Runtime Silos**: No single binary or live process graph executes the full SAVCE × PIX loop. Stage 28 (15-of-15 daemon), Stage 37 (1 GiB 4-shard CoW \+ 4-ISA fleet), Stages 38–40 (each track built as an isolated standalone binary with zero cross-track `#include`s), and the PIX Python/browser front end do not yet communicate end-to-end.  
2. **WAL64 Wire-Format & Crypto ABI Fragmentation**: Stages 16–37 write 64-byte `SAV6` records verified by `dual_auditor_v4`; Stages 38–40 forked into incompatible 256-byte, 1-based records (`SAVCE401`, etc.) and stopped running `dual_auditor_v4`. Within Stage 40 alone, Tracks 40.1, 40.2, and 40.3 independently defined three incompatible SHA-256 context structs and disjoint receipt/graph ABIs.  
3. **Tautological & Synthetic Verification Shortcuts**:  
   - **Stage 40.2 ("Zero Catastrophic Forgetting")**: Epoch 1 trained experts `0..31` (`val_code_purity`) and Epoch 2 unlocked strictly disjoint experts `32..47` (`val_nav_drift`). Because parameter subsets were disjoint by construction, `val_code_purity` NLL (`3,173`) was mathematically guaranteed unchanged regardless of Fisher regularization. In addition, `pix011_drift.c` hardcoded `rcpt->effect_committed = true` (making the failure branch of `effect_prediction_separated` logically unreachable), used `splitmix64` PRNG synthetic data, and read `16 KiB` pages only to unpack `128 B` (99.2% padding).  
   - **Stage 40.1 (Self-Declared Pixel Guard & Hardcoded Thresholds)**: Gate 1 injected the literal constant `1,470,000 ppm > 400,000 ppm`; Gate 5 checked a caller-populated `raw_pixel_bytes` integer field rather than inspecting a transport payload; witnesses hashed local proposal structs rather than external observer signatures.  
   - **Stage 40.3 (Analytical Graph & Local Falsification Loop)**: `tc_build_structural_memory_256()` synthesized a modular product graph guaranteed by construction to collapse `256 -> 16` rather than reading `stage40_1_wal64.bin`; `test_falsification.c` checked a local 1-step loop rather than invoking the core recursive replay verifier.  
   - **Stages 35.3, 36.2, 37.1 (Fixed Self-Healing Template)**: Replayed the same 4 pre-planted defect classes in deterministic order (`4 -> 3 -> 2 -> 1 -> 0`) rather than repairing randomized unseen defects.  
   - **Stage 38.1 / 38.2 / 39.1**: Fixed tile masks (`8/64 = 87.50%`), 4-hypothesis toy world with hardcoded `+2,000 us` sleep flip, and loopback synthetic `GroundMorphism` structs rather than live PNG/DOM/accessibility captures.  
4. **Unmounted 1 GiB Model, Emulation-Only Cross-ISA, & Pending Obligations**:  
   - Stage 40.2 fell back to a synthetic `16 MiB` base after VM reset instead of mounting Stage 32.1's `1 GiB` real-corpus model.  
   - `AArch64` and `RISC-V` have only run under user-mode QEMU on `x86_64` with an `x86_64` loopback TLS sidecar (`eg2_mtls_bridge_x86_64_v35`); no real multi-host `tc netem` packet loss, asymmetric network partitions, or physical clock skew have been tested.  
   - `pixel-multifield.yml` CI for PIX-012..014 remains pending; Exploration 03–10 Verilog RTL has not been simulated in `iverilog`/`Yosys`; Stage 16.3 Deferred Limit 5 (`seccomp-bpf` \+ namespace sandboxing for hot-swapped `.so` kernels) remains open; `03_SAVCE_Integration_Synthesis` §2 misstated Stage 32.1's `49 ppm` RAM ratio as an error rate (actual drift was `0`).

## 2\. Self-Imposed Boundaries: Necessary vs. Engineering Convenience

| Boundary | Classification | Remediation |
| :---- | :---- | :---- |
| Zero-FP arithmetic in deterministic core | **Mathematically necessary** for cross-ISA bit-exactness | Enforce strictly on deterministic core `.o`/`.text` symbols; do not waste effort fighting static glibc startup FP symbols |
| Finite 64-state / 4-hypothesis / 256-state fixed caps | **Engineering convenience** | Parameterize graphs dynamically (`>= 4,096` states, `>= 64` hypotheses, external deserialization API) |
| Fixed 64-expert `uint64_t` bitmasks & `MAX_EPOCHS = 3` | **Engineering convenience** | Replace with multi-word bitsets / sparse sorted index lists and unbounded epoch chains |
| Incompatible 64-byte `SAV6` vs. 256-byte Stage 38–40 WAL | **Engineering convenience** | Unify under `savce_wal_v2.h` (64-byte canonical header \+ TLV payload) audited by a single `dual_auditor_v5` |
| Loopback `127.0.0.1` TLS & sleep-based jitter | **Engineering convenience** | Multi-namespace / multi-host deployment under `tc netem` loss/jitter and asymmetric `iptables` partitions |
| Three incompatible SHA-256 & receipt ABIs in Stage 40 | **Engineering convenience** | Extract one shared `libsavce_core` (`savce_sha256.h`, `savce_wal_v2.h`, `savce_ground_abi.h`) linked by all tracks |

## 3\. Four-Gate Consolidation Plan (Pre-Expansion Freeze)

Before adding Stage 41 or any new capability, execute these four consolidation gates in order:

1. **Gate 1 — Shared Core ABI, Unified WAL, & Doc/CI Hygiene**:  
   - Create `libsavce_core` (single SHA-NI/portable SHA-256 ABI, unified `savce_wal_v2.h`, canonical `GroundMorphism` / `RevisionPin` / `EffectReceipt` structs, and `dual_auditor_v5` auditing both legacy 64-byte and v2 WALs).  
   - Pin green CI for PIX-012..014 in `pixel-multifield.yml` and fix the `49 ppm` RAM-vs-error misstatement in `03_SAVCE_Integration_Synthesis`.  
2. **Gate 2 — Replace Every Tautological / Synthetic Test with Adversarial Oracles**:  
   - Non-disjoint continual learning (`>= 50%` expert overlap between Task A and Task B on real corpus data \+ unregularized Fisher ablation) mounted against a real `O_RDONLY` base (no 99.2% page padding).  
   - Live dynamical predictor residuals (including near-threshold `395,000–405,000 ppm` noise) into `StructuralMemory`; actual byte-buffer inspection at the transport boundary for raw-pixel rejection; real multi-step core replay verifier in congruence falsification; held-out mutation fuzzer for self-healing C11 builds; `>= 64`\-hypothesis / `>= 16`\-probe heavy-tailed Pareto inquiry verified against an exact oracle.  
3. **Gate 3 — Single Unified End-to-End Runtime Graph**:  
   - Link `38.1 -> 39.1/39.2 -> 38.2/38.3 -> 40.1/40.3 -> 40.2 -> 39.3 -> dual_auditor_v5` into one live multi-process graph over real PNG \+ DOM/accessibility captures via FileVisor HTTP `206`, proving one unbroken cryptographic chain from external byte range to CoW epoch commit and PIX-005 action settlement.  
4. **Gate 4 — Break Single-VM & Emulation Boundaries**:  
   - Native ARM64 / RISC-V quorum execution (no QEMU, no x86\_64 TLS sidecar), multi-host `tc netem` \+ asymmetric partition chaos, `seccomp-bpf` sandboxed `.so` hot-swap \+ GCC/Clang differential builds, and host-side `iverilog`/`Yosys` RTL verification.