# Primal–Dual Obstruction Functoriality and the Coupling-Order Barrier

**A Standalone Formal Theory of Obstruction-Directed Quotient Navigation**

---

## §0. Categorical and Epistemic Preliminaries

**Def 0.1 (Epistemic Output Lattice $\mathcal{E}$).**  
Let $\mathcal{E} := \{\mathsf{EXACT},\ \mathsf{BOUNDED}(\varepsilon, \tau, \mathcal{K}),\ \mathsf{INDETERMINATE\_TRAP},\ \mathsf{UNKNOWN},\ \mathsf{REFUSE},\ \mathsf{FAILED}(\mathcal{K})\}$, where $\varepsilon, \tau \in \mathbb{Q}_{\ge 0}$ denote certified error enclosure and admissibility tolerance, and $\mathcal{K}$ is a finite witness or counterexample set.

**Def 0.2 (Inclusive Resource Functional $T_{\text{total}}$).**  
For any compilation, navigation, or realization route $\rho$:
$$T_{\text{total}}(\rho) := T_{\text{const}}(\rho) + T_{\text{chk,circ}}(\rho) + T_{\text{exec}}(\rho) + T_{\text{chk,res}}(\rho) + T_{\text{ser}}(\rho) + T_{\text{host}}(\rho) \in \mathbb{R}_{\ge 0}.$$
All complexity comparisons charge $T_{\text{total}}(\rho)$ in full; no preprocessing, dual discovery, or independent replay work is uncharged.

**Def 0.3 (Canonical Ground & Three-Geometry Separation).**  
A **Ground** is an 8-tuple $G := (L, \Sigma, \Delta, I, O, C, E, \nu)$ specifying description language $L$, state space $\Sigma$, transition family $\Delta \subseteq \Sigma \times A \to \mathcal{P}(\Sigma)$, invariants $I$, observation signature $O$, cost model $C$, evidence contract $E: \mathrm{Run}(G) \to \mathcal{E}$, and content-addressed identity $\nu$. Three geometries remain strictly separated:
1. **Capacity Geometry:** $\Omega_D := \{s \in \Sigma : P(s) \land I(s)\}$.
2. **Observation Geometry:** Intention-relative surjection $q: X \to Q$ on $X \subseteq \Omega_D$ with fibers $X_y := q^{-1}(y)$ and $P$-congruence $x \sim_P y \iff \forall w \in A^*,\ P(T_w x) = P(T_w y)$.
3. **Realization Geometry:** Typed operator DAG $\mathcal{R}$ binding verified transitions to authorized execution loci.

**Ax 0.1 (Orthogonality of Equivalence and Authority).**  
Mathematical equivalence $e \equiv_{\text{math}} e'$ and cryptographic source authenticity never confer receiver execution or commit authority.

---

## §1. Primal–Dual Ground Pairings and the Obstruction Cone

**Def 1.1 (Primal–Dual Pairing).**  
To each Ground $G$ associate:
- a **Primal Realization Space** $\mathcal{X}(G)$ (states, assignments, tours, bilinear decompositions, orbits, or signals),
- a **Dual Functional / Certificate Space** $\mathcal{Y}^*(G)$ (linear functionals, cut prices, cocycles, pseudo-Boolean inequalities, hitting sets, suffix tests, or residual operators), and
- a **Future-Evaluation Pairing** $\langle \cdot, \cdot \rangle_G: \mathcal{Y}^*(G) \times \mathcal{X}(G) \to \mathcal{V}$ into a typed value monoid/semiring $\mathcal{V}$.

**Def 1.2 (Dual Obstruction Cone $\mathcal{D}^*(G)$).**  
An element $\omega \in \mathcal{Y}^*(G)$ is a **certified dual obstruction** for intention $I$ on $G$ if $\omega$ carries an independently replayable proof $\pi_\omega$ establishing a necessary constraint on every valid primal realization $x \in \mathcal{X}_I(G)$ (e.g., $\langle \omega, x \rangle_G \ge d_\omega$, $\langle \omega, x \rangle_G = 0$, or $\mathrm{supp}(\omega) \cap D \neq \emptyset$). The collection of all certified obstructions forms the **dual obstruction cone** $\mathcal{D}^*(G)$ under sound combination rules (nonnegative linear combinations, disjoint packing sums, cocycle additions, or lattice meets).

**Prop 1.1 (Asymmetry of Dual Soundness).**  
Every $\omega \in \mathcal{D}^*(G)$ is sound for excluding invalid primal candidates or restricting candidate algorithm families, yet $\mathcal{D}^*(G)$ does not automatically decide global feasibility:
1. A local dual obstruction ($\omega \in \mathcal{D}^*(G)$ excluding a ball, backdoor class, or representation) proves $\mathcal{X}_{\text{restricted}} = \emptyset$, **not** $\mathcal{X}_I(G) = \emptyset$.
2. Conversely, compatibility with a proper subset $\mathcal{W}^* \subsetneq \mathcal{D}^*(G)$ (e.g., local modular zeros or pairwise fiber overlaps) does **not** imply $\mathcal{X}_I(G) \neq \emptyset$.

---

## §2. The Dual-Induced Quotient Functor $\mathcal{Q}^*$

A central architectural failure mode is treating a certified dual obstruction $\omega \in \mathcal{D}^*(G)$ solely as a **binary refusal gate** ($\omega \mapsto \mathsf{REFUSE}$ or undirected fallback to an unrelated solver), discarding the coordinate structure carried by $\omega$.

**Def 2.1 (Dual-Induced Future Equivalence $\sim_{\mathcal{W}^*}$).**  
Given a finite certified set of dual obstructions $\mathcal{W}^* = \{\omega_1, \dots, \omega_m\} \subset \mathcal{D}^*(G)$, define the **$\mathcal{W}^*$-induced future equivalence** on $\mathcal{X}(G)$:
$$x \sim_{\mathcal{W}^*} x' \iff \forall \omega \in \mathcal{W}^*,\quad \langle \omega, x \rangle_{\text{future}} = \langle \omega, x' \rangle_{\text{future}},$$
where $\langle \omega, x \rangle_{\text{future}}$ denotes the set of admissible future continuations (remaining slack classes, residual evaluations, surviving action masks, or suffix responses) of $x$ relative to $\omega$.

**Def 2.2 (The Dual-Induced Quotient Functor $\mathcal{Q}^*$).**  
Define the Ground-lifting operator:
$$\mathcal{Q}^*(G, \mathcal{W}^*) := \big(L',\ \mathcal{X}(G)/{\sim_{\mathcal{W}^*}},\ \Delta_{\mathcal{W}^*},\ I',\ O_{\mathcal{W}^*},\ C',\ E',\ \nu'\big)$$
with canonical projection $q_{\mathcal{W}^*}: \mathcal{X}(G) \to \mathcal{X}(G)/{\sim_{\mathcal{W}^*}}$, where the dual certificates $\mathcal{W}^*$ are promoted directly into the **coordinate generators** of the next Ground.

**Thm 2.1 (Monotone Quotient Refinement & Minimal Commuting Factorization).**  
Let $\mathcal{W}_0^* \subseteq \mathcal{W}_1^* \subseteq \dots \subseteq \mathcal{W}_t^* \subset \mathcal{D}^*(G)$ be an ascending chain of certified dual witnesses. Then:
1. **Strict Partition Refinement:** $\sim_{\mathcal{W}_{k+1}^*}$ refines $\sim_{\mathcal{W}_k^*}$; if $\omega_{k+1}$ separates a previously collapsed pair $(x, x')$ with $x \sim_{\mathcal{W}_k^*} x'$ and $f_I(x) \neq f_I(x')$, then the quotient rank/cardinality increases strictly toward the minimal intention-sufficient quotient.
2. **Factorization Sufficiency:** Target $f_I: \mathcal{X}(G) \to Y$ factors as $f_I = g_I \circ q_{\mathcal{W}^*}$ iff no $\mathcal{W}^*$-fiber contains a distinguishing pair $(x, x')$ with $f_I(x) \neq f_I(x')$.
3. **Linear Specialization:** Over $\mathbb{F}_p^n$ with transition $T_a(x) = A_a x + b_a$ and observer $H$, $\mathcal{Q}^*$ coincides with the future-observation row-space closure $W_F = \operatorname{span}_{\mathbb{F}_p}\{h A_w : h \in \mathrm{rows}(H),\ w \in A^*\}$, with exact succession refinement cost $d = \mathrm{rank}([B_{\text{old}}; B_{\text{new}}]) - \mathrm{rank}(B_{\text{old}})$.

**Prop 2.1 (Gate-vs.-Quotient Separation).**  
Let $\Pi_{\text{gate}}$ be a policy that uses $\mathcal{W}^*$ only to reject a candidate language $L_1$ and dispatch the unmodified source $G$ to a generic fallback $L_2$. Let $\Pi_{\mathcal{Q}^*}$ instead compile $L_2$ directly on $\mathcal{Q}^*(G, \mathcal{W}^*)$. Whenever $\mathrm{width}(\mathcal{X}/{\sim_{\mathcal{W}^*}}) \ll \mathrm{width}(\mathcal{X})$ and $T_{\text{const}}(\mathcal{Q}^*) = O(\mathrm{poly}(|\mathcal{W}^*|, L))$, $\Pi_{\mathcal{Q}^*}$ strictly dominates $\Pi_{\text{gate}}$ in $T_{\text{total}}$, because $\Pi_{\text{gate}}$ pays $T_{\text{const}}(\mathcal{W}^*)$ without transferring any coordinate reduction to $L_2$.

---

## §3. Coupling Order $\kappa(\omega)$ and the Degree-1 Dual Blindness Theorem

Why do local dual probes stall simultaneously across Boolean satisfiability, perception policy synthesis, bilinear tensor rank, cellular sheaves, and linear recurrences? All five share a single cohomological threshold.

**Def 3.1 (Obstruction Coupling Order $\kappa(\omega)$).**  
Let $\mathcal{U} = \{U_1, \dots, U_M\}$ be the atomic cover of primal coordinates, centers, fibers, tensor cuts, or modular projections accessible to a dual oracle. The **coupling order** $\kappa(\omega) \in \mathbb{N}_{\ge 1}$ of an obstruction $\omega \in \mathcal{D}^*(G)$ is the minimum integer $k$ such that $\omega$ cannot be witnessed or eliminated by any family of local certificates each supported on strictly fewer than $k$ elements of $\mathcal{U}$.

**Thm 3.1 (Degree-$(\kappa - 1)$ Dual Blindness).**  
Let $\mathcal{O}_{<\kappa}$ be any dual oracle restricted to certificates of coupling order $\le \kappa - 1$. There exist explicit finite and infinite Ground families across four distinct mathematical categories on which $\mathcal{O}_{<\kappa}$ observes **zero local obstruction or zero descent gradient**, while an order-$\kappa$ coupled dual certifies exact contraction or global infeasibility:

1. **Helly / Čech Fiber Obstruction ($\kappa = 3$ vs. $\kappa - 1 = 2$):**  
   For deterministic policy existence over perception $S: X \to Y$ with per-state valid action sets $A_{\text{ok}}(x)$, a policy exists iff $\forall y \in S(X),\ \bigcap_{x \in S^{-1}(y)} A_{\text{ok}}(x) \neq \emptyset$. On fiber action sets $\{\{0,1\}, \{1,2\}, \{0,2\}\}$, every pairwise ($\kappa = 2$) intersection is nonempty, yet the triple ($\kappa = 3$) intersection is empty. Any pairwise compatibility check is blind to the inclusion-minimal conflict core $K$.

2. **Coupled Idempotent Rank-Interval Obstruction ($\kappa = 2$ vs. $\kappa - 1 = 1$):**  
   In matrix-rank metric $d(A, B) := \mathrm{rank}(A - B)$ over any field $\mathbb{K}$, the geodesic interval $J(A, B) := \{X : d(A, X) + d(B, X) = d(A, B)\}$ is parameterized by idempotents $A + UPV$ ($B - A = UV$, $P^2 = P$). For the 5-factor motif objective:
   $$\Phi(X, Y) := \mathrm{rank}(A + X + Y) + \mathrm{rank}(B + X) + \mathrm{rank}(C + X) + \mathrm{rank}(D + Y) + \mathrm{rank}(E + Y),$$
   exact minimization reduces to $\mathrm{rank}(B+C) + \mathrm{rank}(D+E) + \min_{X \in J(B,C),\, Y \in J(D,E)} \mathrm{rank}(A + X + Y)$. There exist bilinear matrix-multiplication decompositions where **every single-direction ($\kappa = 1$) update is individually optimal**, yet a coupled ($\kappa = 2$) idempotent pair $(P_1, P_2)$ strictly reduces tensor rank.

3. **Local-to-Global Modular Hasse Obstruction ($\kappa = \infty$ in $\mathbb{Z}/m\mathbb{Z}$ vs. algebraic $\mathbb{Z}$):**  
   There exist order-$7$ integer linear recurrences $u_t \in \mathbb{Z}$ satisfying $\forall t \ge 0,\ u_t \neq 0$, yet $\forall m \ge 1,\ \exists t \ge 0,\ u_t \equiv 0 \pmod m$. Every finite modular dual ($\kappa = 1$ per modulus, or any finite CRT intersection) admits a local zero; global non-reachability is visible only in the global algebraic ring via polynomial/cyclotomic norm identities.

4. **Single-Center Residual & Consensus Blindness ($\kappa \ge 2$ in SAT):**  
   At a single observed center $a \in \{0,1\}^n$ with relative flip coordinates $z_i = x_i \oplus a_i = a_i + (1 - 2a_i)x_i$, a formula can exhibit scalar violation energy $E(a) = 1$ while lying at certified Hamming distance $d_H(x, a) \ge r + 1$ (e.g., $r = 24 \implies d_H \ge 25$) and admitting **zero** single-pivot complementary-clause contractions $(p \lor R) \land (\neg p \lor R) = R$. Local single-center radius expansion costs $O(L \cdot 3^r)$ and full-cube ball covering requires $\ge 2^{n - O(\log^2 n)}$ centers; global contraction requires coupled multi-center cancellations $\sum_j \lambda_j c_j \cdot x \ge \sum_j \lambda_j d_j$ ($\kappa = |\mathrm{supp}(\lambda)| \ge 2$) or nonlocal basis changes.

**Cor 3.1 (Necessary Condition for Non-Stalling Navigation).**  
Any universal Ground navigator operating under inclusive cost $T_{\text{total}}$ must satisfy two conditions: (i) apply $\mathcal{Q}^*(G, \mathcal{W}^*)$ rather than discarding $\mathcal{W}^*$ at a refusal gate, and (ii) dynamically escalate dual coupling order $\kappa_t \mapsto \kappa_t + 1$ whenever order-$\kappa_t$ marginals saturate with $\mathsf{UNKNOWN}$.

---

## §4. Six Unified Domain Instantiations of $\mathcal{Q}^*$

### 4.1 Priced-Cut Combinatorial Optimization
For symmetric nonnegative cost matrix $W$, upper bound $U$, and nested cut prices $\lambda_j \ge 0$ with lower bound $L = 2\sum_j \lambda_j$ and slack $B = U - L$:
- **Dual $\mathcal{W}^*$:** The cut-price vector $\lambda$ and slack budget $B$.
- **$\mathcal{Q}^*$ Lift:** Under $B < 4\min_j \lambda_j$, $\mathcal{Q}^*$ compiles the minimal future-action selector directly in $O(|\text{cuts}|)$ via suffix price guards (`FREE` vs. `SPENT` distinct iff both an earlier and a later affordable cut exist), collapsing exponential/large historical spend states to minimal future classes without enumerating historical spends. Under $B < 6\min_j \lambda_j$, classes equal the rank of remaining capacity among affordable suffix thresholds.

### 4.2 Rational Hankel & Linear-Affine Dynamical Systems
For trace-weight function $f: A^* \to \mathbb{Q}$ with Hankel matrix $H_f(u, v) = f(uv)$:
- **Dual $\mathcal{W}^*$:** Counterexample suffix words $v \in A^*$ separating distinct prefix rows of $H_f$.
- **$\mathcal{Q}^*$ Lift:** Monotone basis expansion $r_t < r_{t+1} \le \operatorname{rank}_{\mathbb{Q}}(H_f)$ terminates at the minimal weighted finite automaton realizing $f$ with certified infinite-horizon commutation.

### 4.3 Spectral Autoregression, Residual Cascades, and Multi-Observer Refraction
For $m$-channel signal $X_t \in \mathbb{R}^{m \times W}$ fitted by AR($p$) column law $\Phi$ via Toeplitz Yule-Walker $R\Phi = r$:
- **Dual $\mathcal{W}^*$:** Innovation cokernel $\varepsilon_t = y_t - \hat{y}_t$ (with Szegő floor $\sigma_{\min}^2 = \exp(\frac{1}{2\pi}\int_{-\pi}^\pi \log S(\omega)\,d\omega)$) and multi-observer spectral nulls $K_i(\omega) \approx 0$.
- **$\mathcal{Q}^*$ Lift:** Passing $\varepsilon_t \to X^{\text{next}}$ converts primal waste into the next navigable substrate until $|\rho_1(\varepsilon_t)| < \tau$; across $m$ observers, Wiener refraction $\hat{X}(\omega) = \frac{\sum_i w_i(\omega)\hat{X}_i(\omega)}{\sum_i w_i(\omega)}$ directs acquisition of a complementary kernel $K_{m+1}(\omega)$ wherever $\sum_{i=1}^m |K_i(\omega)|^2$ drops near zero.

### 4.4 Boolean Satisfiability: Joint Solution-Space & Algorithm-Space Quotients
For a 3-CNF formula $F$ over $x \in \{0,1\}^n$:
- **Dual $\mathcal{W}^*$:** Three coupled dual families:
  1. Solution-space Hamming cuts $c_j \cdot x \ge d_j$ where $c_{ji} = 1 - 2a_{ji}$ and $d_j = r_j + 1 - \sum_i a_{ji}$.
  2. Algorithm-space deletion-backdoor hitting constraints $\sum_{v \in S_k} b_v \ge 1$ derived from contradictory 2-SAT polarity-renaming paths.
  3. Local $\mathbb{F}_2$-translation stabilizer annihilators $H^\perp$ where $H = \{d : f(x) = f(x \oplus d)\}$ on bounded clause scopes.
- **$\mathcal{Q}^*$ Lift:** Rather than routing generically after a backdoor gate fails, form an invertible global change of coordinates $z = Bx$ ($B \in \mathrm{GL}_n(\mathbb{F}_2)$) seeded by rows of $H^\perp$ and the overlapping supports of $\{S_k\}$ and $\{c_j\}$, while retaining $\sum_j \lambda_j c_j \cdot x \ge \sum_j \lambda_j d_j$ ($\lambda_j \ge 0$) as global cutting planes; global UNSAT is certified immediately if $\sum_j \lambda_j d_j > \sum_i \max(0, \sum_j \lambda_j c_{ji})$.

### 4.5 Intention-Driven Perception Synthesis
For action-success map $A_{\text{ok}}: X \to \mathcal{P}(\mathcal{A})$ and bounded sensor grammar $\mathcal{G}_w$:
- **Dual $\mathcal{W}^*$:** Inclusion-minimal conflict cores $K \subseteq S^{-1}(y)$ satisfying $\bigcap_{x \in K} A_{\text{ok}}(x) = \emptyset$ while every proper subset $K' \subsetneq K$ has nonempty intersection.
- **$\mathcal{Q}^*$ Lift:** Solve directly for a minimal-cost feature $f_K \in \mathcal{G}_w$ separating $K$ into $\ge 2$ sub-fibers (algebraic/Boolean separation on $K$ rather than unguided lexicographic enumeration), adding certified $f_K$ to a compositional sensor bank $\mathcal{B}$.

### 4.6 Bilinear Tensor Rank & Nonseparable Packings
For matrix multiplication tensor $T_n = \sum_{h=1}^r a_h \otimes b_h \otimes c_h$ or polynomial packing $\sum_{j=1}^u D_j S_j(G_j A) E_j = T(A)$:
- **Dual $\mathcal{W}^*$:** Partial-flattening rank sums across left-index subsets $I$ (yielding unchanged-left capacity bound $w(b+s)^{2d} \le u(B+S)^{2d}$) and saturated single-direction rank bounds.
- **$\mathcal{Q}^*$ Lift:** Escalate from $\kappa = 1$ flips to $\kappa = 2$ coupled idempotent geodesic moves $(P_1, P_2) \in J(B,C) \times J(D,E)$ and nonseparable source-specific left maps $G_j$ that mix left indices across flattening cuts.

---

## §5. The Universal $\mathcal{Q}^*$-Lifting Fixed-Point Loop

Define the canonical obstruction-directed navigation operator $\mathcal{N}_{\mathcal{Q}^*}(G_0, I, B_{\text{budget}})$:

1. **Initialize:** $t \leftarrow 0$, $G_0 \leftarrow \text{source Ground}$, $\mathcal{W}_0^* \leftarrow \emptyset$, coupling order $\kappa \leftarrow 1$, spent work $W \leftarrow 0$.
2. **Primal Attempt:** Execute bounded realization on $G_t$ within sub-budget $\beta_t$.
   - If output $\in \{\mathsf{EXACT}, \mathsf{BOUNDED}\}$ and independent verifier confirms against $G_0$: **return** `(result, proof, W)`.
3. **Dual Extraction at Order $\kappa$:** Extract certified dual witness(es) $\Delta \mathcal{W}_t^* \subset \mathcal{D}_\kappa^*(G_t)$ and independently replay their soundness proofs against $G_0$.
   - If $\Delta \mathcal{W}_t^*$ certifies global infeasibility (e.g., $\sum \lambda_j d_j > \sum_i \max(0, \sum \lambda_j c_{ji})$ or Fredholm $D^T y = 0, y^T c \neq 0$): **return** `(\mathsf{CERT\_NO}, \Delta \mathcal{W}_t^*, W)`.
4. **Coupling-Order Escalation:** If $\Delta \mathcal{W}_t^* = \emptyset$ or produces zero quotient refinement ($\sim_{\mathcal{W}_t^* \cup \Delta \mathcal{W}_t^*} = \sim_{\mathcal{W}_t^*}$), increment $\kappa \leftarrow \kappa + 1$. If $\kappa > \kappa_{\max}$ or $W \ge B_{\text{budget}}$, **return** `(\mathsf{UNKNOWN}, \mathcal{W}_t^*, \kappa, W)`.
5. **Quotient Lift ($\mathcal{Q}^*$):** Set $\mathcal{W}_{t+1}^* \leftarrow \mathcal{W}_t^* \sqcup \Delta \mathcal{W}_t^*$ (idempotent content-hash union), compile $G_{t+1} \leftarrow \mathcal{Q}^*(G_t, \mathcal{W}_{t+1}^*)$, charge $W \leftarrow W + T_{\text{total}}(\text{step } t)$, set $t \leftarrow t + 1$, and repeat from Step 2.

---

## §6. Unified Conjecture Compendium and Falsification Matrix

**Conj 1 (Dual-Induced Quotient Dominance).**  
For any Ground family $\mathcal{F}$ whose dual obstruction cone $\mathcal{D}^*(G)$ is finitely generated by witnesses of coupling order $\le \kappa$ with $T_{\text{const}}(\mathcal{Q}^*) = O(\mathrm{poly}(|\mathcal{W}^*|, L))$, the lifted navigator $\mathcal{N}_{\mathcal{Q}^*}$ strictly dominates any binary-gate routing policy $\Pi_{\text{gate}}$ in inclusive cost $T_{\text{total}}$ on independently held-out instances of $\mathcal{F}$.  
**Fals 1:** Exhibition of a bounded-$\kappa$ Ground family where $\mathcal{Q}^*(G, \mathcal{W}^*)$ preserves the same exponential state-space width as unguided fallback routing after charging $T_{\text{const}}(\mathcal{Q}^*)$.

**Conj 2 (Strict Coupling-Order Hierarchy).**  
Across Boolean SAT, perception policy synthesis, bilinear tensor rank, and integer linear recurrences, there exists an infinite explicit hierarchy of instances indexed by minimal obstruction coupling order $\kappa \ge 1$ such that every order-$(\kappa - 1)$ dual oracle observes zero local gradient or zero local contraction, while an order-$\kappa$ coupled dual oracle certifies contraction or global infeasibility in $O(n^{c\kappa})$ inclusive work.  
**Fals 2:** Proof that in one of these domains, every order-$\kappa$ obstruction ($\kappa \ge 3$) reduces via a polynomial-time coordinate bijection to order-$1$ marginal duals without exponential basis blowup.

**Conj 3 (Polynomial Coupled-Idempotent Rank Minimization).**  
Over $\mathbb{F}_2$ (and general fields $\mathbb{K}$), minimizing $\mathrm{rank}(A + U_1 P_1 V_1 + U_2 P_2 V_2)$ over idempotents $P_1^2 = P_1, P_2^2 = P_2$ of rank $\le r$ admits an exact algebraic/matroid-intersection algorithm running in $O(\mathrm{poly}(r, n))$ rather than $J(r_1) \cdot J(r_2)$ product enumeration ($J(r) = \sum_{k=0}^r \binom{r}{k}_2 2^{k(r-k)}$).  
**Fals 3:** Proof that coupled 2-idempotent rank minimization over $\mathbb{F}_2$ is $\mathsf{NP}$-hard in $r$.

**Conj 4 (Joint Cut-Stabilizer Basis Contraction on Dense CNF).**  
For dense unplanted CNF instances exhibiting zero order-$1$ consensus contractions and large deletion-backdoor lower bounds, applying $\mathcal{Q}^*$ with joint multi-center pseudo-Boolean cuts ($\kappa \ge 2$) and local $\mathbb{F}_2$-stabilizer annihilators $H^\perp$ achieves a non-trivial free-dimension contraction $\Delta n_{\text{free}} = \Omega(\log n)$ within polynomial inclusive work $T_{\text{total}}$.  
**Fals 4:** Proof that on dense near-threshold 3-CNF, every nonnegative combination of $\mathrm{poly}(n)$ local-ball cuts plus bounded-scope ($\le 8$) stabilizer quotients retains $\Omega(n)$ linear slack and zero fixed coordinates.

**Conj 5 (Residual-Directed Complementary Kernel Synthesis).**  
For a hidden stationary-plus-oscillatory source observed through $m$ LTI kernels $\{K_i(\omega)\}$, choosing observer $m + 1$ by maximizing complementary spectral support on the innovation cokernel $\varepsilon_t$ strictly reduces multi-observer Wiener recovery $\mathrm{RMSE}(\hat{s}_{\text{multi}}, s)$ toward the Szegő floor $\sigma_{\min}^2$ at a strictly faster rate than uniform-bandwidth sensor expansion, and detects ergodic pole-basin shifts earlier than scalar CUSUM at matched false-alarm rate.  
**Fals 5:** Exhibition of a complementary-kernel regime where cross-observer phase skew or finite-window AR estimation variance eliminates the RMSE and detection-delay gains over single-observer scalar alarms.

### Summary Falsification Matrix

| ID | Core Formal Claim | Coupling Order $\kappa$ | Exact Falsifier |
|---|---|---|---|
| **Conj 1** | $\mathcal{N}_{\mathcal{Q}^*}$ strictly beats binary-gate routing $\Pi_{\text{gate}}$ under $T_{\text{total}}$ | Fixed $\kappa$ | Bounded-$\kappa$ family where $\mathcal{Q}^*$ retains exponential width |
| **Conj 2** | Strict hierarchy: order-$(\kappa - 1)$ duals blind; order-$\kappa$ succeeds in $O(n^{c\kappa})$ | Arbitrary $\kappa \ge 1$ | Polytime coordinate collapse of $\kappa \ge 3$ to $\kappa = 1$ without blowup |
| **Conj 3** | Exact $\mathrm{poly}(r, n)$ minimization of $\mathrm{rank}(A + U_1 P_1 V_1 + U_2 P_2 V_2)$ | $\kappa = 2$ | Proof coupled 2-idempotent rank minimization over $\mathbb{F}_2$ is $\mathsf{NP}$-hard |
| **Conj 4** | Joint cuts + $H^\perp$ basis achieves $\Delta n_{\text{free}} = \Omega(\log n)$ on dense CNF | $\kappa \ge 2$ | $\Omega(n)$ slack and $0$ fixed variables across all $\lambda \ge 0$ + scope-$\le 8$ $H^\perp$ |
| **Conj 5** | Residual-directed complementary $K_{m+1}(\omega)$ beats uniform expansion & CUSUM | $\kappa = m + 1$ | Phase skew or AR variance eliminates RMSE / basin-shift lead time |
