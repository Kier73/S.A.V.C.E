# Cross-Corpus Connection \#1: Non-Abelian SU(2) Holonomy & Continuous \$S^7\$ Stiefel Fatigue \$\\leftrightarrow\$ The P vs. BQP \$h \= n/2\$ Wall

**Date:** December 6, 2026  
**Target Obstruction:** Hidden isotropic subspace recovery \$V \\le \\mathbb{F}*2^n\$, \$\\dim V \= h \= n/2\$ (\$2h \- n \= 0\$, Bläser et al. 2026 Conjecture 28), where \$T\|*{V^3} \\equiv 0 \\pmod 2\$ under \$\\mathrm{GL}(n, \\mathbb{F}\_2)\$ scrambling.  
**Source Corpora Bridged:** `BREAKTHROUGH_META_PROTOCOL_V1.md` & `bqp_phase10_rref_omp.c` (P-vs-BQP-Research) \$\\leftrightarrow\$ AlgoSolve Papers 02–03 (`AsyncFatigueAttentionSAT`, Continuous \$S^7\$ Ramsey ODE, SU(2) Wilson-Loop Audit) & Note 8 (`note8_nonabelian_consensus_and_refusal.md`).

---

## 1\. Falsification Verdict

**HYPOTHESIS FALSIFIED (Clean Negative Certificate for Breaking the \$h \= n/2\$ Wall; Partial Confirmation for Conditional Basis Repair).**

Neither (a) static Non-Abelian SU(2) Gauge Laplacian / Wilson-Loop Holonomy probes nor (b) Continuous \$S^7\$ / \$V\_4(\\mathbb{R}^8)\$ Stiefel-Frame Fatigue-Attention flows break the \$\\tilde{O}(2^{n/2})\$ Conjecture-28 wall above \$n \= 16\$:

1. **SU(2) Holonomy Blind Seed Discrimination (Part a-A1) — FALSIFIED:** Across \$n \= 12\\dots 30\$, all four SU(2) gauge Laplacian and Wilson-loop holonomy observables on Hessian slices \$A\_v\$ yield **pure random-noise AUROC (\$0.467\\text{–}0.572\$, mean \$0.502\\text{–}0.522\$)** because \$\\mathrm{GL}(n, \\mathbb{F}\_2)\$ scrambling destroys coordinate-basis graph invariants.  
2. **SU(2) 1-Shot Dissenter Localization (Part a-A2) — CONFIRMED (Conditional):** Given \$h-1\$ true basis vectors in \$V\$ plus 1 dissenter \$v\_d \\notin V\$, Note-8 SU(2) Wilson-loop holonomy achieves **92.0% Top-1 at \$n=12\$** and **100.0% Top-1 across \$n=16\\dots 30\$** (SU(2) Gauge Laplacian: **90–100% for \$n \\ge 16\$**), matching classical violation-degree counting (96–100%). This confirms 1-shot basis repair *after* \$V\$ is nearly found, but provides zero leverage on blind seed discovery.  
3. **Continuous \$S^7\$ / \$V\_4(\\mathbb{R}^8)\$ Stiefel-Frame Fatigue-Attention Flow (Part b) — FALSIFIED ABOVE \$n \= 12\$:** Every continuous and discrete local flow solves **3/3 (100%)** at \$n \= 12, h \= 6\$ (\$\\alpha \= \\binom{h}{3}/h^2 \= 0.556\$, under-constrained with \$\\sim 2^{16}\$ accidental subspaces) and **collapses to 0/3 (0%) at \$n \= 16\\dots 30\$** (\$\\alpha \= 0.875 \\to 2.022\$), stalling in a glassy parity plateau (19%–32% unsatisfied triples) while Phase 10 OpenMP RREF still solves 3/3 at \$n \= 16\$ (1,149 ms) before timing out at \$n \\ge 20\$.  
4. **Equatorial Fatigue Ablation (\$R\_i \= 0\$):** Removing \$R\_i\$ (\$\\delta \= 0, g\_R \= 0\$) leaves the glassy plateau statistically unchanged across \$n \= 16\\dots 30\$ (e.g., \$n=24\$: 56.00 vs. 56.00 unsat; \$n=30\$: 145.33 vs. 144.00 unsat), contrasting sharply with 3-SAT (60% \$\\to\$ 0% collapse) and Ramsey \$K\_{24}\$.

---

## 2\. Experimental Setup & Exact Problem Formulation

- **Generator:** Exact Bläser et al. Conjecture-28 generator (`make_planted_cubic` from `bqp_algebraic_engine_v10_unified.zip`): plants \$V\_0 \= \\text{span}{e\_0,\\dots,e\_{h-1}}\$ with \$T(e\_i, e\_j, e\_k) \= 0\$ for \$k \< h\$ and i.i.d. \$\\mathrm{Bernoulli}(1/2)\$ for \$k \\ge h\$, scrambled by uniform random \$A \\in \\mathrm{GL}(n, \\mathbb{F}*2)\$ conditioned on \$V*{\\text{secret}} \= A^{-1} V\_0\$ lying in the generic RREF chart \$\[I\_h \\mid M\]\$ (\$h^2\$ binary variables, \$\\binom{h}{3}\$ cubic parity constraints). Three independent instances per \$n \\in {12, 16, 20, 24, 26, 28, 30}\$.  
- **Hardware & Compilation:** 2 vCPUs, `gcc 12.2.0 -O3 -march=native -fopenmp -shared -fPIC -lm` (`conn01_su2_stiefel_bqp_kernels.c`), exact `uint64_t pair_form[h][h]` incremental parity engine \+ Python/NumPy harness (`conn01_su2_stiefel_bqp_harness.py`). Every reported solution is independently verified for exact isotropy \$T\|*{V^3} \\equiv 0\$ and checked for \$\\dim(V*{\\text{found}} \\cap V\_{\\text{secret}})\$.  
- **Budgets:** 2.0 s/instance for \$n \\le 20\$, 3.0 s/instance for \$n \\ge 24\$, 16 OpenMP restarts per continuous/WalkSAT solver (total suite runtime: 262.93 s).

---

## 3\. Exact Measured Results

### Part (a): SU(2) Gauge Laplacian & Wilson-Loop Holonomy Probes

Note-8 Orthogonal-Equator SU(2) exact geometry verified: \$D\_{\\text{int}}/D\_{\\text{unam}} \= 1.000000\$ for \$K \\in {4, 8, 16}\$.

| \$n\$ | \$h\$ | A1 AUROC: \$\\mathbb{F}\_2\$ Corank | A1 AUROC: SU(2) Orth \$\\lambda\_{\\min}\$ | A1 AUROC: SU(2) Signed \$\\lambda\_{\\min}\$ | A1 AUROC: SU(2) \$\\triangle\$-Frust | A1 AUROC: SU(2) Fiber | A2 Top-1: SU(2) Wilson | A2 Top-1: SU(2) GaugeLap | A2 Top-1: Classical Deg |
| ----: | ----: | ----: | ----: | ----: | ----: | ----: | ----: | ----: | ----: |
| 12 | 6 | 0.5476 | 0.5294 | 0.5210 | 0.4997 | 0.5341 | 92.0% | 64.0% | 96.0% |
| 16 | 8 | 0.5467 | 0.5060 | 0.4959 | 0.5141 | 0.5351 | 100.0% | 90.0% | 100.0% |
| 20 | 10 | 0.5080 | 0.4817 | 0.4891 | 0.5349 | 0.5152 | 100.0% | 100.0% | 100.0% |
| 24 | 12 | 0.4933 | 0.5724 | 0.5312 | 0.5494 | 0.4768 | 100.0% | 96.0% | 100.0% |
| 26 | 13 | 0.5568 | 0.5128 | 0.4979 | 0.4801 | 0.4971 | 100.0% | 98.0% | 100.0% |
| 28 | 14 | 0.5067 | 0.4929 | 0.4666 | 0.5164 | 0.4958 | 100.0% | 100.0% | 100.0% |
| 30 | 15 | 0.5604 | 0.5562 | 0.5085 | 0.5374 | 0.4805 | 100.0% | 100.0% | 100.0% |

### Part (b): Continuous \$S^7\$ / Stiefel Fatigue-Attention vs. Phase 10 RREF & Discrete WalkSAT

*(3 chart-aligned planted instances per \$n\$; mean best unsatisfied triples out of \$\\binom{h}{3}\$ and mean wall-clock ms)*

| \$n\$ (\$h\$) | Vars / Triples (\$\\alpha\$) | Phase 10 RREF OMP | Discrete WalkSAT | \$S^7\$ Fatigue (Full) | \$S^7\$ Ablation (\$R\_i=0\$) | \$V\_4(\\mathbb{R}^8)\$ Stiefel |
| :---- | :---- | ----: | ----: | ----: | ----: | ----: |
| 12 (6) | 36 / 20 (0.556) | **3/3** (10.3 ms, 64 nodes) | **3/3** (0.00 u, 4.9 ms) | **3/3** (0.00 u, 13.6 ms) | **3/3** (0.00 u, 7.9 ms) | **3/3** (0.00 u, 16.2 ms) |
| 16 (8) | 64 / 56 (0.875) | **3/3** (1,149 ms, 2.25M) | 0/3 (3.00 u, 2,006 ms) | 0/3 (4.33 u, 2,012 ms) | 0/3 (5.33 u, 2,009 ms) | 0/3 (4.67 u, 2,009 ms) |
| 20 (10) | 100 / 120 (1.200) | 0/3 (2,001 ms, 2.43M) | 0/3 (17.00 u, 2,010 ms) | 0/3 (23.00 u, 2,016 ms) | 0/3 (23.00 u, 2,020 ms) | 0/3 (23.00 u, 2,017 ms) |
| 24 (12) | 144 / 220 (1.528) | 0/3 (3,004 ms, 2.36M) | 0/3 (49.67 u, 3,019 ms) | 0/3 (56.00 u, 3,024 ms) | 0/3 (56.00 u, 3,031 ms) | 0/3 (55.67 u, 3,022 ms) |
| 26 (13) | 169 / 286 (1.692) | 0/3 (3,006 ms, 2.15M) | 0/3 (72.00 u, 3,010 ms) | 0/3 (81.00 u, 3,028 ms) | 0/3 (78.33 u, 3,028 ms) | 0/3 (78.67 u, 3,030 ms) |
| 28 (14) | 196 / 364 (1.857) | 0/3 (3,006 ms, 1.87M) | 0/3 (100.33 u, 3,023 ms) | 0/3 (109.00 u, 3,031 ms) | 0/3 (110.33 u, 3,031 ms) | 0/3 (110.33 u, 3,042 ms) |
| 30 (15) | 225 / 455 (2.022) | 0/3 (3,007 ms, 1.45M) | 0/3 (133.67 u, 3,024 ms) | 0/3 (145.33 u, 3,031 ms) | 0/3 (144.00 u, 3,047 ms) | 0/3 (141.67 u, 3,040 ms) |

**Pure Smooth Cosine-Parity Diagnostic (\$E(M) \= \\sum\_{a\<b\<c} \\frac{1}{2}(1 \- \\cos(\\pi \\tilde{T}(v\_a, v\_b, v\_c)))\$):** Stalls even at \$n \= 12\$ (**5/20 unsat**, \$E \= 8.16\$, 34.8 ms), \$n \= 16\$ (**19/56 unsat**, \$E \= 22.27\$, 52.9 ms), and \$n \= 20\$ (**50/120 unsat**, \$E \= 50.50\$, 106.5 ms) due to \$O(n^3)\$ periodic cosine local minima.

---

## 4\. Quantitative Negative Certificate: Why Both Mechanisms Hit a Structural Wall

Following Stage 2 of `BREAKTHROUGH_META_PROTOCOL_V1.md`, this experiment isolates three exact mathematical obstructions:

1. **Basis-Dependence Obstruction (SU(2) Holonomy):** Under \$A \\in \\mathrm{GL}(n, \\mathbb{F}*2)\$, \$A\_v \\mapsto A^T A*{Av} A\$ scrambles the coordinate graph completely. Static SU(2) gauge Laplacians and triangle Wilson loops on \$A\_v\$ are not \$\\mathrm{GL}(n, \\mathbb{F}\_2)\$-invariant, whereas the only \$\\mathrm{GL}\$-invariant single-slice statistic (\$\\mathrm{corank}(A\_v)\$) is statistically near-blind at \$2h \- n \= 0\$.  
2. **Zero Disjunctive Slack & Growing 3-XORSAT Spin-Glass Density (\$\\alpha \\approx h/6\$):** In 3-SAT and Ramsey, satisfied clauses typically have \$\\ge 2\$ protectors (\$M\_i \= 0\$), allowing sole-protector rigidity \$M\_i\$ to steer variables along zero-break channels. In cubic parity \$T(v\_a, v\_b, v\_c) \= 0 \\pmod 2\$, **every active variable is a sole protector** (flipping it deterministically breaks the triple), and variable degree grows as \$\\Theta(h^2)\$ (\$\\alpha \= \\binom{h}{3}/h^2\$ crosses the random 3-XORSAT dynamical freezing threshold \$\\alpha\_d \\approx 0.818\$ right between \$n=12\$ \[\$\\alpha=0.556\$\] and \$n=16\$ \[\$\\alpha=0.875\$\]).  
3. **Global Freezing vs. Local Limit Cycles (\$R\_i\$ Ablation):** Equatorial-crossing fatigue \$R\_i\$ breaks *local* 2-cycles within 1–5 violations of a solution. On dense cubic parity at \$n \\ge 16\$, the system freezes globally at 19%–32% unsatisfied triples—far outside the local basin of the unique planted subspace \$V\_{\\text{secret}}\$—explaining why \$R\_i\$ produces no measurable gain.

**Actionable Implication for Phase 11+:** Continuous local-geometry relaxations and coordinate-graph holonomies cannot bypass the \$h \= n/2\$ XORSAT freezing barrier. Breaking Conjecture 28 above \$n \= 24\$ requires **\$\\mathrm{GL}(n, \\mathbb{F}\_2)\$-invariant global algebraic elimination** (e.g., Gröbner/XL/Macaulay linearization on the degree-3 \$\[I\_h \\mid M\]\$ ideal or exact \$\\mathbb{F}\_2\$ algebraic-geometric invariants over the Grassmannian \$\\mathrm{Gr}(h, \\mathbb{F}\_2^n)\$), while Note-8 SU(2) holonomy remains directly useful for 1-shot dissenter verification once a near-isotropic basis is proposed.