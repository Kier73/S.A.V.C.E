# **Exploration 08 Lab Note — Sylvester FWHT Butterfly PG(5, F₂) Factorization, Single-Pass Physical DiodeGLU (Theorem T-24), and Unified 6-Subsystem 2I³ \+ K₄ Non-Abelian Sheaf Silicon-Runtime (Theorem T-25)**

# **Metadata & Execution Provenance**

* Date: December 9, 2026  
* Folder: 02\_Exploration\_Lab\_Notes\_and\_Suites inside Substrate Agnostic Virtual Computation Explorations  
* Master Index: [00\_SAVCE\_Master\_Index\_and\_Continuity\_Log](https://docs.google.com/document/d/1hGXeSwteIxio1GDS-jlZiJl00aLFCSiKHdWOjiCdt8I/edit)  
* Theorem Compendium: [SAVCE\_Theorem\_Compendium\_v1.0](https://docs.google.com/document/d/1xdQQv3xLdu7_6A2gVQuFd0qI7nZO_IrMy6KHKU_ommA/edit)  
* Agent Function Guide: [SAVCE\_Throughline\_Audit\_and\_Agent\_Function\_Guide\_v1.0](https://docs.google.com/document/d/1Ig2ZIURcuClLxGmH0u37JXUTfggr5mSnzke0B2efA-I/edit)  
* Reproducible Archive: savce\_exploration\_08\_suite.zip (contains savce\_exploration\_08\_evidence.json, savce\_prism\_glu\_bench.c, savce\_autonomous\_pg5\_2i3\_sheaf\_runtime.c, savce\_pg5\_fwht\_rx.v, savce\_k4\_2i\_sheaf\_guard.v, savce\_pg5\_silicon\_top\_v2.v, twoi\_mul\_120x120.hex, README\_SUITE\_08.txt)  
* Execution Host: Linux 4.19.0-gvisor x86\_64, Python 3.10.16, GCC 12.2.0 (-O3 \-Wall \-Wextra \-Werror \-std=c99)  
* Audit Closures: AUD-07 CLOSED (0 unused helpers in C99 runtime) & AUD-08 CLOSED (saturating sat\_q16\_add in savce\_pg5\_silicon\_top\_v2.v)  
* Master Zero-Float Receipt (savce.exploration-08-evidence.v1): 6ccfb75df922f2d01e897a9da7298225cfe1c0551087e1b2cccbbfb7124541b3 (contains\_float \== False)

# **Section 1: Exploration 08A — Physical Square-Law Homodyne ReGLU, Single-Pass Physical DiodeGLU & Sylvester FWHT Butterfly Factorization (Theorem T-24)**

## **1.1 Exact Sylvester FWHT Butterfly Factorization of PG(d, F₂) RX Matched Filters**

Inspecting the exact sign patterns of R₂ᵀ (7×8), R₃ᵀ (14×16), and R₄ᵀ (28×32) revealed that every fine channel RX matched filter in PG(d, F₂) is an UNPERMUTED, ALL-POSITIVE contiguous tail slice of the standard Sylvester Fast Walsh-Hadamard Transform FWHT\_{2^(k+1)}:

* Channel 2 (B₈, 7D): FWHT-8(u\_B\[48:56\])\[1..7\] — all \+1 signs, 0 permutations, max error \= 0; add/sub operations cut from 49 to 24 (2.04× speedup).  
* Channel 3 (B₁₆, 14D): FWHT-16(u\_B\[32:48\])\[2..15\] — all \+1 signs, 0 permutations, max error \= 0; add/sub operations cut from 210 to 64 (3.28× speedup).  
* Channel 4 (B₃₂, 28D): FWHT-32(u\_B\[0:32\])\[4..31\] — all \+1 signs, 0 permutations, max error \= 0; add/sub operations cut from 868 to 160 (5.42× speedup).  
* General PG(d, F₂) Law: R\_kᵀ \= FWHT\_{2^(k+1)}\[2^(k-2) .. 2^(k+1)-1\], entirely eliminating all RX matrix ROM tables and reducing combinational silicon complexity from O(N²) to O(N log N) using zero hardware multipliers.

## **1.2 Single-Pass Physical Half-Wave Square-Law Diode ("Prism-DiodeGLU", φ(x) \= max(0, x)²)**

Scaling the fine up-projection a by dyadic β \= 2⁻ˢ relative to the coarse gate c on each 2-point x₅-pair (u\_A \= c ± 2⁻ˢ·a) and passing through a single physical half-wave square-law diode φ(x) \= max(0, x)² (such as a zero-bias Schottky barrier or square-law photodiode) recovers exact ReLU(c)·a via arithmetic right shift \>\> (6 \+ s) strictly inside \|c\| ≥ 2⁻ˢ\|a\|. This architecture operates with zero separate ReLU stage and zero digital multipliers (evaluated across 500 × 28D Gaussian pre-activations):  
\|---\|---\|---\|  
\| Shift s (β \= 2⁻ˢ) \| Cos vs. ReGLU \| RMSE vs. ReGLU \| Cos vs. SwiGLU \| Exact-Region Fraction (\|c\| ≥ \|β·a\|) \| In-Region Max Error \|  
\| :--- \| :--- \| :--- \| :--- \| :--- \| :--- \|  
\| s \= 0 (β \= 1\) \| 0.957418 \| 0.231833 \| 0.885222 \| 50.56% \| 3.08e-15 \|  
\| s \= 1 (β \= 1/2) \| 0.993384 \| 0.082761 \| 0.947570 \| 71.33% \| 5.33e-15 \|  
\| s \= 2 (β \= 1/4) \| 0.999205 \| 0.028135 \| 0.960152 \| 84.45% \| 1.03e-14 \|  
\| s \= 3 (β \= 1/8) \| 0.999905 \| 0.009703 \| 0.961906 \| 92.19% \| 2.21e-14 \|  
\| s \= 4 (β \= 1/16) \| 0.999988 \| 0.003411 \| 0.962115 \| 96.16% \| 4.95e-14 \|  
\| s \= 6 (β \= 1/64) \| 1.000000 \| 0.000431 \| 0.962143 \| 98.97% \| 2.34e-13 \|

## **1.3 Downstream 28D Gated-FFN Drop-In Fidelity & Honest Substrate-Economics Boundary**

Benchmarked via `savce_prism_glu_bench.c` on a 28D → 28D → 4D gated FFN over 256 test vectors:

* Exact 2-Stage Homodyne ReGLU (Q12.12): Cosine vs ReGLU \= 1.000000, RelRMSE \= 0.000095, Top-1 Classification Accuracy \= 100.00% (ReGLU reference) / 84.77% (SwiGLU reference).  
* Single-Pass Prism-DiodeGLU (s \= 4): Cosine vs ReGLU \= 0.999981, RelRMSE \= 0.006171, Top-1 Classification Accuracy \= 100.00% (ReGLU reference) / 84.77% (SwiGLU reference).  
* Zero-Float Compiled C99 Bit-Exact Audit (10,000 vectors × 28 products \= 280,000 products):  
  * Homodyne ReGLU mismatches: 0 / 280,000 (0.0000%).  
  * Single-Pass DiodeGLU (s \= 4\) strictly inside \|16·g\| ≥ \|u\|: 0 / 271,200 mismatches (0.0000%).  
* Honest Substrate-Economics Boundary (500,000 28D Blocks on an x86 CPU):  
  * Dense Integer ReGLU (28 native CPU multiplies): 34,232,507 blocks/s (14.61 ms).  
  * Software-Simulated PG(5, F₂) Homodyne ReGLU: 652,719 blocks/s (766.03 ms, 52.4× slower than native hardware SIMD multipliers).  
  * Software-Simulated Single-Pass DiodeGLU (s \= 4): 569,620 blocks/s (877.78 ms).  
  * Architectural conclusion: Simulating a 63-simplex wavefield in software on a CPU with native SIMD multipliers never outperforms direct integer arithmetic. Theorem T-21 / T-24 delivers its physical advantage exclusively on analog, photonic, or RF wave substrates offering O(1) physical transit time and 0 digital multipliers, or within multiplier-free ASIC/FPGA interconnect fabrics.

# **Section 2: Exploration 08B — Unified 6-Subsystem Zero-Float FWHT \+ 2I³ \+ K₄ Non-Abelian Sheaf C99 Runtime (Theorem T-25)**

## **2.1 Architecture & AUD-07 Closure**

The autonomous runtime (`savce_autonomous_pg5_2i3_sheaf_runtime.c`, 70,296 B binary, 0 floating-point operations, 0 unused helper functions) consolidates SIX concurrent SAVCE subsystems onto ONE 63-simplex PG(5, F₂) wavefield demuxed strictly via zero-table Sylvester FWHT-8/16/32 butterflies. AUD-07 was formally closed by stripping unused arithmetic helpers (such as `ashift_r`):

* Channel 1 (B₇, 3-term Fano sums \>\> 4): Thermal AR(1) telemetry, autonomous pure-integer 16-τ certified recompiler, and 11-state Event Core.  
* Channel 2 (B₈, FWHT-8\[1..4\] \>\> 5\) \+ Channel 3 (B₁₆, FWHT-16\[2..9\] \>\> 5): 3-Channel 2I³ (1,728,000 exact Z\[φ\] states, K \= 16 blind r ∈ {1, 2}, 272 prototypes in 12D) stressed at 4× higher noise (σ \= 0.20, where 2I² suffered 0.05% confusion in Exp 07C).  
* Channel 3 remaining 6 dimensions (B₁₆, FWHT-16\[10..15\] \>\> 5): Live 4-Sensor K₄ Non-Abelian 2I Gauge Sheaf (120×120 uint8\_t multiplication lookup table, 4 triangular Wilson loops, 1-shot corrupted-edge localization).  
* Channel 4 (B₃₂, FWHT-32\[4..28\] \>\> 5): Live 24D MoE Subspace Sketch and δ → Pure-Integer Pairwise NOC-002 Top-4 Router Certifier (evaluating 32 experts).  
* Epoch Sealer: Native 28-limb 5-adic VL5Q sealing 10-bit 5-subsystem causal receipts across 64-tick (640-bit) epochs.

## **2.2 Verified 20-Seed × 400-Tick (8,000-Tick) High-Noise 6-Subsystem Benchmark**

Evaluating high-noise resilience (σ \= 0.20 on 2I³, 800 K₄ order-swap attacks) across all operational modes:

| C99 Mode (Zero Floats) | Throughput (ticks/s) | Ch 1 Post-Switch RMSE | Fits / Seed | High-Noise 2I³ (σ=0.20) Unam / R1(\#5) / R2(\#3,\#12) | K₄ Non-Abelian Sheaf (Attacks / Clean FP) | Ch 4 NOC-002 False Certs |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| ALWAYS\_PASSIVE | 149,831 | 0.6399°C | 0.00 | 7,199/7,200 · 400/400 · 400/400 (0 conf) | 800/800 · 0/7,200 | 0 / 8,000 |
| ALWAYS\_ACTIVE\_SEARCH | 65,760 | 0.0978°C | 380.00 | 7,199/7,200 · 400/400 · 400/400 (0 conf) | 800/800 · 0/7,200 | 0 / 8,000 |
| AUTONOMOUS\_EVENT\_DRIVEN | 135,849 (2.07× vs Active) | 0.2057°C (3.11× vs Passive) | 5.30 (71.7× cut) | 7,199/7,200 · 400/400 · 400/400 (0 conf) | 800/800 · 0/7,200 | 0 / 8,000 |

## **2.3 Additional Verification & Causal Integrity Metrics**

* Honest High-Noise Erasure Boundary: Exactly 1 of 7,200 unanimous ticks at σ \= 0.20 experienced an honest tail erasure (7,199 / 7,200 \= 99.986%, aligning with Obligation 7.2's 99.99% theoretical curve). Conflict confusion across all 800 R1+R2 adversarial injection attacks remained identically 0 / 800 (0.0000%).  
* Independent Python 5-Adic VL5Q Unwind: 125 / 125 epochs (80,000 exact bits) successfully unwound; 7,999 / 8,000 (99.99%) exact 5-subsystem ground-truth match achieved (the single delta corresponds to the isolated σ \= 0.20 honest erasure); 200 / 200 (100.00%) Step-0 tamper attempts were refused.

# **Section 3: Exploration 08B-RTL — Pruned 255-Adder FWHT Verilog-2001 RX, K₄ Sheaf Guard & Saturating Top v2 (AUD-08 Closed)**

The architecture is implemented in three zero-multiplier, zero-latch Verilog-2001 hardware modules verified to bit-exact precision:

1. `savce_pg5_fwht_rx.v` (24,784 B, SHA-256 6b...): Decodes ALL 56 channel wires (55 independent dimensions) utilizing pruned Sylvester FWHT-8/16/32 butterfly structures. Pruning the 7 unused DC/coarse final-stage wires reduces total combinational hardware logic to 255 add/sub nodes (3.40× smaller than Exploration 07B's 867 adders for only 35 wires), requiring 0 multipliers, 0 latches, and leaving 0 unused wires. Verilog-parsed GCC C99 \-Werror verification against Python across 5,000 frames (2,500 clean \+ 2,500 with ±128-LSB noise \= 280,000 outputs) established:  
   * 0 / 2,500 clean errors.  
   * 0 / 280,000 bit-exact mismatches.  
2. `savce_k4_2i_sheaf_guard.v` (6,599 B) \+ `twoi_mul_120x120.hex` (14.4 KiB exact 2I Cayley BRAM): Evaluates all 4 K₄ triangular Wilson loops utilizing zero-multiplier shift-sub BRAM address calculation `(a << 7) - (a << 3) + b == 120·a + b` (verified bit-exact over all 14,400 coordinate pairs), generating a 3-bit 1-shot `isolated_edge` descriptor.  
3. `savce_pg5_silicon_top_v2.v` (3,561 B): Formally resolves and closes AUD-08 by replacing wrapping addition on `T_cur_q16 = T_off_q16 + OFF45_Q16` with saturating `sat_q16_add`, matching `rcpu.psa.q16_16_add` bit-identically. Interconnects `savce_pg5_fwht_rx`, `savce_k4_2i_sheaf_guard`, and `savce_q16_16_event_core` with unified Byzantine and sheaf fault quarantine mechanisms.

