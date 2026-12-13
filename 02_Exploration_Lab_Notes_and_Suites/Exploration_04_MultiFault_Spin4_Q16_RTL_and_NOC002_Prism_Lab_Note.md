# **Exploration 04 Lab Note — Simultaneous Double-Byzantine (r \= 2\) Spin(4) Localization & 5-Adic Lineage, 11-State (4-Bit) Q16.16 Ties-to-Even Verilog-2001 Silicon Core, and Exact-Rational NOC-002 × PG(4, F₂) Nonlinear Prism Equivariance**

* **Date:** December 9, 2026  
* **Folder:** `02_Exploration_Lab_Notes_and_Suites` inside `Substrate Agnostic Virtual Computation Explorations`  
* **Master Index:** [00\_SAVCE\_Master\_Index\_and\_Continuity\_Log](https://docs.google.com/document/d/1hGXeSwteIxio1GDS-jlZiJl00aLFCSiKHdWOjiCdt8I/edit)  
* **Theorem Compendium:** [SAVCE\_Theorem\_Compendium\_v1.0](https://docs.google.com/document/d/1xdQQv3xLdu7_6A2gVQuFd0qI7nZO_IrMy6KHKU_ommA/edit)  
* **Reproducible Archive:** `savce_exploration_04_suite.zip` (in `02_Exploration_Lab_Notes_and_Suites`; contains `savce_exploration_04_evidence.json`, `savce_q16_16_event_core.v`, `savce_q16_core.c`)  
* **Execution Host:** Linux 4.19.0-gvisor x86\_64, Python 3.10.16, GCC 12.2.0 (`-O2 -Wall -Wextra -Werror -std=c99`)  
* **Master Zero-Float Receipt (`savce.exploration-04-evidence.v1`):** `bcddeb49255dcaa2cfe0565d1cd754632d4e914d1e2a227324c24eb637e91031` (`contains_float == False`)

# **Section 1: Exploration 04A — Simultaneous Double-Byzantine (r \= 2\) Localization in Spin(4) \= 2I × 2I & 5-Adic Quaternion Causal Lineage**

## **1.1 Double-Byzantine (r \= 2\) Information-Theoretic Capacity & Poisson Birthday Curve (N \= 14,400 States)**

Using the exact same 8 real numbers (16 exact Z\[φ\] integers, zero floats) from Exploration 02's symmetric aperiodic Spin(4) \= 2I × 2I holonomy gate, we evaluated simultaneous 2-emitter fault pairs (i, j) across K ∈ {8, 16, 32, 64}.

| K | C(K,2) Pairs | Unique r=2 (maj-0) | r=2 vs. r=0,1 Collisions | Min P\_sep (r=2) | 1-Shot r=2 Loc (σ \= 0.05 / 0.10 / 0.20) |
| :---- | :---- | :---- | :---- | :---- | :---- |
| 8 | 28 | 28 / 28 | r0 \= 0, r1 \= 0 | 0.6180 (1/φ) | 100.00% / 100.00% / 100.00% |
| 16 | 120 | 119 / 120 | r0 \= 0, r1 \= 0 | 0.0000 | 99.13% / 98.83% / 99.30% |
| 32 | 496 | 468 / 496 | r0 \= 4, r1 \= 4 | 0.0000 | 94.30% / 93.97% / 94.23% |
| 64 | 2,016 | 1,879 / 2,016 | r0 \= 0, r1 \= 10 | 0.0000 | 93.40% / 93.93% / 92.27% |

* **Honest finite-group boundary:** Uniqueness tracks the exact Poisson birthday prediction on 14,400 states: at K \= 64, 14,400 · (1 − exp(−2016 / 14400)) \= 1,882 predicted vs. 1,879 measured. This confirms a sharp ceiling for 1-shot collision-free r \= 2 localization at K \= 8 (and 99.3% at K \= 16).

## **1.2 Colluding vs. Independent Double-Byzantine Attack on libm17 Golay(24,12,8) \+ Spin(4) (Blind Fault-Count Receiver)**

A unified r ∈ {1, 2} prototype bank was evaluated where the receiver operates without a priori knowledge of whether 1 or 2 emitters fault per codeword symbol. The receiver was evaluated against honest 0xA5A, a colluding pair (0x5A5, 0x5A5; 24/24 dual-fault symbols), and an independent pair (0x5A5, 0xF0F; 12 single-fault \+ 12 double-fault symbols) across all 12 combinations of K ∈ {16, 32} × {COLLUDING, INDEPENDENT} × σ ∈ {0.05, 0.10, 0.20}:

* **Refusal & Leakage:** 24 / 24 symbols refused, 0 leaked across all 12 runs.  
* **Blind Per-Symbol Fault-Set Accuracy:** 24 / 24 exact symbol fault-set hits across all 12 runs (100.0% discrimination of r \= 1 vs. r \= 2 symbols even at K \= 32, σ \= 0.20).  
* **Culprit Pair Recovery & Innocent False-Positives:** 12 / 12 exact culprit pairs recovered ((3, 12\) at K \= 16; (3, 28\) at K \= 32); tally votes \= (24, 24\) on colluding, (24, 12\) on independent, and identically 0 votes assigned to any innocent emitter across all 12 runs (`max_innocent_votes` \= 0).

## **1.3 5-Adic Integer Quaternion (VL5Q) Causal Lineage Fusion Over 64-Tick Spin(4) Quorum Stream**

Stream history spanning 64 ticks (640 bits of verdict \+ culprit \+ epoch data) was folded into 4 exact arbitrary-precision Lipschitz integers:

Q \= ∏\_{t=1}^{64} g\_{b\_t} ∈ Z\[1, i, j, k\], where g₀ \= 1 \+ 2i, g₁ \= 1 \+ 2k

* **Size Footprint:** Raw JSON \= 2,340 B → 5-Adic JSON \= 911 B (2.57×) → 5-Adic Binary \= 376 B (6.22×).  
* **Latency & Exactness:** Encode latency \= 1.794 ms, exact unwind \= 7.169 ms; exactly 640 / 640 bits recovered identically.  
* **Adversarial Tamper Audit:** Across 1,000 synthetic mutations spanning \+1, −1, random non-5 delta, \+5 delta, and coordinate swaps, exactly 1,000 / 1,000 (100.00%) were refused at Step 0 via N(Q) \= 5^L norm validation and Lipschitz parity checks.

# **Section 2: Exploration 04B — Reachability-Pruned 11-State (4-Bit) Verilog-2001 RTL \+ Pure-Integer Q16.16 Ties-to-Even Silicon Core**

## **2.1 Reachability Pruning \+ Exact Moore Minimization**

The 160-state SAVCE mismatch/guard source machine was pruned to its 88 reset-reachable states. Exact partition refinement collapsed these into 11 minimal quotient states (requiring 4 state bits, representing a 14.5455× compression from 160 states) with 55 / 55 BFS-verified pairwise distinguishability witnesses.

## **2.2 Zero-Trig Bit-Shift S³ Equator Guard & Exact Ties-to-Even Q16.16 Audit**

* **Conservative Bit-Shift S³ Guard:** Since sin(x) ≤ x for all x ≥ 0, replacing \|q.w\| ≤ sin(ε\_in / 2\) with the bit-shift condition \|q.w\| ≤ (ε\_in \>\>\> 1\) eliminates trigonometric LUTs while remaining strictly conservative with negligible excess boundary margin: \+0.00167% at ε \= 0.02 rad, \+0.01042% at ε \= 0.05 rad, and \+0.04168% at ε \= 0.10 rad.  
* **Rounding Mode Parity Audit:** Inspection of `rcpu/psa.py` revealed that `q16_16_mul` employs `_round_ratio_ties_even` (round-half-to-even), whereas naive C and Verilog right-shifts round half-away-from-zero, producing a silent 1-ULP divergence on exact half ties (remainder \== 32,768). Both `savce_q16_core.c` and `savce_q16_16_event_core.v` were upgraded to exact round-half-to-even with 64-bit magnitude saturation and formally audited across 19 explicit edge cases (exact half-ties, INT32\_MIN, INT32\_MAX saturation), achieving 19 / 19 PASS.

## **2.3 10,000-Cycle Bit-Exact Multi-Regime Hardware Verification**

* **3-Way Parity:** Python `rcpu.psa` Q16.16 vs. GCC 12.2.0 C99 (`-O2 -Wall -Wextra -Werror`) vs. zero-latch Verilog-2001 RTL yielded 0 / 10,000 mismatches across all 6 per-cycle signals (`state_q`, `obs`, `S_q16`, `pred_q16`, `eq_fail`, `act`).  
* **Q16.16 vs. FP64 AR(1) Prediction Error:** Maximum absolute difference \= 1.3789e-04 °C; mean absolute difference \= 4.7810e-05 °C.  
* **Verdict Distribution (10,000 Cycles):** PASSIVE \= 5,579; COLLECT \= 3,563; CERTIFY \= 231; DEFER \= 312 (298 bit-shift equator guard trips); QUARANTINE \= 315\.  
* **Artifact Receipts:** `savce_q16_16_event_core.v` (10,264 B, 0 latches, SHA-256 `dd96a520307a0a0c13b701e3...`), Trace SHA-256 `f79f396053006fbb9b498345...`.

# **Section 3: Exploration 04C — Exact-Rational Pairwise NOC-002 Router Certificate & Nonlinear Fiber-Equivariance of the PG(4, F₂) Prism**

## **3.1 Exact-Rational Pairwise NOC-002 Router Certificate (64 Experts, d \= 256, top\_k \= 4, Compiled Subspace r \= 32\)**

Evaluated exact `fractions.Fraction` certificates (upward-rounded sensitivity bounds, downward-rounded logit gaps, zero floats) comparing Global 2 · M\_glob · δ, Per-Expert (r\_i \+ r\_j) · δ, and Pairwise Difference-Cancellation \|\|(I − QQᵀ)(R\_i − R\_j)\|\|₂ · δ:

* **Honest Negative Boundary (Isotropic Noise Failure):** When orthogonal router energy dominated the compiled subspace (\|\|R\_e^⊥\|\|₂ ≈ 5.24 vs. \|\|R\_e^∥\|\|₂ \= 1.0), all three tiers certified 0 / 800 queries with 0 / 800 false certifications, verifying fail-closed refusal when the compiled subspace fails to capture principal router energy.  
* **Calibrated SVD-Compiled MoE Subspace:** Evaluated with \|\|R\_e^⊥\|\|₂ ∈ \[0.181, 0.270\] across 8 correlated expert clusters (pairwise tightening \= 1.80× overall, 4.85× intra-cluster mean, 6.53× maximum):

| Regime (200 Queries Each) | Exact Top-4 | Global Cert | Per-Expert Cert | Pairwise Cert | False Certs (G / PE / PW) |
| :---- | :---- | :---- | :---- | :---- | :---- |
| ID Ultra-Tight (δ \= 0.01) | 199 / 200 | 158 / 200 | 161 / 200 | 172 / 200 | 0 / 0 / 0 |
| ID Tight (δ \= 0.05) | 196 / 200 | 50 / 200 | 61 / 200 | 97 / 200 (1.94× Global) | 0 / 0 / 0 |
| ID Moderate (δ \= 0.10) | 191 / 200 | 18 / 200 | 21 / 200 | 55 / 200 (3.06× Global) | 0 / 0 / 0 |
| ID Wide (δ \= 0.20) | 179 / 200 | 1 / 200 | 2 / 200 | 7 / 200 | 0 / 0 / 0 |
| Adversarial OOD Flip (δ \= 0.45) | 1 / 200 | 0 / 200 | 0 / 200 | 0 / 200 | 0 / 0 / 0 |

* **Total Certification Soundness:** 0 / 1,800 false certifications across all 1,000 structured queries and 800 isotropic boundary queries.

## **3.2 Discovery — Nonlinear Fiber-Equivariance of the PG(4, F₂) 3-Channel Haar Flag-Prism Under INT4/INT8/Q16.16 Quantization**

Evaluation of Pre-Prism (A-side superposed medium) vs. Post-Prism (B-side decoupled blocks) quantization across 300 trials per operational mode:

| Plane & Precision | Ch 1 Cos (6D) | Ch 2 Cos (7D) | Ch 3 Cos (14D) | 10× Ch 1 → Ch 3 Cross-Talk RMS |
| :---- | :---- | :---- | :---- | :---- |
| B-side FP64 | 1.000000 | 1.000000 | 1.000000 | 4.84e-16 |
| B-side Q16.16 | 1.000000 | 1.000000 | 1.000000 | 0.00e+00 |
| B-side INT8 | 0.999985 | 0.999985 | 0.999988 | 0.00e+00 |
| B-side INT4 | 0.994908 | 0.994895 | 0.995947 | 0.00e+00 |
| A-side FP64 | 1.000000 | 1.000000 | 1.000000 | 4.40e-16 |
| A-side Q16.16 | 1.000000 | 1.000000 | 1.000000 | 4.76e-16 |
| A-side INT8 | 0.999986 | 0.999985 | 0.999987 | 4.89e-16 |
| A-side INT4 | 0.995218 | 0.995121 | 0.995898 | 4.28e-16 |

* **Algebraic Proof of Exact Nonlinear Immunity:** On the 28-point affine plane A₂₈, Channel 1 places an identical scalar c\_f on all 4 points of each (x₃, x₄)-fiber. Any deterministic elementwise nonlinearity φ (such as an INT4 quantizer, ADC clipping, ReLU, or thermal saturation) preserves fiber-constancy:  
    
  φ

(\[c\_f, c\_f, c\_f, c\_f\]) \= \[φ(c\_f), φ(c\_f), φ(c\_f), φ(c\_f)\]

This output remains strictly orthogonal to the fiber-mean-zero subspaces defining Channel 2 and Channel 3, yielding identically zero harmonic cross-talk even when applied on the pre-prism superposed A-side.

* **Symmetry & Channel Separation:** Odd nonlinearities (e.g., symmetric INT4/INT8 quantization) preserve pure Channel 2 profiles (\[+a, \+a, −a, −a\]) with zero leakage into Channel 1 or Channel 3\. Asymmetric nonlinearities (such as ReLU) on Channel 2 leak strictly into Channel 1 and never into Channel 3\. Under simultaneous 3-way signaling, INT4 quantization introduces only modest intermodulation while maintaining \> 0.995 cosine fidelity across all three channels.

