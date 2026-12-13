# **Paper 03: Asynchronous *O*(1) *S*7 Fatigue-Attention SAT, Zero-Flip Continuous Ramsey *K*42 & *K*34/*K*35, and *SU*(2) Holonomy vs. Tropical LSE Audits**

**Date:** December 6, 2026  \|  **Lab:** AlgoSolve Experimental Lab (03\_experimental\_lab\_and\_papers)  \|  **Follows:** Papers 01 & 02

## **Abstract**

We report Wave 3 of our experimental program bridging continuous Riemannian geometry, AI-native attention, and archival non-Abelian / tropical intuitions: (1) **Native C11+OpenMP AsyncFatigueAttentionSAT** converts synchronous *O*(*m*) attention into ***O*****(1) asynchronous active-clause *S*7 Riemannian wave propagation** (3.4–4.6 M micro-steps/s) with exact incremental sole-satisfier rigidity *Mi* and exact lazy-decayed equatorial-crossing fatigue *Ri*, matching compiled algo\_probsat\_omp's exact SAT rate on **4 of 5 critical 3-SAT suites** (60% at *n*\=500 unplanted; 100% in 1.35 ms at *n*\=1,000 planted and 3.75 ms at *n*\=2,500 planted — within 1.18×–1.49× of discrete ProbSAT with zero discrete flips), with an ablation proving removing *Ri* collapses *n*\=1,000 unplanted from 60% → 0%; (2) **Continuous *S*7 Ramsey ODE v2** with smooth global force normalization solves warm-started ***R*****(5,5) *K*42 (0 / 850,668 in 11.3 ms, step 31\)** with zero discrete flips and slashes cold-start violations on **open *R*(4,6) *K*34** to **6–7 / 1,391,280 (99.9995%)** and **open *R*(4,6) *K*35** to **16 / 1,675,520 (99.99905%)**; and (3) empirical audits establish that **Non-Abelian *SU*(2) Wilson-Loop Holonomy & Gauge Laplacian** defeat the 1/*K* Halfway-Mixture Tax with **96–100% Top-1** dissenting-edge localization on group-structured cycles (vs. 76–78% classical) while exposing why static holonomy stalls on disjunctive 3-SAT (0.620 AUROC) and why Smooth Tropical LSE underperforms cubic CTDS (linear vs. cubic vanishing near satisfaction).

## **1\. Asynchronous *O*(1) *S*7 Fatigue-Attention SAT vs. OpenMP ProbSAT**

Maintaining incremental sat\_cnt\[c\], sat\_xor\[c\] (*O*(1) sole-satisfier recovery), M\[v\], and a dense unsat\_list updated only when a continuous *S*7 trajectory crosses *zi* \= 0, each micro-step updates only the 3 variables of an active unsatisfied clause (\~218 ns/micro-step) and integrates equatorial fatigue continuously via ∫ exp(−25*z*2)\|*dz*\|.

| 3-SAT Suite (2 vCPUs, OpenMP) | C11 1D CTDS (Sync) | AsyncFatigue *S*7 (Det) | AsyncFatigue *S*7 (Stoch) | AlgoSolve ProbSAT OMP |
| :---- | :---- | :---- | :---- | :---- |
| Unplanted *n*\=250, α=4.20 (6 inst) | 1/6 (2.50 u, 27.7ms) | **2/6 (0.67 u)**, 116.9ms | **2/6 (0.67 u)**, 117.1ms | 2/6, 46.3ms |
| Unplanted *n*\=500, α=4.20 (5 inst) | 0/5 (6.00 u, 30.3ms) | **3/5 (0.60 u)**, 97.0ms | **3/5 (0.60 u)**, 94.6ms | 3/5, 41.4ms |
| Unplanted *n*\=1000, α=4.20 (5 inst) | 0/5 (20.4 u, 23.0ms) | **3/5 (0.60 u)**, 196.2ms | 2/5 (0.60 u), 237.7ms | **4/5**, 77.8ms |
| Planted *n*\=1000, α=4.26 (5 inst) | 1/5 (2.80 u, 20.6ms) | **5/5 (0.00 u)**, 1.56ms | **5/5 (0.00 u)**, **1.35ms** | 5/5, 1.14ms |
| Planted *n*\=2500, α=4.26 (4 inst) | 0/4 (3.00 u, 35.7ms) | **4/4 (0.00 u)**, 3.90ms | **4/4 (0.00 u)**, **3.75ms** | 4/4, 2.51ms |

**Fatigue Ablation (Unplanted *n*\=1,000, α=4.20):** Setting δ=0, *gR*\=0 collapsed solve rate from **60% (3/5, 0.60 unsat)** to **0% (0/5, 5.60 unsat)** despite running faster (7.02 Msteps/s), proving continuous equatorial fatigue is the decisive limit-cycle breaker. The remaining 2.3× gap vs. ProbSAT on unplanted 3-SAT comes from \~1.25–1.30 simultaneous crossings/micro-step vs. ProbSAT's exact 1.0 flip/step.

## **2\. Zero-Flip Continuous *S*7 Ramsey ODE v2: *K*42 Solved & *K*34/*K*35 Slashed**

Adding smooth global force normalization *F*eff \= *F* · *f*cap/(*f*cap \+ max\|*F*\|), lazy on-demand *Me*, and an exact zero-crossing cache cut simultaneous crossings/step from 57.3 → 1.44 and lifted throughput to 40,363 steps/s:

| Ramsey Target | Total Cliques | Init → Best (Sat %) | Breakdown | Runtime | Independent Verifier |
| :---- | :---- | :---- | :---- | :---- | :---- |
| ***R*****(5,5) *K*42** (Cyclic(43)\\{0} warm-start) | 850,668 | 38 → **0 (100.0000%)** | *K*5\=0, *K*5\=0 | **11.3 ms** (step 31\) | Exact Bitmask \= 0 |
| **OPEN *R*(4,6) *K*34** (cold start) | 1,391,280 | 1,172 → **7 (99.99950%)** (6 in sweep) | *K*4\=7, *K*6\=0 | 10.50 s | Exact Bitmask \= 7 |
| **OPEN *R*(4,6) *K*35** (cold start) | 1,675,520 | 2,100 → **16 (99.99905%)** | *K*4\=12, *K*6\=4 | 9.51 s | Exact Bitmask \= 16 |

## **3\. Non-Abelian *SU*(2) Wilson-Loop Holonomy & Smooth Tropical LSE Audits**

> * ***SU*****(2) Wilson-Loop & Gauge Laplacian (1-Shot Dissenter Localization):** Completely eliminated the 1/*K* Halfway-Mixture Tax on group-structured odd cycles and 2-XOR \+ 1 dissenting edge: **100.0% Top-1** on 2D tori and **96.0–100.0% Top-1** on random cycle graphs (vs. 76–78% classical diluted/greedy), plus **100% UNSAT detection** on Tseitin+Noise in 0.76 ms/inst and **0.620 AUROC** (vs. 0.536 degree) on small 3-SAT MUS cores. On disjunctive 3-SAT, static holonomy hits an intrinsic ceiling because disjunctions (∨) are non-invertible.  
> * **Smooth Tropical LSE Continuation (Honest Negative Result):** Underperformed 1D CTDS across 3-SAT (10% vs. 25% at *n*\=100; 5% vs. 20% at *n*\=150) and NAE-3 (0% vs. 25% at *n*\=100) because tropical min*k* *qk* vanishes only linearly *O*(*q*) near satisfaction whereas CTDS's cubic product *q*1*q*2*q*3 vanishes cubically, suppressing background noise from nearly-satisfied clauses.