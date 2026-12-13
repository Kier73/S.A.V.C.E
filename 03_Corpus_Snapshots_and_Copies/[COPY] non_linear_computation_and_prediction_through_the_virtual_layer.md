# Non-Linear Computation and Prediction through the Virtual Layer

**Standalone Formal Mathematical Monograph: Exact Linearization, Topological Orbit Compression, Certified Analytical Enclosures, and Refusal Boundaries**

---

## 0. Preliminaries: Non-Linearity Witnesses, Epistemic Admission, and Cost Accounting

Let $\Sigma$ be a discrete or continuous state space, $A$ a finite action alphabet, $\mathcal{T} = \{T_a : \Sigma \to \Sigma\}_{a \in A}$ a family of deterministic transitions, and $O : \Sigma \to Y$ an observer readout map.

**Def 0.1 (Second-Difference Witness of Genuine Non-Affinity).**
When $\Sigma$ carries an abelian group structure $(\Sigma, +)$ (in particular $\Sigma = \mathbb{F}_2^n$ with bitwise XOR $\oplus$, or $\Sigma = (\mathbb{Z}/m\mathbb{Z})^n$), a transition $T : \Sigma \to \Sigma$ is *genuinely non-affine* iff there exist $x, u, v \in \Sigma$ such that the second finite difference is non-vanishing:
$$\Delta^2_{u,v} T(x) := T(x + u + v) - T(x + u) - T(x + v) + T(x) \neq 0.$$
Over $\mathbb{F}_2^n$, this specializes to the Boolean second derivative witness $T(u \oplus v) \oplus T(u) \oplus T(v) \oplus T(0) \neq 0$. Any Virtual Layer lift claiming non-linear scope must exhibit a non-zero $\Delta^2$ witness and refuse admission into purely affine or $\mathbb{F}_2$-linear navigators.

**Def 0.2 (Epistemic Lattice & Inclusive Cost Accounting).**
1. Every non-linear prediction or navigation step emits a typed epistemic status in the lattice
$$\mathcal{E}_{\text{ep}} := \{\mathsf{EXACT},\, \mathsf{BOUNDED},\, \mathsf{HYPOTHESIS},\, \mathsf{INDETERMINATE\_TRAP},\, \mathsf{UNKNOWN},\, \mathsf{REFUSE}\}.$$
2. Every realization $\pi$ is charged against a four-dimensional inclusive cost vector $\mathbf{C}(\pi) = (L, E, B, R) \in \mathbb{R}_{\ge 0}^4$ (latency, compute work, byte movement, verification/recovery overhead), with scalar inclusive wall time
$$T_{\text{total}} = T_{\text{construction}} + T_{\text{circuit\_check}} + T_{\text{execution}} + T_{\text{result\_check}} + T_{\text{serialization}} + T_{\text{host\_transition}}.$$

**Ax 0.1 (The Non-Linear Qualification Principle).**
The Virtual Layer does not bypass general non-linear or chaotic computation in $O(1)$ time. Instead, non-linear computation and long-horizon prediction are partitioned into three formally certified regimes—*(I) Exact Algebraic Linearization*, *(II) Topological & Compositional Orbit Compression*, and *(III) Certified Analytical & Geometric Enclosures*—bounded by explicit chaos, rank, and non-bilinearity refusal gates.

---

## 1. Exact Linearization via Pullback, Carleman, and Polynomial Flow Algebras

### 1.1 Boolean ANF Koopman Pullback Closure

Let $\mathcal{B}_n := \mathbb{F}_2[x_0, \dots, x_{n-1}]/(x_i^2 - x_i)$ be the $2^n$-dimensional Boolean polynomial ring of algebraic normal forms (ANF), where monomials correspond to bitmasks $m \in [0, 2^n)$ and multiplication satisfies $x_i^2 = x_i$ (bitmask union $m_1 \mid m_2$ with XOR cancellation).

**Def 1.1 (Exact Boolean Koopman Pullback Operator).**
For a Boolean transition $T_a : \mathbb{F}_2^n \to \mathbb{F}_2^n$ whose coordinate functions $(T_a)_i \in \mathcal{B}_n$ are given symbolically, define the linear pullback (Koopman) operator $K_a : \mathcal{B}_n \to \mathcal{B}_n$ by
$$(K_a f)(x) := (f \circ T_a)(x), \qquad K_a\!\left(\prod_{i \in S} x_i\right) = \prod_{i \in S} (T_a)_i(x) \pmod{x_j^2 - x_j}.$$
Given observer polynomials $O = (o_1, \dots, o_k) \subset \mathcal{B}_n$, the minimal pullback-invariant observable subspace is
$$W := \operatorname{span}_{\mathbb{F}_2}\!\left\{ K_{a_1} \cdots K_{a_\ell} o_j : \ell \ge 0,\ a_i \in A,\ j \in \{1..k\} \right\} \subseteq \mathcal{B}_n.$$

**Thm 1.1 (Exact Observer-Native Linearization without State Enumeration).**
Suppose $\dim_{\mathbb{F}_2} W = r \le r_{\max}$ with ordered basis $q(x) = (f_1(x), \dots, f_r(x))^\top \in \mathbb{F}_2^r$. Then there exist unique exact matrices $M_a \in \mathbb{F}_2^{r \times r}$ ($a \in A$) and readout matrix $D \in \mathbb{F}_2^{k \times r}$ such that for every $x \in \mathbb{F}_2^n$, every action word $w = (a_1, \dots, a_s) \in A^*$, and every repetition count $t \in \mathbb{N}_0$:
$$q(T_a(x)) = M_a q(x), \qquad O(x) = D q(x), \qquad O(T_w^t(x)) = D (M_{a_s} \cdots M_{a_1})^t q(x).$$
Evaluation at arbitrary horizon $t$ requires $O(r^2 \log(t+1))$ bit-matrix operations (e.g., via Four-Russians / binary powering) with **zero** enumeration of the $2^n$ source states.

**Prop 1.1 (Linear Dimension vs. Realized Quotient Cardinality).**
The Koopman basis rank $r = \dim_{\mathbb{F}_2} W$ minimizes linear pullback-invariant feature dimension, which is strictly distinct from the information-theoretic cardinality of the realized quotient image:
$$N_{\text{classes}} := |q(\mathbb{F}_2^n)| \le 2^r, \qquad b_{\text{image}} := \lceil \log_2 N_{\text{classes}} \rceil \le r.$$
Equality holds iff the basis polynomials $f_1, \dots, f_r$ are algebraically independent in $\mathcal{B}_n$.

**Thm 1.2 (Rank-Draining Conditional Non-Linear Streams).**
Let $\mathcal{T}$ be generated by causal-tier invariants assigning each bit $i \in \{0, \dots, n-1\}$ a tier $\tau(i) \in \{-1, 0, \dots, H-1\}$ such that protected registers ($\tau(i) = -1$) are invariant and active registers ($\tau(i) \ge 0$) depend solely on strictly higher active tiers ($\tau(j) > \tau(i)$). Then:
1. For any initial state $x_0 \in \mathbb{F}_2^n$ and nonempty action word $w$ of length $|w|$, all active bits drain to zero within at most $H_{\text{word}} = \lceil H / |w| \rceil$ word iterations, reaching a fixed point $x_\infty$.
2. For a conditional emission stream with value bit $v$ and gate bit $g$ (emitting iff $O_g(T_w^t(x_0)) = 1$), let $E$ be the finite list of transient emissions over $1 \le t \le H_{\text{word}}$ and $G_\infty = O_g(x_\infty)$:
   - If $G_\infty = 0$, the stream has finite length $|E|$ and any index $k \ge |E|$ is deterministically $\mathsf{REFUSE}$d.
   - If $G_\infty = 1$, the $k$-th emitted event ($k \ge |E|$) is located in $O(1)$ arithmetic at iteration $t_k = H_{\text{word}} + 1 + k - |E|$ with value $O_v(x_\infty)$, without replaying $k$ non-linear transitions.

### 1.2 Scalar Observable Minimal Polynomial Flow & Representation Revision

**Thm 1.3 (Krylov Minimal Polynomial Navigation in $\mathcal{B}_n$).**
For a single non-linear Boolean operator $F : \mathbb{F}_2^n \to \mathbb{F}_2^n$ with Koopman operator $U f = f \circ F$ and scalar observable $h \in \mathcal{B}_n \setminus \{0\}$, generate Krylov iterates $g_k = U^k h$ ($k = 0, 1, \dots$) reduced by incremental $\mathbb{F}_2$ echelon elimination until the first linear dependency occurs at rank $r$:
$$U^r h = \bigoplus_{j=0}^{r-1} c_j U^j h \iff p(U) h = 0, \qquad p(z) := z^r + \sum_{j=0}^{r-1} c_j z^j \in \mathbb{F}_2[z].$$
For any $t \ge 0$, let $z^t \bmod p(z) = \sum_{j=0}^{r-1} \alpha_j(t) z^j$ computed via binary polynomial squaring in $\mathbb{F}_2[z]/(p(z))$. Then:
$$(U^t h)(x) = h(F^t(x)) = \bigoplus_{j=0}^{r-1} \alpha_j(t) \, g_j(x)$$
is evaluated in $O(r^2 \log(t+1))$ operations without storing an $r \times r$ matrix.

**Thm 1.4 (Exponential-Rank Obstruction & Algebraic Representation Revision).**
Consider the $n$-bit modular increment $F(x) = (x + 1) \bmod 2^n$. In the Boolean polynomial ring $\mathcal{B}_n$, its exact carry chain has ANF:
$$x_0' = x_0 \oplus 1, \qquad x_k' = x_k \oplus \prod_{j=0}^{k-1} x_j \quad (1 \le k < n).$$
For the high-bit observable $h(x) = x_{n-1}$, the minimal polynomial over $\mathcal{B}_n$ is $p(z) = z^{2^n} + 1$, forcing exponential Krylov rank $r = 2^n$. A bounded-rank polynomial flow refuses with $\mathsf{REFUSE}$ at $r_{\max} \ll 2^n$, signaling a **representation obstruction**: revising the coordinate algebra from $\mathcal{B}_n$ to the modular ring $\mathbb{Z}/2^n\mathbb{Z}$ collapses $F^t(x) = (x + t) \bmod 2^n$ to $O(1)$ modular arithmetic.

### 1.3 Finite-Field & Integer Polynomial Carleman Lifts with Veronese Verification

**Def 1.2 (Finite-Field Degree-$d$ Carleman Monomial Lift).**
Let $T : \mathbb{F}_p^2 \to \mathbb{F}_p^2$ ($p$ prime) be a non-linear transition and let $\mathcal{M}_d = \{x^\alpha y^\beta : \alpha + \beta \le d\}$ be the ambient monomial dictionary of size $m_{\text{all}} = \binom{d+2}{2}$ ($d < p$). Starting from $\{1, x, y\}$, iteratively solve the Vandermonde interpolation system over $\mathbb{F}_p$ for each pullback $(x^\alpha y^\beta) \circ T \in \operatorname{span}_{\mathbb{F}_p}(\mathcal{M}_d)$ and exhaustively verify identity across all $p^2$ edges. If closure succeeds on a subspace $\Phi = (\phi_0, \dots, \phi_{m-1})^\top$ with matrix $M \in \mathbb{F}_p^{m \times m}$, then:
$$\Phi(T^t(x_0, y_0)) = M^t \Phi(x_0, y_0) \pmod p \quad \text{in } O(m^3 \log t).$$

**Prop 1.2 (Runtime Veronese Variety Invariant).**
Because linear powering $M^t \Phi(x_0, y_0)$ operates in ambient space $\mathbb{F}_p^m$, every projected terminal vector $\Phi_t = (\phi_0^{(t)}, x_t, y_t, \dots)^\top$ must satisfy the algebraic Veronese variety check:
$$\forall (\alpha, \beta) \in \Phi,\qquad \phi_{\alpha,\beta}^{(t)} \equiv x_t^\alpha y_t^\beta \pmod p.$$
Violation of this invariant immediately raises $\mathsf{REFUSE}$, preventing silent drift off the non-linear state manifold.

**Obs 1.1 (Unbounded Integer Triangular Carleman Closure).**
Over $\mathbb{Z}[x, y]$, triangular polynomial maps such as $T(x, y) = (x + y^2, y + 1)$ (refused by affine oracles due to multiplication) close exactly on the 4-dimensional monomial basis $\phi(x, y) = [1, y, y^2, x]^\top$:
$$\phi(T(x, y)) = \begin{pmatrix} 1 & 0 & 0 & 0 \\ 1 & 1 & 0 & 0 \\ 1 & 2 & 1 & 0 \\ 0 & 0 & 1 & 1 \end{pmatrix} \phi(x, y),$$
enabling exact $t$-step integer prediction (e.g., $t = 10^{12}$) in $O(\log t)$ matrix multiplications with runtime variety check $\phi_2^{(t)} = (\phi_1^{(t)})^2$.

### 1.4 Exact-Rational Hankel Predictive Laws (Black-Box Trace Realization)

**Thm 1.5 (Minimal Rational Hankel Realization & Monotone Counterexample Expansion).**
Let $f : A^* \to \mathbb{Q}$ be a black-box trace weight function (e.g., controlled stochastic or non-linear system observation mass $f(w) = \alpha M_w \mathbf{1}$) accessible solely through word probes. For finite prefix/suffix bases $(P, S)$ with $|P| = |S| = r$, form the exact-rational Hankel matrix $H_{p,s} = f(ps)$ and shifted matrices $(H_a)_{p,s} = f(pas)$ ($a \in A$). Whenever $\det H \neq 0$, define:
$$K_a := H^{-1} H_a \in \mathbb{Q}^{r \times r}, \qquad z_0 := (f(s))_{s \in S}^\top, \qquad c := H^{-1}(f(p))_{p \in P}.$$
Then the learned predictive law $\hat{f}(a_1 \cdots a_t) = z_0^\top K_{a_1} \cdots K_{a_t} c$ reproduces $f$ on all $(P \cup PA) S$ words.
1. If an independent equivalence oracle returns a counterexample word $w^*$ with $f(w^*) \neq \hat{f}(w^*)$, adjoining all prefixes and suffixes of $w^*$ to $(P, S)$ strictly increases $\operatorname{rank}_{\mathbb{Q}}(H)$ monotonically while preserving the prior Ground immutably.
2. For scalar sequences $(s_k)_{k \ge 0}$ over $\mathbb{Z}$ or $\mathbb{Z}/M\mathbb{Z}$, fraction-free Bareiss elimination certifies Kronecker–Castelnuovo rank stabilization when $\operatorname{rank}(H_k) = d^*$ persists across a plateau window of width $\tau$, extracting the exact recurrence kernel vector without rational denominator blowup.

---

## 2. Group, Symplectic, Reversible, and Semiring Non-Linear Orbits

### 2.1 Reversible Cubic Shear and Involutive Gate Algebras

**Prop 2.1 ($O(1)$ Closed-Form Non-Linear Cubic Shear).**
Let $w$ be an even word width (e.g., $w = 32$), $M_{\text{lo}} = 2^{w/2} - 1$, and $k \in \mathbb{Z}$ satisfy $2^{w/2} \mid k$. Define the cubic shear map on $\mathbb{Z}/2^w\mathbb{Z}$:
$$E_k(x) := \big(x + k (x \mathbin{\&} M_{\text{lo}})^3\big) \bmod 2^w.$$
Because $2^{w/2} \mid k$, the low half-word is strictly invariant: $E_k(x) \mathbin{\&} M_{\text{lo}} = x \mathbin{\&} M_{\text{lo}}$. Consequently, $E_k$ is a genuinely non-linear bijection ($H_{\text{erasure}} = 0$) whose $t$-fold iterate for any $t \in \mathbb{Z}$ (forward or exact inverse) collapses to $O(1)$ arithmetic:
$$E_k^{(t)}(x) = \big(x + (tk) (x \mathbin{\&} M_{\text{lo}})^3\big) \bmod 2^w.$$

**Def 2.1 (Involutive Gate Circuits & $\mathbb{Z}_4$ Geometric Phase).**
A controlled Toffoli ($\mathsf{X}$) or Fredkin ($\mathsf{SWAP}$) gate $G$ with disjoint positive/negative control masks $(M^+, M^-)$ disjoint from target bit(s) satisfies $G \circ G = \mathrm{id}$. Executing a circuit $C = G_L \circ \dots \circ G_1$ on tape $x$ is exactly invertible by $C^{-1} = G_1 \circ \dots \circ G_L$ and accumulates a discrete $\mathbb{Z}_4$ geometric phase $\phi = (-i)^{N_{\text{fired}} \bmod 4}$ from the count $N_{\text{fired}}$ of active gate firings.

### 2.2 Metaplectic / Weil Quadratic-Phase Symplectic Grounds and Gauss Cocycles

**Thm 2.1 (Projective Symplectic Navigation of Quadratic Chirp-Fourier Chains).**
Let $p$ be an odd prime, $\omega = e^{2\pi i / p}$, and define on $\mathbb{C}^p$ the discrete Fourier transform $(Fv)(y) = p^{-1/2} \sum_{x \in \mathbb{F}_p} \omega^{xy} v(x)$ and quadratic diagonal chirp $(D_a v)(y) = \omega^{a y^2} v(y)$. The elementary transfer $T_a = D_a F$ maps to the metaplectic/symplectic matrix
$$J = \begin{pmatrix} 0 & -1 \\ 1 & 0 \end{pmatrix}, \qquad S_a = \begin{pmatrix} 1 & 0 \\ 2a & 1 \end{pmatrix}, \qquad A_a = S_a J = \begin{pmatrix} 0 & -1 \\ 1 & -2a \end{pmatrix} \in \operatorname{SL}(2, \mathbb{F}_p).$$
For a periodic chirp schedule $(a_0, \dots, a_{L-1})$ with cycle matrix $C = A_{a_{L-1}} \cdots A_{a_0}$ and prefix $P_r = A_{a_{r-1}} \cdots A_{a_0}$, the $n$-step ($n = qL + r$) operator is $A(n) = P_r C^q = \begin{pmatrix} \alpha & \beta \\ \gamma & \delta \end{pmatrix}$ in $O(L + \log n)$ modular $2 \times 2$ multiplications. Applied to basis state $|x_0\rangle$, the output ray (exact up to global phase) is:
$$|\psi_n\rangle \propto \begin{cases} |\alpha x_0 \bmod p\rangle & \text{if } \beta \equiv 0 \pmod p, \\ p^{-1/2} \sum_{y \in \mathbb{F}_p} \omega^{u y^2 + v y} |y\rangle & \text{if } \beta \not\equiv 0 \pmod p,\quad u = \delta(2\beta)^{-1},\ v = -x_0 \beta^{-1} \in \mathbb{F}_p. \end{cases}$$
1. **Exact Inverse Temporal Coordinate:** Because $\operatorname{ord}(C)$ divides one of $\{p-1, p+1, p, 2p\}$ (classified by trace discriminant $\operatorname{tr}(C)^2 - 4$), the earliest step $n^*$ realizing a target symplectic matrix is recovered via baby-step giant-step in $O(L\sqrt{\operatorname{ord}(C)})$ products.
2. **Exact Central Phase Restoration (Quadratic Gauss Cocycle):** Restoring the exact scalar amplitude lifts $\operatorname{SL}(2, \mathbb{F}_p)$ to the central extension $U = i^q K_M$ ($q \in \mathbb{Z}_4$), where composition $K_M K_N = i^{c(M, N)} K_{MN}$ acquires the quadratic Gauss cocycle:
$$c(M, N) = \begin{cases} 0 & \text{if } b f B \equiv 0 \pmod p, \\ \big(\mathbb{I}[p \equiv 3 \pmod 4] + 2\,\mathbb{I}[\chi(B(2bf)^{-1}) = -1]\big) \bmod 4 & \text{otherwise}, \end{cases}$$
with $b = M_{0,1}$, $f = N_{0,1}$, $B = (MN)_{0,1}$, and $\chi$ the Legendre character over $\mathbb{F}_p$.
3. **Optimization No-Go Boundary:** Every non-delta output ray is strictly flat ($|\psi_n(y)|^2 = 1/p$ for all $y \in \mathbb{F}_p$); thus any marked subset $S \subset \mathbb{F}_p$ carries exact probability $|S|/p$, refuting constructive amplitude amplification of arbitrary objectives within the quadratic-phase Clifford/Weil family.

### 2.3 Tropical Semiring and Associative Flash-Stream Monoid Lifting

**Prop 2.2 (Non-Linear Dynamic Programming & Softmax Attention Monoids).**
1. **Tropical $(\min, +)$ Semiring:** Sequential non-linear Bellman/DP recurrences $d^{(t+1)}_j = \min_i (d^{(t)}_i + W^{(t)}_{i,j})$ lift to associative products over $(\mathbb{R} \cup \{+\infty\}, \min, +)$:
$$d^{(T)} = d^{(0)} \odot \left(\bigodot_{t=0}^{T-1} W^{(t)}\right), \qquad (A \odot B)_{i,j} := \min_k (A_{i,k} + B_{k,j}),$$
permitting $O(n^3 \log T)$ powering for time-homogeneous weights and arbitrary associative tree reduction across stream shards.
2. **Associative Flash-Stream Attention Monoid:** Multi-shard non-linear softmax attention over partitioned key-value shards $\{(K^{(h)}, V^{(h)})\}_{h=1}^H$ lifts to the exact associative monoid on $\mathbb{R} \times \mathbb{R}_{\ge 0} \times \mathbb{R}^{d_v}$ with identity $(-\infty, 0, \mathbf{0})$:
$$(m_A, \ell_A, \mathbf{o}_A) \otimes (m_B, \ell_B, \mathbf{o}_B) := \Big(m_{AB},\; e^{m_A - m_{AB}}\ell_A + e^{m_B - m_{AB}}\ell_B,\; e^{m_A - m_{AB}}\mathbf{o}_A + e^{m_B - m_{AB}}\mathbf{o}_B\Big),$$
where $m_{AB} = \max(m_A, m_B)$. Normalization $\mathbf{o}/\ell$ is deferred strictly to the terminal receiver.
*Negative Control:* Prematurely normalizing shard outputs $\mathbf{o}_h/\ell_h$ and averaging across shards violates the non-linear partition-function coupling and induces $O(1)$ error.

### 2.4 Quadratic Algebraic Norm Bounds for All-Modulus Skolem Obstructions

**Thm 2.2 (Quadratic-Norm Zero Exclusion Beyond Modular Residue Filters).**
Consider an integer linear recurrence $(a_n)_{n \ge 0}$ for which every tested modular reduction $a_n \bmod p_i$ admits zero residues (all-modulus compatibility). Suppose there exist integers $D > 0$, $|a| \le 2$, period $L \ge 1$, a degree-2 component $V_n$ obeying $V_{n+2} = a V_{n+1} - 2 V_n$, and a periodic sequence $W_{n \bmod L}$ such that $D a_n = V_n + W_{n \bmod L}$ identically. Define the positive-definite quadratic norm invariant:
$$d := 8 - a^2 > 0, \qquad N := (2 V_1 - a V_0)^2 + d V_0^2 = 2^e s^2 > 0.$$
Then $4 N \cdot 2^n = (2 V_{n+1} - a V_n)^2 + d V_n^2$ for all $n \ge 0$. At any zero $a_n = 0$, $V_n = -W_{n \bmod L}$ forces $4 N \cdot 2^n \equiv d W_{n \bmod L}^2 \pmod{\text{squares}}$, which is barred for all $n \ge n_0$ whenever either: (i) $L$ is even and $(n \bmod L + e)$ is even (violating 2-adic square parity), or (ii) there exists a prime $p \mid d W_r^2$ with $p \nmid N$ and $\left(\frac{2}{p}\right) = -1$, bounding the maximum possible zero index by $4N \cdot 2^{n_0} > (d W_r^2 + 1)^2$. Exhaustively checking $0 \le n < n_0$ then certifies $\mathsf{PROVED\_ZERO}(n^*)$ or $\mathsf{PROVED\_NO\_ZERO}$ with an independently checkable algebraic receipt.

---

## 3. Zero-Algebra Functional-Graph Atlases, Cascades, and Switching Orbits

### 3.1 Complete Functional-Graph $\rho$-Orbit Atlases

**Thm 3.1 (Zero-Algebra Forward, Inverse, and "Never" Navigation).**
Let $f : \Sigma \to \Sigma$ be an arbitrary finite non-linear, non-invertible transition map on $|\Sigma| = N$ states. Indegree-zero peeling decomposes the functional graph in $O(N)$ time into directed trees rooted on disjoint cycles, assigning every $x \in \Sigma$ its tail depth $d(x) \in \mathbb{N}_0$, cycle index $c(x)$, and cycle entry offset $p(x) \in [0, \lambda_{c(x)})$, certified by local edge invariants independent of peeling order:
$$d(x) > 0 \implies \big(d(f(x)) = d(x) - 1,\; c(f(x)) = c(x),\; p(f(x)) = p(x)\big),$$
$$d(x) = 0 \implies \big(d(f(x)) = 0,\; c(f(x)) = c(x),\; p(f(x)) = (p(x) + 1) \bmod \lambda_{c(x)}\big).$$
Augmenting tail states with $\lceil \log_2 \max(1, d_{\max}) \rceil$ binary-lifting levels yields:
1. **Arbitrary-Horizon Forward Jump:** $O(1)$ modular indexing for $t \ge d(x)$ and $O(\log d_{\max})$ tail lifting for $t < d(x)$.
2. **Exact Inverse First-Occurrence & "Never" Proof:** Given observer predicate $O : \Sigma \to Y$ and target $y \in Y$, indexing cycle positions of $O^{-1}(y)$ answers $\min\{t \ge 0 : O(f^t(x)) = y\}$ in $O(\log \lambda)$ time—or emits an exact proof of `"never"` when neither the finite tail prefix nor the target cycle intersects $O^{-1}(y)$.

### 3.2 Composed Product Atlases and Holonomy Period-Return Cascades

**Thm 3.2 (Additive-Memory Product Composition via Residue-Set CRT).**
Let $F = (f_1, \dots, f_K)$ act independently on $\Sigma = \prod_{i=1}^K \Sigma_i$. Constructing individual $\rho$-atlases requires memory $\sum_{i=1}^K |\Sigma_i|$ rather than $\prod_{i=1}^K |\Sigma_i|$ (e.g., $8 \times 2^{20}$ entries navigating a $2^{160}$-state space). For a joint target $(y_1, \dots, y_K)$:
1. For $t < t_{\text{pre}} := \max_i d_i(x_i)$, check the bounded pre-periodic window directly.
2. For $t \ge t_{\text{pre}}$, subsystem $i$ hits $y_i$ iff $t \bmod \lambda_i \in R_i$ (a finite residue set read from atlas $i$). Iteratively intersecting congruences via generalized Chinese Remainder Theorem over residue sets either yields the exact earliest joint hit $t^* = \min \bigcap_{i=1}^K (R_i + \lambda_i \mathbb{Z}_{\ge 0})$ or produces an empty intersection certifying `"never"`.

**Thm 3.3 (Holonomy / Period-Return Map for Non-Linear Cascades).**
Consider a one-way coupled cascade on $A \times B$ driven through a port observation $\sigma : A \to \Gamma$:
$$(a, b) \longmapsto \big(f(a),\; g(\sigma(a), b)\big).$$
Let the sender $f$ enter a cycle $C = (a_0, a_1, \dots, a_{\lambda - 1})$ of length $\lambda$ with minimal perceived symbol-stream period $p_C \mid \lambda$. Define the receiver **holonomy (period-return) map** over one period:
$$H_C := g(\sigma(a_{p_C - 1}), \cdot) \circ \dots \circ g(\sigma(a_0), \cdot) : B \to B.$$
Compiling a single $\rho$-atlas for $H_C$ costs $p_C \cdot |B|$ element-steps—scaling strictly with the *perceived symbol period* rather than $|A|$—and navigates any horizon $t$ in three stages: (i) walk sender tail to base point $a_0$ ($\le d_A + \lambda$ steps), (ii) jump $m = \lfloor (t - t_{\text{align}})/p_C \rfloor$ full periods in $O(1)$ via the $H_C$-atlas, and (iii) step remainder $r < p_C$.

### 3.3 Piecewise-Switching Affine Orbits and Quadratic-Clock Alignment

**Prop 3.1 (Quotient-Closed Switching Orbits).**
Let $x_{t+1} = M_{\iota(x_t)} x_t \pmod m$ be a piecewise-affine map switching matrices according to residue index $\iota(x) = x \bmod q$. Whenever $q \mid m$, the induced map on $\mathbb{Z}/q\mathbb{Z}$ is well-defined and deterministic, closing into a finite transient of length $\mu$ and cycle of length $\lambda$ on $(\mathbb{Z}/q\mathbb{Z})^d$. Composing the ordered cycle product $C_{\text{cyc}} = M_{p_{\lambda-1}} \cdots M_{p_0} \pmod m$ reduces arbitrary $t$-step navigation to $O(\mu + \lambda + \log t)$ matrix multiplications. If $q \nmid m$, the quotient fails to close and admission is refused.

**Prop 3.2 (Common-Geometry Alignment of Quadratic Clocks).**
Let two sources advance with linearly growing cycle lengths $A_i + D_i t$, yielding quadratic cumulative origin coordinates $P_i(t) = A_i t + \frac{1}{2} D_i t(t-1)$ ($i \in \{1, 2\}$). Given a synchronized origin $P_1(s_1) = P_2(s_2)$, exact common cycles exist at positive integer strides $(k, l)$ iff the quadratic and linear displacement coefficients match identically:
$$D_1 k^2 = D_2 l^2 \qquad \land \qquad \big(2(A_1 + D_1 s_1) - D_1\big) k = \big(2(A_2 + D_2 s_2) - D_2\big) l.$$
Within any common regime where slot boundaries cross at most once, bilinear products and absolute-coordinate-weighted first moments over $K$ cycles are polynomials of degree $\le 3$ in the cycle index $q$, compiled exactly from at most 4 in-domain samples via Newton forward differences $\sum_{q=0}^{K-1} \binom{q}{j} = \binom{K}{j+1}$.

---

## 4. Non-Linear Neural Computation, Observer Cuts, and Certified Enclosures

### 4.1 Constructive Multivariate Polyhedral Hinge Compilation

**Thm 4.1 (Zero-Gradient Exact Rational ReLU Compilation & Ridge Verification).**
Every continuous piecewise-affine specification $f : \mathbb{Q}^d \to \mathbb{Q}^m$ with $K$ polyhedral hinge hyperplanes $\langle n_k, x \rangle + \beta_k = 0$ compiles constructively (without gradient descent) into an exact 2-layer rational ReLU network:
$$f(x) = c + \sum_{i=1}^d A_{:,i}\big(\operatorname{ReLU}(x_i) - \operatorname{ReLU}(-x_i)\big) + \sum_{k=1}^K \gamma_k \operatorname{ReLU}(\langle n_k, x \rangle + \beta_k).$$
Using $\operatorname{ReLU}(z) = \frac{1}{2}(z + |z|)$ and normalizing each distinct hyperplane so its leading non-zero normal entry is $+1$, the functions $\{1, x_1, \dots, x_d\} \cup \{|\langle \tilde{a}_r, x \rangle + \tilde{\delta}_r|\}_{r=1}^R$ are linearly independent over $\mathbb{R}^d$. Consequently:
1. Whole-domain equivalence $f_{\text{net}} \equiv f_{\text{spec}}$ reduces from $\Theta(H^d)$ chamber enumeration to $O(U \cdot d + U \cdot m)$ exact rational ridge-coefficient matching.
2. Any non-zero residual ridge produces a constructive rational counterexample witness $x^* \in \mathbb{Q}^d$ with $f_{\text{net}}(x^*) \neq f_{\text{spec}}(x^*)$.

### 4.2 Observer-First Non-Linear SiLU / SwiGLU MLP Cut

**Thm 4.2 (Certified Early-Exit Sign Decision on Non-Linear Gated MLPs).**
Consider a gated MLP layer $h = u + D(\operatorname{SiLU}(Gx) \odot Px) \in \mathbb{R}^d$ ($D \in \mathbb{R}^{d \times m}$, $G, P \in \mathbb{R}^{m \times d}$) and a linear observer functional $a \in \mathbb{R}^d$ seeking $\operatorname{sign}(\langle a, h \rangle)$. Define the exact linear pullback $b := D^\top a \in \mathbb{R}^m$ so that
$$\langle a, h \rangle = \langle a, u \rangle + \sum_{k=1}^m b_k \, \operatorname{SiLU}(\langle g_k, x \rangle) \, \langle p_k, x \rangle.$$
Since $|\operatorname{SiLU}(t)| \le |t|$ for all $t \in \mathbb{R}$, combining Cauchy–Schwarz and Hölder bounds yields a tight per-channel envelope computable before touching any MLP dot product:
$$B_k(x) := |b_k| \cdot \min\!\big(\|g_k\|_2 \|x\|_2,\; \|g_k\|_1 \|x\|_\infty\big) \cdot \min\!\big(\|p_k\|_2 \|x\|_2,\; \|p_k\|_1 \|x\|_\infty\big).$$
Ordering channels by descending $B_k(x)$ as $\pi(1), \dots, \pi(m)$ and accumulating exact compensated partial sums $S_j = \langle a, u \rangle + \sum_{i=1}^j b_{\pi(i)} \operatorname{SiLU}(\langle g_{\pi(i)}, x \rangle) \langle p_{\pi(i)}, x \rangle$, the sign of $\langle a, h \rangle$ is **provably settled** at step $j$ whenever:
$$|S_j| > \sum_{i=j+1}^m B_{\pi(i)}(x) + \varepsilon_{\text{guard}}(S_j),$$
avoiding $2(m - j)$ dense dot products. If the inequality never holds (e.g., exact cancellation), the observer emits $\mathsf{UNRESOLVED\_NUMERICAL\_MARGIN}$ rather than an unsafe sign.

### 4.3 Local Causal-Span Quadratic Laws and Out-of-Span Refusal

**Prop 4.1 (Qualified Local Quadratic Readout on High-Dimensional Non-Linear States).**
Given observed causal hidden states $\{h_1, \dots, h_k\} \subset \mathbb{R}^D$ ($k \ll D$) spanning orthonormal basis $U_k \in \mathbb{R}^{D \times k}$, fit a local quadratic law $q_k(c) = c^\top Q c + b^\top c + \gamma$ on reduced coordinates $c = U_k^\top h$. For any query $h_{\text{new}}$, compute the orthogonal residual:
$$r_\perp(h_{\text{new}}) := \frac{\|(I - U_k U_k^\top) h_{\text{new}}\|_2}{\|h_{\text{new}}\|_2}.$$
- If $r_\perp(h_{\text{new}}) \le \tau_{\text{span}}$, $q_k(U_k^\top h_{\text{new}})$ evaluates unseen in-plane queries to machine precision.
- If $r_\perp(h_{\text{new}}) > \tau_{\text{span}}$, the observer refuses extrapolation ($\mathsf{REFUSE}$) and requires an immutable basis expansion $U_k \to U_{k+1}$ in a new Ground revision.

### 4.4 Sub-Stochastic Sinkhorn Mixing and Proof-Carrying Rational Error Enclosures

**Prop 4.2 (Regularized Birkhoff–Sinkhorn Spectral Contraction).**
In an $m$-lane non-linear residual stream $H^{(\ell)} \in \mathbb{R}^{T \times m \times d}$ with lane-mixing matrix $C^{(\ell)}$ produced by $K$ alternating row/column Sinkhorn–Knopp normalizations terminating on $\varepsilon$-regularized column division:
$$C^{(t)}_{i,j} = \frac{\widetilde{C}^{(t)}_{i,j}}{\sum_{r=0}^{m-1} \widetilde{C}^{(t)}_{r,j} + \varepsilon} \quad (\varepsilon > 0),$$
every column sum satisfies $\sum_{i=0}^{m-1} C^{(K)}_{i,j} = 1 - \frac{\varepsilon}{S_j + \varepsilon} < 1$, strictly enforcing $\|C^{(K)}\|_1 < 1$ and spectral radius $\rho(C^{(K)}) < 1$ against multi-layer exponential amplification.

**Thm 4.3 (Exact Rational Lipschitz Error Enclosure & Certified Token Invariance).**
Let an $L$-layer approximate non-linear trajectory (quantized, streamed, or cross-host) carry per-layer upper-bounded Lipschitz constants $L_\ell \in \mathbb{Q}_{\ge 0}$ and local perturbation radii $\eta_\ell \in \mathbb{Q}_{\ge 0}$ (converted strictly upward via 1-ULP rational inflation). Define the exact rational error recurrence:
$$\varepsilon^{(0)} = \eta_{\text{init}}, \qquad \varepsilon^{(\ell+1)} = L_\ell \varepsilon^{(\ell)} + \eta_\ell \in \mathbb{Q}_{\ge 0}.$$
For terminal logits $\tilde{z} = W_{\text{head}} \tilde{h}^{(L)} + b_{\text{head}}$ with top-1 index $v_1 = \arg\max_v \tilde{z}_v$, Cauchy–Schwarz guarantees for every competitor $v \neq v_1$:
$$z^{\text{exact}}_{v_1} - z^{\text{exact}}_v \ge (\tilde{z}_{v_1} - \tilde{z}_v) - \|w_{v_1} - w_v\|_2 \, \varepsilon^{(L)} - 2 \eta_{\text{head}}.$$
If this lower bound is strictly positive for all $v \neq v_1$, $\arg\max_v z^{\text{exact}}_v = v_1$ is **provably invariant** without higher-precision re-evaluation; otherwise the escalator triggers high-precision refinement selectively on that ambiguous step.

---

## 5. Complexity Boundaries, Chaos Guards, and Negative Controls

### 5.1 Putnam Guard: Algebraic Frobenius Pockets vs. Chaotic Light-Cone Blowup

**Thm 5.1 (Sparse Frobenius Expansion vs. Exponential ANF Monomial Growth).**
1. **Navigable Algebraic Pocket:** For linear additive cellular automata over $\mathbb{F}_2[S, S^{-1}]$ such as Rule 90 ($f(x) = (S + S^{-1}) x$), the Frobenius endomorphism over characteristic $2$ satisfies
$$(S + S^{-1})^{2^k} = S^{2^k} + S^{-2^k}.$$
Hence $f^t(x_0)$ jumps $t$ ticks in exactly $\operatorname{popcount}(t)$ sparse shift-XOR passes, independently verifiable at any single cell $i$ via the Lucas–Kummer binomial submask oracle:
$$f^t(x_0)_i = \bigoplus_{j \preceq_{\text{bit}} t} x_0\big[(i + t - 2j) \bmod N\big].$$
2. **Chaos / Universality Refusal (Putnam Guard):** For non-linear chaotic or Turing-complete local rules (e.g., Rules 30 and 110), exact light-cone ANF profiling measures algebraic degree $\deg(f^t_i)$ and monomial count $|f^t_i|_{\text{ANF}}$. Exponential growth of $|f^t_i|_{\text{ANF}}$ with light-cone radius $t$ violates the closure budget and triggers deterministic $\mathsf{REFUSE}$, preventing unsound extrapolation.

### 5.2 Non-Bilinear Attention and Non-Affine Carry Obstructions

**Prop 5.1 (Softmax Fixed-State Insufficiency).**
Over a prime field $\mathbb{F}_p$ with linear/affine feature map $\phi(x) = (1, x_1, \dots, x_{d_k})$, retaining the fixed-size sufficient statistics $S_T = \sum_{t=1}^T \phi(k_t) \otimes v_t \in \mathbb{F}_p^{(d_k+1) \times d_v}$ and $z_T = \sum_{t=1}^T \phi(k_t) \in \mathbb{F}_p^{d_k+1}$ answers arbitrary prefix queries in $O(d_k d_v)$ independent of sequence length $T$ (refusing zero-mass denominators). By contrast, standard softmax attention $w_{t,\tau} \propto \exp(\langle q_t, k_\tau \rangle)$ has infinite-rank kernel $\exp(\langle q, k \rangle) = \sum_{m=0}^\infty \frac{1}{m!} \langle q, k \rangle^m$, constructively proving no exact fixed-dimension sufficient-state collapse exists without changing the kernel or invoking the associative streaming monoid of Prop 2.2.

### 5.3 Polar-Form Quadratic Compression and Factored Signed Cofactors

**Thm 5.2 (Minimal Linear Quotient of Boolean Quadratics via Polar Form).**
Let $f : \mathbb{F}_2^n \to \mathbb{F}_2$ be a degree-2 Boolean function $f(x) = c \oplus \langle l, x \rangle \oplus \sum_{(i,j) \in P} x_i x_j$. Its polar bilinear form
$$B_f(x, d) := f(x \oplus d) \oplus f(x) \oplus f(d) \oplus c = \langle x, B d \rangle$$
has symmetric zero-diagonal matrix $B \in \mathbb{F}_2^{n \times n}$ whose row span $V_{\text{pol}} = \operatorname{rowspan}(B)$ has even rank $2k$. Define the radical subspace $R_f = \ker(B)$ on which $f(x) \oplus c$ restricts to a linear functional $\ell_R$. Then the minimal linear observer projection $z = Q x$ determining $f(x)$ has exact dimension:
$$\dim Q = \operatorname{rank}_{\mathbb{F}_2}(B) + \mathbb{I}[\ell_R \not\equiv 0],$$
with every basis row certified by a distinguishing counterexample pair $(x, x \oplus d)$ satisfying $f(x) \neq f(x \oplus d)$.

**Prop 5.2 (Exponential-Catalogue Avoidance via Factored Signed Cofactors).**
Let $r(x) = 0$ be an admitted vanishing non-linear ANF equation on $\mathbb{F}_2^n$ (e.g., $r = 1 \oplus \bigoplus_{i=0}^{m-1} x_{2i} x_{2i+1}$, which has $2^m$ inclusion-minimal hitting sets). For a signed cube intention with disjoint one/zero masks $(A, B)$ and factored indicator $g_{A,B}(x) = \prod_{i \in A} x_i \prod_{j \in B}(1 \oplus x_j)$, expanding $g_{A,B}$ into ANF requires $2^{|B|}$ terms. Instead, direct cofactor restriction—dropping monomials intersecting $B$, stripping $A$ from remaining monomials, and XOR-cancelling—checks $r|_{A=1, B=0} = 1$ in time linear in $|r|_{\text{ANF}}$, certifying $g_{A,B} \cdot r = g_{A,B}$ (disjointness from the Ground) without exponential expansion.

---

## 6. Deep Open Conjectures and Falsification Matrix

**Conj NL1 (Deciding Representational Linearizability).**
Given a symbolic degree-$d$ Boolean map $F : \mathbb{F}_2^n \to \mathbb{F}_2^n$ whose ANF Koopman rank exceeds $r_{\max}$, deciding whether there exists a polynomial-time computable bijection $\psi : \mathbb{F}_2^n \to R$ onto a finite ring or abelian group $R$ in which $\psi \circ F \circ \psi^{-1}$ is affine or has polynomial Krylov rank is $\mathsf{NP}$-hard in $n$ (generalizing Theorem 1.4 beyond modular increment).
*Fals NL1:* Exhibit a polynomial-time algorithm that either finds a linearizing coordinate ring isomorphism $\psi$ or certifies its non-existence for arbitrary degree-2 Boolean bijections.

**Conj NL2 (Finite-Field Carleman Closure Dichotomy).**
A polynomial map $T : \mathbb{F}_p^n \to \mathbb{F}_p^n$ of degree $\ge 2$ admits an exact degree-$d$ Carleman lift ($d < p$) over $\mathbb{F}_p$ without wrapping modulo $x_i^p - x_i$ iff, after an invertible affine coordinate change $P \in \operatorname{GL}_n(\mathbb{F}_p)$, $T$ is strictly triangular (unipotent/nilpotent Jacobian structure).
*Fals NL2:* Construct a genuinely non-triangular degree-2 map over $\mathbb{F}_p^n$ ($p$ arbitrarily large) whose monomial pullbacks close within fixed degree $d < p$ independent of $p$.

**Conj NL3 (Holonomy Entrainment vs. Period Explosion in Cascades).**
For a random non-linear cascade $(a, b) \mapsto (f(a), g(\sigma(a), b))$ on $|A| = |B| = N$, as the perceived port entropy $H(\sigma(C))$ crosses a critical threshold $h_c > 0$, the holonomy map $H_C$ transitions sharply from an entrained short-cycle regime ($\lambda(H_C) = O(\log N)$) to a random-functional-graph regime ($\lambda(H_C) = \Theta(\sqrt{N})$, joint period $\Theta(p_C \sqrt{N})$).
*Fals NL3:* Prove that $\mathbb{E}[\lambda(H_C)] = O(\operatorname{polylog} N)$ uniformly for all non-constant port projections $\sigma$ regardless of port entropy.

**Conj NL4 (Tightness of Dual-Norm Pullback Cuts on Gated MLPs).**
For observer-first SiLU/SwiGLU cuts (Theorem 4.2) on high-dimensional transformer layers ($d, m \gg 1$) with approximately isotropic activations, the dual $(\ell_2, \ell_1)$ Cauchy–Hölder channel bound $B_k(x)$ overestimates true channel magnitude by $\Theta(\sqrt{d})$ unless coupled with low-rank subspace projection $U_r$ of $x$, which tightens the early-exit fraction from $o(1)$ to $\Omega(1)$ on non-adversarial margins.
*Fals NL4:* Demonstrate $\Omega(1)$ channel-skipping fractions on dense isotropic $d \ge 4096$ SwiGLU layers using raw $(\ell_2, \ell_1)$ bounds alone without subspace conditioning.

**Conj NL5 (Clifford-Hierarchy Wall for Non-Quadratic Phase Grounds).**
Adjoining any non-quadratic diagonal phase gate $D_{\text{cubic}}(y) = \omega^{c y^3}$ ($c \not\equiv 0 \pmod p$) to the metaplectic Fourier/chirp algebra $\langle F, D_a \rangle$ over $\mathbb{F}_p$ destroys exact $O(\operatorname{poly}(\log p))$-dimensional symplectic phase-space closure: the minimal linear operator algebra dimension jumps from $O(1)$ ($\operatorname{SL}(2, \mathbb{F}_p)$) to $\Omega(p)$.
*Fals NL5:* Construct a $o(p)$-dimensional exact algebraic representation closed under $\{F, D_a, D_{\text{cubic}}\}$ that evaluates $n$-step amplitudes in $O(\operatorname{poly}(\log p, \log n))$.

**Conj NL6 (Multilinear Polar-Radical Compression for Degree-$k$ Observers).**
Theorem 5.2 extends to arbitrary degree-$k$ Boolean observers $f \in \mathcal{B}_n$ via the $(k-1)$-fold polarized multilinear derivative $\Delta^{k-1}_{d_1, \dots, d_{k-1}} f(x)$: the minimal linear quotient subspace $Q_f \subseteq (\mathbb{F}_2^n)^*$ is generated by the contraction images of all $j$-th polarized derivatives ($1 \le j < k$) together with at most one radical functional per degree tier.
*Fals NL6:* Exhibit a degree-3 Boolean function whose minimal linear quotient space strictly contains a vector orthogonal to all polarized contraction subspaces and degree-tier radicals.

**Conj NL7 (Inclusive Break-Even Horizon for Non-Linear Virtual Navigation).**
For any non-linear lift $\mathcal{L}$ with construction time $T_{\text{build}}$, per-step lifted cost $c_{\text{lift}}$, independent verification cost $T_{\text{ver}}$, and direct stepping cost $c_{\text{step}}$, strict inclusive Pareto dominance ($T_{\text{total}}(\mathcal{L}, t) < t \cdot c_{\text{step}}$) holds iff the prediction horizon $t$ exceeds the exact break-even threshold:
$$t > t^*(\mathcal{L}) := \inf\!\left\{ t \in \mathbb{N} : T_{\text{build}} + T_{\text{ver}} + c_{\text{lift}}(t) < t \cdot c_{\text{step}} \right\}.$$
For logarithmic lifts ($c_{\text{lift}}(t) = \alpha \log_2 t$), $t^* = \Theta\!\big((T_{\text{build}} + T_{\text{ver}})/c_{\text{step}}\big)$; below $t^*$, direct native stepping strictly dominates under honest inclusive accounting.
*Fals NL7:* Demonstrate a verified non-linear lift achieving $T_{\text{total}}(\mathcal{L}, t) < t \cdot c_{\text{step}}$ for $t < (T_{\text{build}} + T_{\text{ver}})/c_{\text{step}}$.
