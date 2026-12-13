# **`Lab Note 02 — Cyclotomic Transfer Law, Boundary-to-Cone Teleportation & PG(3,2) Hadamard H4`**

`Date: Dec 8, 2026`  
`Companion files in Drive folder: Plots, Script`

# **`1. Tree Obstruction & The Cyclotomic Field Law Across PG(2, F_q)`**

## **`Edge-Count Obstruction & Cycle Transition`**

`In PG(2, F_q) with n = q^2 + q + 1 triangles, each reflection/transvection fixes q + 1 (char 2) or q + 2 (odd q) points, yielding (q^2)/2 or (q^2 - 1)/2 edges per involution. Three involutions form an acyclic tree (n - 1 = q^2 + q edges) IF AND ONLY IF q = 2 (n = 7, 6 edges) or q = 3 (n = 13, 12 edges).`

`For all q >= 4, 3-involution complexes always enforce nontrivial cycle topology:`

* `PG(2, F_4): n = 21 triangles, 24 edges (beta_1 = 4 cycles).`  
* `PG(2, F_5): n = 31 triangles, 36 edges (beta_1 = 6 cycles).`

## **`Disproof of the Conference-Matrix Conjecture`**

`In PG(2, F_5), the 6-corner partition [5, 5, 5, 5, 5, 5, 1] does NOT produce C_6 / sqrt(5). Instead it yields an exact 6x6 orthogonal matrix M with entries strictly in {0, +-1/sqrt(5), +-1/(phi*sqrt(5)), +-phi/sqrt(5)}, where phi = (1 + sqrt(5))/2 is the golden ratio.`

* `Row 1 / Col 1 is pure +-1/sqrt(5) because Orbit #0 consists of 5 collinear points on the connecting line L* = span(p_0, p_1).`  
* `Orbits #1..5 are non-collinear 5-point orbits carrying irrational algebraic phase shifts.`

## **`Unified Cyclotomic Field Law`**

`Derived via Schur's Lemma on the dihedral subgroup D_m = <g_0, g_1> <= PGL(3, F_q). For every projective-plane Gassmann pair over F_q and every dominant corner wedge count m, the exact orthogonal transfer matrix satisfies:`

`M_ij in (1 / sqrt(q)) * Z[2 cos(pi / m)]`

| `Field q` | `Wedge count m` | `Generator 2 cos(pi / m)` | `Resulting Matrix Structure` |
| :---- | :---- | :---- | :---- |
| `q = 2` | `m = 3` | `1` | `H_2 / sqrt(2) (pure +-1/sqrt(2))` |
| `q = 3` | `m = 3` | `1` | `C_4 / sqrt(3) (Conference matrix)` |
| `q = 3` | `m = 4` | `sqrt(2)` | `Magic-angle 54.7356 deg rotation` |
| `q = 4` | `m = 5` | `phi` | `4x4 golden-ratio matrix (1/2) * Z[phi]` |
| `q = 5` | `m = 4` | `sqrt(2)` | `6x6 matrix in (1/sqrt(5)) * Z[sqrt(2)]` |
| `q = 5` | `m = 5` | `phi` | `6x6 golden-ratio matrix in (1/sqrt(5)) * Z[phi]` |
| `q = 5` | `m = 6` | `sqrt(3)` | `4x4 matrix in (1/sqrt(5)) * Z[sqrt(3)]` |
| `q = 5` | `m = 10` | `phi` | `2x2 rotation by icosahedron vertex angle arctan(1/phi) = 31.717 deg` |

# **`2. Boundary-Corner <-> Interior Cone-Point Teleportation (PG(2, F_4), 21-Triangle Orbifold)`**

## **`Matching Singularity Exponents`**

`When a 2-color subgraph contains both open paths of length m and a closed even cycle of length 2m, the 2D angular doublet (cos, sin) of the interior cone point shares the exact same radial singularity exponent:`

`p = pi / (m * alpha)`

`as the m-wedge boundary corners.`

## **`Bipartite PG(2, F_4) Construction`**

`On the bipartite pair with paths = [3, 3, 3, 3, 1] and cycles = [6, 2]:`

* `The 4 boundary 270 deg corners and the 2D doublet of the interior 540 deg cone point span an exact closed 6x6 orthogonal transfer subspace.`  
* `Algebraic projection residual: 6.66e-16.`

## **`Symmetry Breaking & Energy Teleportation (P1 FEM)`**

* `On a 45-45-90 right-isosceles base triangle, surfaces are isomorphic under swapping legs (c0 <-> c1), forcing ConeE_A == ConeE_B.`  
* `Breaking leg-swap symmetry via scalene 30-60-90 base triangle (glued 21-triangle mesh, 20 Dirichlet modes, max delta_lambda/lambda = 1.73e-15) yields genuinely non-isometric orbifolds and confirms 6x6 transfer matrix accuracy (median rel err: 1.50e-14, max: 4.52e-14).`

| `Mode` | `Eigenvalue lambda` | `Surface A Distribution` | `Surface B Distribution` | `Singularity Energy Dynamics` |
| :---- | :---- | :---- | :---- | :---- |
| `Mode 11` | `12.036` | `Cone: 11.983 (86.7%)Bnd: 1.836 (13.3%)` | `Cone: 2.386 (17.3%)Bnd: 11.434 (82.7%)` | `Teleports 82.7% cone energy to boundary (Total E conserved = 13.819)` |
| `Mode 9` | `9.834` | `Cone: 13.3%Bnd: 86.7%` | `Cone: 63.0%Bnd: 37.0%` | `Reverse transfer: boundary energy teleports into interior cone` |

# **`3. PG(3, F_2) 15-Triangle Trees & Exact 4x4 Regular Hadamard H_4 / 2 Focusing`**

## **`Classification in GL(4, 2)`**

`Using two rank-1 transvections (4 edges each) and one rank-2 involution (6 edges) gives 4 + 4 + 6 = 14 edges on 15 vertices, generating trees (n - 1 = 14):`

* `Exactly 5 non-isomorphic tree-pair families arise (all have dim Hom_G = 2).`  
* `Family #1 partitions: [6, 3, 3, 2, 1], [6, 3, 3, 2, 1], [3, 3, 3, 3, 1, 1, 1].`  
* `Yields two exact M = +1 whispering corners and an exact 4x4 Bush-type regular Hadamard transfer operator M = H_4 / 2 (all 16 matrix entries are +-1/2) across the four 270 deg corners.`

## **`P1 FEM Benchmark (30-60-90 Triangles)`**

* `Degeneracy broken using scalene 30-60-90 geometry (20 Dirichlet modes, max delta_lambda/lambda = 5.62e-15).`  
* `H_4 / 2 transfer law verified: median error 9.08e-15, max error 7.84e-14.`  
* `Mode 5 demonstrates 4-to-1 crack-tip singularity focusing:`  
  * `Drum A (Distributed): Corner coefficients (+1.388, -1.033, -0.825, -1.186).`  
  * `Drum B (Focused): Corner coefficients (+0.358, +0.205, -0.003, -2.216).`  
  * `Singularity localization: 96.6% of total singularity energy concentrates strictly into Corner 4.`

# **`4. Neumann vs Dirichlet Conjugacy & PG(2, F_3) Cross-Harmonic Tower`**

## **`Parity Conjugacy on Bipartite vs Non-Bipartite Complexes`**

* `Bipartite complexes (including all trees): Dirichlet and Neumann boundary reflection matrices satisfy sign-conjugacy via bipartition parity matrix D: R_Neu = -D R_Dir D.`  
* `Consequently, Q_Neu = D_B Q_Dir D_A; transfer operators at every nonzero harmonic are identical up to signed row/col permutations.`  
* `Non-bipartite complexes (containing odd reflection cycles / Mobius twists, e.g. PG(2, F_4) [5^4, 1]): Dirichlet intertwining space collapses entirely (dim Hom_G = 0), while Neumann retains full intertwining symmetry (dim Hom_G = 2).`

## **`PG(2, F_3) Family #4 [6, 3, 2, 1, 1] Harmonic Decomposition`**

`The harmonic tower across radial singularity exponents p:`

* `p = 1/6 and p = 5/6: Identity [+-1] whispering twins.`  
* `p = 2/6 and p = 4/6: Exact tetrahedral magic-angle rotations coupling the 6-wedge corner to the 3-wedge corner.`  
* `p = 3/6: Complete off-diagonal swap [[0, -1], [1, 0]] between the 3rd harmonic of the 6-wedge corner and the 1st harmonic of the 2-wedge corner.`

## **`Decoupling on Partition [4, 4, 2, 2, 1]`**

* `At exponent p = 2/4, the global 4x4 transfer matrix completely decouples into two independent, block-diagonal 2x2 magic-angle rotations.`  
* `Each 4-wedge corner pairs exclusively with a single 2-wedge corner without cross-block leakage.`

