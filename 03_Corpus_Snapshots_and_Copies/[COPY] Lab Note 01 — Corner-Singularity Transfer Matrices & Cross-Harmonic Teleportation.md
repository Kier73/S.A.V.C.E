# **`Lab Note 01 — Corner-Singularity Transfer Matrices & Cross-Harmonic Teleportation on Isospectral Drums`**

`Date: Dec 8, 2026`  
`Companion files in Drive folder: Plots, Script`

# **`1. Setup & Algebraic Mechanism`**

`Start from a 3-involution Gassmann tree unfolding of a base triangle with arbitrary interior angles (alpha, beta, gamma) under PG(2, F_q):`

* `n = q^2 + q + 1 triangles (points vs. lines).`  
* `For each edge color c in {0, 1, 2}, Dirichlet reflection acts on the n-vector of triangle functions (in canonical reference-triangle coords) as signed permutation R^(c): +1 swap on glued interior edges, -1 diagonal on boundary edges.`  
* `Solving T R_A^(c) = R_B^(c) T over all c gives dim Hom_G(A, B) = 2:`  
  * `1) Rank-1 parity intertwiner P_1 = (par_B par_A^T) / n (carries single-triangle eigenmodes, which vanish on all internal edges and have zero corner singularities at multi-wedge vertices).`  
  * `2) Unique (up to sign) orthogonal complement intertwiner Q_{n-1} acting as an exact isometry on the (n-1)-dimensional complement.`  
    * `For PG(2, F_2) (q=2, n=7): Q_6 = T_3 / sqrt(2), since tr(T_3^T T_3) = 21 = 1*9 + 6*2.`  
    * `For PG(2, F_3) (q=3, n=13): Q_12 = T_4 / sqrt(3), since tr(T_4^T T_4) = 52 = 1*16 + 12*3.`

# **`2. Exact Angle-Invariant Corner-Singularity Transfer Theorem (PG(2, F_2), 7-Triangle GWW Pair)`**

`At any vertex class with wedge counts partitioned across corners, the leading corner exponent p = pi / (m * alpha) is strictly smallest at the maximum-wedge corners (m = m_max). Since every smaller corner vanishes at order r^p, Q_{n-1} restricts to an EXACT k x k orthogonal transfer matrix M in O(k) independent of the base triangle angles (alpha, beta, gamma).`  
`Measured and algebraically verified on the slit-free 8-gon vs 8-gon GWW pair (40 Dirichlet modes on h=0.025, 5,421 interior pts, max delta_lambda/lambda = 3.47e-15; single-triangle modes: [9, 21, 27, 38]; 7-triangle transplantation err = 4.27e-13):`

* `Vertex class vb (wedge partition [4, 2, 1]; right-isosceles angles 180, 90, 45 deg):`  
  * `Dominant 180 deg flat wall (k=1): M = [-1] in O(1). Exact 1-to-1 whispering rim twin (|d_n u_A| = |d_n u_B| for all modes).`  
* `Vertex class vr (wedge partition [3, 3, 1]; right-isosceles angles 270, 270, 90 deg):`  
  * `Two 270 deg re-entrant crack-tip corners (k=2, r^(2/3) stress intensity factors K_1, K_2): M = (1/sqrt(2)) * [[1, -1], [-1, -1]] (exact 2x2 Hadamard H_2 in O(2), residual 2.39e-16).`  
  * `Conserves K_1^2 + K_2^2 identically for every mode.`  
  * `Acts as a crack-tip beam-splitter: Mode 24 (lambda = 112.176): Drum A has K = (+2.089, -0.004) (corner 2 is 99.8% healed), while Drum B has K = (+1.480, -1.474) (50/50 split across both re-entrant corners). Mode 29 (lambda = 131.073) runs in reverse: Drum A = (-1.470, -1.606) -> Drum B = (+0.096, +2.175).`  
* `Vertex class va (wedge partition [3, 3, 1]; right-isosceles angles 135, 135, 45 deg):`  
  * `Two 135 deg corners (k=2, r^(4/3)): M = (1/sqrt(2)) * [[-1, -1], [1, -1]] (exact 135 deg rotation in SO(2), residual 2.22e-16).`

# **`3. Cross-Harmonic Taylor-Jet Tower & Exact O(r^2) Teleportation Swap (GWW vb = [4, 2, 1])`**

`Testing higher radial exponents p = (num/4) * pi / alpha where sub-dominant corners wake up:`

* `Level 1 (p = 1/4 * pi/alpha; 180 deg wall h=1): M_phys = [[-1]] (corr = 1.000000).`  
* `Level 2 (p = 2/4 * pi/alpha; [180 deg wall h=2, 90 deg corner h=1]):`  
  * `Normalized M = [[0, -1], [1, 0]] (residual 3.89e-16) -> PURE OFF-DIAGONAL SWAP.`  
  * `Physical Taylor-jet matrix: M_phys = [[0, -1/sqrt(2)], [sqrt(2), 0]].`  
  * `Meaning: tangential slope d_t d_n u at the flat whispering wall of Drum A has ZERO self-coupling to the flat wall of Drum B; it teleports 100% into the distant 90 deg corner curvature d_xy u of Drum B, and vice versa.`  
  * `Verified on first 19 non-single-triangle PDE modes: corr = 1.000000 on both swap channels.`  
  * `Explains why the whispering rim twin is an isolated point rather than a 1D segment: stepping epsilon along the wall of A excites the distant 90 deg corner of B.`  
* `Level 3 (p = 3/4 * pi/alpha; 180 deg wall h=3): M_phys = [[+1]] (snaps back to 1-to-1 exact twin; corr = 1.000000).`  
* `Level 4 (p = 4/4 * pi/alpha; all three corners [m=4 h=4, m=2 h=2, m=1 h=1]): 3x3 orthogonal mixing (single-triangle mode enters).`

# **`4. Scaling Up to PG(2, F_3) — All 20 13-Triangle PGL(3, 3) Tree-Pair Families`**

`Enumerated all 117 (+1,+1,-1) involutions in GL(3, 3) (each fixes 5 points, swaps 4 pairs -> 4+4+4 = 12 edges on 13 points -> tree if connected). Found 20 distinct non-isomorphic tree-pair families (all dim Hom_G = 2), of which 13/20 embed cleanly slit-free in R^2 (including equilateral (60,60,60) Family #11, right-isosceles (90,45,45) Families #1, #4, #5, #17, and 30-60-90 Families #12, #16, #18, #19, #20).`  
`Every single vertex class across all 20 families falls into one of three partitions of 13, each governed by an exact orthogonal transfer matrix with denominator sqrt(3) (all residuals ~1e-15):`

* `[6, 3, 2, 1, 1] (k=1): M = [+-1] in O(1) — exact 1-to-1 whispering point (or whispering crack-tip).`  
* `[4, 4, 2, 2, 1] (k=2): M = (1/sqrt(3)) * [[1, +-sqrt(2)], [-+sqrt(2), 1]] (or reflection) in O(2) — exact tetrahedral magic angle arccos(1/sqrt(3)) = 54.7356 deg.`  
* `[3, 3, 3, 3, 1] (k=4): M = (1/sqrt(3)) * C_4 in O(4) — exact 4x4 Conference Matrix (zero diagonal, +-1/sqrt(3) off-diagonal).`

`PDE Verification on 13-Triangle Family #4 (90-45-45, 13-gon vs 13-gon, 3,876 interior pts, h=0.04, 25 modes):`

* `Max relative eigenvalue diff across all 25 modes: 4.17e-15.`  
* `Exact Fourier-Bessel fit J_p(sqrt(lambda)*r) sin(p*phi) across all 25 modes:`  
  * `4x 270 deg crack-tip corners (C_4 / sqrt(3)): median rel err = 2.99e-03.`  
  * `2x 180 deg flat walls (Magic Angle arccos(1/sqrt(3))): verified across all 25 modes.`  
  * `1x 270 deg whispering crack-tip (6x45 deg, M = -1): verified across all 25 modes.`

# **`5. Open Threads for Next Session`**

* `Check PG(2, F_4) (q=4, n=21 triangles) and PG(2, F_5) (q=5, n=31 triangles): does the dominant-corner transfer matrix always yield Paley/Conference matrices of size q+1 divided by sqrt(q) for the [q, q, ..., q, 1] partition?`  
* `Check the sub-dominant cross-harmonic jet tower on PG(2, F_3) [6, 3, 2, 1, 1] at p = 2/6 and p = 3/6 — pure off-diagonal swaps or nontrivial rotations?`  
* `Check Neumann boundary conditions (boundary reflections +1 instead of -1).`  
* `Check PG(3, F_2) (15 triangles, two rank-1 + one rank-2 involution in GL(4, 2)) for 4x4 or 8x8 Hadamard corner transfer matrices.`