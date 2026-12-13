# **`Lab Note 05 — Solid 3D Euclidean Isospectral Polyhedra (15 vs 16 Vertices), Bulk-to-Surface Teleportation & Recursive PG(3,2) Prism`**

`Date: Dec 8, 2026`  
`Companion files in Drive folder: Plots, 3D Solid Coordinates JSON`

# **`1. Solid Flat 3D Euclidean 15-Tetrahedron Isospectral Polyhedra in R^3 (GL(4, 2) + B_3 Kuhn Orthoscheme)`**

`Resolving the Lab Note 04 3D screw-holonomy obstruction: in GL(4, 2) acting on PG(3, F_2) (15 points vs. 15 planes), selecting 4 rank-1 transvections (4 edges each -> 16 edges on 15 tetrahedra, beta_1 = 2) with commuting pairs forces both fundamental cycles to be pure 2-color 4-cycles ([1, 0, 1, 0] and [2, 3, 2, 3]).`

`Placing these two cycles on 90-degree dihedral edges of the B_3 Kuhn orthoscheme {0 <= z <= y <= x <= 1} (face_perm = (0, 2, 3, 1)) satisfies r_a r_b r_a r_b = I identically in Isom(R^3). Result: zero screw holonomy, zero self-overlap, zero slits.`

## **`Geometry & Topology of Solid 3D Pair in R^3`**

| `Metric / Property` | `Solid 3D Polyhedron A` | `Solid 3D Polyhedron B` |
| :---- | :---- | :---- |
| `Volume` | `2.5000 (15 * 1/6)` | `2.5000 (15 * 1/6)` |
| `Surface Area` | `16.8995` | `16.8995` |
| `Bounding Box` | `[2, 3, 3]` | `[3, 2, 3]` |
| `Surface Vertices (V)` | `15` | `16` |
| `Surface Edges (E)` | `41` | `42` |
| `Surface Faces (F)` | `28` | `28` |
| `Euler Characteristic (chi)` | `2 (genus g = 0, S^2 boundary)` | `2 (genus g = 0, S^2 boundary)` |
| `Interior Vertices` | `0` | `0` |
| `Topology` | `Simply connected 3-ball` | `Simply connected 3-ball` |
| `Parity / Orientability` | `Bipartite (orientable)` | `Bipartite (orientable)` |

`Visibly distinct outer vertex counts (15 vertices != 16 vertices) with identical volume and surface area.`

## **`Exact 3D Tetrahedral P1 FEM Verification (N_g = 5, 1,875 3D Sub-Tetrahedra)`**

* `3D Dirichlet (164 DOFs, 18 modes): max relative eigenvalue difference = 1.842e-15; max 15-tet 3D transplantation error = 4.580e-14 (0 single-tet modes in first 18).`  
* `3D Neumann (516 DOFs, 18 modes): max relative eigenvalue difference = 4.320e-15.`

# **`2. 3D Interior-Bulk <-> Outer-Surface Gradient Teleportation & 1D Dihedral-Edge Transfer Atlas`**

`All 6 1D dihedral-edge classes of the Solid 3D Pair satisfy exact orthogonal transfer laws under Q14_3d_dir = D_B Q14_pg32 D_A (all algebraic residuals <= 1.67e-16).`

| `Edge Class` | `Dihedral Angle` | `Polyhedron Realization` | `Orbit Decomposition` | `Local Transfer Matrix` |
| :---- | :---- | :---- | :---- | :---- |
| `Edge (0, 1)` | `90 deg` | `Four 270 deg re-entrant crack-edges` | `[3, 3, 3, 3, 1, 1, 1]` | `Exact 4x4 Regular Hadamard H_4 / 2 (all entries +-1/2)` |
| `Edge (1, 3)` | `45 deg` | `Four 135 deg edges` | `[3, 3, 3, 3, 1, 1, 1]` | `Exact 4x4 Regular Hadamard H_4 / 2 (all entries +-1/2)` |
| `Edge (0, 2)` | `45 deg` | `Two 180 deg flat-face lines` | `[4, 4, 2, 2, 1, 1, 1]` | `Exact 2x2 Hadamard H_2 / sqrt(2)` |
| `Edge (2, 3)` | `60 deg` | `Two 240 deg re-entrant crack-edges` | `[4, 4, 2, 2, 1, 1, 1]` | `Exact 2x2 Hadamard H_2 / sqrt(2)` |
| `Edge (0, 3) & (1, 2)` | `90 deg` | `Four 180 deg outer flat-face lines + ONE 360 deg interior bulk line` | `paths=[2, 2, 2, 2, 1, 1, 1], cycles=[4]` | `Exact 6x6 Orthogonal M_6 (bulk-to-bulk lower-right 2x2 block == 0)` |

## **`Bulk-to-Surface Gradient Teleportation Analysis`**

`For Edge (0, 3) and Edge (1, 2), the 6x6 orthogonal transfer matrix M_6 possesses an identically zero lower-right 2x2 bulk-to-bulk sub-block:t`  
`M_6[4:, 4:] = [[0, 0],`  
`[0, 0]]`

```

Physical implication: The 2D transverse gradient (d_x u, d_y u) along the 1D interior bulk line segment inside Solid B receives exactly zero contribution from the interior bulk line segment of Solid A. It teleports entirely from the normal derivatives of the outer flat boundary faces of Solid A:

* d_x u_bulk(B) = -(1/sqrt(2)) * (d_n u_wall1(A) + d_n u_wall4(A))
* d_y u_bulk(B) = -(1/sqrt(2)) * (d_n u_wall2(A) + d_n u_wall3(A))

(And symmetrically under exchange of A and B).

Numerical validation on all 18 3D Dirichlet FEM modes at edge midpoint (5, 2, 2):
* Max relative error predicting interior bulk gradient of Solid B from outer faces of Solid A alone: 3.651e-14.
* Max full 6x6 reconstruction error across all DOFs: 4.975e-14.

## 3. Higher-Dimensional Projective Fiber-Prism Theorem: PG(3, F_2) Recursive Fano Cover (14 ⊔ 1) -> (8_AG32 ⊔ 7_GWW)

Stabilizing point q* = (0, 0, 0, 1) in PG(3, F_2) (n = 15, I_15 I_15^T = 4 I_15 + 3 J_15, Q_14 = (I_15 - (7/15) J_15) / 2):

* Point split: P' (14 points, 7 disjoint fibers of size 2 = lines through q*) + {q*} (1 point).
* Plane split: L_+ (7 planes through q* = lines of the Fano plane PG(2, F_2)) + L_0 (8 affine planes missing q* = AG(3, F_2)).
* Exact PG(d, F_q) Vertex-Potential Gap Law: Delta u_B / Delta u_A = q^(-(d-1)/2).
  For PG(3, F_2) (q=2, d=3): exact rational gap ratio = 2^(-1) = 1/2 = 0.50000000.

### Exact Recursive Spectral Prism Factorization

* 6D mean-zero fiber-constant modes on A_14 map 100% into B_7 (||Q_14 -> B_8|| = 1.20e-16). The induced 7x7 map on the quotient A_14 / Z_2 -> B_7 is identically the Fano-plane GWW transplantation Q_6.
* 7D fiber-odd modes on A_14 map 100% into B_8 (||Q_14 -> B_7|| = 6.93e-17).

All-orientable 3-involution triple constructed in Stab_{GL(4,2)}(q*):
* Complex A_14: 14 triangles, 14 edges, beta_1 = 1, orientable. Double cover of GWW Drum A (quotient A_14 / Z_2 is a 7-triangle tree non-isomorphic to B_7).
* Complex B_7: 7 triangles, 6 edges, beta_1 = 0, orientable. Identical to GWW Drum B.
* Complex B_8: 8 triangles, 8 edges, beta_1 = 1, orientable. Affine complement AG(3, F_2).

### Scalene 30-60-90 2D P1 FEM Verification (18 Modes)

* Dirichlet max relative eigenvalue difference: 2.495e-15.
* Neumann max relative eigenvalue difference: 1.071e-14.
* Spectral decomposition routing: Every non-single-triangle mode routes 100.00% / 0.00% into either B_8 or B_7:
  * Routed to Affine B_8: Modes 1, 2, 4, 6, 8, 10, 11, 13.
  * Routed to GWW Drum B_7: Modes 3, 5, 7, 9, 12, 14.
* Planar embedding note: Non-overlapping check across 420 2-color-cycle candidates yielded 0 flat R^2 realizations. A_14 cycle is an 8-cycle ([1, 2, 1, 2, 1, 2, 1, 2]) whereas B_7 is a tree; forms a curved/orbifold prism.

## 4. Length-4 Reflection-Cycle Obstruction in Constant Curvature (S^3, R^3, H^3)

Observation recorded for reference: In any constant-curvature 3-space (S^3, R^3, H^3), a 4-face reflection cycle r_a r_b r_c r_d visiting all 4 distinct faces of a non-degenerate tetrahedron cannot equal the identity. 

Proof sketch: r_a r_b = r_d r_c implies that the two codimension-2 rotation axes H_a \cap H_b and H_d \cap H_c coincide, forcing all four bounding planes to intersect along a common axis or parallel family, collapsing 3D tetrahedral volume to zero. 

Consequently, non-trivial embeddings of reflection complexes with beta_1 > 0 in 3-space require either:
1. 2-color cycles (commuting pairs on orthogonal dihedral edges, as implemented via B_3 Kuhn 90-degree 4-cycles).
2. Multi-face Coxeter relations of length >= 6.

## 5. Open Threads for Next Note

* Enumerate all flat solid 3D Euclidean 15-tetrahedron isospectral polyhedra in R^3 generated by GL(4, 2) across both B_3 Kuhn and Affine A_3 disphenoid tiles:
  * Count total distinct topological 3-ball pairs.
  * Determine maximum vertex-count gap max |V_A - V_B|.
  * Investigate existence of Euclidean solid pairs with distinct genus (e.g., topological 3-ball vs. solid torus). Can one hear the genus of a 3D Euclidean solid polyhedron?
* Compute 3D outer-surface nodal lines and acoustic overtone patterns for Solid A (15 vertices) vs. Solid B (16 vertices). Check for boundary S^2 whispering faces or singular points.
* Two-step recursive projective tower PG(4, F_2) (31 -> 30 \sqcup 1 -> 16 \sqcup 15 -> 16 \sqcup 8 \sqcup 7): determine if a 30-simplex cover can be cleanly decomposed across three independent disjoint manifolds (16_affine4, 8_affine3, 7_GWW) as a 3-channel Russian-doll spectral prism.
```

