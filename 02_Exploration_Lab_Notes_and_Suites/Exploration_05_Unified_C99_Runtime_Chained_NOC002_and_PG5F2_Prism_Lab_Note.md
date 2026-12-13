# **Exploration 05 Lab Note — Zero-Float Unified C99 Silicon \+ Prism Runtime (176K Ticks/s), 4-Layer RMSNorm Chained Exact-Rational NOC-002 Early-Exit, and PG(5, F₂) 4-Channel Unidirectional Nonlinear Cascade Theorem**

## **Protocol Verification & Metadata Block**

* Date: December 9, 2026  
* Folder: 02\_Exploration\_Lab\_Notes\_and\_Suites inside Substrate Agnostic Virtual Computation Explorations  
* Master Index: [00\_SAVCE\_Master\_Index\_and\_Continuity\_Log](https://docs.google.com/document/d/1hGXeSwteIxio1GDS-jlZiJl00aLFCSiKHdWOjiCdt8I/edit)  
* Theorem Compendium: [SAVCE\_Theorem\_Compendium\_v1.0](https://docs.google.com/document/d/1xdQQv3xLdu7_6A2gVQuFd0qI7nZO_IrMy6KHKU_ommA/edit)  
* Reproducible Archive: savce\_exploration\_05\_suite.zip (in 02\_Exploration\_Lab\_Notes\_and\_Suites; contains savce\_exploration\_05\_evidence.json, savce\_unified\_runtime.c, README\_SUITE\_05.txt)  
* Execution Host: Linux 4.19.0-gvisor x86\_64, Python 3.10.16, GCC 12.2.0 (-O3 \-Wall \-Wextra \-Werror \-std=c99)  
* Master Zero-Float Receipt (savce.exploration-05-evidence.v1): f98b90b5daf361c05dc72eaa01888f920483c94f1b4e50d08c7964ec29453cca (contains\_float \== False)

# **1\. Exploration 05A — Full Unified Zero-Float Compiled C99 Runtime (savce\_unified\_runtime.c)**

## **1.1 Architecture & Zero-Float Audit**

The complete SAVCE vertical slice was fused into a single standalone compiled C99 binary (29,320 bytes compiled with GCC 12.2.0 \-O3 \-Wall \-Wextra \-Werror \-std=c99; zero occurrences of float or double anywhere in executable C99 code). The core stages execute as follows:

1. Passive PG(4, F₂) Q16.16 Ties-to-Even Matched-Filter Demux (Y1: 2×7, Y2: 4×8, Y3: 4×16) reading 31-element B-side frames.  
2. Zero-Float Spin(4) \= 2I × 2I (K \= 16, seed 749046\) Refusal Gate (exact Q16.16 squared chord distance \< 0.25 per channel, zero sqrt) \+ Blind r ∈ {1, 2} 1-Shot Localizer (272 integer prototypes: 32 r \= 1 \+ 240 r \= 2).  
3. Reachability-Pruned 4-Bit (11-State) Ties-to-Even Q16.16 Event Core (AR(1) predictor \+ Huber-CUSUM \+ bit-shift S³ equator guard \|q.w\| ≤ (ε \>\>\> 1)).  
4. Native Multi-Limb Arbitrary-Precision 5-Adic Integer Quaternion (VL5Q) Epoch Sealer (28 base-2³⁰ limbs \= 840-bit signed BigInt; seals 64 ticks × 10 bits \= 640-bit Lipschitz quaternion Q \= ∏ g\_{b\_t} every epoch).

## **1.2 Benchmark & Independent Python 5-Adic Verification**

Validation was conducted over 20 Iterations × 10,240 Ticks \= 204,800 Ticks per medium:

| Input Medium Precision | Throughput (ticks/s) | 204,800-Tick Wall Time | Spin(4) Unam (of 7,680) | Spin(4) R1 \#5 (of 1,280) | Spin(4) R2 \#3,\#12 (of 1,280) | 11-State Core (EQ Defer / CUSUM Trip) | Independent Py 5-Adic Unwind & Ground-Truth Match | Step-0 Tamper Refusal |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| Q16.16 Medium (σ\_w \= 0.04) | 171,137 ticks/s | 1,196.70 ms | 7,680 / 7,680 (100%) | 1,280 / 1,280 (100%) | 1,280 / 1,280 (100%) | 224 / 1 | 160 / 160 epochs (10,240 / 10,240 \= 100.00%) | 200 / 200 (100.00%) |
| Per-Block INT4 Medium (σ\_w \= 0.04) | 176,676 ticks/s | 1,159.18 ms | 7,680 / 7,680 (100%) | 1,280 / 1,280 (100%) | 1,280 / 1,280 (100%) | 224 / 11 | 160 / 160 epochs (10,240 / 10,240 \= 100.00%) | 200 / 200 (100.00%) |

## **1.3 Honest Memory & Telemetry Audit**

* Memory Accounting Boundary: Under gVisor, getrusage(RUSAGE\_SELF).ru\_maxrss reports the container's inherited parent watermark (296,868 KiB), whereas /proc/self/status on an independent C99 probe confirms VmHWM \= 3,532 KiB and VmData \= 224 KiB. The exact resident working footprint of savce\_unified\_runtime is 10,123 bytes (9.9 KiB) of static LUTs \+ 528 bytes (0.52 KiB) of live runtime state (excluding the 1,480 KiB preloaded test-input file).  
* CUSUM Trip Count Difference (Q16.16 \= 1 vs. INT4 \= 11): Because the benchmark kept fixed τ \= 15 s parameters across alternating 512-tick regime switches while INT4 quantization injected extra Ch 1 residual energy into B₇, the INT4 stream crossed h \= 6.5 eleven times across the 10 shift windows vs. once on the clean Q16.16 stream (where periodic Byzantine bursts every 64 ticks temporarily diverted the FSM to mode 4 during collection). Importantly, 4-bit INT4 quantization on the B-side medium caused ZERO degradation on Spin(4) K \= 16 blind r ∈ {1, 2} localization (10,240 / 10,240 \= 100.00%).

# **2\. Exploration 05B — 4-Layer RMSNorm Chained Exact-Rational Pairwise NOC-002 \+ Spectral Carleman-Koopman Early-Exit**

## **2.1 Honest Scaling Bug Caught & Fixed Between Initial & Final Runs**

In the initial unnormalized run where h\_hat^(l+1) \= K\_l · h\_hat^(l) with \|\|K\_l\|\| \= L, setting L \= 1.65 scaled both the signal norm \|\|h\_hat\|\| AND the error radius ε by 1.65^l simultaneously—artificially inflating SNR in the expansive regime while shrinking SNR under L \= 0.78.

Enforcing realistic Transformer RMSNorm unit-sphere signal normalization (\|\|h\_hat^(l)\|\|₂ \= 1.0 at every layer, with layer Jacobian Lipschitz factor L\_err governing error propagation ε^(l+1) \= L\_err · ε^(l) \+ η in exact fractions.Fraction) exposed the true phase transition across 4 layers (E \= 32 experts/layer, d \= 128, compiled subspace rank r \= 24, top\_k \= 4, 200 queries/regime \= 3,200 layer-query checks):

| Regime (200 Queries × 4 Layers) | Per-Layer Exact Top-4 | Per-Layer Global Cert | Per-Layer Pairwise Cert | Full-4-Layer Passive Skip (Global vs. Pairwise) | False Certs (G / PW) |
| :---- | :---- | :---- | :---- | :---- | :---- |
| 1\. Contractive Koopman (L \= 0.70, η\_⊥ \= 0.012) | \[199, 200, 199, 198\] | \[103, 110, 88, 73\] | \[142, 146, 122, 116\] | 5 / 200 (2.5%) vs. 34 / 200 (17.0%, 6.8× lift) | 0 / 0 |
| 2\. Neutral Stability (L \= 1.00, η\_⊥ \= 0.015) | \[199, 200, 197, 197\] | \[112, 73, 42, 34\] | \[150, 115, 82, 69\] | 1 / 200 (0.5%) vs. 11 / 200 (5.5%, 11.0× lift) | 0 / 0 |
| 3\. Expansive Chaos (L \= 1.75, η\_⊥ \= 0.020) | \[199, 195, 193, 189\] | \[110, 44, 2, 0\] | \[155, 75, 24, 2\] | 0 / 200 vs. 0 / 200 (fail-closed escalation) | 0 / 0 |
| 4\. Adversarial OOD Flip (δ₀ \= 0.45, L \= 0.70) | \[15, 188, 190, 193\] | \[0, 1, 6, 9\] | \[4, 13, 27, 35\] | 0 / 200 vs. 0 / 200 (heals safely at depth) | 0 / 0 |

Total false certifications across all 3,200 exact-rational layer checks: 0 / 3,200 (0.0000%).

Under Regime 4 (adversarial Layer-0 OOD flip inside a contractive L \= 0.70 stack), the certificate refuses Layer 0 (catching the attack) and then safely re-certifies deeper layers as contraction heals the perturbation (Exact recovers 15 → 188 → 190 → 193; Pairwise cert recovers 4 → 13 → 27 → 35 with 0 false certifications).

# **3\. Exploration 05D — Higher-Rank PG(5, F₂) 4-Channel Russian-Doll Haar Flag-Prism & The Strict Unidirectional Triangular Nonlinear Cascade Theorem**

## **3.1 Exact Dyadic 63-Simplex Construction (Zero Irrational √2)**

Stabilizing the 3-level nested point-line-plane flag q\* \= e₆ ∈ L\* \= span(e₅, e₆) ⊂ Π\* \= span(e₄, e₅, e₆) in PG(5, F₂) (63 points, 63 hyperplanes):

* Point partition: P₅₆ (7 disjoint 8-point fibers indexed by (x₃, x₄, x₅)) ⊔ (Π\*\\L\*, 4 pts) ⊔ (L\*\\q\*, 2 pts) ⊔ {q\*} (1 pt).  
* Hyperplane partition: H₃₂ (AG(5,2)) ⊔ H₁₆ (AG(4,2)) ⊔ H₈ (AG(3,2)) ⊔ H₇ (Fano PG(2,2)).  
* Incidence identity: \|\|I₆₃ · I₆₃ᵀ \- (16·I₆₃ \+ 15·J₆₃)\|\|\_∞ \= 0.000e+00.  
* Exact Dyadic Complement Intertwiner: Q₆₂ \= (I₆₃ \- (31/63)·J₆₃) / 4 (isometry err \= 1.332e-15). Because PG(d, F₂) scales by 2^(-(d-1)/2), every odd projective dimension d \= 3, 5, 7, ... yields an exact power-of-two shift denominator (here 4 \= 2²), eliminating irrational √2 factors completely for integer/hardware prisms.  
* 4-Channel 55D Routing (55D \= 6D \+ 7D \+ 14D \+ 28D): Ch 1 → B₇, Ch 2 → B₈, Ch 3 → B₁₆, Ch 4 → B₃₂ each route 100.00% / 0.00% / 0.00% / 0.00% with all singular values \= 1.000000.

## **3.2 Simultaneous 4-Way A-Side Quantization (55 Active Dimensions on 63 Simplices, 200 Trials/Mode)**

| A-Side Mode | Ch 1 Cos (6D) | Ch 2 Cos (7D) | Ch 3 Cos (14D) | Ch 4 Cos (28D) |
| :---- | :---- | :---- | :---- | :---- |
| FP64 | 1.000000 | 1.000000 | 1.000000 | 1.000000 |
| Q16.16 | 1.000000 | 1.000000 | 1.000000 | 1.000000 |
| INT8 | 0.999979 | 0.999983 | 0.999982 | 0.999983 |
| INT4 | 0.993268 | 0.994373 | 0.994464 | 0.994125 |

## **3.3 Discovery & Exact Proof — The Strict Unidirectional Triangular Nonlinear Cascade Law**

Testing every pure source channel k ∈ {1, 2, 3, 4} at 10× amplitude through pre-prism A-side nonlinearities (symmetric odd INT4\_SYM and arbitrary asymmetric RELU):

* Under Symmetric Odd Nonlinearity (INT4\_SYM): The 4×4 energy routing matrix is the EXACT IDENTITY MATRIX (100.000% diagonal across ALL 4 channels; max off-diagonal leakage \= 1.259e-32).  
* Under Asymmetric Nonlinearity (RELU): The 4×4 energy routing matrix is STRICTLY LOWER-TRIANGULAR:

| Source Channel (A-Side ReLU) | Recv Ch 1 (B₇) | Recv Ch 2 (B₈) | Recv Ch 3 (B₁₆) | Recv Ch 4 (B₃₂) |
| :---- | :---- | :---- | :---- | :---- |
| Src Ch 1 (6D) | 100.000% | 0.000% | 0.000% | 0.000% |
| Src Ch 2 (7D) | 22.609% | 77.391% | 0.000% | 0.000% |
| Src Ch 3 (14D) | 13.133% | 12.953% | 73.914% | 0.000% |
| Src Ch 4 (28D) | 5.483% | 6.517% | 14.291% | 73.709% |

Strict upper-triangular (coarser → finer) max energy leakage \= 1.174e-32 (0.000%).

Algebraic Proof: In PG(d, F₂), channel k ∈ {1..d-1} is piecewise-constant on every 2^(d-1-k)-point sub-fiber of the nested binary flag partition. Any deterministic elementwise nonlinearity φ preserves sub-fiber constancy, forcing φ(V\_k) ⊆ ⊕\_{j ≤ k} V\_j (zero upward harmonic cascade into finer channels j \> k). If φ is also odd (φ(-x) \= \-φ(x), e.g., symmetric INT4/INT8/tanh), sign-antisymmetry on the active binary flip coordinate further preserves orthogonality to all coarser channels j \< k, forcing exact diagonal invariance φ(V\_k) ⊆ V\_k.