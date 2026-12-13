# **Exploration 11 Lab Note — Soft-Decision Multi-Root 600-Cell K₅ Holonomy Decoding (Theorem T-30) and Unified 127-Simplex PG(6, F₂) 7-Subsystem Zero-Float Runtime & Parseval Precision-Floor Law (Theorem T-31)**

## **Technical Metadata Block**

* **Date:** December 9, 2026  
* **Folder:** 02\_Exploration\_Lab\_Notes\_and\_Suites inside Substrate Agnostic Virtual Computation Explorations  
* **Master Index:** [00\_SAVCE\_Master\_Index\_and\_Continuity\_Log](https://docs.google.com/document/d/1hGXeSwteIxio1GDS-jlZiJl00aLFCSiKHdWOjiCdt8I/edit)  
* **Theorem Compendium:** [SAVCE\_Theorem\_Compendium\_v1.0](https://docs.google.com/document/d/1xdQQv3xLdu7_6A2gVQuFd0qI7nZO_IrMy6KHKU_ommA/edit)  
* **Agent Function Guide:** [SAVCE\_Throughline\_Audit\_and\_Agent\_Function\_Guide\_v1.0](https://docs.google.com/document/d/1Ig2ZIURcuClLxGmH0u37JXUTfggr5mSnzke0B2efA-I/edit)  
* **Reproducible Archive:** savce\_exploration\_11\_suite.zip (in 02\_Exploration\_Lab\_Notes\_and\_Suites; contains savce\_exploration\_11\_evidence.json, savce\_pg6\_7subsys\_runtime.c, README\_SUITE\_11.txt)  
* **Execution Host:** Linux 4.19.0-gvisor x86\_64, Python 3.10.16, GCC 12.2.0 (-O3 \-Wall \-Wextra \-Werror \-std=c99)  
* **Master Zero-Float Receipt (savce.exploration-11-evidence.v1):** `fd8b7b19f646076c3755b3951648d3608ce497be14f580fb51f88f9eb94de34f` (contains\_float \== False)

# **Section 1: Exploration 11B — Soft-Decision Multi-Root Top-2 600-Cell K₅ Holonomy Decoding (Theorem T-30)**

## **1.1 Algebraic Coding Geometry of Flat K₅ Connections**

On K₅ (10 edges, 120¹⁰ ≈ 6.2 × 10²⁰ ambient states), a flat 2I connection U(u → v) \= h\_v h\_u⁻¹ is completely determined by 4 vertex potentials (fixing h₀ \= 1), yielding 120⁴ ≈ 2.07 × 10⁸ flat codewords (rate 4/10 \= 0.40). Modifying any vertex potential alters all 4 incident edges, establishing an exact minimum edge-Hamming distance d\_min \= 4 edges and minimum 40D Euclidean chord distance d\_K5 \= √(4 / φ²) \= 2 / φ \= 1.236068. This architecture delivers a \+6.02 dB (4× squared distance) topological coding gain over single-edge 600-cell symbols (1 / φ \= 0.618034).

## **1.2 Multi-Root Top-2 Spanning-Tree Decoder & Security Defect Caught Between v1 and v2**

Evaluating Top-2 600-cell candidates across all 5 vertex-star spanning trees generates ≤ 80 flat K₅ candidates per tick via pure integer table lookups and vector dot products.

* **Honest Security Defect Caught in v1:** On the initial build, verifying solely whether an intact opposite K₄ existed misclassified 100% of adversarial 2-edge face-canceling collusions (on edges (0,1) and (1,2), both incident on vertex 1\) as ROGUE\_VERTEX(1), yielding 0% collusion refusal under clean conditions.  
* **Exact Topological Fix (v2 Outlier-Cardinality Gate):** Fixing the flat opposite-K₄ connection and minimizing outlier counts across vertex v's 4 incident edges sharply isolates every fault class:  
  * **0 outliers** (+ Forney margin ≥ 0.18) → FLAT  
  * **1 outlier** (+ Forney margin ≥ 0.18 on trimmed-9 score) → HEALED\_EDGE (1-shot exact pre-fault recovery)  
  * **2 outliers** → REFUSE\_MULTI\_FAULT (strictly refuses 2-edge collusion)  
  * **≥ 3 incident outliers** at a unique vertex v with intact opposite K₄ → ROGUE\_VERTEX(v)

## **1.3 Verified Noise & INT4 Sweep**

Evaluation parameters: 400 Trials × 4 Classes × 9 Media \= 14,400 Trials, R\_out \= 0.48, Forney Margin \= 0.18.

| Medium Regime | Soft Clean Exact | Wrong State Err | 1-Edge Loc+Heal | 2-Edge Coll Refused | Rogue Vertex Isolated |
| :---- | :---- | :---- | :---- | :---- | :---- |
| Clean (σ\_w \= 0.00) | 400 / 400 (100.0%) | 0 / 400 (0.00%) | 400 / 400 (100.0%) | 400 / 400 (100.0%) | 400 / 400 (100.0%) |
| Noise σ\_w \= 0.06 | 400 / 400 (100.0%) | 0 / 400 (0.00%) | 400 / 400 (100.0%) | 400 / 400 (100.0%) | 398 / 400 (99.5%) |
| Noise σ\_w \= 0.08 | 400 / 400 (100.0%) | 0 / 400 (0.00%) | 398 / 400 (99.5%) | 400 / 400 (100.0%) | 390 / 400 (97.5%) |
| Noise σ\_w \= 0.10 | 400 / 400 (100.0%) | 0 / 400 (0.00%) | 396 / 400 (99.0%) | 400 / 400 (100.0%) | 377 / 400 (94.2%) |
| Noise σ\_w \= 0.12 | 398 / 400 (99.5%) | 0 / 400 (0.00%) | 370 / 400 (92.5%) | 400 / 400 (100.0%) | 363 / 400 (90.8%) |
| Noise σ\_w \= 0.15 | 366 / 400 (91.5%) | 0 / 400 (0.00%) | 262 / 400 (65.5%) | 395 / 400 (98.8%) | 321 / 400 (80.2%) |
| Noise σ\_w \= 0.18 | 231 / 400 (57.8%) | 0 / 400 (0.00%) | 131 / 400 (32.8%) | 388 / 400 (97.0%) | 234 / 400 (58.5%) |
| Noise σ\_w \= 0.20 | 145 / 400 (36.2%) | 2 / 400 (0.50%) | 83 / 400 (20.8%) | 380 / 400 (95.0%) | 178 / 400 (44.5%) |
| B-side 4-bit INT4 | 400 / 400 (100.0%) | 0 / 400 (0.00%) | 399 / 400 (99.8%) | 400 / 400 (100.0%) | 400 / 400 (100.0%) |

**Headline Improvement over Exp 10A Hard TopoHeal:** At σ\_w \= 0.12, clean exact recovery increases from 87.8% → 99.5% (+11.7 pp over Exp 10A, \+62.5 pp over hard Voronoi) and 1-edge attack localization/healing jumps from 46.8% → 92.5% (+45.7 pp) while maintaining 100.0% 2-edge collusion refusal and 0.00% wrong-state errors up through σ\_w \= 0.18.

**Honest Boundary:** Wrong-state errors first appear at σ\_w \= 0.20 (2 / 400 \= 0.50%), matching the theoretical 4D 3σ \= 1.20 ≈ d\_K5 \= 1.2361 coding wall.

# **Section 2: Exploration 11A — Unified 127-Simplex PG(6, F₂) 7-Subsystem Zero-Float C99 Runtime & The 8-Bit Parseval Precision Floor (Theorem T-31)**

## **2.1 Architecture**

The runtime is realized in `savce_pg6_7subsys_runtime.c` (78,664 B binary, GCC \-O3 \-Werror, 0 float/double declarations, 0 unused helpers). It executes all seven SAVCE subsystems concurrently on ONE 127-simplex zero-ROM FWHT-128 wavefield using deterministic integer arithmetic (including exact 64-bit integer `isqrt64` for S³ unit normalization in the Ch 5 Soft-List K₅ decoder):

* **Subsystem 1:** Zero-ROM Sylvester FWHT-8/16/32/64 \+ Fano PG(6, F₂) 5-Channel Demux (0 multipliers).  
* **Subsystem 2 (Ch 1, B₇, \>\>5):** Thermal AR(1) \+ Autonomous Pure-Integer 16-τ Certified Recompile.  
* **Subsystem 3 (Ch 2+3, B₈+B₁₆, \>\>6):** 3-Channel 2I³ (1.728M states, K \= 16 blind r ∈ {1,2}, 272 protos).  
* **Subsystem 4 (Ch 4, B₃₂, \>\>6):** Quantization-Aware 32-Expert Pairwise NOC-002 MoE Router (with exact FWHT-32 Parseval envelope \|\|Δp₄\|\|₂ ≤ step / 4).  
* **Subsystem 5 (Ch 5, B₆₄, \>\>6, 40D):** 40D 600-Cell K₅ Soft-List Holonomy Decoder (≤ 80 candidates, complete 5-class taxonomy).  
* **Subsystem 6:** 4-Bit (11-State) Ties-to-Even Q16.16 Event Core \+ Conservative Bit-Shift S³ Equator Guard.  
* **Subsystem 7:** Native 28-Limb 5-Adic VL5Q 64-Tick (640-Bit) Epoch Sealer.

## **2.2 Honest Soundness Catch & The 8-Bit Parseval Precision-Floor Law**

On the initial INT4 run, operating NOC-002 without accounting for B-side 4-bit quantization on B₃₂ produced 454 / 5,120 false certifications. Applying the exact Parseval FWHT-32 worst-case quantization envelope \|\|Δp₄\|\|₂ ≤ step / 4 (= max\|u\_B\[64:96\]\| / 28 for INT4; max\|u\_B\[64:96\]\| / 508 for INT8) alongside precomputed pairwise parallel sensitivities MOE\_DPAR\[i\]\[j\] eliminated 100% of false certifications (0 / 5,120 across all 4 physical media).

The empirical benchmark covers 16 seeds × 320 ticks \= 5,120 ticks (10 bench iterations \= 51,200 ticks per medium):

| Physical Medium (5,120 Ticks) | Throughput | Ch 1 Post-Switch RMSE | Ch 2+3 2I³ (Unam / R1 / R2) | Ch 4 NOC-002 Certs & False | Ch 5 40D 600-Cell K₅ (Clean / 1-Br / Rogue / Coll) | 5-Adic Unwind & Step-0 Tamper |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| CLEAN\_Q16\_16 | 44,883 ticks/s | 0.2126°C (4.31 fits) | 4,608/4,608 · 256/256 · 256/256 | 2,823/5,120 · 0 false | 4,352/4,352 · 256/256 · 256/256 · 256/256 | 80/80 · 100/100 |
| NOISY\_B64\_W008 (σ\_w=0.08 on B₆₄) | 56,577 ticks/s | 0.2126°C (4.31 fits) | 4,608/4,608 · 256/256 · 256/256 | 2,823/5,120 · 0 false | 4,352/4,352 (0 wrong) · 254/256 · 247/256 · 256/256 | 80/80 · 100/100 |
| INT8\_ALL5\_BLOCKS (Parseval mx/508) | 50,204 ticks/s | 0.2236°C (4.44 fits) | 4,608/4,608 · 256/256 · 256/256 | 1,713/5,120 (37.2% ID) · 0 false | 4,352/4,352 · 256/256 · 256/256 · 256/256 | 80/80 · 100/100 |
| INT4\_ALL5\_BLOCKS (Parseval mx/28) | 60,975 ticks/s | 0.6213°C (12.38 fits) | 4,608/4,608 · 256/256 · 256/256 | 0/5,120 (fail-closed) · 0 false | 4,352/4,352 (0 wrong) · 256/256 · 254/256 · 256/256 | 80/80 · 100/100 |

## **2.3 Core Architectural Conclusion**

Discrete algebraic and topological channels (2I³ in B₈+B₁₆, 600-cell K₅ Soft-List in B₆₄, and 5-adic VL5Q) remain 99.2%–100.0% accurate down to 4-bit INT4 quantization. Conversely, continuous metric margin certification (NOC-002 in B₃₂) and sub-0.25°C thermal tracking (Ch 1 in B₇) necessitate ≥ 8-bit INT8 B-side resolution to maintain simultaneous soundness (0 false certifications) and operational throughput.