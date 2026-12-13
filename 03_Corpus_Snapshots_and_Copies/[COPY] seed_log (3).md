# Seed log

Running record of the matching-seed experiments. Utility: `artifacts/matching_seed.py`.

## Seed (as of round 2)
T_q(Y) = Σ_M q^{cr(M)} ∏_{e∈M} y_e over perfect matchings of K_n in convex position.

| q | object | status |
|---|---|---|
| −1 | Pfaffian | easy (1 Pfaffian; one-pivot elimination exact) |
| 0 | noncrossing sum | easy (interval DP, O(n³)) |
| +1 | hafnian | no shortcut found |

## Established findings
- Gram lemma: an exact signed-determinant average needs support ≥ #PM.
- Single weighting (s=1), −q any N-th root of unity, N=2..24: exists at n=4, never at n=6,8,10.
- Elimination Y' = Y + (α y0i y1j + β y0j y1i)/y01: exact only at q=−1, (α,β)=(−1,+1).
- Rank of the crossing form on span(PM) over GF(2): 0, 6, 16, 30 for n=4..10 (fits C(n,2) − 3n/2).
- Complex Pfaffian rank of the hafnian: s=2 (n=6), s=6 (n=8) — same as a random target. No structure.
- Split rank (vertex-split grids) is rank 1 at q=±1: blind to the obstruction. Dropped.
- Context: T_q is the q-Gaussian mixed moment (Bożejko–Speicher): fermion / free / boson.

## Round 3 plan (three paths)
1. Expand the seed: add a nesting weight p, T_{q,p} = Σ q^{cr} p^{ne} ∏ y.
2. Adaptive generation: `activate(ctx, g)` searches the state grammar and returns a cost profile.
3. Boolean satisfiability: hardness as a mixture moves away from an easy point (2+p-SAT, XOR+OR), compared with the seed moving away from q=−1 / q=0.

## Round 3 results

### Path 1: expanding the seed
- **Nesting axis collapses.** Σ_e (b−a−1) = 2(cr+ne) (each crossing or nesting pair puts 2 endpoints inside arcs). So
  T_{q,p}(Y) = T_{q/p}(h∘Y), h_e = p^{(b−a−1)/2}. Verified n=6,8,10. Integer combos a·cr+b·ne affine on matchings: only a=b.
- K_8 grid sweep of (q,p): rank 1 exactly on p = −q (Pfaffian after reweighting); everything else generic. Consistent with the identity.
- Walk u: −1 → +1 (K_8), s=1 residual: 0, 0.027, 0.12, 0.32, 0.40, 0.63, 0.86 at u = −1, −.95, −.8, −.5, 0, .5, 1.
  Exact rank jumps immediately; the approximate residual grows continuously, roughly linear in (1+u) near −1.

### Path 2: adaptive generation
- `activate(ctx, g)` returns exact Pfaffian rank, the residual curve, and a random-target control.
- **Fitter correction:** exp-parametrized weights can't reach 0 and overstate rank for structured targets.
  `fit_direct` uses raw complex weights (zero = edge deletion). Controls under fit_direct at K_8: random = 6, hafnian = 6.

### Path 3: 2+p-SAT (fraction p of 3-clauses), DPLL nodes at per-N threshold
| p | N range | median nodes | growth |
|---|---|---|---|
| 0–0.6 | 40–260 | 5 → ~40 | ≈ linear in N |
| 0.8 | 40–180 | 13 → 77 | faster than linear, slope ≈ 0.011 per variable |
| 1.0 | 30–105 | 27 → 668 | exp-slope ≈ 0.04 per variable |
- Hardness switches on smoothly with p; these sizes can't localize the onset. (Literature, as recalled: the threshold stays 2-SAT-like up to p ≈ 2/5.)

### Cross-path: defect tolerance
Pfaffian sign everywhere except a set F of crossing edge-pairs that carry the hafnian sign (K_8, 70 crossing pairs).
| |F| | Pfaffian rank (fit_direct) |
|---|---|
| 0 | 1 |
| 1 | 4 (upper bound 4 via zero weights: 1−2x_e x_f is a 4-term product sum) |
| 2 | 2 (one instance; pair structure matters) |
| 3 | 3 or 7 |
| ≈5+ | generic (6–7) |
- **Contrast:** the SAT easy algorithm tolerates a constant fraction of hard clauses. The Pfaffian easy point tolerates only O(1) defects before reaching generic rank; each defect costs a factor of up to 4. Same shape as the 4^genus count.
- Caveat: K_8's generic ceiling (6) masks the scaling. Needs K_10 (945 matchings) to separate 4^|F| from saturation.

## Round 4 results

### Correction to Round 3
- One defect costs exactly **2** Pfaffians, not 4: g = 1 − 2χ_eχ_f, and χ_eχ_f is one Pfaffian with zero weights on edges touching V(e)∪V(f) except e, f. fit_direct got stuck in a local minimum.
- The "4 per defect / 4^genus shape" claim is withdrawn. The contrast with 2+p-SAT also compared decision (2-SAT) to counting (Pfaffian). The fair comparison is below.

### Path 1: exact defect calculus (`defect_expansion`)
g = ∏_{(e,f)∈F}(1 − 2χ_eχ_f) = Σ_U c_U χ_U over partial matchings U covered by defect pairs. Exact (error 0) at K_6..K_10.
| |F| (random) | constructive rank, K_8 / K_10 / K_12 |
|---|---|
| 1 | 2 / 2 / 2 |
| 4 | 5–6 / 5–7 / 5–7 |
| 8 | 9–13 / 12–13 / 10–15 |
| 32 | 64–68 / 94–101 / 136–158 |
| 64 | 189–197 / 336–363 / 573–642 |
- Sparse defects cost about |F|+1. Dense defects grow polynomially in |F| at fixed n.
- Full hafnian (all crossing pairs): 20 / 214 / 2658 at n = 6/8/10 vs #PM 15 / 105 / 945. **Worse than brute force** (ratio ~2.8 at n=10).
- Local defects (all 4 endpoints within window w): still exponential. w=3: 4, 7, 14, 26, 50, 95 for n = 6..16 (~1.9× per +2). w=5: 20 → 15381.
- **Path-2 insight:** sum-of-terms is the wrong compressor. Local defects should admit a transfer/gadget method, and this expansion can't see it. The generator needs a *compose* operation (gadget substitution into the Pfaffian), not only *sum*.

### Path 3: SAT bridge, fair comparison (linear easy point + OR defects)
Counting counterpart of the Pfaffian = XOR-SAT (Gaussian elimination). Defects = random 3-OR clauses. `count_ie` (inclusion–exclusion grouped by forced literals) vs `decide_xor_or` (branch on OR clauses only).
| setting | counting terms | decision nodes |
|---|---|---|
| N=60, 30 XOR, k ≤ 16 (underconstrained) | 4 → 9152 (vs 2^k = 65536) | ≈ k (always sat) |
| linear part leaves 2^d solutions, d ≤ 8 | ≤ 2^d (trivial regime) | small |
| threshold, N=2d, k=5.2d | 423, 2956, 19919 at d=6,8,10 (≈2.6^d, **worse than brute force 2^d**) | 35, 48, 76, 96, 370, 608, 1480, 4045, 6565 at d=6..32 (≈1.23^d) |
- **Same shape on both sides:** inclusion–exclusion around a linear easy point beats brute force only for sparse defects. Dense defects lose to brute force (Pfaffian 2.8×, XOR 2.6^d vs 2^d).
- **Decision tolerates density; counting does not.** Decision with linear propagation stays at a small exponential base (~1.23^d) at threshold.

### Round 5 candidates
1. Gadget compose: realize local sign flips (window w=3) by Pfaffians on an enlarged graph. Tests whether *compose* gives polynomial where *sum* gives 1.9^{n/2}.
2. Decision analog in the seed: "is T_{+1}(Y) ≠ 0 on 0/1 inputs" (perfect-matching existence) is easy. Look for the seed's version of the 1.23^d regime.
3. Measure the decision base vs XOR density d/N, to find where linear propagation stops helping.

## Round 5 results

### Tooling
- `fit_pf`: single Pfaffian of an N×N skew matrix with affine entries; damped Gauss–Newton, direct Pfaffian (`pf_batch`, batched Schur elimination). Fitting det = T² was ill-conditioned; dropped.
- **Global fitting is unreliable:** random starts fail even on the plain Pfaffian at N=6 (local convergence from the warm start works). Global negatives from `fit_pf` are not evidence. Continuation (`continuation`) stalls immediately for one defect at N=6 and N=8.
- Replaced with exact linear algebra: `tangent_at` (first-order reach) at decoupled (`warm_L`) and coupled (`coupled_L`, reverse-Schur) representations.

### Path 1+2: first-order reach of "compose"
| n | N | representation | tangent rank | matching-coefficient directions reached |
|---|---|---|---|---|
| 6 | 6, 8, 10 | decoupled | 205, 220, 220 | 10 / 15 |
| 6 | 8, 10 | coupled (2 seeds × 2 scales) | 303, 415 | 10 / 15 |
| 8 | 8, 10 | decoupled | 749, 777 | 21 / 105 |
- Reach equals the affine span of matchings, dim C(n,2) − n + 1 (10, 21; 36 at n=10). That is exactly the edge-reweighting directions.
- The unreachable part is the cokernel: 5 (n=6) = the 5-dim space of signed matching cycles found in Round 2; 84 (n=8).
- Enlarging N grows the tangent but **adds no coefficient direction**. All four targets (one defect, local w=3, hafnian, random sign) have residual 0.25–0.5 at every size.
- Caveat: only first order, and only representations reachable by Schur steps from Pf(Y). Other components of the size-N representation space are not tested.

### Gadget level (matchgate identity)
- Random gadgets (4 external + 0/2/4 internal nodes) satisfy Γ^∅Γ^{0123} − Γ^{01}Γ^{23} + Γ^{02}Γ^{13} − Γ^{03}Γ^{12} = 0 to 1e−15.
- Crossover (wires 0–2, 1–3): sign −1 → identity 0 (realizable). Sign +1 → identity 2: **no gadget of any size** realizes a single bosonic crossing. (Known: Valiant's matchgates / Grassmann–Plücker.)
- So a local defect can't be composed in as a gadget. Any compose route must be non-local.

### Path 3: decision base vs linear share δ = d/N (k = 5.2d, first-moment threshold)
| δ | nodes at d = 8, 12, 16, 20, 24 | base per free dim |
|---|---|---|
| 0.25 | 94, 260, 619, 1171, 3641 | 1.25 |
| 0.5 | 38, 117, 379, 710, 2058 | 1.28 |
| 0.75 | 26, 67, 100, 189, 299 | 1.16 |
- Cost tracks the free dimension d left after elimination, not N. Elimination absorbs the linear part completely.

### Cross-path compression
**Cost lives in the cokernel of the easy point.** SAT: elimination absorbs N − d dims; cost ≈ 1.2^d. Seed: the Pfaffian absorbs C(n,2) − n + 1 dims (edge reweighting); the remaining (n−1)!! − C(n,2) + n − 1 dims are untouched by sum (Round 4), by first-order compose (Round 5), and locally by gadgets (matchgate identity). In SAT, d is a free parameter. In the seed it's forced to be almost everything.

## Round 6 plan: scale invariance, hot starts, checkpoints
User direction: scale invariance is the key to checkpoints for any SAT process. Start from an observation of the whole problem (a hot start: the seed's best guess), not from zero.
Operationalized as:
1. Global observation = belief propagation (BP) marginals on the whole formula → hot-start assignment.
2. Checkpoints = times (flips/N) for local search to reach unsat fractions 1e−2, 1e−3, 0. Scale invariant iff these collapse across N.
3. Hot vs cold (random) start: compare checkpoint times and scaling.
4. Seed analog: the Godsil–Gutman determinant sees every matching at once (a whole-problem observation). Checkpoint = per-vertex growth rate of its relative variance; scale invariant iff the rate is constant in n.

## Round 6 results
Code: `artifacts/round6_hot.py` (gen3, bp, walksat2, bp_state, unit_prop, decimate, haf01, gg_graph).

### Hot start = one whole-formula observation (BP marginals → assignment)
- Starting unsat fraction: hot 0.3–1.5% (α = 3.0–4.25) vs cold ≈ 12%. One N=200, α=4.0 instance was solved outright by the hot start (verified, 0 unsat).

Checkpoint times, flips/N (median of 4, cap 150N):
| α | N | HOT 1e−2 / 1e−3 / solve | COLD 1e−2 / 1e−3 / solve |
|---|---|---|---|
| 3.8 | 500 | 0 / 0.43 / 0.58 | 1.12 / 8.0 / 8.9 |
| 3.8 | 1000 | 0 / 0.39 / 1.77 | 1.20 / 5.3 / 8.5 |
| 3.8 | 2000 | 0 / 0.08 / 0.52 | 1.17 / 5.6 / 8.9 |
| 3.8 | 4000 | 0 / 0.30 / 1.04 | 1.27 / 6.9 / 13.9 |
| 4.0 | 500 | 0 / 2.3 / 9.4 | 1.80 / 5.5 / 25.4 |
| 4.0 | 1000 | 0 / 2.2 / 34.3 | 1.90 / 13.5 / 94.3 |
| 4.0 | 2000 | 0 / 5.3 / 11.7 | 2.07 / 21.8 / 49.8 |
| 4.0 | 4000 | 0 / 2.8 / 38.2 | 2.10 / 22.0 / 57.3 |
- **Scale invariant:** the cold 1e−2 checkpoint (1.1–2.1 flips/N, flat in N). The hot start removes this phase entirely.
- α=3.8: hot is ~10× faster to solve, flat in N. α=4.0: speedup shrinks to ~2–4×, and the last phase (1e−3 → 0) costs about the same hot or cold.
- So the whole-problem observation absorbs the scale-invariant part. What's left is the last phase, which isn't.

### Repeated hot re-starts (BP decimation, 4% per slice, warm messages), checkpoints at fixed fraction θ
| α | N | solved | θ=0.2: \|bias\| / live / 2-clause frac | θ=0.4: \|bias\| / live / 2-clause frac |
|---|---|---|---|---|
| 3.6 | 500/1000/2000 | 4,4,4 of 4 | 0.51, 0.54, 0.53 / 0.61 / 0.20 | 0.49, 0.50, 0.49 / 0.34 / 0.40 |
| 3.8 | 500/1000/2000 | 4,4,4 | 0.57, 0.55, 0.55 / 0.61 / 0.21 | 0.54, 0.53, 0.52 / 0.34 / 0.41 |
| 4.0 | 500/1000/2000 | 2,3,3 | 0.55, 0.60, 0.63 / 0.62 / 0.22 | 0.54, 0.58, 0.62 / 0.35 / 0.43 |
| 4.15 | 500/1000/2000 | 0,0,2 | 0.64, 0.63, 0.63 / 0.62 / 0.22 | 0.60, 0.66, 0.69 / 0.34 / 0.47 |
- Live-clause and 2-clause fractions collapse across N at every α (scale-invariant checkpoints).
- Mean |bias| collapses at α ≤ 3.8 but **drifts upward with N at α ≥ 4.0**, the same place decimation starts failing.
- **Candidate checkpoint signal:** a scale-free statistic that stops collapsing marks where the process loses scale invariance. Only 4 samples per cell: suggestive, not established. (Literature, as recalled: BP-guided decimation fails above α ≈ 3.86.)

### Seed analog: whole-problem estimator X = |Pf(σ∘A)|² (unbiased for #PM; mean/haf within 3% everywhere)
| graph | E[X²]/haf², complex phases | real ±1 |
|---|---|---|
| K_n, n = 6 → 20 | 1.94 → 3.55 (~n^0.50) | 2.8 → 7.3 (~n^0.84) |
| G(n, ½), n = 8 → 20 | 2.18 → 3.29 | 3.5 → 7.1 |
| G(n, 5/n), n = 8 → 20 | 2.07 → 3.81 | 3.3 → 9.4 |
| k disjoint prisms (6 vertices each), k = 1, 2, 3 | 1.74, 3.02, 5.73 (**1.74 per block, exactly constant**) | — |
- Dense and random graphs: error grows polynomially at these sizes (consistent, as recalled, with Frieze–Jerrum on dense graphs). Monte Carlo second moments can underestimate heavy tails.
- Block products: the rate per block is exactly scale invariant, and the whole-problem estimator is exponential in the number of blocks.
- **Reversal:** on block products, estimating each piece separately makes the error additive instead of multiplicative. A constant per-unit rate is the signal that the problem factors at that scale, so that scale is where the checkpoint goes.

### Cross-path compression (Round 6)
- The whole-problem observation absorbs exactly the scale-invariant part: the linear-time phase in SAT, the polynomial-variance regime in counting.
- What's left is either a last phase that doesn't scale invariantly (SAT near threshold) or a product structure with a constant per-unit rate (counting). The second is a cue to split, not to observe globally.
- **Proposed protocol:** observe globally (hot start) → measure scale-free statistics at checkpoints → where a statistic stays invariant, keep going; where a per-unit rate is constant, factor; where it drifts with N, that's the hard core.

### Round 7 candidates
1. Drift detector: more samples at α = 3.8–4.2 to test whether |bias| drift with N tracks decimation failure.
2. Factor-on-signal: estimator that detects block structure from the rate and splits; test on blocks joined by a few edges (near-products).
3. Hard core: isolate what remains at the 1e−3 checkpoint near threshold, measure its size vs N.
