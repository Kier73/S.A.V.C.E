# Stage 16 Phase 1: Independent Limits & Capability Expansion Audit

**Auditor Posture**: Zero-Trust Architecture Auditor (Read-Only on Stage 15 Artifacts)  
**Audit Date**: 2026-12-11  
**Probed Baseline**: `/tmp/stage15_ultrametric_quorum/` (`STAGE15_CERTIFIED_PASS`, `64` artifacts, `17` ELFs, `0` FP ops, `0` `libm`)  
**Probe Suite**: `/tmp/stage16_external_frontier/stage16_3_limits_and_expansion_audit/run_stage16_limits_probes.py`

---

## Executive Verdict: Has SAVCE Earned Expansion?

**Yes—selectively, and only where its mathematical invariants are protected by deterministic airlocks.**

Across Stages 1–15, SAVCE's five self-imposed constraints did real work: they prevented silent IEEE-754 drift, forced hardware-level mastery of AVX-512/GFNI/SHA-NI, and proved bit-exact Byzantine quorum execution, reproducible hot-swap, and 5-adic sheaf consensus on live silicon. However, direct falsification probes against Stage 15 show that **three of those constraints have now flipped from protective scaffolding into hard ceilings** that block external navigation, real-world data ingestion, and genuine general-purpose modeling—while **two sub-invariants remain load-bearing and must never be broken**.

| Limit | Core Sub-Boundary | Verdict | Why (Measured Evidence) |
| :---- | :---- | :---- | :---- |
| **1\. Absolute Zero-Float** | Runtime inference, 5-adic routing, Sheaf/Fiedler, WAL64, auditors | **KEEP** | Load-bearing invariant for 3-mode bit-exactness (`0` drift across scalar/1T/2T) and cross-node `SHA-NI` consensus across all `17` Stage 15 ELFs. |
| **1\. Absolute Zero-Float** | Offline pre-training & external JSON/scientific float ingestion | **SHED NOW** | Pure-Python integer QAT runs at `12,265 kMACs/s`—`801x` below Stage 15.2's `454M` scale. A **decimal-string-to-rational airlock** passed `5/5` exact round-trips on external float payloads (`199.95`, `44.6921`, `-12.375`, `0.9875`, `0.000125`) with `0` IEEE-754 ops inside SAVCE. |
| **2\. Single-Host `fork()`/`mmap()`** | External read-only HTTP/JSON/file navigation & real TCP/TLS transport with batched epochs | **SHED NOW** | Stage 15.1 has `0` sockets (`fork=3, mmap=2`). Measured loopback TCP 64B RTT is `20.75 µs`. Per-token lockstep collapses from `3,075 tok/s` to `754 tok/s` (`1 ms` LAN) and `28 tok/s` (`35 ms` WAN); batching `B=64` tokens/epoch recovers `1,146 tok/s` across `35 ms` WAN. **Prerequisite**: unify `wal64_abi.h` first (Stage 15.1 & 15.3 `dual_auditor_v3` currently fail cross-audit with `rc=1`). |
| **3\. Toy Fixed Vocab & Zero KV-Cache** | Byte-level BPE (`>= 8k–32k` vocab, UTF-8 safe) & integer KV-cache attention | **SHED NOW** | Stage 15.2 (`454M`) has `vocab=1024` and **`0` KV-cache/attention refs**. Stage 15.4 maps inputs to `20` fixed concepts over `1,532` corpus words, hitting **`74.47%` token OOV (`87.83%` unique-word OOV)** on `/usr/include/{stdint,stdio}.h` and **`77.02%` token OOV** on real HTTP/JSON/SQL/UTF-8 payloads (silently dropping non-ASCII UTF-8 bytes). |
| **4\. Static `K_7` & Sync Round-Lock** | Dynamic open-world membership (`N > 8`, join/leave, async WAN) | **DEFER** | Stage 15.3 `wal_frame64_t` hardcodes `uint8_t` bitmasks (max `8` nodes, `0` reconfig ops), and Regime 5 multi-bridge Chimera `kuramoto_r_q16 = 55,742` sits just `3,240` Q16 units (`4.9%`) below Stage 15.1's `58,982` lock threshold. Defer dynamic membership until a unified epoch-tagged view-change ABI (`uint64_t` masks \+ Sheaf-gated reconfig) is proven. |
| **5\. Single-Step Compiler Trust & Synthetic Data** | Real external data grounding & multi-step read-only tool ingestion | **SHED NOW** | Stage 15.4 trained on `0` real external records (`1,210` synthetic, `49.33%` unique-response ratio). Ingesting real external C headers, web docs, and public datasets through an attested airlock is earned now. |
| **5\. Single-Step Compiler Trust & Synthetic Data** | Autonomous multi-toolchain / untrusted external C library hot-swap | **DEFER** | `-march=x86-64-v4` fails to compile Stage 15.1's emitted kernel (`rc=1`), `-march=x86-64-v4 -mavx512vnni -mavx512vpopcntdq` diverges in SHA-256 (`6596cc06...`) from `-march=native` (`1fdda7b1...`), `-O2` diverges from `-O3`, and `clang` is absent on this VM. Defer untrusted external code hot-swap until explicit portable `-march` pinning \+ seccomp/namespace sandboxing \+ multi-compiler differential checks exist. |

---

## Detailed Quantitative Findings Across All 5 Limits

### Limit 1: Absolute Zero-Float (`0` FP Ops Everywhere)

- **What Must Stay (`KEEP`)**: All runtime execution (`k7_ultrametric_moe_service_v15`, `libeg2_ultrametric_moe_400m_v15.so`, `ecpu_rcpu_asymmetric_chimera_v15`, `eg2_umoe_specialist_eval_v15`, `dual_auditor_v3`) must remain strictly `0` FP / `0` `libm`. This is what guarantees `0` drift across `scalar_ref`, `avx512_1t`, and `avx512_2t` and identical `SHA-NI` WAL64 hashes across quorum replicas.  
- **What Has Become a Bottleneck (`SHED NOW`)**:  
  1. **Offline Pre-Training**: Pure-Python integer QAT measured **`12,265 kMACs/s`** (`~12.3M MACs/s`). Scaling Stage 15.4 (`566,592` weights) to Stage 15.2 (`454,033,408` weights, an **`801x`** jump) in pure-Python integer loops is a dead end. Offline BF16/FP32 pre-training (PyTorch/CUDA or C) followed by a **deterministic BitNet-b1.58 ternary quantization \+ SHA-256 weight-pinning airlock** preserves `0` FP in every SAVCE runtime binary while unlocking real model capability.  
  2. **External Data Ingestion**: Real-world web APIs, financial feeds, and scientific datasets emit decimal floats. Our probe verified a **zero-float decimal-string-to-rational/Q16.16 ingestion airlock** (`5/5` exact round-trips without touching IEEE-754 `float`). Keep `contains_float == False` inside SAVCE's internal state/WAL/reports, and parse external decimal numbers strictly at the ingestion boundary.

### Limit 2: Single-Host `fork()`/`mmap()` Quorum vs. Networked TCP/TLS & External HTTP

- **Measured Reality**:  
  - `stage15_1`'s `k7_ultrametric_moe_service_v15.c` uses `fork=3`, `mmap=2`, and **`socket=0, connect=0, bind=0`**. All 7 replicas communicate via local shared memory.  
  - Real measured `AF_INET` loopback TCP 64-byte RTT on this host is **`20,748 ns` (`20.75 µs`)**.  
  - At Stage 15.1's `3,075 tok/s` (`325,203 ns/tok`), synchronous per-token lockstep over a `1 ms` LAN RTT drops throughput to **`754 tok/s`** (`4.08x` drop); over a `35 ms` WAN RTT it collapses to **`28 tok/s`** (`109.8x` collapse).  
  - **Batching `B=64` tokens per consensus epoch** over a `35 ms` WAN RTT recovers **`1,146 tok/s`** (`40.9x` recovery over per-token lockstep).  
- **Hidden Defect Caught by Cross-ABI Probe**:  
  - Both Stage 15.1 and Stage 15.3 ship binaries named `dual_auditor_v3` and tag frames with `WAL6` (`0x57414C36`), yet **`stage15_3`'s auditor fails (`rc=1`) on `stage15_1`'s `node_0.wal64`**, and **`stage15_1`'s auditor fails (`rc=1`) on `stage15_3.wal`**.  
  - Stage 15.1 puts `seq` at byte `0` with a 32-byte `SHA-NI` hash; Stage 15.3 puts `magic` at byte `0` with a truncated 16-byte software SHA-256 hash. Before moving to networked multi-host TCP/TLS or external HTTP ingestion, **unify `wal64_abi.h` into one canonical versioned wire format**.  
- **Verdict**: **SHED NOW** for external HTTP/API navigation (behind a zero-float airlock \+ `SHA-256` provenance pinning) and real TCP/TLS transport with batched epochs (`B >= 32–64`), gated on unifying `wal64_abi.h`.

### Limit 3: Toy Fixed Vocabularies & Zero KV-Cache vs. Byte-Level BPE & Long-Context KV

- **Measured Reality**:  
  - Stage 15.2 (`454M` MoE) has `UMOE_VOCAB_SIZE = 1024` and **`0` KV-cache or attention structures** (`moe_400m_engine.c` is pure token-independent MoE FFN layers—it has no multi-token sequence memory).  
  - Stage 15.4's corpus (`1,210` records) spans only **`1,532` unique words** (`748` unique prompts, `597` unique responses) and routes to **`20` fixed output concepts** (`4` branches × `5` concepts).  
  - **External OOV Stress Test**:  
    - Real system C11 headers (`/usr/include/stdint.h` \+ `/usr/include/stdio.h`, `4,999` tokens, `855` unique words): **`74.47%` token OOV** and **`87.83%` unique-word OOV**.  
    - Real external web/HTTP/JSON/SQL/UTF-8 payloads: **`77.02%` token OOV**; non-ASCII UTF-8 characters (`°`, `—`, `€`) are silently dropped by ASCII-only feature extraction.  
- **Verdict**: **SHED NOW**. SAVCE cannot meaningfully navigate external web pages, APIs, or arbitrary C codebases with a `1024`\-token vocab, `0` KV-cache, and `20` fixed output templates. Moving to **byte-level BPE (UTF-8 lossless, `8,192–32,768` vocab)** and **integer-quantized KV-cache attention** is the single highest-leverage capability expansion for Stage 16/17.

### Limit 4: Static `K_7` Clique & Synchronous Round-Lock vs. Dynamic Open-World Membership

- **Measured Reality**:  
  - Stage 15.3's `wal_frame64_t` uses `uint8_t` bitmasks (`quorum_mask`, `bridge_mask`, `rogue_mask`), hard-capping the ABI at **`8` nodes** with **`0` dynamic membership/reconfiguration operations**.  
  - In Regime 5 (multi-bridge `K_4`–`K_5`), `kuramoto_r_q16 = 55,742` sits only **`3,240` Q16 units (`4.9%`)** below Stage 15.1's `58,982` lock threshold. Under asynchronous WAN jitter or nodes joining/leaving mid-epoch, scalar Kuramoto phase-lock alone will suffer false positives/negatives.  
- **Verdict**: **DEFER** dynamic open-world membership (`N > 8`, hot join/leave, asynchronous consensus).  
  - **Concrete Prerequisite Gate**: (1) Expand membership bitmasks to `uint64_t` (or Merkle membership roots) in the unified WAL64 ABI; (2) decouple sheaf-cohomology view-change from synchronous Kuramoto phase ticks; (3) prove zero false commits under simulated WAN jitter (`5–100 ms`) and mid-epoch node churn before deploying open-world membership.

### Limit 5: Single-Step Compiler Trust & Synthetic-Only Data vs. Multi-Toolchain & External Grounding

- **Measured Reality**:  
  - Stage 15.1's reproducible build (`build_a.so == build_b.so == 1fdda7b1...3e832a`) verified cleanly under exact flags, **but**:  
    - Plain `-march=x86-64-v4` **fails to compile (`rc=1`)** on `self_emitted_moe_expert_v15.c` due to `avx512vnni`/`avx512vpopcntdq` intrinsics.  
    - Portable `-march=x86-64-v4 -mavx512vnni -mavx512vpopcntdq` compiles cleanly, **but produces a different SHA-256 (`6596cc06...f6adc09`)** than `-march=native` (`1fdda7b1...3e832a`).  
    - `-O2` vs `-O3` diverges in hash, and **`clang` is not installed** on this VM (`clang_available_on_vm: false`).  
  - Stage 15.4 trained on **`0` real external data records** (`1,210/1,210` synthetic bootstrap records; `49.33%` unique-response ratio).  
- **Verdict**:  
  - **SHED NOW (External Data Grounding & Multi-Step Read-Only Tool Use)**: SAVCE has earned the right to ingest real external web documents, public datasets, and open-source C headers through a SHA-256-attested, zero-float ingestion airlock.  
  - **DEFER (Untrusted External Code Hot-Swap & Multi-Toolchain Self-Hosting)**: Do not `dlopen()` external or multi-toolchain libraries into the live quorum until (1) `-march=native` is replaced by explicit pinned ISA target flags (`-march=sapphirerapids` or explicit `-mavx512*`), (2) a second compiler (`clang` or pinned hermetic toolchain container) is verified, and (3) untrusted code execution is isolated behind a seccomp/namespace sandbox prior to quorum admission.

---

## Stage 16/17 Recommended Expansion Sequence

1. **Unify `wal64_abi.h`** across all tracks (single versioned 64-byte wire header, full 32-byte `SHA-NI` chain hash, unified `dual_auditor_v3` CLI).  
2. **Build the Deterministic External Airlock**: HTTP/file fetcher \+ UTF-8 lossless byte-level BPE \+ decimal-string-to-rational/Q16.16 parser \+ `SHA-256` source provenance pinning into WAL64.  
3. **Add Integer KV-Cache Attention \+ Offline-FP-to-BitNet-b1.58 QAT Airlock**: Break out of the `1024`\-vocab / `20`\-concept / `0`\-context ceiling without introducing a single FP instruction into the SAVCE runtime.  
4. **Move from `fork()`/`mmap()` to Batched-Epoch TCP/TLS (`B=64`)**: Keep `K_7` static until the `uint64_t` view-change prerequisite gate for dynamic membership is passed.