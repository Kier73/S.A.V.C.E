# Complexity Navigation

---

## §0. Complexity Models, Resource Contracts, and the Four-Constraint Taxonomy

**Def 0.1 .**  
For input $x$ of encoded length $L = |x|$ (laboratory CNF proxy $L := 1 + n + \sum_{C \in F}(1 + |C|)$), define the localized Ground $G(x) := (S, T, O, I, E)$. Six complexity regimes are strictly separated:
1. **$\mathsf{P}$:** Uniform deterministic algorithm deciding $x \in \mathcal{L}$ in total bit work $\le C L^d$ on all positive and negative inputs, charging language selection, construction, navigation, verification, and reconstruction.
2. **$\mathsf{NP}$:** Witness fiber $W(x) := \{w \in \{0,1\}^{\mathrm{poly}(L)} : V(x, w) = 1\}$; intention is constructive witness $w \in W(x)$ or certified $W(x) = \emptyset$.
3. **$\mathsf{coNP}$:** Three-valued discipline $\{\mathsf{CERT\_YES}, \mathsf{CERT\_NO}, \mathsf{UNKNOWN}\}$; failed search never implies $W(x) = \emptyset$.
4. **$\mathsf{VP}$:** Formal polynomial family $\{f_n\}$ of $\mathrm{poly}(n)$ variables, degree, and arithmetic circuit size over field $\mathbb{K}$ (nonuniform per $n$; bit-extraction is not a free field op).
5. **$\mathsf{VNP}$:** Formal polynomial witness sum $f_n(X) = \sum_{e \in \{0,1\}^{r(n)}} g_n(X, e)$ with $g_n \in \mathsf{VP}$ (formal identity, distinct from finite-point evaluation, e.g., $X^q - X \equiv 0$ on $\mathbb{F}_q$ yet $\neq 0 \in \mathbb{F}_q[X]$).
6. **$\overline{\mathsf{VP}}$ (Border VP):** Coefficientwise formal degeneration over $\mathbb{K}((\epsilon))$ (finite numerical agreement is not degeneration).

**Ax 0.1 (Four-Way Constraint Separation — `DISCOVERY_DOCTRINE.md` / `ARBITRARY_BOUNDARY_AUDIT.md`).**  
Every constraint encountered during navigation partitions into four non-conflatable classes:
$$\mathcal{K}_{\text{math}} \;\sqcup\; \mathcal{K}_{\text{repr}} \;\sqcup\; \mathcal{K}_{\text{alloc}} \;\sqcup\; \mathcal{K}_{\text{ops}}$$
- $\mathcal{K}_{\text{math}}$: Mathematical invariants (exact polynomial identity, source equivalence, uniform worst-case bound).
- $\mathcal{K}_{\text{repr}}$: Representation-dependent obstructions (ROBDD width, bounded-width CNF projection, local Horn backdoor, tabular separator size).
- $\mathcal{K}_{\text{alloc}}$: Experimental allocations (node caps, $3\text{M}$ diagnostic meter, `n <= 4096`, `MAX_PARTS = 128`, `SFI` free-dim cap $20$, `MMG` restart cadence $2500$). Never promote $\mathcal{K}_{\text{alloc}}$ to an impossibility theorem.
- $\mathcal{K}_{\text{ops}}$: Observer/operational rules (independent replay, provenance, bit-cost metering).

**Def 0.2 (Typed Refusal-as-Generator — `DISCOVERY_DOCTRINE.md`).**  
Every failed navigation attempt emits a typed 5-tuple:
$$\mathcal{R}_{\text{fail}} := (I_{\text{exact}},\ \omega_{\text{obs}},\ \mathcal{S}_{\min},\ \tau_{\text{cand}},\ \mathcal{V}_{\text{retire}})$$
recording exact intention, observed obstruction, minimal failing structure, candidate language/coordinate transform, and retirement verification condition.

**Prop 0.1 (Representational Obstruction $\not\implies$ Navigation Obstruction — `CLT-006`).**  
On the $n$-bit coupled triangular map $(l, h) \mapsto (L_h(l), R(h))$ ($4$ low bits, $n-4$ high bits, $R$ rotation by $3$), degree-$4$ pullback closure halts at rank $77$ (`CLT-005`) and ordered BDD powering exhausts the $150{,}000$-node cap at $n \in \{14, 20\}$ (`CLT-006`), yet $R^P = \mathrm{id}$ for $P = (n-4)/\gcd(n-4, 3)$ guarantees orbit return in $\le 16P$ steps ($32, 160, 256$ for $n=10, 14, 20$), certifying direct source-cycle navigation.

---

## §1. The 39-Entry Complexity Obstruction Atlas 

Let $\mathcal{A}_{39} = \mathcal{A}_A \sqcup \mathcal{A}_N \sqcup \mathcal{A}_C$ be the live obstruction register targeting unrestricted uniform $\mathsf{P} = \mathsf{NP}$:

### 1.1 Atlas A — Representation & Structural Translation (`A01`–`A18`)
- **Clause/Circuit Closure (`A01`–`A03`, `A14`–`A15`):** Variable elimination with $(p, q)$ polarities generates $pq$ resolvents and width $w_1 + w_2 - 2$ (`A01`); bounded clause width is not closed under exact existential projection (`A02`, `SG-031` finite miters); factored DAGs accumulate $\sim 10^6$ dead/equivalent nodes (`A03`); small circuit for $F$ does not bound existential witness selector (`A14`); exact polynomial indicator expansion explodes in monomial count (`A15`).
- **Ordered/Separator/Algebraic Width (`A04`–`A07`, `A10`):** Every variable order of an even $k \times k$ grid forces $\ge 2^{\lceil k/160 \rceil}$ distinct middle-cut ROBDD residuals (`A04`, `SG-032`, superpolynomial in $n = k^2$); explicit separator tables scale as $2^k$ (`A05`, `SG-022/023` width-12 refusal); min-fill ordering exhausts $3\text{M}$ ops before node allocation on 96-var sources (`A06`); local affine closure leaves nonlinear coupling (`A07`); exact counting/cube covers may be exponential even when decision is easy (`A10`, `SG-025/026`).
- **Sections, Dependencies, Matchings & Relaxations (`A08`–`A09`, `A11`–`A13`):** Partial/multi-valued relations lack total functional charts (`A08`, `SG-027`); two-copy miter dependency discovery $F(x) \land F(y) \land (x_i \neq y_i)$ dominates cost (`A09`, `SG-028`); Hall matching recognition misses dense random formulas (`A11`, `SG-033`); frozen complements remove all models (`A12`, `SG-034`); real relaxations lose $x_i^2 - x_i = 0$ integrality (`A13`).
- **Dual Solution-Space & Algorithm-Space Constraints (`A16`–`A18`):**
  - `A16` (`SG-035`): Solution-space Hamming-ball cut $\sum_i (1 - 2a_i)x_i \ge r + 1 - \sum_i a_i$.
  - `A17` (`SG-036`): Algorithm-space deletion-backdoor hitting constraint $\sum_{v \in S} b_v \ge 1$ over 2-SAT polarity-renaming contradictions.
  - `A18` (`SG-036`): Pointwise consensus contraction $(p \lor R) \land (\neg p \lor R) = R$ finds $0$ contractions on all four dense `SG-035` residuals.

### 1.2 Atlas N — Navigation & Proof Formation (`N01`–`N14`)
- **Potential/Metric Failure (`N01`–`N03`):** Scalar violation count $E(a) = 1$ can lie at certified Hamming distance $d_H \ge 25$ from all models (`N01`, `SG-035` `192/0`); adaptive positive weights ($E \le 250m$) lack strict descent (`N02`); repair pilots waste $750\text{k}$ on small UNSAT (`N03`).
- **Local Closure & Covering Lower Bounds (`N04`–`N06`):** Watched propagation reduces per-conflict work, not conflict count (`N04`); bounded flip closure costs $O(L \cdot 3^r)$ (`N05`); covering $\{0,1\}^n$ by $O(\log n)$-radius balls requires $\ge 2^n / \sum_{i \le r} \binom{n}{i} = 2^{n - O(\log^2 n)}$ centers (`N06`).
- **Verification, Portfolio, Memory & Thawing (`N07`–`N14`):** Planted vs. unplanted gap (`N07`); fixed portfolio fractions (`N08`); proof replay bottlenecks (`N09`: indexed $1{,}848{,}333$ vs. watched $167{,}376$ on `source9`; `N10`: demand slicing $2{,}059{,}199$ when $318/332$ rows needed); proof-size existence $\not\implies$ proof discovery (`N11`: $\mathsf{NP} = \mathsf{coNP} \not\implies \mathsf{P} = \mathsf{NP}$); finite miter absence $\not\implies$ universal closure (`N12`); stale structural memory (`N13`, `SG-029/030`); assumption-core thawing releasing $165/171$ (192-var) and $212/230$ (384-var) coordinates yet returning `UNKNOWN` (`N14`).

### 1.3 Atlas C — Computational Model & Universal Obligations (`C01`–`C07`)
- `C01`: Abstract operation meters omit full bit complexity (BigInt, hashing, sorting, allocation).
- `C02`: Binary-encoded $n$ vs. active variables; $3\text{M}$ laboratory ceilings are not asymptotic lower bounds.
- `C03`: Per-source language existence $\not\implies$ uniform polytime language selector.
- `C04`: Finite union of tractable domains returning `UNKNOWN` on residuals is not a total SAT decider.
- `C05`–`C07`: Parallel span $\neq$ sequential work (`C05`); nonuniform advice $\neq$ uniform worst-case (`C06`); $\mathsf{P}/\mathsf{NP}$, $\mathsf{VP}/\mathsf{VNP}$, $\overline{\mathsf{VP}}$, and $\#\mathsf{P}$ do not automatically transfer (`C07`).

---

## §2. Classical SAT/$\#\text{SAT}$ Navigation: Flip Algebra, Algorithm Formation, and Parity Quotients

**Thm 2.1 (Source-Relative Flip Algebra & Multi-Center Refutation — `SG-035`).**  
At center $a \in \{0,1\}^n$, set $z_i := x_i \oplus a_i = a_i + (1 - 2a_i)x_i$. Every clause $C$ translates to $(\bigwedge_{i \in N(C)} z_i) \implies (\bigvee_{i \in P(C)} z_i)$ with Boolean violation indicator $\prod_{i \in N(C)} z_i \prod_{i \in P(C)} (1 - z_i)$.
1. Any disjoint positive-support packing $\mathcal{P}_{\text{disj}}$ of currently violated clauses with $|\mathcal{P}_{\text{disj}}| > r - |S|$ closes branch $S$ within radius $r$.
2. Uncapped tree size $\le \sum_{j=0}^r 3^j = O(3^r)$, producer bound $O(L \cdot 3^r)$ ($O(L^2)$ at $r = \lfloor \log_3 L \rfloor$).
3. An admitted $\mathsf{EXCLUDED}(a, r)$ receipt proves globally $\forall x \models F$:
   $$d_H(x, a) \ge r + 1 \iff \sum_{i=1}^n (1 - 2a_i)x_i \ge r + 1 - \sum_{i=1}^n a_i.$$
4. Nonnegative combinations $\lambda_j \ge 0$ of cuts $c_j \cdot x \ge d_j$ certify global UNSAT iff $\sum_j \lambda_j d_j > \sum_{i=1}^n \max(0, \sum_j \lambda_j c_{ji})$.

**Thm 2.2 (Algorithm-Space Backdoor Obstruction & Consensus Erasure — `SG-036` / `SG-037`).**  
Let $r_v \in \{0,1\}$ denote coordinate complementation ($x_v = y_v \oplus r_v$). Renamable-Horn admissibility reduces to a 2-SAT implication graph ($O(L)$ edges) where opposite-polarity SCC paths $r_v=0 \to r_v=1 \to r_v=0$ with variable support $S$ force every deletion backdoor $D$ ($b_v := [v \in D]$) to satisfy:
$$\sum_{v \in S} b_v \ge 1.$$
Pairwise variable-disjoint supports $S_1, \dots, S_p$ certify $|D| \ge p$ in $O((p+1)L)$ work; conditional on $|D| \le k = \lfloor \log_2 L \rfloor$, Horn-fiber compilation runs in $O((k + 1 + 2^k)L) = O(L^2)$. Pointwise consensus contraction $(p \lor R) \land (\neg p \lor R) = R$ erases syntactic backdoors on concealed $k$-gadget controls through $k = 512$ ($n = 1{,}025$, $1{,}536$ contractions).

**Obs 2.1 (Dense Residual Benchmark Table — `SG-035` / `SG-036` / `SG-037`).**

| Retained Source | Min Violations at Center | Certified $d_H$ Lower (`SG-035`) | Full Backdoor Lower (`SG-036`) | Consensus Contractions | `SG-037` Routed Work (3M Cap) | Global Status |
|---|---:|---:|---:|---:|---:|---|
| `192/0` | $1$ | $\ge 25$ | $\ge 27$ (gate $>11$) | $0$ | $2{,}993{,}072$ | `UNKNOWN` |
| `192/1` | $2$ | $\ge 21$ | $\ge 27$ (gate $>11$) | $0$ | $2{,}993{,}080$ | `UNKNOWN` |
| `384/0` | $11$ | $\ge 29$ | $\ge 48$ (gate $>12$) | $0$ | $2{,}986{,}147$ | `UNKNOWN` |
| `384/1` | $17$ | $\ge 33$ | $\ge 48$ (gate $>12$) | $0$ | $2{,}986{,}152$ | `UNKNOWN` |

**Thm 2.3 ($\mathbb{F}_2$ Translation Stabilizer Quotient — `DGN-025`).**  
For each local clause group $f$ (scope $\le 8$), its translation stabilizer $H = \{d \in \mathbb{F}_2^n : \forall x,\ f(x) = f(x \oplus d)\}$ is an $\mathbb{F}_2$-subspace. Any basis $L$ of $H^\perp$ yields unique quotient $g$ with $f(x) = g(Lx)$ ($\ker L = H$). Completing frequently occurring rows of $L$ into an invertible global basis $B \in \mathrm{GL}_n(\mathbb{F}_2)$ gives bijection $z = Bx$ preserving exact $\#\mathrm{SAT}$ counts even when $g$ remains nonlinear.

**Prop 2.2 (Separator Multiplicity, Hierarchical Contraction, and Implication Lifecycle — `SG-022`..`025`, `SGL-001`).**  
1. `SG-022` discovers multi-variable separators ($2{,}051$ vars $\to 256$ private $8$-var components; $181$-digit exact $\#\text{SAT}$ on $773$ vars).
2. `SG-023/024` localize hierarchical updates ($2{,}047$-var tree update: $2{,}096 \to 50$ ops; guarded $97$-var UNSAT reuse: $1{,}248{,}235 \to 8{,}523$ ops).
3. `SGL-001` admits independently replayed UNSAT implications $F \land a \land \neg b \vdash \bot \implies (a \to b, \neg b \to \neg a)$ into a transitive graph ($484/572$ unseen implications composed; cold $423.3\text{M} \to$ learned $38.1\text{M}$ vs. direct single-resolution $47.0\text{M}$).

**Conj N1 (Nonlocal Obstruction-Directed Basis Synthesis — `SG-035` / `SG-037` / `DGN-025`).**  
On the four dense retained `SG-034/035` residuals (`192/0, 192/1, 384/0, 384/1`), replacing undirected `SG-037` portfolio routing with a joint constraint system combining $m = O(n)$ multi-center `SG-035` pseudo-Boolean cuts, `DGN-025` stabilizer-quotient coordinates, and `SG-036` obstruction-support variable-elimination rewrites yields either a certified model, an algebraic refutation, or a strict contraction in residual free dimension ($\Delta n_{\text{free}} \ge \Omega(\log n)$) within the $3\text{M}$ inclusive envelope.  
**Fals N1:** Proof or exhaustive campaign showing every $O(n)$-center cut + local-scope ($\le 8$) stabilizer combination leaves zero fixed variables and $\Omega(n)$ linear-combination slack on all four targets.

---

## §3. Spectral Grounds and the Algebraic $\mathsf{VP}$ vs. $\mathsf{VNP}$ Frontier (`SG-001`–`SG-010`, `CP-001`)

**Thm 3.1 (Hilbert Contraction, Exact Distortion, and Cut-Cone Obstructions — `SG-001`–`SG-004`).**  
Over $M_n = \mathrm{Mat}_n(\mathbb{F}_2)$ with $d^*(A, B) = \sqrt{\mathrm{rank}(A - B)}$:
1. $E_n(f) \le 2(1 - 2^{-n}) E_1(f)$ for all Hilbert maps $f: M_n \to \mathcal{H}$, with exact bi-Lipschitz distortion $c_{\mathcal{H}}(M_n, d^*) = \sqrt{n / [2(1 - 2^{-n})]}$ (`SG-001`).
2. Cut-price sums fail the quadrilateral inequality and geometric-mean flattening ranks fail subadditivity ($q + 1 > 2\sqrt{q}$).
3. $d^*$ admits an exact CAT(0) Euclidean building realization (`SG-003`), proving CAT(0) geometry alone does not exclude the rank-saturation price in the pinned `Alternative.lean` (`thm_alt_rank_price`) branch of Anthropic's `vp-vnp` formalization.

**Def 3.1 (Eight-Party Graph-Tensor Restriction Target — `SG-005`–`SG-010`, `RESEARCH_OBLIGATIONS.md`).**  
Let $X := K_{4,4}(2)$ and $Y := (K_4 \sqcup K_4)(2)$ with spectral threshold $\gamma := L_Y / L_X \approx 1.010332154$.
- **Known Design Constraints:** Equal-power local linear restriction $X^a \to Y^a$ is obstructed over all fields (`SG-005`); sparse translation budgets (`SG-006`); sharp complex stabilizer routing rate (`SG-007`); Choi nullity lower bound for arbitrary complex maps (`SG-008`).
- **Whole-Tensor Identity Check (`SG-010`, `CP-001`):** Gram residual modulo prime $p = 65521$ certifies rejection over $\mathbb{R}$ and $\mathbb{C}$ without materializing all $16{,}777{,}216$ output coefficients (8-party dense full-local-rank $a=b=1$ rejected by residual $7631 \bmod 65521$).

**Conj N2 (Unequal-Power Eight-Party Graph-Tensor Realization — `RESEARCH_OBLIGATIONS.md` §2).**  
There exist integers $(a, b)$ with $a/b < \gamma \approx 1.010332154$ (e.g., $a = 98, b = 97$) and exact factored local maps realizing $X^a \to Y^b$ with nonzero full-output proportionality verified by `SG-010` Gram norm/overlap, thereby excluding the rank-saturation price and selecting the contracting branch of the pinned `vp-vnp` proof.  
**Fals N2:** Derivation of an asymptotic unequal-power restriction lower bound $a/b \ge \gamma$ over $\mathbb{C}$ extending `SG-005`/`SG-008` from equal powers and stabilizer maps to arbitrary complex local linear maps.

**Conj N3 (Symbolic Permanent Compilation vs. Fixed-Rank Specialization — `CP-001` §4).**  
While `CP-001` evaluates numerical permanents of tridiagonal ($256 \times 256$, width $2$) and rank-$\le 2$ ($256 \times 256$) matrices in polynomial time, no uniform polynomial-size arithmetic circuit family over odd-characteristic $\mathbb{K}$ compiles the generic $n^2$-variable permanent $\mathrm{perm}(X) = \sum_{\sigma \in S_n} \prod_i X_{\sigma(i), i}$ via finite-width group-algebra frontiers without incurring exponential frontier width $\Omega(2^n)$ or collapsing $\mathsf{VNP} = \mathsf{VP}$.  
**Fals N3:** An explicit uniform polynomial-size arithmetic circuit family computing formal $\mathrm{perm}(X)$ over $\mathbb{Q}$ (or a valid countermodel to a lemma in pinned `vp-vnp`).

---

## §4. Matrix Multiplication Grounds, Polynomial Packings, and Rank-Interval Fields

**Thm 4.1 (Structural Coverage & Bilinear Rank Gates — `MMG-001` / `MMG-038`).**  
For $\langle n, n, n \rangle$ matrix multiplication tensor $T_n = \sum_{h=1}^r a_h \otimes b_h \otimes c_h$:
1. Restricting inputs to row $i$ and column $k$ yields $I_n$, forcing $\ge n$ active terms per output $(i, k)$ and total incidence $\ge n^3$. Any strict $\omega < 9/4$ witness ($r^4 < n^9$) requires average incidence $> n^{3/4}$ per term (at $n=64$: $r \le 11{,}585$, incidence $\ge 262{,}144$).
2. Alder–Strassen ($r \ge 2n^2 - 1$) and Bläser ($r \ge \lceil \frac{5}{2}n^2 - 3n \rceil$) exclude all square sizes $n \in [2, 33]$ against $r^4 < n^9$; minimal unexcluded shapes are $n = 34$ ($L = 2788 < 2791$) and $(3, 4, 4)$ ($L = 18$, target $18$).
3. Flip move $abc + ade = a(b+d)c + ad(e+c)$ and plus move $abc + def = a(b+e)c + ae(c+f) + (a+d)ef$ locate exact $\mathbb{F}_2$ ranks $7$ ($n=2$), $23$ ($n=3$, after $95{,}070$ proposals), and $49$ ($n=4$).

**Thm 4.2 (Unchanged-Left Balanced Packing Capacity & 2-for-1 Obstruction — `PACK-006`).**  
For $F = \mathrm{Full}(a, b)$, $M = F^{23}$, $s = a + b - 1$, $B = b + t$, $S = s + t$, $n = 2d$ copied left factors, $u$ sources, and $w$ targets (arbitrary linear/Laurent right encoder $E$ and output decoder $D$):
1. Summing partial flattening ranks over all $2^{2d}$ left-index subsets $I$ proves over every field:
   $$w (b + s)^{2d} \le u (B + S)^{2d} \implies \frac{w}{u} \le \left(1 + \frac{2t}{a + 2b - 1}\right)^{2d}.$$
2. At $a = b' = \rho b + O(1)$, the limiting compression statistic obeys $\Gamma = \frac{\log(w/u)}{d \log \rho} \le \frac{2\log(3\rho/(\rho+2))}{\log\rho} + o(1) \le \frac{4}{3} + o(1)$, barring exponent improvement via increased same-left target count.
3. **Exact 2-for-1 Obstruction ($a=b=2, t=1, d=1$):** Left conciseness forces any $4 \times 4$ left map $G$ invertible; choosing $A$ so $GA$ is decomposable gives source slice rank $9$ (odd) vs. two-target direct-sum rank even—contradiction over all fields.

**Thm 4.3 (Exact Rank-Interval Geodesic & Coupled Motif Theorems — `HONEY-LANG v0.7`).**  
Let $d(A, B) := \mathrm{rank}(A - B)$ and geodesic interval $J(A, B) := \{X : d(A, X) + d(B, X) = d(A, B)\}$. Over any field $\mathbb{K}$:
1. **Interval Geodesic Law:** $\forall Y,\ \min_X [d(A, X) + d(B, X) + d(X, Y)] = d(A, B) + \min_{X \in J(A, B)} d(X, Y)$.
2. **Idempotent Parameterization:** If $B - A = UV$ has full rank $r$, then $J(A, B) = \{A + UPV : P \in \mathbb{K}^{r \times r},\ P^2 = P\}$. Over $\mathbb{F}_2$, $|J(A, B)| = J(r) := \sum_{k=0}^r \binom{r}{k}_2 2^{k(r-k)}$ ($1, 2, 8, 58, 802, 20834$ for $r = 0..5$).
3. **Coupled 5-Factor Motif:** $\min_{X, Y}[\mathrm{rank}(A+X+Y) + \mathrm{rank}(B+X) + \mathrm{rank}(C+X) + \mathrm{rank}(D+Y) + \mathrm{rank}(E+Y)] = \mathrm{rank}(B+C) + \mathrm{rank}(D+E) + \min_{X \in J(B,C),\, Y \in J(D,E)} \mathrm{rank}(A+X+Y)$. Empirically (`018`/`019`), $9/14$ verified MM compressions ($8 \to 7$, $18 \to 17$, $27 \to 26$) are **strictly coupled-only** (all single-direction updates individually optimal).

**Conj N4 (Nonseparable Joint Left-Map Packing Escape — `PACK-006`).**  
Replacing copied left inputs with source-specific nonseparable left maps $G_j$ in $\sum_{j=1}^u D_j S_j(G_j A) E_j = T(A)$ (for $u \ge 2$ or nonsaturated dimensions escaping the exact 2-for-1 rank-parity obstruction; motivated by $\mathrm{GL}(4, 2)$ raising partial-flattening rank sum from $49$ to $72$) breaks the unchanged-left capacity bound $\Gamma \le 4/3$ and yields a certified asymptotic packing compression exceeding Pass's unchanged-left limit after charging all extra products.  
**Fals N4:** Proof that joint nonseparable left maps $G_j$ preserve an invariant upper bound $\Gamma \le 4/3$ on the cube-recursion exponent across all $u \ge 2$.

**Conj N5 (Compositional Rank-Interval Field Algebra — `HONEY-LANG v0.7`).**  
For coupled rank-interval sums $\min_{X \in J(B,C),\, Y \in J(D,E)} \mathrm{rank}(A + X + Y)$, there exists an exact algebraic/matroid-intersection representation of the projection sum $U_1 P_1 V_1 + U_2 P_2 V_2$ computing the minimum in $O(\mathrm{poly}(r, n))$ instead of $J(p) \cdot J(q)$ product enumeration, enabling certified coupled macro-compressions on $n \ge 4$ matrix multiplication tensors.  
**Fals N5:** Proof that minimizing $\mathrm{rank}(A + U_1 P_1 V_1 + U_2 P_2 V_2)$ over idempotents $P_1^2 = P_1, P_2^2 = P_2$ over $\mathbb{F}_2$ is $\mathsf{NP}$-hard in $r = \max(p, q)$.

---

## §5. Exact TSP Grounds: Priced Cuts, Symbolic Future Selectors, and Moving Agents (`TSP-001`–`TSP-007`)

**Thm 5.1 (Priced Nested-Cut Component Envelope — `TSP-002` / `TSP-003` / `TSP-006`).**  
For symmetric nonnegative cost matrix $W$ (no metricity assumed), feasible tour upper bound $U$, and nonnegative nested cut prices $\{\lambda_j\}$ certifying lower bound $L = 2\sum_j \lambda_j$ with slack $B := U - L \ge 0$:
1. If $B < 2\min_j \lambda_j$, every competitive tour crosses every nested cut exactly twice (`TSP-002`: 16-city paired source $3{,}972{,}437 \to 2{,}422$ ops, opt $70{,}585$).
2. If $B < 4\min_j \lambda_j$, at most **one** prefix has two path components ($4$ crossings); all others have $2$ crossings (`TSP-003`: 128-city refusal solved to global opt $630{,}491$ in $1{,}236$ peak states; 8-city global $236 < 238$).
3. If $B < 6\min_j \lambda_j$, at most **two** extra components occur across all cuts (two $4$-crossing prefixes or one $6$-crossing prefix; `TSP-006`: 8-city opt $100 < 110$, 16-city snapshot repair $491{,}695 \to 144{,}254$ ops).

**Thm 5.2 (Symbolic Future-Selector Minimality — `TSP-004` / `TSP-005` / `TSP-006`).**  
Two cumulative budget states at cut $i$ are future-equivalent iff they admit identical remaining component-count sequences. Under $B < 4\min \lambda$, the minimal future-action selector quotient is constructed directly in $O(|\text{cuts}|)$ time from suffix price guards (`FREE` vs. `SPENT` distinct iff an earlier affordable cut exists and a later affordable cut remains), collapsing $2{,}027$ raw historical spend states to $126$ exact future classes via $63$ price guards on the 128-city benchmark without historical spend enumeration. Under $B < 6\min\lambda$, classes equal the rank of remaining capacity among affordable suffix thresholds.

**Def 5.1 (Revision-Bound Moving-Agent Completion Ground — `TSP-007`).**  
An agent commits travelled prefix $\pi_{\text{past}}$ and maintains an exact completion DAG over `(curr_city, remaining_set)`. Ordered cost deltas trigger dependency-local repair strictly within the affected future cone; stale-revision plans are refused. On the 12-city disruptive schedule: causal adaptive $= 776$, frozen initial $= 3{,}628$, full foresight $= 372$ (negative reactive-adversary control: adaptive $781$ vs. frozen $511$).

**Conj N6 (Prefix-Conditioned Priced-Cut Completion Scalability — `TSP-007` Frontier).**  
Conditioning `TSP-006`'s symbolic suffix-threshold layered path processor on `TSP-007`'s committed travelled prefix $\pi_{\text{past}}$ extends exact revision-bound moving-agent completion beyond the $n \le 16$ Held–Karp table cap to $n \ge 128$ cities on bounded-slack cut-priced graphs, with per-revision repair cost $O(|\text{affected layers}| \cdot W_{\text{frontier}})$ under independent replay.  
**Fals N6:** Demonstration that single-edge cost revisions invalidate the nested cut-price dual certificate globally on $\Omega(n)$ layers, forcing full dual recomputation on every step.

---

## §6. Recurrence Zero Reachability (Skolem) and Polynomial Flow Grounds (`SG-013`–`SG-018`, `PFG-002`)

**Thm 6.1 (Skolem All-Modulus Obstruction & Spectral Projectors — `SG-014`–`SG-018`).**  
1. `SG-014` exhibits an explicit order-7 integer linear recurrence $u_t \in \mathbb{Z}$ with $\forall t \ge 0,\ u_t \neq 0$, yet $\forall m \ge 1,\ \exists t \ge 0,\ u_t \equiv 0 \pmod m$. Consequently, no finite modular-zero intersection certifies non-reachability of $0$; algebraic polynomial-identity / cyclotomic-norm fallbacks (`SG-015/016`) are mathematically mandatory.
2. On the 64-source corpus (`SG-017/018`), coupled projective phases yield $58$ nonzero certificates vs. $59$ for scalar modular baselines (with $5$ initial zero witnesses).

**Thm 6.2 (Recurrence Window & Delayed-Observation Obstruction — `PFG-002`).**  
1. **Window Theorem:** For any scalar homogeneous linear recurrence of order $r$ over a field $\mathbb{K}$, $\exists t \in [T, H],\ u_t \neq 0 \iff \exists t \in [T, \min(H, T + r - 1)],\ u_t \neq 0$ (evaluated in $O(r^2 \log(T + 1))$ via $z^T \bmod p(z)$ over $\mathbb{F}_2$).
2. **Delayed-Observation Lower Bound:** Any sequence with $u_0 = \dots = u_{D-1} = 0$ and $u_D = 1$ requires homogeneous recurrence order $r \ge D + 1$. For $k$ pairwise-coprime clocks $p_1, \dots, p_k$, $h(t) = \bigwedge_i [t \bmod p_i = p_i - 1]$ has first hit $M - 1$ ($M = \prod p_i$) and exact scalar order $M$ (exponential in encoded bit length $\sum \log p_i$).
3. **Prime-Clock SAT Embedding:** Setting $x_i(t) := [t \bmod p_i = 1]$ for the first $n$ primes embeds arbitrary $n$-variable CNF satisfiability into bounded periodic event reachability over $[0, M - 1]$ with $\log M = O(\mathrm{poly}(L))$, isolating the exact complexity boundary: **intersection of congruence unions without exponential DNF distribution**.

**Conj N7 (Factorized CRT Projection for Non-Distributed Congruence CNF — `PFG-002`).**  
There exists a factorized symbolic CRT intersection operator over prime-clock CNF embeddings that preserves exact existential reachability (and separately tracks earliest-hit witnesses) without CNF-to-DNF distribution on bounded-treewidth / bounded-stabilizer clock networks, strictly dominating explicit DNF merging under full bit-cost accounting.  
**Fals N7:** Proof that every non-distributing symbolic CRT projection on prime-clock CNF either loses exactness (producing false positive modular compatibility like `SG-014`) or incurs worst-case size equivalent to explicit separator tables (`A05`).

**Conj N8 (Effective Algebraic Completeness for Low-Order Skolem Residuals — `SG-016`–`SG-018`).**  
Augmenting `SG-016/017`'s coprime spectral projectors and prime-power $p$-adic valuations with effective Pell / Ramanujan–Nagell exponential-Diophantine certificates decides all non-degenerate integer linear recurrences of order $\le 5$ (and equal-determinant quadratic-plus-periodic residuals) with independently replayable certificates for both `proved-zero` and `proved-no-zero`.  
**Fals N8:** Exhibition of an order-$\le 5$ non-degenerate integer recurrence with three or more equal-modulus non-root-of-unity dominant poles escaping effective Baker/Pell bounds.

---

## §7. Master Conjecture Index and Falsification Matrix (`P-NP-main`)

| ID | Domain / Series | Formal Claim Summary | Verified Baseline / Obstruction | Exact Falsifier |
|---|---|---|---|---|
| **Conj N1** | Classical SAT (`SG-035/37`, `DGN-025`) | Multi-center cuts + stabilizer quotients + support rewrites contract `SG-034/35` dense residuals within $3\text{M}$ | `192/0..384/1`: $d_H \ge \{25,21,29,33\}$, backdoor $\ge \{27,27,48,48\}$, `SG-037` `UNKNOWN` | Zero fixed variables and $\Omega(n)$ slack across all $\lambda \ge 0$ + scope-$\le 8$ stabilizers |
| **Conj N2** | Spectral Grounds (`SG-005`–`010`) | Exact factored local maps $X^a \to Y^b$ ($X=K_{4,4}(2), Y=(K_4\sqcup K_4)(2)$) exist at $a/b < 1.010332154$ | Equal-power $a=b$ excluded (`SG-005`); 8-party dense rejected (`7631 mod 65521`) | General complex unequal-power lower bound $a/b \ge \gamma$ |
| **Conj N3** | Algebraic $\mathsf{VP}/\mathsf{VNP}$ (`CP-001`) | Finite-width group-algebra frontiers cannot compile generic formal $\mathrm{perm}(X)$ in $\mathrm{poly}(n)$ over char $\neq 2$ | Tridiagonal & rank-$\le 2$ $256\times 256$ exact; dense $24, 48$ `UNKNOWN-width` | Uniform $\mathrm{poly}(n)$ arithmetic circuit for formal $\mathrm{perm}(X)$ over $\mathbb{Q}$ |
| **Conj N4** | Polynomial Packings (`PACK-006`) | Nonseparable source-specific left maps $G_j$ ($u \ge 2$) beat unchanged-left capacity limit $\Gamma \le 4/3$ | Unchanged-left $w/u \le (1 + 2t/(a+2b-1))^{2d}$; exact 2-for-1 rank-parity obstruction | Proof that arbitrary $G_j$ preserve $\Gamma \le 4/3$ across all $u \ge 2$ |
| **Conj N5** | Rank-Interval Fields (`HONEY v0.7`) | Exact $\mathrm{poly}(r, n)$ minimization of $\mathrm{rank}(A + U_1 P_1 V_1 + U_2 P_2 V_2)$ over idempotents $P_1, P_2$ | 9 coupled-only MM compressions via $J(p)J(q)$ search; $J(5) = 20{,}834$ | Proof that coupled idempotent rank minimization over $\mathbb{F}_2$ is $\mathsf{NP}$-hard in $r$ |
| **Conj N6** | Exact Moving TSP (`TSP-006/007`) | Prefix-conditioned symbolic suffix-threshold DAG scales moving-agent TSP to $n \ge 128$ | `TSP-005/006`: 128-city opt $630{,}491$ ($126$ classes); `TSP-007` capped at $n \le 16$ | Single-edge delta invalidates cut-price dual on $\Omega(n)$ layers every step |
| **Conj N7** | Polynomial Flow (`PFG-002`) | Factorized CRT intersection solves prime-clock CNF without exponential DNF distribution on structured clocks | Delay order $\ge D+1$; prime-clock SAT embedding on $[0, M-1]$ | Proof non-distributing CRT either loses exactness or matches `A05` separator size |
| **Conj N8** | Skolem Reachability (`SG-014`–`018`) | Coprime projectors + $p$-adic valuations + Pell/Ramanujan–Nagell decide order-$\le 5$ Skolem residuals | `SG-014` order-7 all-modulus obstruction; `SG-018` $58/64$ certs | Order-$\le 5$ non-degenerate recurrence escaping effective Baker/Pell bounds |
