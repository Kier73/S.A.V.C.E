# **`Lab Note 03 — 3D Isospectral Orientable vs. Non-Orientable Polyhedra & Conical Vertex Demultiplexing`**

`Dec 8, 2026 | Companion files: Plots, Script`

# **`1. Projective-Geometry Origin of the Pure Row in PG(2, F_5) [5^6, 1]`**

`Analysis of Row 1 / Col 1 in the 6x6 PG(2, F_5) [5,5,5,5,5,5,1] golden-ratio transfer matrix:`

* `Row 1 / Col 1 evaluated strictly to pure +-1/sqrt(5).`  
* `Lower-right 5x5 sub-block is valued in (1/sqrt(5)) * Z[phi].`

`Mechanism:`

* `Let g_0, g_1 be two reflections in PGL(3, 5) with respective centers u_0, u_1 and axes L_0, L_1.`  
* `Fixed point q* = L_0 cap L_1 forms the singleton [1] orbit.`  
* `Preserved line L* = span(u_0, u_1).`  
* `Orbit #0 (length 5) lies 5/5 on L* (strictly collinear).`  
* `Orbits #1..5 (length 5 each) lie 0/5 on L* (non-collinear 5-point orbits).`  
* `Dual lines l != L* intersect collinear line L* at exactly 1 point:`  
  * `Orbit #0 couples to dual orbits via single incidence hits (pure +-1/sqrt(5)).`  
  * `Non-collinear orbits intersect in 0, 1, or 2 points, yielding two-term Fourier sums sin(k_1 pi/5) +- sin(k_2 pi/5) in Z[phi].`

# **`2. Exhaustive 3D Enumeration: 4 Transvections in GL(3, 2) (7 Tetrahedra, 8 Interior Faces)`**

`Enumerated all C(20, 3) = 1,140 quadruples (0, j, k, l) of transvections in GL(3, 2) acting on 7 tetrahedra (points vs. lines of the Fano plane). Found 8 distinct non-isomorphic 3D families. Two notable configurations:`

| `Family` | `Bipartite (Orientability)` | `Vertex Links A vs B` | `1D Dihedral Edges` | `Spectral Properties` |
| :---- | :---- | :---- | :---- | :---- |
| `Family #1` | `bip = (True, False)` | `A: ((6, 1), (7,), (7,), (7,))B: ((4, 3), (7,), (7,), (7,))` | `Mixed` | `Poly A orientable; Poly B non-orientable (odd reflection cycles). Conical demux.` |
| `Family #2` | `bip = (True, True)` | `A: ((7,), (7,), (7,), (7,))B: ((7,), (7,), (7,), (7,))` | `Two [3,3,1] edgesFour [4,2,1] edges` | `Both orientable. All 4 links are 2D GWW spherical drums. Isospectral for Dir & Neu.` |

`Family #2 edge characterization:`

* `Two [3,3,1] crack edges act as exact 2x2 Hadamard H_2 beam-splitters.`  
* `Four [4,2,1] edges act as exact M = [+1] whispering 1D edges (zero interior cycles across all 6 edges).`

# **`3. The (6 ⊔ 1) vs. (4 ⊔ 3) Conical-Vertex Spectral Demultiplexer (3D Family #1)`**

`At the split vertex class (faces (0, 1, 2)), the 7-triangle vertex links decompose into:`

* `Polyhedron A:`  
  * `A_comp6: 6 triangles, 6 edges, beta_1 = 1 (orientable 6-cycle annulus).`  
  * `A_comp1: 1 isolated triangle.`  
* `Polyhedron B:`  
  * `B_comp4: 4 triangles, 4 edges, beta_1 = 1 (non-orientable Mobius strip: 3-cycle + 1 tail).`  
  * `B_comp3: 3 triangles, 2 edges, beta_1 = 0 (orientable 3-triangle polygon).`

`Exact Fano Incidence Block Structure (T3_neu reordered as (B4, B3) x (A6, A1)):`

* `Top-right (4x1) [B4 vs A1]: All zeros.`  
* `Bottom-right (3x1) [B3 vs A1]: All ones [1, 1, 1]^T.`  
* `Bottom-left (3x6) [B3 vs A6]: Exactly two 1s per row pairing antipodal triangles {(1,4), (0,3), (2,5)} of A6.`

`Spectral Consequence:`

* `Antipodal-even modes of A_comp6 map 100.00% to B_comp3, 0.00% to B_comp4.`  
* `Antipodal-odd modes of A_comp6 map 100.00% to B_comp4, 0.00% to B_comp3.`  
* `Dirichlet spectrum breaks (max diff = 4.1154) due to non-orientability of B_comp4.`  
* `Exact Neumann identity verified via scalene 30-60-90 2D P1 FEM (15 modes, max diff = 2.38e-13):`  
  `Spec_Neu(A_comp6) \ Spec_Neu(Delta) = (Spec_Neu(B_comp4) \ Spec_Neu(Delta)) ⊔ (Spec_Neu(B_comp3) \ Spec_Neu(Delta))`

| `Mode Index` | `A_comp6 Mode` | `Demux Route` | `Target Fraction` |
| :---- | :---- | :---- | :---- |
| `1` | `1.4363` | `B_comp3 (Orientable)` | `100.00%` |
| `2` | `3.5368` | `B_comp4 (Mobius)` | `100.00%` |
| `3` | `4.5595` | `B_comp3 (Orientable)` | `100.00%` |
| `4` | `9.7594` | `B_comp4 (Mobius)` | `100.00%` |
| `5` | `9.8322` | `B_comp3 (Orientable)` | `100.00%` |
| `6` | `13.1098` | `B_comp4 (Mobius)` | `100.00%` |

# **`4. Direct 3D Tetrahedral P1 FEM Verification`**

`Mesh details: Zero-symmetry scalene 3D orthoscheme {0 <= z/1.83 <= y/1.37 <= x/1.0 <= 1} subdivided via Kuhn 6-subtet triangulation (1,512 sub-tets at N_g=6; 2,401 sub-tets at N_g=7).`

## **`4.1 Global Spectrum & Transplantation Checks`**

* `3D Family #2 (Orientable vs. Orientable):`  
  * `Dirichlet (N_g=7, 260 DOFs, 16 modes): max rel eigenvalue diff = 2.51e-15; max 6D-complement 7-tet transplantation error = 4.11e-14 (single-tet mode: [14]).`  
  * `Neumann (N_g=6, 364 DOFs, 14 modes): max rel eigenvalue diff = 2.10e-15.`  
* `3D Family #1 (Orientable A vs. Non-Orientable B):`  
  * `Neumann (N_g=6, 365 DOFs, 14 modes): max rel eigenvalue diff = 2.32e-15; max 6D-complement 7-tet transplantation error = 1.54e-13 (single-tet modes: [3, 5, 9, 10]).`  
  * `Dirichlet (N_g=6, 150 DOFs): BROKEN (max rel diff = 1.02e-01). Validates pure Neumann isospectrality.`

## **`4.2 Conical-Vertex Local Invariants (Evaluated at Mesh Vertex (6,6,0))`**

`Evaluated across all 9 non-single-tet 3D Neumann modes:`

1. `Exact 3D Vertex-Potential Gap Ratio:`  
   `(u_B(V_4^B) - u_B(V_3^B)) / (u_A(V_6^A) - u_A(V_1^A)) = 0.707107 (1/sqrt(2) to 6 decimal places).`  
2. `Direct 3D Conical-Shell Antipodal Demultiplexing:`  
   * `E_shell(A_6^even) / E_shell(B_3^orientable) = 1.000000 across all modes (range: 0.13121 to 8.04194).`  
   * `E_shell(A_6^odd) / E_shell(B_4^Mobius) = 1.000000 across all modes (range: 0.00688 to 0.96343).`

# **`5. Open Threads for Next Note`**

* `Flat Embedding in R^3: Test if any of the 8 3D GL(3,2) families (or 4-involution PGL(3,3) / GL(4,2) complexes) embed flatly without self-overlap using a 3D Hill orthoscheme. Dihedral angles are pi/2, pi/3, pi/4, pi/6, allowing 4- or 6-cycles around interior edges to sum to 2*pi.`  
* `Time-Domain Wave-Packet Dynamics: Model d_tt u = Delta u. Inject localized pulse at V_6^A in Family #1; verify if antipodal-even component routes strictly to V_3^B and antipodal-odd routes strictly to non-orientable Mobius vertex V_4^B.`  
* `Generalization to PG(2, F_q) (q = 3, 4, 5): Test whether an isolated point q* always induces a 100%/0% spectral split between the q+1 concurrent lines and the q^2 non-incident lines.`

