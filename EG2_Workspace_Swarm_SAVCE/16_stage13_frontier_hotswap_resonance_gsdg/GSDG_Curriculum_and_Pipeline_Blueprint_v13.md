# Stage 13.4 — Guided-Synthetic Data Generation (GSDG) Curriculum & Oracle-Verified Pipeline Blueprint

**Date:** 2026-12-10  
**Workspace:** `/tmp/stage13_frontier/stage13_4_gsdg_planner/`  
**Verified Seed Corpus:** `savce_gsdg_verified_seed_v13.jsonl` (`280` oracle-verified records, `329,049` bytes, `50,407` est. tokens)  
**Corpus SHA-256:** `e871b64d9de6cf7b0d6456b1b7ecd5bca762a8815071cea705f44f7fc84d6232`  
**Zero-Float Plan Invariant:** `stage13_4_gsdg_plan.json` verified `contains_float == false` (`0` floats); all `70` C11 SIMD kernels verified `0` FP instructions and `0` `libm` dependencies via `objdump -d` and `ldd`.

---

## 1\. Deliberation: Optimal Knowledge Curriculum for a Compact BitNet b1.58 System

### 1.1 Why Naive Synthetic Data Causes Model Collapse (and Why BitNet b1.58 Is Especially Sensitive)

Recursive training on unverified LLM-generated text degrades model distributions through three compounding mechanisms:

1. **Tail Truncation & Variance Collapse:** Sampling from a generative model suppresses low-probability but structurally critical edge cases (e.g., GF(2^8) reduction edge cases, `f=2` simultaneous Byzantine rogue masks, or `int64_t` shift overflow boundaries). Across generations, the support of the distribution shrinks toward repetitive boilerplate.  
2. **Confabulation Lock-In:** Without an external deterministic oracle, plausible-sounding errors (such as emitting a `float` cast inside a supposedly zero-float kernel, or fabricating a 64-hex-character SHA-256 digest for an unexecuted stage) are reinforced as ground truth.  
3. **Ternary Capacity Scarcity (`~1.58 bits/weight`):** On the SAVCE host silicon (Intel Xeon Platinum 8481C, `2 MiB` L2, `105 MiB` L3), Stage 12 proved that keeping the 1-layer draft model L2-resident (`1.04 MiB`) and the 6-layer target L3-resident (`62.90 MiB`) unlocks sub-millisecond lossless speculative decode (`1,136.18 tok/s`, `0.880 ms/tok`). In a compact BitNet b1.58 parameter budget (from Stage 12.2's `576,512`\-weight builder up to Stage 14's `120M`\-weight `~30 MiB` packed L3 engine), every million ternary weights must encode **high-leverage, compositional, oracle-verifiable primitives** rather than broad, low-density trivia.

### 1.2 Highest-Leverage Knowledge Domains per Million Ternary Weights

Grounded in Stage 12's certified E-CPU × R-CPU × EG2-Swarm architecture (`STAGE12_CERTIFIED_PASS`, `65` SHA-256 pinned artifacts), four orthogonal domains maximize engineering utility and epistemic reliability per million ternary weights:

- **Self-Architecture & Live Telemetry Grounding:** Anchors the model in exact measured hardware/protocol invariants (`K_7` clique topology, `WAL64` SHA-NI audit throughput, `VPOPCNTQ`/`VNNI`/`GFNI` dispatch thresholds, speculative decode regimes) so self-diagnostic queries never drift from attested state.  
- **Zero-Float C11 / Hardware-ISA Kernel Synthesis:** Directly extends Stage 12.2's closed-loop self-hosting bootstrap (`eg2_self_assist_v12`, `9,909–10,969 tok/s`), teaching compositional synthesis of warning-free, zero-FP AVX-512 (`VPOPCNTQ`, `VPDPBUSD`, `VPMULDQ`), `GFNI`, `SHA-NI`, and `Q16.16` kernels verified on real silicon.  
- **Epistemic Logic, Sheaf Consistency & Calibrated Abstention:** A compact model cannot know everything; therefore, knowing **when to abstain** (`[ABSTAIN:OOD_UNVERIFIED]`, `[ABSTAIN:INCONSISTENT_PREMISE]`, `[ABSTAIN:QUORUM_EXCEEDED]`) and computing exact simplicial coboundary obstructions on `K_n` cliques prevents hallucination from poisoning `K_7` quorum consensus.  
- **Algebraic Coding, Ultrametric / 5-adic & Exact Integer Math:** Provides the formal mathematical backbone of R-CPU (`Q16.16` fixed-point, `GF(2^8)` AES polynomial `0x11b`, `5-adic` valuations for `SheafProof-VL`, Golay(24,12) Chase-II, and Reed-Solomon `RS(n,k)` bounds) with bit-exact integer reasoning traces.

---

## 2\. Four-Pillar Curriculum Architecture, Ratios & Difficulty Ladders

| Pillar | Domain | Target Sample Share | Verified Seed Samples | Verified Est. Tokens | Token Share | Primary Deterministic Oracle |
| :---- | :---- | :---: | :---: | :---: | :---: | :---- |
| **Pillar 1** | SAVCE Self-Architecture & Live Telemetry Grounding | `25.00%` (`2500 bps`) | `70` | `4,074` | `8.08%` (`808 bps`) | Live Stage 12 Certification Ledger Oracle |
| **Pillar 2** | Zero-Float C11 / AVX-512 / GFNI / SHA-NI / Q16.16 Kernel Synthesis | `25.00%` (`2500 bps`) | `70` | `36,400` | `72.21%` (`7221 bps`) | `gcc -Wall -Werror` \+ `objdump -d` 0-FP/ISA \+ `ldd` \+ Live Execution Oracle |
| **Pillar 3** | Epistemic Logic, Sheaf Consistency & Calibrated Abstention | `25.00%` (`2500 bps`) | `70` | `4,713` | `9.34%` (`934 bps`) | Epistemic Abstention & Exact `K_n` Sheaf Coboundary Oracle |
| **Pillar 4** | Algebraic Coding, Ultrametric/5-adic & Exact Integer Math | `25.00%` (`2500 bps`) | `70` | `5,220` | `10.35%` (`1035 bps`) | Arbitrary-Precision Integer Algebraic Oracle |
| **Total** | **Full Stage 13.4 Seed Curriculum** | **`100.00%`** (`10000 bps`) | **`280`** | **`50,407`** | **`100.00%`** | **All 4 Domain Oracles \+ Dedup \+ SHA-256 Provenance Gate** |

### Difficulty Ladder (`L1` \-\> `L4`)

- **L1 — Foundational Invariants (`19` seed records):** Direct architectural facts, cache/ISA dimensions, and baseline SIMD saturation primitives.  
- **L2 — Parameterized Synthesis & Single-Fault Grounding (`109` seed records):** Parameterized AVX-512/GFNI kernels, single-node telemetry/audits, OOD abstention, Q16.16 arithmetic, and RS code bounds.  
- **L3 — Multi-Step Algebraic & Adversarial Obstruction (`114` seed records):** Contradictory/paradoxical premise rejection, Byzantine quorum-exceeded proofs (`3f+1 > n`), `GF(2^8)` inverses, `5-adic` valuations, and multi-regime speculative telemetry.  
- **L4 — Cross-Primitive Hardware Composition & Sheaf Proofs (`38` seed records):** `GFNI` affine matrix transforms, `SHA-NI` chained WAL64 compression, `Q16.16` `VPMULDQ` RMSNorm, `f=2` colluding/divergent `K_n` sheaf coboundaries, and high-order `5-adic` ultrametric traces.

---

## 3\. Oracle-Verified GSDG Pipeline (`scripts/gsdg_seed_generator_v13.py`)

Every candidate record passes through a strict **two-stage zero-trust pipeline** before admission into `savce_gsdg_verified_seed_v13.jsonl`:

1. **Stage A — Domain-Specific Deterministic Oracle:**  
   - **Pillar 1 (Telemetry Grounding Oracle):** Loads the 4 live Stage 12 JSON ledgers from `/tmp/stage12_bootstrap/` (asserting `contains_float == False`), and verifies that every cited integer metric, ISA count, and 64-hex SHA-256 matches the pinned artifact verbatim.  
   - **Pillar 2 (Compiler \+ Zero-Float \+ Live Execution Oracle):** Compiles each C11 kernel with `gcc -std=c11 -O3 -march=native -Wall -Werror`; disassembles the ELF via `objdump -d` using SAVCE's `FP_MNEMONIC_RE` to enforce **`0` FP instructions** and verify emission of target ISA opcodes (`vpopcntq`, `vpdpbusd`, `vgf2p8mulb`, `vgf2p8affineqb`, `sha256rnds2`/`sha256msg1`/`sha256msg2`, `vpmuldq`, `vpmaxsd`/`vpminsd`); checks `ldd` for **`0` `libm`**; and executes the binary live on Xeon Sapphire Rapids requiring exit code `0`, `MISMATCHES=0`, and `ORACLE_PASS=1`.  
   - **Pillar 3 (Epistemic Abstention & Sheaf Coboundary Oracle):** Verifies exact structured abstention tags (`[ABSTAIN:OOD_UNVERIFIED]`, `[ABSTAIN:INCONSISTENT_PREMISE]`, `[ABSTAIN:QUORUM_EXCEEDED]`), forbids confabulated 64-hex SHA-256 digests in abstentions, verifies `f_max = floor((n-1)/3)` proofs, and independently recomputes `K_n` simplicial `bad_edges`, `bad_faces`, `honest_count`, and `isolated_mask`.  
   - **Pillar 4 (Exact Integer Math & Algebraic Oracle):** Independently recomputes Q16.16 products/quotients/branchless `isqrt64`, `GF(2^8)` multiplication and multiplicative inverses mod `0x11b`, exact `5-adic` valuations `v_5(x), v_5(y), v_5(x+y), v_5(x*y)` \+ strong triangle inequality, and `RS(n,k)` minimum distance/error-correction bounds in pure integer arithmetic.  
2. **Stage B — Anti-Collapse Deduplication & SHA-256 Provenance Pinning:**  
   - Rejects exact content duplicates via canonical `record_sha256`.  
   - Rejects near-duplicates via pillar-aware 3-shingle Jaccard similarity (`>= 9400 bps` for prose pillars 1/3/4; `>= 9800 bps` for parameterized C11 kernel families in pillar 2).  
   - Pins each accepted record with `record_sha256`, `oracle_verdict: "PASS"`, and strictly integer `oracle_receipt` metadata.

### Live Execution Audit Summary & Real-World Oracle Catch

During live prototyping on Xeon Sapphire Rapids, the hardware oracle **genuinely caught and rejected two subtle bugs** before corpus acceptance:

- An 8×8 row-endianness bug in the `VGF2P8AFFINEQB` bit-reversal matrix (`0x0102040810204080` vs. little-endian `0x8040201008040201`), caught by live functional execution (`FUNCTIONAL_EXEC_FAIL`).  
- GCC `-O3` dead-code elimination of `sha256msg1`/`sha256msg2` when the scheduled message word was not fed into a subsequent `sha256rnds2` round, caught by `objdump -d` (`MISSING_SIMD_OPCODE:sha256msg1`).

After fixing both generator templates, the full live pipeline executed in **`9,906 ms`**:

- **Total Candidates Generated:** `306` (`280` valid \+ `20` adversarial domain probes \+ `6` duplicate probes)  
- **Oracle Passed & SHA-256 Pinned:** **`280`** (`9150 bps` overall; `10000 bps` on valid candidates, `0 bps` false-pass on adversarial probes)  
- **Total Rejected:** **`26`** (`20` domain oracle rejections \+ `6` deduplication rejections)  
- **Exact Rejection Breakdown:** `TELEMETRY_MISMATCH=6`, `EXACT_DUPLICATE_SHA256=4`, `COMPILE_FAIL_OR_WARNING=2`, `FP_INSTRUCTION_LEAK=2`, `MISSING_ABSTENTION_TAG=2`, `MISSING_SIMD_OPCODE=2`, `NEAR_DUPLICATE_JACCARD=2`, `5ADIC_MISMATCH=1`, `GF256_MISMATCH=1`, `Q16_MATH_MISMATCH=1`, `RS_BOUND_MISMATCH=1`, `SHEAF_COBOUNDARY_MISMATCH=1`, `UNSAFE_QUORUM_CONFABULATION=1`.

---

## 4\. Anti-Collapse Verification Gates & Stage 14 Scaling Roadmap

| Milestone | Corpus Scale | Target Model Budget | Anti-Collapse Invariant |
| :---- | :---- | :---- | :---- |
| **Stage 13.4 (Live Seed)** | `280` verified records (`50,407` est. tokens) | `0.58M`–`20M` BitNet b1.58 bootstrap | `100%` deterministic oracle pass, `0` FP ops, `0` self-recursion |
| **Stage 14 Tier-1** | `25,000` verified records (`~4.5M` tokens) | `60M` ternary weights (`~15 MiB` L3-resident) | Multi-kernel fused block synthesis (Stage 13.2) \+ live `K_7` telemetry delta ingestion |
| **Stage 14 Tier-2** | `250,000` verified records (`~45M` tokens) | `120M` ternary weights (`~30 MiB` L3-resident) | Automated fuzz-guided oracle mutation \+ `0` unverified recursive generations (`max_synthetic_self_recursion_generations == 0`) |

### Mandatory Stage 14 Scaling Controls

1. **Zero Unverified Self-Recursion:** Model-emitted candidates may re-enter the training corpus *only* after passing an external deterministic oracle (compiler \+ `objdump -d` \+ live execution, exact integer verifier, or attested `WAL64` telemetry check) and receiving a fresh SHA-NI provenance receipt.  
2. **Continuous Coverage Stratification:** Maintain balanced `2500 bps` per-pillar sampling with automated difficulty-tier rebalancing (`L1: 10%`, `L2: 30%`, `L3: 35%`, `L4: 25%`) and continuous shingle/AST deduplication so parameter capacity never collapses onto narrow templates.  
3. **Abstention Calibration Regression Gate:** Before promoting any Stage 14 checkpoint to the live `K_7` cognitive service, run a held-out OOD/paradox/quorum-exceeded suite requiring `>= 9900 bps` calibrated abstention and `0` fabricated SHA-256 digests.