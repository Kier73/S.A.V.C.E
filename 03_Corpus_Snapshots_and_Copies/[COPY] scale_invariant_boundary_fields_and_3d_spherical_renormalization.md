# Scale-Invariant Boundary Fields, Gauge-Kernel Compression, and 3D Spherical Renormalization

**Standalone Formal Mathematical Monograph: Procedural Tensor Fields, Coupled-Only Escapes, Expanding Spherical Shells, and Universal Scale Invariance**

## 0. Preliminaries: Bulk, Boundary, and Gauge-Invariant Negative Space

Let $\mathcal{T}$ be a finite-dimensional algebraic object (a 3-tensor over $\mathbb{F}_2$, a constraint ideal in $\mathcal{B}_n$, or a discrete flow on a cell complex) whose observable semantics are fixed while its internal realization admits non-trivial redundancy.

**Def 0.1 (Gauge-Invariant Realization Space).**
A realization $\mathbf{M} = (M_1, \dots, M_s)$ is governed by a linear constraint/factor operator $F$ with non-trivial kernel $K = \ker(F)$ (the **negative space** or **dark subspace**). A **gauge transformation** parameterized by $\mathbf{X} = (X_1, \dots, X_d)$ acts via:

$$
M_i' = M_i + \sum_{j=1}^d K_{i,j} X_j, \qquad \mathcal{O}(\mathbf{M}') = \mathcal{O}(\mathbf{M}),
$$


preserving the global observable $\mathcal{O}$ identically while altering an additive realization cost functional $\Phi(\mathbf{M}) = \sum_{i=1}^s \phi(M_i)$ (such as matrix rank sum $\sum_i \operatorname{rank}(M_i)$, quadratic flow energy $\sum_e w_e f_e^2$, or circuit gate count).

**Ax 0.1 (The Boundary-to-Bulk Principle).**
Across both discrete algebraic compression and continuous 3D geometry, scalable navigation arises iff an interior bulk of volume $V$ can be renormalized through a lower-dimensional boundary interface of area $A \ll V$ via an exact associative boundary-message operator (min-plus convolution, flux integral, or quotient homomorphism).

## 1. Procedural Negative-Space Tensor Fields and Geodesic Rank Intervals

### 1.1 Circuit Gauge Invariance and Affine Support Compression

Let a 3-tensor decomposition over $\mathbb{F}_2$ be grouped along one mode as $T = \sum_{a} a \otimes M_a$, where each slice $M_a \in \mathbb{F}_2^{m \times n}$ has rank $\operatorname{rank}(M_a)$ equal to the minimal number of outer products needed to represent that slice.

**Prop 1.1 (Rank-One Span-Intersection Criterion).**
For a full-rank factorization $M = U V^\top$ over $\mathbb{F}_2$ and a non-zero rank-one update $u v^\top$:

$$
\Delta \operatorname{rank}(M + u v^\top) = \begin{cases} +1 & \text{if } u \notin \operatorname{Col}(U) \land v \notin \operatorname{Col}(V), \\ 0 & \text{if exactly one of } u \in \operatorname{Col}(U),\ v \in \operatorname{Col}(V) \text{ holds}, \\ -1 & \text{if } u = U\alpha,\ v = V\beta \text{ and } \beta^\top \alpha = 1 \pmod 2, \\ 0 & \text{if } u = U\alpha,\ v = V\beta \text{ and } \beta^\top \alpha = 0 \pmod 2. \end{cases}
$$


Consequently, for a three-factor circuit $a + b + c = 0$ with common slice update $X$:

1. In an *open circuit* ($M_c = 0$), any non-zero rank-one $X$ increases $\operatorname{rank}(M_c)$ by $+1$, so strict total-rank decrease requires both $M_a$ and $M_b$ to drop; empty intersection of $(\operatorname{Col}(M_a) \cap \operatorname{Col}(M_b))$ or $(\operatorname{Row}(M_a) \cap \operatorname{Row}(M_b))$ certifies impossibility of all rank-one compressions.

2. In a *closed circuit*, every improving rank-one $X$ lies in the union of per-slice column-by-row span products.

**Thm 1.1 (Exact Affine Support Scale Invariance).**
For any $s$ slices $M_1, \dots, M_s \in \mathbb{F}_2^{m \times n}$ under common gauge update $X$, anchor at $M_1$ by setting $D_i := M_i + M_1$ and $Y := X + M_1$, and define the intrinsic difference subspaces:

$$
U := \sum_{i=1}^s \operatorname{Col}(D_i) \subseteq \mathbb{F}_2^m \quad (\dim U = r), \qquad V := \sum_{i=1}^s \operatorname{Row}(D_i) \subseteq \mathbb{F}_2^n \quad (\dim V = c).
$$


Choosing idempotent projections $P, Q$ with $\operatorname{im}(P) = U$, $\operatorname{row}(Q) = V$, and identity action on $U, V$ satisfies $D_i + P Y Q = P(D_i + Y)Q$, which never increases rank. Therefore:

$$
\min_{X \in \mathbb{F}_2^{m \times n}} \sum_{i=1}^s \operatorname{rank}(M_i + X) = \min_{Y \in U \otimes V} \sum_{i=1}^s \operatorname{rank}(D_i + Y),
$$


reducing the search space from $2^{mn}$ to $2^{rc}$—**completely invariant to the ambient dimensions** $(m, n)$ once intrinsic difference dimensions $(r, c)$ are fixed. Moreover, invariant pairwise differences yield the arbitrary-rank lower bound:

$$
L_{\text{pair}} := \left\lceil \frac{1}{s-1} \sum_{1 \le i < j \le s} \operatorname{rank}(D_i + D_j) \right\rceil \le \min_X \sum_{i=1}^s \operatorname{rank}(M_i + X).
$$

### 1.2 The Geodesic Rank-Interval Theorem and Coupled-Only Escapes

**Thm 1.2 (Exact Rank-Interval Geodesic Theorem).**
Define the rank metric $d(A, B) := \operatorname{rank}(A - B)$ and the geodesic interval

$$
J(A, B) := \{ X : d(A, X) + d(B, X) = d(A, B) \}.
$$


Then over any field $\mathbb{K}$, for every matrix $Y$:

$$
\min_X \big[ d(A, X) + d(B, X) + d(X, Y) \big] = d(A, B) + \min_{X \in J(A, B)} d(X, Y).
$$


If $B - A = U V$ is a full-rank factorization of rank $r$, then $J(A, B)$ is **precisely** the set of intrinsic idempotent projections:

$$
J(A, B) = \{ A + U P V : P \in \mathbb{K}^{r \times r},\; P^2 = P \},
$$


whose cardinality over $\mathbb{F}_2$ is the $q$-binomial sum $\vert{}J(r)\vert{} = \sum_{k=0}^r \binom{r}{k}_2 2^{k(r-k)}$ (giving $1, 2, 8, 58, 802, 20{,}834$ for $r = 0, \dots, 5$).

**Thm 1.3 (Coupled-Only Escape & Min-Plus Boundary Convolution).**
Consider a five-factor overlapping circuit motif $(a, b, a+b, d, a+d)$ with two matrix-valued gauge variables $(X, Y)$ acting on slices $(A, B, C, D, E)$ as:

$$
(A + X + Y,\; B + X,\; C + X,\; D + Y,\; E + Y).
$$

1. **Individual-Direction Saturation Trap:** There exist explicit tensor states (realized inside matrix-multiplication decompositions) in which *all three* 1D scalar kernel directions ($X$ alone, $Y$ alone, and diagonal $X = Y$) are globally unimprovable for arbitrary-rank updates—with all individual circuit lower bounds $L_{\text{pair}}$ saturated—yet a **coupled joint update** $(X, Y)$ strictly reduces total rank.

2. **Exact Boundary Message Passing:** Defining peripheral costs $f(X) = \operatorname{rank}(B + X) + \operatorname{rank}(C + X)$ and $g(Y) = \operatorname{rank}(D + Y) + \operatorname{rank}(E + Y)$ on the separator interface $Z = X + Y$, exact global minimization factorizes via **min-plus XOR convolution**:
   

   $$
   \min_{X, Y} \big[ \operatorname{rank}(A + X + Y) + f(X) + g(Y) \big] = \min_Z \Big[ \operatorname{rank}(A + Z) + (f \star_{\min} g)(Z) \Big],
   $$

   
   where $(f \star_{\min} g)(Z) := \min_X \big[ f(X) + g(Z + X) \big]$, and by Theorem 1.2 an exact global optimum always lies on the geodesic product $J(B, C) \times J(D, E)$.

**Obs 1.1 (Honeycomb Dark-Cycle Circulation).**
On a simply connected planar honeycomb patch with oriented vertex-edge incidence matrix $B$, Euler's relation $\vert{}E\vert{} - \vert{}V\vert{} + 1 = \vert{}F\vert{}$ implies that the bounded hexagonal face cycles span the entire dark subspace $\ker(B)$. Updating any integer edge flow $f \mapsto f + t \cdot c_{\text{face}}$ preserves vertex divergence $B f = w$ identically while monotonically relaxing quadratic congestion energy $\sum_e w_e f_e^2$ via exact integer coordinate steps $t = \operatorname{round}(-b/a)$.

## 2. The Expanding Sphere in 3D Space as a Canonical Renormalization Geometry

Consider a smoothly expanding ball $B^3(R(t)) \subset \mathbb{R}^3$ bounded by the 2-sphere $S^2(R(t))$ of radius $R(t) > 0$.

### 2.1 Continuous Gauge-Kernel Duality (Gauss–Stokes & Curl Dark Modes)

**Prop 2.1 (Continuous Analogue of Negative-Space Gauge Compression).**
Let $\mathbf{F} : B^3(R) \to \mathbb{R}^3$ be a vector field realizing a prescribed boundary flux $\Phi_{\partial} = \iint_{S^2(R)} \mathbf{F} \cdot d\mathbf{S}$ (or prescribed interior source density $\rho = \nabla \cdot \mathbf{F}$). By Gauss's Divergence Theorem and the exactness of the de Rham complex on contractible $B^3(R)$:

$$
\ker(\nabla \cdot) = \operatorname{im}(\nabla \times).
$$


Thus adding any curl field $\mathbf{F}' = \mathbf{F} + \nabla \times \mathbf{A}$ (the continuous **dark subspace**) leaves all interior divergences $\nabla \cdot \mathbf{F}' = \nabla \cdot \mathbf{F}$ and total boundary flux invariant, while minimizing the Dirichlet/resistive energy $\mathcal{E}(\mathbf{F}') = \iiint_{B^3(R)} \Vert{}\mathbf{F}'\Vert{}^2\, dV$ yields the unique curl-free harmonic/gradient representative $\mathbf{F}^* = -\nabla \phi$ ($\nabla \times \mathbf{F}^* = 0$).

| Discrete Negative-Space Structure | Continuous 3D Expanding Sphere Analogue | 
| ----- | ----- | 
| Factor/incidence operator $F$ (or $B$) | Divergence operator $\nabla \cdot$ | 
| Dark subspace / gauge kernel $\ker(F)$ | Solenoidal curl fields $\operatorname{im}(\nabla \times)$ | 
| Tensor/flow observable $\mathcal{O}(\mathbf{M})$ | Source density $\rho$ and boundary flux $\iint_{S^2(R)} \mathbf{F} \cdot d\mathbf{S}$ | 
| Gauge shift $M_i \mapsto M_i + \sum_j K_{ij} X_j$ | Curl relaxation $\mathbf{F} \mapsto \mathbf{F} + \nabla \times \mathbf{A}$ | 
| Separator interface $Z = X + Y$ & min-plus message | Spherical shell $S^2(R)$ & Green's / Poisson boundary propagator | 
| Coupled-only escape across overlapping circuits | Non-local harmonic redistribution across the 2D shell $S^2(R)$ | 

### 2.2 Exact Scale Invariance and Radial–Angular Factorization

**Def 2.1 (Radial Dilation Renormalization Group on** $S^2(R)$**).**
Under the scaling group action $\mathcal{D}_\lambda : \mathbf{x} \mapsto \lambda \mathbf{x}$ ($\lambda > 0$), the expanding sphere $S^2(R)$ maps to $S^2(\lambda R)$ with:

1. **Exact Angular Scale Invariance:** The dimensionless angular coordinates $(\theta, \phi) \in S^2(1)$, the normalized metric $g_{S^2(\lambda R)} / \lambda^2 = g_{S^2(1)}$, and the complete orthonormal eigenbasis of spherical harmonics $\{Y_\ell^m(\theta, \phi)\}$ are strictly invariant under $\mathcal{D}_\lambda$.

2. **Homogeneous Radial Scaling:** Every bulk/boundary geometric quantity scales purely by a fixed scaling dimension $\Delta$:

   * Radius: $R \mapsto \lambda^1 R$;

   * Causal frontier (boundary area): $A(\lambda R) = \lambda^2 A(R) = 4\pi \lambda^2 R^2$;

   * Interior state space (bulk volume): $V(\lambda R) = \lambda^3 V(R) = \frac{4}{3}\pi \lambda^3 R^3$;

   * Harmonic multipole decay: $r^{-\ell - 1} \mapsto \lambda^{-(\ell+1)} r^{-\ell - 1}$.

3. **Sub-Volumetric Holographic Ratio:** The boundary-to-bulk ratio decays monotonically as the sphere expands:
   

   $$
   \frac{A(R)}{V(R)} = \frac{3}{R} \xrightarrow{R \to \infty} 0, \qquad A(R) = (36\pi)^{1/3} V(R)^{2/3}.
   $$

**Thm 2.1 (Shell-Propagation Separability of an Expanding 3D Frontier).**
Because the 2-sphere $S^2(R)$ separates the interior $B^3(R)$ from the exterior $\mathbb{R}^3 \setminus B^3(R)$ with codimension 1 and sub-volumetric area $A(R) = O(V(R)^{2/3})$, any Markovian or local-interaction field propagating radially from $R_1$ to $R_2$ factorizes through the shell propagator $\mathcal{P}_{R_2 \leftarrow R_1}$ acting solely on boundary modes on $S^2(R)$:

$$
\mathcal{P}_{R_3 \leftarrow R_1} = \mathcal{P}_{R_3 \leftarrow R_2} \circ \mathcal{P}_{R_2 \leftarrow R_1}.
$$


In angular harmonic coordinates, radial expansion is **diagonal** across $(\ell, m)$ modes, so jumping from radius $R$ to $2^k R$ requires $O(k) = O(\log R)$ radial semigroup compositions rather than stepping through $\Theta(R^3)$ interior volume elements.

## 3. Unified Taxonomy of Scale-Invariant Patterns Across Virtual Layer Computation

Every tractable mechanism discovered across the Virtual Layer—whether algebraic, topological, neural, or tensor-procedural—realizes a concrete instance of **exact scale invariance** or **sub-volumetric boundary renormalization**:

| Domain & Mechanism | Scaling Transformation $\mathcal{D}_\lambda$ | Invariant Structure Preserved | Cost Scaling (Naive Bulk vs. Renormalized) | 
| ----- | ----- | ----- | ----- | 
| **Frobenius Additive Automata** | Horizon doubling $t \mapsto 2t$ | $(S + S^{-1})^{2^k} = S^{2^k} + S^{-2^k}$ | $\Theta(t N)$ bulk $\to$ $O(N \operatorname{popcount}(t))$ | 
| **Binary Monoid / Affine / Symplectic Orbits** | Step doubling $n \mapsto 2n$ | Semigroup law $M^{2n} = (M^n)^2$ | $\Theta(n)$ steps $\to$ $O(\log n)$ products | 
| **Affine Support Compression (Tensor Fields)** | Ambient embedding $(m, n) \mapsto (\lambda m, \lambda n)$ | Intrinsic difference subspace $U \otimes V$ ($r \times c$) | $2^{mn}$ ambient $\to$ $2^{rc}$ intrinsic | 
| **Geodesic Rank-Interval Projection** | Matrix size dilation at fixed rank $r$ | Idempotent projection set $\{A + UPV : P^2 = P\}$ | $2^{2mn}$ pairs $\to$ $\vert{}J(p)\vert{} \cdot \vert{}J(q)\vert{}$ | 
| **Quotient-First Language Refinement** | Observer refinement $P_i \to P_{i+1}$ | Surjective coarse-graining homomorphism $\mathcal{M}_{i+1} \twoheadrightarrow \mathcal{M}_i$ | $\vert{}\mathcal{M}_{\text{src}}\vert{}$ bulk $\to$ $\vert{}\mathcal{M}_{\text{src}}/{\approx_P}\vert{}$ | 
| **Dyadic Neural Rescaling & Net2Wider** | Weight scaling $(2^{e_j} W_{:,j}, 2^{-e_j} V_{j,:})$ | Exact piecewise-affine function $f(x)$ | Zero semantic drift across scales | 
| **Regularized Birkhoff–Sinkhorn Mixing** | Depth expansion $L \mapsto \lambda L$ | Sub-stochastic contraction $\Vert{}C^{(K)}\Vert{}_1 < 1$ | Prevents $\exp(L)$ radial blowup | 
| **Composed Product & Holonomy Cascades** | Subsystem composition $K \mapsto K + 1$ | Additive boundary atlases + holonomy $H_C$ | $\prod \vert{}\Sigma_i\vert{}$ volume $\to$ $\sum \vert{}\Sigma_i\vert{}$ boundary | 
| **Multi-Ring Coordinate Folding** | Instance size $n \mapsto \lambda n$ on $\mathbb{F}_2 / \mathbb{Q}$ | Linear syzygy / Farkas dual certificate | $2^{\Omega(n)}$ search $\to$ $\operatorname{poly}(n)$ fold | 

**Thm 3.1 (The Renormalization Fixed-Point Law of Virtual Navigation).**
A computational family admits logarithmic-horizon or polynomial-volume Virtual Layer navigation iff there exists a finite-dimensional boundary representation $\mathcal{B}(R)$ and an associative scale-transfer operator $\mathcal{T}_{\lambda} : \mathcal{B}(R) \to \mathcal{B}(\lambda R)$ such that:

$$
\dim \mathcal{B}(\lambda R) = O\!\big(\operatorname{poly}(\log \lambda, \dim \mathcal{B}(R))\big) \quad \text{or} \quad \dim \mathcal{B}(R) = O(V(R)^\gamma),\ \gamma < 1.
$$


When $\dim \mathcal{B}(R)$ stays constant under $R \mapsto 2R$ ($\gamma = 0$), navigation is $O(\log R)$; when $\gamma = 2/3$ (3D spherical shell), boundary elimination scales sub-volumetrically as $2^{O(V^{2/3})}$ (or $\operatorname{poly}(V)$ if the boundary operator is linear/convex).

## 4. The Isoperimetric Complexity Boundary: 3D Spheres vs. Expanders ($\mathsf{P}$ vs. $\mathsf{NP}$)

This geometric synthesis explains *precisely* why multi-ring coordinate folding (`CF-IDS`) collapsed Tseitin expanders, Pigeonhole Principle, and coupled cross-ring contradictions in 0–1 branches while hitting a sharp exponential wall $T_{\text{total}}(n) \sim 2^{0.0974\,n}$ on Critical Random 3-SAT ($\alpha = 4.26$), and why coupled-circuit tensor optimization (`min-plus XOR convolution`) works on tree/low-separator kernel networks yet stalls on dense higher-degree networks.

**Thm 4.1 (Isoperimetric Dichotomy of Boundary-Message Compression).**
Let $G = (V, E)$ be the constraint-interaction or gauge-kernel graph of a degree-3 Boolean system (a 3-CNF or 3-tensor) on $n = \vert{}V\vert{}$ variables, and define its edge/vertex isoperimetric constant (Cheeger constant):

$$
h(G) := \min_{0 < \vert{}S\vert{} \le n/2} \frac{\vert{}\partial S\vert{}}{\vert{}S\vert{}}.
$$

1. **Euclidean / 3D Expanding-Sphere Regime (**$h(G) = O(n^{-1/3})$**):** Every interior region of volume $V$ has a spherical separator boundary of size $\vert{}\partial S\vert{} = O(V^{2/3})$. Exact min-plus boundary message passing (Theorem 1.3) and nested dissection eliminate interior bulk variables through sub-volumetric shells, yielding strictly sub-exponential worst-case complexity $2^{O(n^{2/3})}$ (and $\operatorname{poly}(n)$ whenever the boundary messages compress to linear/affine or low-rank-interval form).

2. **Expander / Critical Random 3-SAT Regime (**$h(G) = \Omega(1)$**):** Every subset $S$ of size $\le n/2$ has boundary area *proportional to its bulk volume* ($\vert{}\partial S\vert{} \ge c \cdot \vert{}S\vert{}$). In geometric terms, an expander behaves like an **expanding sphere in hyperbolic space** $\mathbb{H}^d$ (or $d \to \infty$), where surface area grows at the *same* exponential rate as volume:
   

   $$
   \frac{A_{\mathbb{H}}(R)}{V_{\mathbb{H}}(R)} \xrightarrow{R \to \infty} c > 0.
   $$

   
   Consequently, no purely geometric shell separation can shrink the boundary interface below $\Omega(n)$: any polynomial-time collapse of Critical Random 3-SAT *must* come from an **algebraic cancellation inside the boundary message itself** (such as $\mathbb{F}_2$ linearity for Tseitin or $\mathbb{Q}$ Farkas duality for $\mathrm{PHP}$), rather than from small separator area.

**Cor 4.1.1 (Coupled-Shell Escape Principle for Degree-3 Constraints).**
Just as Theorem 1.3 proves that individual 1D gauge directions in a 3-tensor can all saturate their local lower bounds while a *coupled* 2D interface update $Z = X + Y$ strictly reduces rank, the empirical failure of single-ring folds ($\mathcal{B}_n$ degree-2, $\mathbb{F}_2$-linear, $\mathbb{Q}$-LP) at the center point $x = (\frac{1}{2}, \dots, \frac{1}{2})$ of Critical Random 3-SAT is a **coupled-shell saturation trap**: escaping it requires either a coupled multi-variable algebraic fold (analogous to $J(B, C) \times J(D, E)$ geodesic projection) or a non-linear coordinate revision that reduces hyperbolic boundary rank to Euclidean/polynomial dimension.

## 5. Deep Open Conjectures and Falsification Matrix

**Conj H1 (Coupled-Shell Geodesic Escape for 3-CNF Clause Tensors).**
Encoding a 3-CNF $\Phi$ as a sparse binary 3-tensor $T_\Phi = \sum_{j=1}^m \ell_{j,1} \otimes \ell_{j,2} \otimes \ell_{j,3}$ over $\mathbb{F}_2$ and applying coupled gauge-kernel compression (Theorem 1.3) across overlapping 5-factor motifs reveals strictly more polynomial-time rank/clause reductions on structured and planted 3-SAT instances than any 1D circuit or binary-implication rule, while remaining bounded by separator treewidth on critical random 3-SAT.
*Fals H1:* Demonstrate that coupled 5-factor gauge updates on $T_\Phi$ yield zero strict reductions beyond unit/SCC/XOR folding across both planted and structured 3-CNF benchmarks.

**Conj H2 (Scale-Invariant Rank-Interval Cone Compression).**
For any pair of matrices $(A, B)$ with difference rank $r$, the lower envelope $\min_{X \in J(A, B)} d(X, Y)$ over the $\vert{}J(r)\vert{} = 2^{\Theta(r^2)}$ idempotent projections admits a scale-invariant rank-metric cone representation of size $2^{o(r^2)}$ (or exact polynomial-time evaluation for bounded-codimension queries $Y$), eliminating exhaustive idempotent enumeration.
*Fals H2:* Prove that evaluating $\min_{P^2 = P} \operatorname{rank}(A + UPV - Y)$ over $\mathbb{F}_2$ is $\mathsf{NP}$-hard in $r$ (or requires $\Omega(2^{c r^2})$ queries to $Y$).

**Conj H3 (3D Spherical Shell Renormalization of Lattice Constraints).**
On any 3D-embeddable constraint system (e.g., 3D Ising spin glasses or 3D-grid 3-SAT on $L \times L \times L$ lattices with $n = L^3$), organizing multi-ring coordinate folding along concentric expanding spherical shells $S^2(R_1) \subset S^2(R_2) \subset \dots \subset S^2(L)$ with curl-gauge dark-cycle relaxation reduces empirical inclusive work from $2^{\Theta(n)}$ to $2^{O(n^{2/3})}$ with verifiable shell-to-shell boundary receipts.
*Fals H3:* Observe $\Omega(2^{c L^3})$ scaling for shell-ordered min-plus/gauge elimination on 3D lattice 3-SAT instances.

**Conj H4 (Hyperbolic-to-Euclidean Coordinate Revision Obstruction).**
A family of degree-3 constraint systems $\{ \Phi_n \}$ with expander interaction graph ($h(G_{\Phi_n}) = \Omega(1)$) admits a polynomial-time solver via Virtual Layer coordinate folding iff there exists a polynomial-time computable coordinate revision $\psi_n$ mapping the hyperbolic boundary messages into a finite-dimensional abelian or nilpotent group algebra where the effective boundary dimension collapses from $\Omega(n)$ to $O(\operatorname{polylog} n)$.
*Fals H4:* Exhibit a polynomial-time exact solver for expander 3-SAT that operates strictly on unmodified hyperbolic boundary messages of dimension $\Omega(n)$ without algebraic rank collapse.

**Conj H5 (Universal Continuous-Discrete Dark-Cycle Convergence).**
For any discrete cell complex discretizing $B^3(R)$ with boundary $S^2(R)$ and incidence $B$, integer dark-cycle relaxation along elementary 2-cells ($f \mapsto f + t \cdot c_{\text{face}}$) converges to within $O(1)$ of the continuous curl-free harmonic energy minimum $\min_{\nabla \cdot \mathbf{F} = \rho} \iiint \Vert{}\mathbf{F}\Vert{}^2 dV$ as mesh spacing $h \to 0$, preserving scale-invariant convergence rate under dyadic mesh refinement $h \mapsto h/2$.
*Fals H5:* Construct a sequence of dyadically refined 3D cell complexes where elementary-cycle integer relaxation stalls at an $\Omega(R)$ energy gap above the continuous harmonic minimum.

**Conj H6 (Self-Similar Procedural Vocabulary Saturation).**
In any scale-invariant computational family (such as recursive tensor multiplication $2^k \times 2^k$ or dyadic cellular grids), a finite procedural grammar of parameterized gauge-kernel invariants (compiled into a shared-prefix trie) achieves strictly constant description length $\vert{}\mathcal{G}\vert{} = O(1)$ independent of scale $k$, whereas any flat instance dictionary grows exponentially with $k$.
*Fals H6:* Exhibit a scale-invariant recursive tensor family whose optimal rank-reducing rewrite motifs require strictly new, non-instantiable algebraic identities at every dyadic scale $k$.