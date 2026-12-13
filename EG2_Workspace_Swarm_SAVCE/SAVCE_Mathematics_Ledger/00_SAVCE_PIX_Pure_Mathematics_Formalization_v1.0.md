# Pure Mathematical Formalization of the SAVCE × PIX Computational Architecture (Stage 40 / PIX-014)

## 0\. Methodological Conventions and Epistemic Discipline

This monograph formalizes the mathematical structure of the integrated SAVCE (Stages 1–40) and PIX (PIX-001 through PIX-014) computational architecture. To prevent circularity and separate formal consequences from engineering conventions, every statement is typed into one of four categories:

1. **Definition**: Introduces a mathematical object, relation, or operator. Definitions carry no truth value and impose no falsifiable constraint by themselves.  
2. **Axiom / Protocol Invariant**: A constraint enforced externally by hardware execution rules, cryptographic primitives, compiler/disassembly audits, or runtime admission gates. Invariants are falsifiable empirically against implementations, not provable from prior definitions.  
3. **Proposition / Theorem**: A non-trivial mathematical consequence derived from stated Definitions and Axioms. Every Proposition and Theorem explicitly states its **Domain Boundary** (e.g., finite state space, non-saturating integer interior, single monotonic clock, or computational hardness assumption).  
4. **Epistemic Remark / Eliminated Tautology**: Explicitly identifies where a naive formulation would be vacuous, where an empirical proxy is not a proven lower bound, or where a protocol guarantee fails outside its stated domain.

Throughout, \$\\mathbb{Z}\$ denotes the ring of integers, \$\\mathbb{Z}*{\\ge 0} \= {0, 1, 2, \\dots}\$, \$\\mathbb{Z}*{\> 0} \= {1, 2, \\dots}\$, \$\[N\] \= {0, 1, \\dots, N-1}\$, and \$H : {0, 1}^\* \\to {0, 1}^{256}\$ denotes SHA-256 modeled as a collision-resistant and second-preimage-resistant hash function.

## Layer I — Arithmetic and Coding Substrate

### 1.1 Exact Integer, Q16.16 Saturating, and Integer-PPM Domains

**Definition 1.1 (Core Numeric Domains).** The runtime arithmetic substrate consists of three strictly discrete numeric structures:

1. **Signed Fixed-Width Integers**: \$\\mathbb{Z}*{32} \= \[-2^{31}, 2^{31}-1\] \\cap \\mathbb{Z}\$ and \$\\mathbb{Z}*{64} \= \[-2^{63}, 2^{63}-1\] \\cap \\mathbb{Z}\$, with saturation projection \$\\operatorname{sat}*{32} : \\mathbb{Z} \\to \\mathbb{Z}*{32}\$ defined by \$\\operatorname{sat}\_{32}(z) \= \\min(2^{31}-1, \\max(-2^{31}, z))\$.  
2. **Q16.16 Fixed-Point Algebra**: Elements \$x \\in \\mathbb{Z}*{32}\$ representing the dyadic rational \$x \\cdot 2^{-16} \\in \[-2^{15}, 2^{15} \- 2^{-16}\]\$. Exact ties-to-even multiplication \$\\otimes*{16} : \\mathbb{Z}*{32} \\times \\mathbb{Z}*{32} \\to \\mathbb{Z}*{32}\$ is defined via an intermediate exact product in \$\\mathbb{Z}*{64}\$: \$\$a \\otimes\_{16} b \= \\operatorname{sat}\_{32}\!\\left(\\operatorname{round\_half\_even}\!\\left(\\frac{a \\cdot b}{2^{16}}\\right)\\right),\$\$ where for \$z \= q \\cdot 2^{16} \+ r\$ with \$0 \\le r \< 2^{16}\$, \$\$\\operatorname{round\_half\_even}\!\\left(\\frac{z}{2^{16}}\\right) \= \\begin{cases} q & \\text{if } r \< 2^{15}, \\ q \+ 1 & \\text{if } r \> 2^{15}, \\ q \+ (q \\bmod 2\) & \\text{if } r \= 2^{15}. \\end{cases}\$\$  
3. **Integer-PPM Confidence and Metric Domain**: \$\\mathcal{P}*{\\text{ppm}} \= {0, 1, \\dots, 10^6} \\subset \\mathbb{Z}*{\\ge 0}\$, representing normalized ratios \$p / 10^6 \\in \[0, 1\]\$ without floating-point representation.

**Axiom 1.2 (Zero-Float Purity Invariant).** Let \$\\mathcal{I} \= {\\text{x86\_64}, \\text{AArch64}, \\text{RISC-V 64}, \\text{WASM32}}\$ be the set of target instruction set architectures. Every certified runtime binary \$B\_\\alpha\$ (\$\\alpha \\in \\mathcal{I}\$) and every serialized receipt or telemetry record \$R\$ satisfies:

1. Zero floating-point arithmetic instructions, zero FP-domain vector move/shuffle idioms (e.g., `movaps`, `movups`, `vshufps`, `vxorps`), and zero linkage to `libm`.  
2. Zero IEEE-754 floating-point values in serialized state (`contains_float = false`).

**Proposition 1.3 (Cross-Substrate Reduction Determinism and Saturation Boundary).** Let \$f : \\mathbb{Z}*{32}^n \\to \\mathbb{Z}*{32}\$ be a finite reduction built solely from integer addition, exact multiplication in \$\\mathbb{Z}*{64}\$ (or \$\\mathbb{Z}*{128}\$), bit-shifts, and \$\\max/\\min\$.

1. *Order-Invariance in the Non-Saturating Interior*: If all intermediate sums of a summation \$\\sum\_{i=1}^n x\_i\$ remain within \$\[-2^{63}, 2^{63}-1\]\$ and saturation \$\\operatorname{sat}\_{32}\$ is deferred to a single terminal cast, then for every permutation \$\\sigma \\in S\_n\$ and every parenthesization tree \$\\mathcal{T}\$ (scalar, multi-threaded, or SIMD-tiled), the output is bit-identical across all \$\\alpha \\in \\mathcal{I}\$.  
2. *Failure of Associativity Under Intermediate Saturation*: Saturation breaks associativity on \$\\mathbb{Z}*{32}\$. Specifically, let \$M \= 2^{31}-1\$; then \$\$\\operatorname{sat}*{32}(\\operatorname{sat}*{32}(M \+ 1\) \+ (-1)) \= M \- 1 \\neq M \= \\operatorname{sat}*{32}(M \+ \\operatorname{sat}\_{32}(1 \+ (-1))).\$\$

*Domain Boundary*: Cross-ISA and cross-schedule bit-identity holds strictly for programs whose intermediate integer accumulations do not overflow their accumulator width (eliminating undefined signed-overflow behavior in C11) and whose saturating operations are evaluated in a canonical reduction order when saturation can be triggered. By contrast, IEEE-754 FP32 addition fails associativity even inside its normal non-overflowing range (empirically producing \$0/6\$ pairwise digest agreement across 4 reduction orders in Stage 8.3/10.1, vs. \$6/6\$ for Q16.16).

### 1.2 Finite-Field \$\\mathbb{F}\_{2^8}\$ Reed–Solomon \$\\mathrm{RS}(32, 28)\$ Error Correction

**Definition 1.4 (Galois Field and Code Structure).** Let \$\\mathbb{F}*{2^8} \\cong \\mathbb{F}2\[x\] / (x^8 \+ x^4 \+ x^3 \+ x \+ 1)\$ (primitive polynomial representation `0x11b`) with primitive element \$\\alpha \\in \\mathbb{F}{2^8}^\\times\$ of multiplicative order \$255\$. The systematic Reed–Solomon code \$\\mathrm{RS}(32, 28)\$ over \$\\mathbb{F}*{2^8}\$ is the linear subspace \$\\mathcal{C} \\subset \\mathbb{F}*{2^8}^{32}\$ of dimension \$k \= 28\$ and block length \$n \= 32\$ defined by the parity-check equations: \$\$c \= (c\_0, \\dots, c*{31}) \\in \\mathcal{C} \\iff S\_r(c) := \\sum\_{j=0}^{31} c\_j \\alpha^{jr} \= 0 \\in \\mathbb{F}\_{2^8} \\quad \\forall r \\in {0, 1, 2, 3}.\$\$

**Proposition 1.5 (Exact Bounded-Distance Decoding Capacity and Weight-\$\\ge 3\$ Boundary).**

1. Because \$\\mathrm{RS}(32, 28)\$ is Maximum Distance Separable (MDS), its minimum Hamming distance is \$d\_{\\min} \= n \- k \+ 1 \= 5\$.  
2. For any codeword \$c \\in \\mathcal{C}\$ and error vector \$e \\in \\mathbb{F}*{2^8}^{32}\$ with Hamming weight \$w\_H(e) \\le t \= \\lfloor (d*{\\min} \- 1)/2 \\rfloor \= 2\$, the syndrome vector \$(S\_0, S\_1, S\_2, S\_3)\$ uniquely determines \$e\$, guaranteeing exact recovery of \$c\$ from \$y \= c \+ e\$ (e.g., 1-byte and 2-byte Rowhammer faults).  
3. *Boundary Condition (\$w\_H(e) \\ge 3\$)*: For \$w\_H(e) \\ge 3\$, bounded-distance decoding of radius \$t \= 2\$ cannot guarantee recovery. Either \$y\$ lies outside every Hamming ball of radius \$2\$ around \$\\mathcal{C}\$ (triggering an uncorrectable decoding failure and fail-closed self-quarantine), or \$y\$ lies within distance \$\\le 2\$ of a distinct codeword \$c' \\neq c\$ (silent miscorrection).

*Epistemic Remark*: \$\\mathrm{RS}(32, 28)\$ alone does not provide zero-miscorrection guarantees against adversarial errors of weight \$\\ge 3\$. In SAVCE, weight-\$\\ge 3\$ miscorrection is bounded only by composing \$\\mathrm{RS}(32, 28)\$ with an outer SHA-256 page/frame digest verification (Layer II).

### 1.3 5-Adic Ultrametric Routing Valuation

**Definition 1.6 (5-Adic Valuation and Truncated Ultrametric).** For \$x \\in \\mathbb{Z} \\setminus {0}\$, the 5-adic valuation is \$v\_5(x) \= \\max{k \\in \\mathbb{Z}*{\\ge 0} : 5^k \\mid x}\$, with \$v\_5(0) \= \+\\infty\$. The induced 5-adic distance is \$\$d\_5(x, y) \= \\begin{cases} 5^{-v\_5(x \- y)} & \\text{if } x \\neq y, \\ 0 & \\text{if } x \= y. \\end{cases}\$\$ At finite routing depth \$E \\in \\mathbb{Z}*{\>0}\$, keys are projected into the finite quotient ring \$\\mathbb{Z}/5^E\\mathbb{Z}\$, inducing a rooted regular 5-ary prefix tree \$T\_5^{(E)}\$ with \$5^E\$ leaves (e.g., \$E \= 3 \\implies 125\$ leaves in Stage 16.4).

**Proposition 1.7 (Strong Triangle Inequality and Exact Branch Isolation).** For all \$x, y, z \\in \\mathbb{Z}\$, \$d\_5\$ satisfies the ultrametric inequality: \$\$d\_5(x, z) \\le \\max\!\\bigl(d\_5(x, y),, d\_5(y, z)\\bigr),\$\$ with equality whenever \$d\_5(x, y) \\neq d\_5(y, z)\$ (every triangle is isosceles with at least two equal maximal sides). Consequently, for any radius \$5^{-k}\$ (\$0 \\le k \\le E\$), the closed balls \$B\_k(x) \= {y \\in \\mathbb{Z}/5^E\\mathbb{Z} : d\_5(x, y) \\le 5^{-k}}\$ form an exact partition of \$\\mathbb{Z}/5^E\\mathbb{Z}\$: any two balls of equal radius are either disjoint or identical.

*Consequence for MoE Routing*: Routing a query key \$x\$ to experts indexed by its prefix ball \$B\_k(x)\$ guarantees structurally zero cross-branch leakage across distinct depth-\$k\$ subtrees—a topological property of ultrametric balls rather than an empirical regularization effect.

*Domain Boundary*: All silicon implementations operate on the finite quotient \$\\mathbb{Z}/5^E\\mathbb{Z}\$ (or bounded fixed-width integers), not on the uncountable completion \$\\mathbb{Z}\_5\$ or \$\\mathbb{Q}\_5\$.

## Layer II — External Transport, Typed Grounds, and Witness Morphisms

### 2.1 Range-Addressed External Byte Space

**Definition 2.1 (Versioned External Byte Space and Range-First Selection).** An external source is a map \$B : \\mathcal{R} \\to \\bigcup\_{L \\ge 0} {0, \\dots, 255}^L\$, where \$\\mathcal{R}\$ is a partially ordered set of authoritative source revisions and \$B^{(r)}\$ has length \$L\_r\$. A partial-content range fetch (HTTP 206\) is the restriction operator: \$\$\\rho\\bigl(r, \[a, b\]\\bigr) \= \\bigl(B^{(r)}*a, B^{(r)}*{a+1}, \\dots, B^{(r)}*b\\bigr), \\qquad 0 \\le a \\le b \< L\_r.\$\$ When a frame \$F\$ is partitioned into \$N\$ disjoint fixed-size tiles indexed by \$\[N\]\$, a **range-first adaptive selector** is a map \$\$S : \\mathcal{I}*{\\text{int}} \\times 2^{\[N\]} \\to 2^{\[N\]}, \\qquad (I, M\_{\\text{res}}) \\mapsto S(I, M\_{\\text{res}}),\$\$ evaluated *prior* to transport dispatch, where \$I \\in \\mathcal{I}*{\\text{int}}\$ is the active Intention and \$M*{\\text{res}}\$ is an optional residual-refinement mask. Transport bytes fetched scale strictly as \$\|S(I, M\_{\\text{res}})\| / N\$ (e.g., \$8/64 \= 12.5%\$ for `CURRENT_VIEW` and localized residual ROI in Stage 38.1).

### 2.2 `RevisionPin` Freshness Preorder and Failure of Extensional Freshness

**Definition 2.2 (`RevisionPin` and Freshness Preorder).** Let \$(\\mathcal{R}, \\preceq\_{\\text{rev}})\$ be a preorder on source revisions (strictly ordered \$r\_1 \\prec\_{\\text{rev}} r\_2\$ when \$r\_1 \\preceq\_{\\text{rev}} r\_2\$ and \$r\_2 \\not\\preceq\_{\\text{rev}} r\_1\$). A `RevisionPin` is a tuple \$\$\\pi \= (\\mathrm{uri},; r,; \\mathrm{etag},; h\_B,; \\gamma,; \\iota),\$\$ where \$h\_B \= H(B^{(r)})\$ is the SHA-256 digest of the external byte payload, \$\\gamma \\in \\Gamma\$ is the Ground type identifier, and \$\\iota\$ is the Intention digest. Two pins \$\\pi\_1, \\pi\_2\$ are **revision-equivalent** (\$\\pi\_1 \\equiv\_{\\text{pin}} \\pi\_2\$) iff all six coordinates match identically.

**Proposition 2.3 (Non-Implication of Freshness from Byte or Pixel Equality).** Let \$\\operatorname{decode} : {0, \\dots, 255}^\* \\to \\mathcal{X}*{\\text{pix}}\$ be any deterministic decoder from bytes to pixel rasters. In any external system possessing hidden or non-rendered state (such as server-side revision counters, authorization epochs, or private model state), there exist revisions \$r\_1 \\prec*{\\text{rev}} r\_2\$ such that: \$\$B^{(r\_1)} \= B^{(r\_2)} ;\\land; \\operatorname{decode}(B^{(r\_1)}) \= \\operatorname{decode}(B^{(r\_2)}), \\qquad \\text{yet } \\pi\_1 \\not\\equiv\_{\\text{pin}} \\pi\_2.\$\$ Therefore, pixel equality (and even raw byte digest equality) does **not** imply revision equivalence or freshness: \$\$H(B^{(r\_1)}) \= H(B^{(r\_2)}) ;\\not\\Longrightarrow; r\_1 \= r\_2.\$\$

*Proof*: Immediate by counterexample from the non-injectivity of the projection \$r \\mapsto B^{(r)}\$ whenever the external state space contains unrendered state components (explicitly realized in PIX-004, PIX-011, and Stage 38.3 Suite B, where 32 byte-identical revision advances triggered HTTP 412 aborts). \$\\square\$

**Axiom 2.4 (Fail-Closed Torn-Revision Abort).** Every multi-range fetch sequence \${\\rho(r\_k, \[a\_k, b\_k\])}\_{k=1}^m\$ executing under a pinned `RevisionPin` \$\\pi\$ must verify \$\\mathrm{etag}(r\_k) \= \\pi.\\mathrm{etag} \\land r\_k \= \\pi.r\$ on every chunk; any mismatch aborts fail-closed (HTTP 412), discarding the partial read and requiring a clean re-pin.

### 2.3 VL-64 Typed Grounds and SHA-256 `GroundMorphism` Witness Chains

**Definition 2.5 (Non-Collapsible Typed Grounds).** A sensory acquisition is stratified into three distinct typed Grounds:

- \$G\_1\$: **Opaque-Bytes Ground** (raw transport bytes and container header metadata, e.g., PNG-IHDR without verified full-image decode).  
- \$G\_2\$: **Decoded-Raster Ground** (explicit pixel lattice, further distinguishing backing-store readback \$G\_2^{\\text{canvas}}\$ from compositor output \$G\_2^{\\text{comp}}\$).  
- \$G\_3\$: **Accessibility / Affordance Ground** (structured control tree, visibility, bounding-box spatial relations, and 3-state enabledness).

*Epistemic Remark (Empirical Non-Commutativity)*: PIX-003 demonstrated that \$G\_2^{\\text{canvas}}\$ (`getImageData`) and \$G\_2^{\\text{comp}}\$ (compositor screenshot) diverge on real headless Chromium renders (max channel difference \$142\$, up to \$1{,}536\$ differing pixels). Collapsing \$G\_1, G\_2, G\_3\$ into an untyped observation conflates distinct physical measurement channels.

**Definition 2.6 (`GroundMorphism` and Witness Chain).** A typed transition \$f\_{i \\to j} : G\_i \\to G\_j\$ between Grounds is **witnessed** iff it carries a canonical SHA-256 witness digest \$\$W\_{i \\to j} \= H\\bigl(\\mathrm{ser}(G\_i) \\parallel \\mathrm{ser}(G\_j)\\bigr),\$\$ forming a verifiable witness chain \$(W\_{1 \\to 2}, W\_{2 \\to 3})\$ from raw bytes through decoded raster to structured affordances. In PXRD v1 streams, every derived observer projection frame additionally binds `(raw_seq, byte_offset, payload_sha256)` to the underlying `source.raw` frame.

**Axiom 2.7 (Witnessed Morphism Admission).** No cross-Ground inference or join may consume a value in \$G\_j\$ derived from \$G\_i\$ unless \$W\_{i \\to j}\$ is present and matches recomputation.

*Domain Boundary*: Witness binding guarantees tamper-evidence and lineage integrity under the computational assumption that SHA-256 is collision-resistant and second-preimage-resistant. It does *not* prove semantic correctness of the transformation \$f\_{i \\to j}\$ itself—only that the exact serialized inputs and outputs are cryptographically bound.

## Layer III — Observation Equivalence and Transition Congruence

### 3.1 Intention-Conditioned Moore/Hopcroft Quotient

**Definition 3.1 (Intention-Conditioned Deterministic Transition System).** Fix an Intention \$I\$. The \$I\$-conditioned world model is a finite deterministic Moore machine \$\$\\mathcal{M}\_I \= (Q, A\_I, \\delta, \\omega\_I),\$\$ where \$Q\$ is a finite set of microstates (\$\|Q\| \< \\infty\$), \$A\_I \\subseteq A\$ is the finite set of \$I\$-relevant actions, \$\\delta : Q \\times A\_I \\to Q\$ is the deterministic transition function (extended inductively to \$\\delta^\* : Q \\times A\_I^\* \\to Q\$), and \$\\omega\_I : Q \\to Y\_I\$ is the \$I\$-conditioned observation map.

**Definition 3.2 (Transition Congruence \$\\sim\_I\$).** The **Intention-conditioned transition congruence** \$\\sim\_I ,\\subseteq Q \\times Q\$ is the coarsest equivalence relation on \$Q\$ refining \$\\ker(\\omega\_I)\$ that is a right congruence with respect to \$\\delta\$: \$\$q\_1 \\sim\_I q\_2 \\iff \\omega\_I(q\_1) \= \\omega\_I(q\_2) ;\\land; \\forall a \\in A\_I,; \\delta(q\_1, a) \\sim\_I \\delta(q\_2, a).\$\$ Define the finite-horizon approximants inductively by: \$\$q\_1 \\equiv\_I^{(0)} q\_2 \\iff \\omega\_I(q\_1) \= \\omega\_I(q\_2),\$\$ \$\$q\_1 \\equiv\_I^{(k+1)} q\_2 \\iff q\_1 \\equiv\_I^{(k)} q\_2 ;\\land; \\forall a \\in A\_I,; \\delta(q\_1, a) \\equiv\_I^{(k)} \\delta(q\_2, a).\$\$

**Theorem 3.3 (Finite Stabilization and Exact Replay Equivalence).** For any finite \$\\mathcal{M}\_I \= (Q, A\_I, \\delta, \\omega\_I)\$:

1. *Finite Termination*: The descending chain of equivalence relations \$\\equiv\_I^{(0)} \\supseteq \\equiv\_I^{(1)} \\supseteq \\dots\$ stabilizes at some \$k^\* \\le \|Q\| \- \|Q / {\\equiv\_I^{(0)}}\| \\le \|Q\| \- 1\$, and \$\\equiv\_I^{(k^\*)} ,=, {\\sim\_I}\$.  
2. *Exact Replay Equivalence*: For all \$q\_1, q\_2 \\in Q\$, \$\$q\_1 \\sim\_I q\_2 \\iff \\forall w \\in A\_I^*,; \\omega\_I\\bigl(\\delta^*(q\_1, w)\\bigr) \= \\omega\_I\\bigl(\\delta^\*(q\_2, w)\\bigr).\$\$  
3. *Minimality*: The quotient machine \$\\mathcal{M}\_I / {\\sim\_I} \= (Q/{\\sim\_I}, A\_I, \\bar{\\delta}, \\bar{\\omega}\_I)\$ with \$\\bar{\\delta}(\[q\], a) \= \[\\delta(q, a)\]\$ and \$\\bar{\\omega}\_I(\[q\]) \= \\omega\_I(q)\$ is well-defined and is the unique (up to isomorphism) minimal deterministic transition system preserving all \$I\$-conditioned replay traces.

*Proof*: Each strict refinement \$\\equiv\_I^{(k+1)} \\subsetneq \\equiv\_I^{(k)}\$ strictly increases the number of equivalence classes \$\|Q / {\\equiv\_I^{(k)}}\| \\in {1, \\dots, \|Q\|}\$. Hence stabilization occurs in at most \$\|Q\| \- \|Q / {\\equiv\_I^{(0)}}\|\$ rounds. By induction on \$\|w\|\$, \$q\_1 \\equiv\_I^{(k)} q\_2 \\iff \\forall w \\in A\_I^{\\le k},; \\omega\_I(\\delta^*(q\_1, w)) \= \\omega\_I(\\delta^*(q\_2, w))\$; once \$\\equiv\_I^{(k^*\+1)} \= \\equiv\_I^{(k^*)}\$, induction extends this to all \$w \\in A\_I^\*\$. Well-definedness of \$\\bar{\\delta}\$ and \$\\bar{\\omega}\_I\$ follows directly from the congruence condition, and minimality follows from \$\\sim\_I\$ being the coarsest such relation. \$\\square\$

### 3.2 Impossibility of Passive Counterfactual Separation

**Proposition 3.4 (Passive Observation Limit).** Suppose \$A\_I \= \\emptyset\$ (passive observation without intervention). Then \$\\sim\_I ,=, \\ker(\\omega\_I)\$. Consequently, for any two distinct microstates \$q\_1 \\neq q\_2\$ with identical immediate observations \$\\omega\_I(q\_1) \= \\omega\_I(q\_2)\$—specifically:

1. identical still frames with opposite hidden velocity (\$v \= \+1\$ vs. \$v \= \-1\$), or  
2. an occluded target present behind an occluder vs. an absent target—

no passive function of the current observation can separate \$q\_1\$ from \$q\_2\$. Separation requires a non-empty action \$a \\in A\_I\$ (e.g., `tick` or `reveal`) such that \$\\omega\_I(\\delta(q\_1, a)) \\neq \\omega\_I(\\delta(q\_2, a))\$.

**Corollary 3.5 (Task-Relative Merging of Unobservable Microstates).** Even when \$A\_I \\neq \\emptyset\$, states whose entire future observation trees under \$A\_I^*\$ coincide remain merged in \$Q/{\\sim\_I}\$. In PIX-010 / Stage 40.3 (\$\|Q\| \= 64\$, \$A\_I \= {\\text{tick}, \\text{reveal}}\$), all 16 `absent_left` and 16 `absent_right` microstates satisfy \$\\omega\_I(\\delta^*(q\_1, w)) \= \\omega\_I(\\delta^*(q\_2, w))\$ for all \$w \\in A\_I^*\$ and therefore collapse into a single equivalence class (\$64 \\to 3\$ classes in 2 rounds).

*Domain Boundary*: Theorem 3.3 requires finite \$\|Q\|\$, deterministic transitions \$\\delta\$, and exact knowledge of \$(Q, A\_I, \\delta, \\omega\_I)\$. Under partial observability with unknown dynamics or stochastic transitions, \$\\sim\_I\$ does not directly apply.

## Layer IV — Multi-Observer Sheaf Cohomology and Fail-Closed Admission

### 4.1 Cryptographic Observer Independence and Monotonic E-CPU Authority

**Definition 4.1 (Observer Fleet and Cryptographic Independence Predicate).** Let \$\\mathcal{O} \= {O\_1, \\dots, O\_m}\$ be a finite set of observer processes, where each \$O\_i\$ is authenticated by an X.509 mTLS leaf certificate fingerprint \$C\_i\$ and an Ed25519 signing public key \$K\_i\$, and emits observations over an assigned Ground \$G\_i\$. The **cryptographic independence predicate** is: \$\$\\mathrm{Indep}(\\mathcal{O}) \\iff \\forall i, j \\in {1, \\dots, m},; i \\neq j \\implies (C\_i \\neq C\_j) \\land (K\_i \\neq K\_j).\$\$

**Axiom 4.2 (Non-Inflation and E-CPU High-Water Monotonicity).**

1. *Verifier Non-Inflation*: The admission verifier is strictly excluded from \$\\mathcal{O}\$ (\$\\mathrm{verifier\_counted\_as\_observer} \= 0\$).  
2. *Monotonic High-Water Epoch*: Every admitted observation carries an E-CPU-signed authority epoch \$e\_{\\text{obs}} \\in \\mathbb{Z}*{\\ge 0}\$ satisfying \$\$e*{\\text{obs}} \\ge e\_{\\text{HW}},\$\$ where \$e\_{\\text{HW}}\$ is the local non-decreasing high-water mark updated upon each certified commit. Any observation with \$e\_{\\text{obs}} \< e\_{\\text{HW}}\$ is rejected fail-closed (`REJECTED_HIGH_WATER_REGRESSION`).

*Epistemic Remark (Cryptographic vs. Physical Independence)*: \$\\mathrm{Indep}(\\mathcal{O})\$ is a **necessary** anti-spoofing and anti-duplication gate, *not* a sufficient proof of causal or physical independence. Two observers holding distinct keys \$(C\_1, K\_1) \\neq (C\_2, K\_2)\$ that read from a single shared browser acquisition remain causally correlated (as explicitly distinguished in PIX-012).

### 4.2 Cellular Sheaf \$H^1\$ Coboundary Obstruction and Prohibition of Majority Voting

**Definition 4.3 (Predicate Stalks and Discrete \$H^1\$ Obstruction).** Fix a shared `SourcePin` \$\\pi\$ and a shared predicate \$P\$ with value domain \$\\mathcal{V}\$. Let \$s\_i \\in \\mathcal{V}\$ denote the verified assignment returned by observer \$O\_i\$ (\$i \\in {1, \\dots, m}\$) together with its cryptographic witness chain \$W\_i\$. Treating the \$m\$ observers as vertices of the complete overlap graph \$K\_m\$ with identity restriction maps \$\\mathcal{F}*{i \\unlhd (i,j)} \= \\mathrm{id}*{\\mathcal{V}}\$, the discrete 0-coboundary indicator on edge \$(i, j)\$ is \$\\mathbf{1}\[s\_i \\neq s\_j\]\$, and the integer **Sheaf \$H^1\$ coboundary obstruction count** is: \$\$h\_1(s) \= \\sum\_{1 \\le i \< j \\le m} \\mathbf{1}\[s\_i \\neq s\_j\] \\in \\mathbb{Z}\_{\\ge 0}.\$\$

**Proposition 4.4 (Global Section Equivalence and Non-Collapsing Conflict Preservation).**

1. \$h\_1(s) \= 0 \\iff \\exists v \\in \\mathcal{V}\$ such that \$\\forall i \\in {1, \\dots, m},; s\_i \= v\$ (i.e., \$s \\in H^0(K\_m; \\mathcal{F})\$ is a global section).  
2. Whenever \$h\_1(s) \> 0\$, no global section exists. In particular, for a 2-vs-1 split among \$m \= 3\$ observers (\$s\_1 \= s\_2 \\neq s\_3\$), \$h\_1(s) \= 2 \> 0\$ (or \$1\$ distinct unordered disagreeing value pair in Stage 39.2's reduced witness count).

**Axiom 4.5 (Prohibition of Majority Voting and Last-Writer-Wins).** Whenever \$h\_1(s) \> 0\$, the join operator \$\\mathcal{J}\$ is prohibited from resolving disagreement via majority vote or last-writer-wins (`majority_vote_forbidden = 1`). Instead, \$\\mathcal{J}\$ must:

1. Refuse authoritative admission and emit `STATUS_CONFLICT`;  
2. Preserve every distinct contradicting witness chain \$(W\_A, W\_B, \\dots)\$ verbatim;  
3. Route the surviving conflict hypotheses to the Layer V inquiry selector to determine whether an admissible disambiguating probe exists.

*Connection to Spectral Fiedler Chimera Obstructions (Stage 15.3)*: On a general consistency subgraph \$G\_c \= C\_\\alpha \\cup\_B C\_\\beta \= K\_{\|B\|} \+ (K\_{\|A'\|} \\sqcup K\_{\|B'\|})\$ formed by two cliques overlapping on a bridge set \$B\$ (\$\|B\| \\ge 1\$) with disjoint non-bridge lobes \$A', B'\$, the combinatorial Laplacian \$L(G\_c) \= D \- A\$ has exact integer Fiedler eigenvalue \$\\lambda\_2(L(G\_c)) \= \|B\|\$, nodal-zero bridge eigenvector \$v\_2(u) \= \+\|B'\|\$ (\$u \\in A'\$), \$0\$ (\$u \\in B\$), \$-\|A'\|\$ (\$u \\in B'\$), and frustrated triangle count \$\|\\mathcal{T}*{\\text{frust}}\| \= \|A'\|\\cdot\|B\|\\cdot\|B'\|\$. Stage 15.3 demonstrated that scalar phase-synchronization order parameters (\$R \= 55{,}742\$ vs. \$58{,}982\$ lock threshold on \$K\_4 \\cup*{{2,3}} K\_5\$) can approach false lock under asymmetric seams, proving that explicit coboundary/spectral obstruction detection—not scalar aggregation—is load-bearing for safety.

### 4.3 Three-State Kleene Affordance Logic and Non-Borrowing Cross-Modality Admission

**Definition 4.6 (Kleene-Like 3-State Affordance Logic).** Affordance predicates take values in the three-element Kleene truth domain \$\$\\mathcal{K}*3 \= {\\mathsf{FALSE}, \\mathsf{UNKNOWN}, \\mathsf{TRUE}},\$\$ equipped with the Kleene strong conjunction \$\\land\_3\$ (\$\\mathsf{TRUE} \\land\_3 \\mathsf{TRUE} \= \\mathsf{TRUE}\$; \$x \\land\_3 \\mathsf{FALSE} \= \\mathsf{FALSE}\$; otherwise \$\\mathsf{UNKNOWN}\$) and the fail-closed admission projection \$\\pi*{\\text{admit}} : \\mathcal{K}*3 \\to {0, 1}\$: \$\$\\pi*{\\text{admit}}(x) \= \\begin{cases} 1 & \\text{if } x \= \\mathsf{TRUE}, \\ 0 & \\text{if } x \\in {\\mathsf{FALSE}, \\mathsf{UNKNOWN}}. \\end{cases}\$\$ In particular, \$\\mathsf{UNKNOWN} \\not\\Longrightarrow \\mathsf{TRUE}\$.

**Axiom 4.7 (Non-Borrowing Cross-Modality Action Admission).** Let an action \$a\$ require a conjunction of typed preconditions across distinct Grounds—specifically, for `step`: \$\$\\mathrm{Admit}(\\texttt{step}) \\iff \\bigl(\\mathrm{marker\_visible}*{G\_2} \= \\mathsf{TRUE}\\bigr) ;\\land; \\bigl(\\mathrm{enabled}*{G\_3} \= \\mathsf{TRUE}\\bigr) ;\\land; \\bigl(h\_1 \= 0\\bigr) ;\\land; \\mathrm{PinMatch}.\$\$ No predicate evaluated in Ground \$G\_i\$ may be substituted for or inferred from a predicate in Ground \$G\_j\$ (\$i \\neq j\$). If \$\\mathrm{enabled}\_{G\_3} \= \\mathsf{UNKNOWN}\$, admission fails closed regardless of visual certainty in \$G\_2\$.

*Epistemic Remark*: In PIX-012, the standalone prototype also records a geometric shared-index quantity \$\\text{distance} \\cdot \\log\_2(\|\\Sigma\|)\$ (e.g., \$2 \\cdot \\log\_2(8) \= 6\$ bits). This quantity is strictly an illustrative accounting proxy, **not** a proven information-theoretic lower bound, and is excluded from the theorems of this layer.

## Layer V — Two-Dimensional Empirical Inquiry Economics and Idempotent Action Lifecycle

### 5.1 Nearest-Rank Integer p90 Latency Estimator

**Definition 5.1 (Empirical Single-Clock p90 Estimator).** For each probe method \$m \\in \\mathcal{M}\$, let \$t\_1, \\dots, t\_n \\in \\mathbb{Z}*{\\ge 0}\$ be \$n \\ge 5\$ integer nanosecond durations recorded on a single monotonic clock (`CLOCK_MONOTONIC_RAW`, single clock actor/segment), and let \$t*{(1)} \\le t\_{(2)} \\le \\dots \\le t\_{(n)}\$ be their order statistics. The **nearest-rank integer p90 index** and empirical observation cost are: \$\$k\_{90}(n) \= \\left\\lceil \\frac{90 n}{100} \\right\\rceil \= \\left\\lfloor \\frac{90 n \+ 99}{100} \\right\\rfloor \\in {1, \\dots, n}, \\qquad c\_{\\text{obs}}(m) \= t\_{(k\_{90}(n))} \\in \\mathbb{Z}\_{\\ge 0}.\$\$

*Verification and Boundary Remark*: For all \$n \\in \\mathbb{Z}*{\>0}\$, \$\\lceil a / b \\rceil \= \\lfloor (a \+ b \- 1\) / b \\rfloor\$ holds identically in \$\\mathbb{Z}\$, requiring zero floating-point division. Note that at the PIX-014 / Stage 38.2 sample size \$n \= 9\$, \$k*{90}(9) \= \\lfloor 909 / 100 \\rfloor \= 9\$, so \$c\_{\\text{obs}}(m) \= t\_{(9)} \= \\max\_{1 \\le i \\le 9} t\_i\$. Thus at \$n \= 9\$, the nearest-rank p90 estimator coincides with the sample maximum, which is conservative against tail latency spikes but sensitive to single-sample outliers.

### 5.2 All-Survivor Admission Gate and Orthogonal Pareto Order

**Definition 5.2 (All-Survivor Probe Admissibility).** Let \$\\mathcal{H}\$ be a finite set of candidate world hypotheses, and let \$\\mathrm{admissible} : \\mathcal{H} \\times \\mathcal{M} \\to {0, 1}\$ be the ground-truth state-dependent admissibility predicate. At any policy tree node with non-empty surviving hypothesis set \$H \\subseteq \\mathcal{H}\$, probe \$m \\in \\mathcal{M}\$ is **admissible on \$H\$** iff: \$\$\\mathrm{Admissible}(m, H) \\iff \\bigwedge\_{h \\in H} \\mathrm{admissible}(h, m).\$\$

**Definition 5.3 (Two-Dimensional Inquiry Cost and Orthogonal Pareto Order).** Every probe \$m \\in \\mathcal{M}\$ carries a two-dimensional integer cost vector \$\$c(m) \= \\bigl(c\_{\\text{int}}(m),; c\_{\\text{obs}}(m)\\bigr) \\in \\mathbb{Z}*{\\ge 0}^2,\$\$ where \$c*{\\text{int}}(m) \\in \\mathbb{Z}*{\\ge 0}\$ is a fixed symbolic intervention cost and \$c*{\\text{obs}}(m) \\in \\mathbb{Z}*{\\ge 0}\$ is the empirical p90 observation latency. For a finite-horizon policy tree \$\\pi\$ resolving Intention \$I\$ on \$H\$, let \$C(\\pi) \= (C*{\\text{int}}(\\pi), C\_{\\text{obs}}(\\pi)) \\in \\mathbb{Z}*{\\ge 0}^2\$ be its worst-case (or branch-aggregated) cost pair. Policies are compared by the **orthogonal product partial order** \$\\preceq*{\\text{Pareto}}\$ on \$\\mathbb{Z}*{\\ge 0}^2\$: \$\$(a\_1, b\_1) \\preceq*{\\text{Pareto}} (a\_2, b\_2) \\iff (a\_1 \\le a\_2) \\land (b\_1 \\le b\_2),\$\$ with strict dominance \$\\prec\_{\\text{Pareto}}\$ when at least one inequality is strict.

**Theorem 5.4 (Non-Contamination of Safety and Intervention Order by Transport Latency).** Let \$\\Pi\_{\\text{adm}}(H, I)\$ be the set of all complete finite-horizon policy trees over \$\\mathcal{M}\$ that satisfy \$\\mathrm{Admissible}(m, H')\$ at every internal node \$H'\$ and resolve Intention \$I\$ on every leaf. For any two positive empirical latency assignments \$c\_{\\text{obs}}, c'*{\\text{obs}} : \\mathcal{M} \\to \\mathbb{Z}*{\\ge 0}\$:

1. *Admissibility Invariance*: \$\\Pi\_{\\text{adm}}(H, I)\$ is strictly independent of \$c\_{\\text{obs}}\$. In particular, if \$\\Pi\_{\\text{adm}}(H, I) \= \\emptyset\$ (`NO_COMPLETE_POLICY`, as in `direction_when_absent`), no latency assignment can synthesize a policy or dispatch a probe.  
2. *Symbolic Intervention Non-Dominance*: If \$\\pi\_1, \\pi\_2 \\in \\Pi\_{\\text{adm}}(H, I)\$ satisfy \$C\_{\\text{int}}(\\pi\_1) \< C\_{\\text{int}}(\\pi\_2)\$, then \$\\pi\_2\$ can **never** Pareto-dominate \$\\pi\_1\$ under any latency assignment \$c'*{\\text{obs}}\$, regardless of how small \$C'*{\\text{obs}}(\\pi\_2)\$ becomes.  
3. *Iso-Intervention Latency Selection*: If \$C\_{\\text{int}}(\\pi\_1) \= C\_{\\text{int}}(\\pi\_2)\$, then \$\\pi\_1 \\prec\_{\\text{Pareto}} \\pi\_2 \\iff C\_{\\text{obs}}(\\pi\_1) \< C\_{\\text{obs}}(\\pi\_2)\$.

*Proof*: (1) \$\\mathrm{Admissible}(m, H')\$ and the observation partitioning of \$H'\$ depend solely on \$\\mathrm{admissible}(\\cdot, \\cdot)\$ and \$\\omega\_I\$, neither of which takes \$c\_{\\text{obs}}\$ as an argument. (2) By Definition 5.3, \$\\pi\_2 \\preceq\_{\\text{Pareto}} \\pi\_1\$ requires \$C\_{\\text{int}}(\\pi\_2) \\le C\_{\\text{int}}(\\pi\_1)\$, contradicting \$C\_{\\text{int}}(\\pi\_1) \< C\_{\\text{int}}(\\pi\_2)\$. (3) Immediate from setting \$a\_1 \= a\_2\$ in Definition 5.3. \$\\square\$

*Domain Boundary*: Theorem 5.4 holds for exact finite-horizon planning over a finite hypothesis set \$\\mathcal{H}\$ with deterministic probe outcomes and a single monotonic clock. If a downstream scalarizer collapses the Pareto frontier via a weighted sum \$\\alpha C\_{\\text{int}} \+ \\beta C\_{\\text{obs}}\$, property (2) is destroyed; SAVCE × PIX preserves property (2) by maintaining lexicographic/Pareto separation (verified in Stage 38.2, where a \$+2{,}000,\\mu\\text{s}\$ latency injection on `step_roi` flipped selection cleanly from `step_roi` to `step_full` at constant \$C\_{\\text{int}} \= 30\$ and constant blocked-probe count).

### 5.3 Five-State Idempotent Action Lifecycle Over Hash-Chained WAL64

**Definition 5.5 (Five-State Action Transition System).** Each external action instance identified by a unique `action_id` traverses a directed state machine over five explicit phases: \$\$\\Sigma\_{\\text{act}} \= {; S\_1:\\texttt{ADMITTED},; S\_2:\\texttt{DISPATCHED\_ACK},; S\_3:\\texttt{EFFECT\_RECEIPT},; S\_4:\\texttt{SUCCESSOR\_OBSERVED},; S\_5:\\texttt{RESULT\_PUBLISHED} ;},\$\$ where \$S\_3\$ carries a typed receipt status \$u \\in {\\texttt{PARTIAL}, \\texttt{COMMITTED}, \\texttt{REFUSED}, \\texttt{INDETERMINATE}}\$. Valid transitions obey:

1. \$S\_1 \\to S\_2\$ only after Layer IV admission succeeds.  
2. \$S\_2 \\to S\_3(u)\$ upon receipt or timeout (`INDETERMINATE`).  
3. From \$S\_3(\\texttt{INDETERMINATE})\$, re-entry to \$S\_2\$ (retry) is **blocked** unless an Ed25519-signed `ABSENCE_PROOF` for `action_id` is verified.  
4. \$S\_3(\\texttt{COMMITTED}) \\to S\_4\$ iff the successor observation's `RevisionPin` matches the committed `source_revision` and original `intention_digest` (forbidding revision regression).  
5. \$S\_4 \\to S\_5\$ publishes the final artifact without re-entering \$S\_2\$.

**Definition 5.6 (Hash-Chained WAL64 Log and Prefix-Truncation Operator).** A durable write-ahead log is a byte file containing a sequence of fixed-width records \$r\_1, \\dots, r\_L\$ (256-byte frames in Stages 38–40; 64-byte ABI v16 frames in Stage 16\) possibly followed by an incomplete or corrupted byte tail \$\\tau\$: \$\$h\_0 \= 0^{256}, \\qquad h\_k \= H\\bigl(h\_{k-1} \\parallel \\mathrm{seq}\_k \\parallel \\mathrm{payload}\_k\\bigr) \\quad (1 \\le k \\le L),\$\$ with strictly sequential \$\\mathrm{seq}*k \= k\$. Upon restart after a crash-stop fault, the **prefix-truncation recovery operator** \$\\mathcal{R}*{\\text{WAL}}\$ scans from \$k \= 1\$, identifies the maximal index \$c \\in {0, \\dots, L}\$ such that all records \$1 \\le k \\le c\$ satisfy magic, sequentiality, and SHA-256 chain verification, and executes `ftruncate` to the byte offset of \$r\_c\$ followed by `fsync`.

**Proposition 5.7 (Crash-Safe Prefix Recovery and Local Idempotence).** Assume a crash-stop fault model (`_exit`, `SIGKILL`) with atomic `fsync` durability for committed records and a monotonically non-repeating `action_id` space. If a record \$r\_j\$ logging \$S\_3(\\texttt{COMMITTED})\$ was `fsync`\-committed prior to a crash (even if followed by an arbitrary torn tail \$\\tau\$), then \$\\mathcal{R}\_{\\text{WAL}}\$ retains \$r\_j\$ in the recovered prefix and advances the lifecycle from \$S\_3(\\texttt{COMMITTED}) \\to S\_4 \\to S\_5\$ with external dispatch count \$\\mathrm{exec\_count}(\\mathrm{action\_id}) \= 1\$.

*Domain Boundary*: Proposition 5.7 guarantees exactly-once dispatch strictly across the local WAL64 boundary and against external hosts that issue signed receipts or signed `ABSENCE_PROOF`s. If an external host executes a side effect and crashes permanently before emitting any receipt, and never provides an `ABSENCE_PROOF`, the protocol halts safely in \$S\_3(\\texttt{INDETERMINATE})\$ (preserving safety at the expense of liveness—consistent with the impossibility of solving the two-generals problem without out-of-band idempotence).

## Layer VI — Hypothesis-Gated Structural Memory and Elastic Integer STE CoW Dynamics

### 6.1 Pixel-Free Structural Memory and Promotion Gate

**Definition 6.1 (Pixel-Free Structural Graph).** Long-term structural memory is a 5-tuple \$\$M\_{\\text{struct}} \= (V, E, T, C, R),\$\$ where:

- \$V\$ is a finite set of typed entity nodes;  
- \$E \\subseteq V \\times \\mathcal{L}\_E \\times V\$ is a set of typed spatial/causal relations with \$\\mathcal{L}\_E \= {\\texttt{left\_of}, \\texttt{right\_of}, \\texttt{same\_row}, \\texttt{above}, \\texttt{overlaps}, \\texttt{enables}}\$;  
- \$T\$ is an ordered log of temporal episodes;  
- \$C\$ is a set of explicit `STATUS_CONFLICT` witness pairs;  
- \$R\$ is a set of external `RevisionPin` references.

**Axiom 6.2 (Zero-Pixel Retention Invariant).** Every record committed to \$M\_{\\text{struct}}\$ and its backing WAL64 satisfies \$\\mathrm{raw\_pixel\_bytes\_retained} \= 0\$. Any submission containing raw pixel payloads is rejected fail-closed.

**Axiom 6.3 (`HYPOTHESIS` \$\\to\$ `AUTHORITATIVE` Promotion Predicate).** Every speculative extraction or dynamical-model proposal \$p\$ enters strictly with status `STATUS_HYPOTHESIS` and is barred from mutating \$(V, E)\$. Promotion to `STATUS_AUTHORITATIVE` occurs iff: \$\$\\mathrm{Promote}(p) \\iff \\bigl(\\mathrm{residual\_ppm}(p) \\le \\tau\_{\\text{res}}\\bigr) ;\\land; \\mathrm{ValidSHA\_NI\_Witness}(p) ;\\land; \\mathrm{RevisionPinMatch}(p),\$\$ where \$\\tau\_{\\text{res}} \= 400{,}000\\text{ ppm}\$ (empirically calibrated against PIX-002's `WeakFormLocalRGAtlas` failure at \$1{,}470{,}000\\text{ ppm}\$). If a witness-confirmed proposal \$p\$ contradicts an existing authoritative relation on the same `SourcePin`, \$M\_{\\text{struct}}\$ inserts the pair into \$C\$ under `STATUS_CONFLICT` without overwriting the existing authoritative entry.

*Epistemic Remark*: \$\\tau\_{\\text{res}} \= 400{,}000\\text{ ppm}\$ is a domain-calibrated protocol threshold, not a universal mathematical constant. The non-trivial structural guarantee is the conjunction with \$\\mathrm{ValidSHA\_NI\_Witness}(p)\$ and conflict preservation: a low residual alone (\$50{,}000\\text{ ppm}\$ without a valid witness) is still rejected fail-closed (Stage 40.1 Gate 2).

### 6.2 Tropical–Ternary MoE, Sparse CoW Overlays, and Elastic Integer STE Dynamics

**Definition 6.4 (Bit-Sliced Ternary MoE and Sparse CoW Epoch Composition).** Let \$\\Theta\_0 \\in {-1, 0, \+1}^{D}\$ be an immutable base parameter tensor mounted strictly `O_RDONLY` via `pread()`, partitioned into \$N\_E\$ experts \${0, \\dots, N\_E \- 1}\$ (each representable via bit-sliced binary planes \$W \= W^+ \- W^-\$ with \$W^+, W^- \\in {0, 1}^{m \\times n}\$, paired with tropical max-plus attention \$(Q \\odot K^\\top)*{ij} \= \\max\_k(q*{ik} \+ k\_{jk})\$ or Hilbert projective form eliminating softmax). For each training epoch \$\\tau \\in {1, \\dots, K}\$, a **sparse Copy-on-Write (CoW) overlay** is a finite partial map \$\$\\Delta\_\\tau : \\mathrm{Dom}(\\Delta\_\\tau) \\to {-1, 0, \+1}^{d\_E}, \\qquad \\mathrm{Dom}(\\Delta\_\\tau) \\subseteq \[N\_E\], \\quad \|\\mathrm{Dom}(\\Delta\_\\tau)\| \\ll N\_E.\$\$ The effective parameter map at epoch \$\\tau \\in {0, 1, \\dots, K}\$ (with \$\\mathrm{Dom}(\\Delta\_0) \= \\emptyset\$) is: \$\$W(e, \\tau) \= \\begin{cases} \\Delta\_\\tau(e) & \\text{if } e \\in \\mathrm{Dom}(\\Delta\_\\tau), \\ \\Theta\_0(e) & \\text{otherwise.} \\end{cases}\$\$

**Definition 6.5 (Residual-Localized Elastic Integer STE Update Under Fisher Locks).** Maintain integer Q16.16 shadow weights \$w\_i^{(t)} \\in \\mathbb{Z}\_{32}\$ mapped to ternary weights by \$\\operatorname{tern}(w\_i) \\in {-1, 0, \+1}\$. Given:

- per-expert integer Fisher importance \$F\_e \\in \\mathbb{Z}*{\\ge 0}\$ computed on prior task(s) with binary lock mask \$L\_e \= \\mathbf{1}\[F\_e \> \\theta*{\\text{lock}}\]\$;  
- a PIX-011 residual-localized active expert mask \$M\_{\\text{loc}} \\subseteq \[N\_E\]\$ triggered by observed-vs.-predicted successor drift;  
- integer step size \$\\eta\_t\$, integer STE gradient proxy \$g\_i^{(t)}\$, and elastic Q16 anchor weight \$\\lambda\_{\\text{anc}} \\in \\mathbb{Z}*{\\ge 0}\$ toward the previous epoch overlay \$w\_i^{(\\Delta*{\\tau-1})}\$;

the **elastic integer STE update** is: \$\$w\_i^{(t+1)} \= \\begin{cases} w\_i^{(t)} & \\text{if } L\_{e(i)} \= 1 \\text{ or } e(i) \\notin M\_{\\text{loc}}, \\ \\operatorname{clip}\!\\Bigl(w\_i^{(t)} \- \\eta\_t \\otimes\_{16} g\_i^{(t)} \- \\lambda\_{\\text{anc}} \\otimes\_{16} \\bigl(w\_i^{(t)} \- w\_i^{(\\Delta\_{\\tau-1})}\\bigr)\\Bigr) & \\text{otherwise.} \\end{cases}\$\$

**Proposition 6.6 (Exact Multi-Epoch Time-Travel Determinism and Disjoint-Support Non-Forgetting).**

1. *Exact Time-Travel Determinism*: Because \$\\Theta\_0\$ is `O_RDONLY` immutable and every sealed overlay \$\\Delta\_\\tau\$ is immutable, the inference operator \$\\mathcal{F}(\\cdot; \\tau)\$ depends purely on \$(\\Theta\_0, \\Delta\_\\tau)\$. Consequently, any sequence of epoch pointer transitions \$\\tau\_0 \\to \\tau\_1 \\to \\dots \\to \\tau\_m\$ with \$\\tau\_m \= \\tau\_0\$ satisfies \$\$\\forall x,\\quad \\mathcal{F}(x; \\tau\_m) \= \\mathcal{F}(x; \\tau\_0)\$\$ with identically \$0\$ Q16 LSB drift across all substrates \$\\alpha \\in \\mathcal{I}\$ (verified across 1,000 live switches in Stage 40.2 at 25 ns median).  
2. *Exact Zero Catastrophic Forgetting on Locked Disjoint Support*: Let task \$A\$ have active routed expert support \$E\_A \\subseteq \[N\_E\]\$ under a fixed deterministic router (e.g., Layer I 5-adic ultrametric routing). If \$E\_A \\subseteq {e : L\_e \= 1}\$ and task \$B\$'s update mask satisfies \$M\_{\\text{loc}} \\cap E\_A \= \\emptyset\$, then for every input \$x \\in \\mathcal{D}*A\$, \$\$\\mathcal{L}*{\\text{Q16}}(x; \\tau) \= \\mathcal{L}\_{\\text{Q16}}(x; \\tau \- 1)\$\$ identically (zero forgetting by exact invariance of active parameters, verified in Stage 40.2 where experts \$0\\text{..}31\$ remained Fisher-locked while experts \$32\\text{..}47\$ adapted to \+2-cell navigation drift).

*Domain Boundary and Eliminated Overclaim*: Property (2) is a structural invariance theorem **strictly contingent** on disjoint active expert support (\$M\_{\\text{loc}} \\cap E\_A \= \\emptyset\$) and router invariance. When two tasks share active experts (\$M\_{\\text{loc}} \\cap E\_A \\neq \\emptyset\$) or when routing boundaries themselves evolve, the elastic anchor term \$-\\lambda\_{\\text{anc}}(w\_i^{(t)} \- w\_i^{(\\Delta\_{\\tau-1})})\$ provides only an empirical regularization trade-off (as in Stage 37.2), **not** a mathematical zero-forgetting guarantee.

## 7\. Formal Open Problems and Unproved Boundary Conditions

The formalization above establishes what is mathematically guaranteed within the Stage 40 / PIX-014 domain boundaries. The following six problems remain **unproved** and define the formal frontier of the architecture:

1. **Unbounded and Continuous World Generalization (Layers III & V)**: Theorem 3.3 (Moore/Hopcroft stabilization) and Theorem 5.4 (Trial-08 Pareto inquiry) rely strictly on finite state spaces \$\|Q\| \< \\infty\$, finite hypothesis sets \$\|\\mathcal{H}\| \< \\infty\$, and deterministic transitions \$\\delta\$. Extending exact observation-equivalence minimization and all-survivor inquiry to continuous metric spaces \$(Q, d)\$, stochastic transition kernels \$P(\\cdot \\mid q, a)\$, or countably infinite open worlds requires replacing exact congruence \$\\sim\_I\$ with probabilistic/metric bisimulation distances and establishing finite-sample PAC or anytime termination bounds.  
2. **Asynchronous Cross-Host Byzantine Latency and Dynamic View-Change Bounds (Layers IV & V)**: Layer V's p90 estimator assumes a single monotonic clock (`CLOCK_MONOTONIC_RAW`), and Layer V's crash-recovery assumes local WAL64 durability plus signed receipts. Under asynchronous or partially synchronous WAN networks with \$N \> 8\$ dynamically joining/leaving Byzantine nodes, bounded clock skew, and adversarial message delays, formal liveness bounds for \$2I\$-twisted directed sheaf quorums and cross-host `ABSENCE_PROOF` finality remain unproved.  
3. **Non-Stationary Multi-Task Fisher Interference and Integer STE Convergence Bounds (Layer VI)**: No analytical convergence theorem or worst-case forgetting bound currently exists for quantized integer Straight-Through Estimator updates under Q16.16 fixed-point arithmetic when sequential tasks share overlapping expert support (\$E\_A \\cap E\_B \\neq \\emptyset\$). Because \$\\operatorname{tern}(\\cdot)\$ is piecewise constant with zero almost-everywhere derivative, classical smooth Lipschitz gradient-descent bounds do not apply.  
4. **Causal/Physical Observer Independence Beyond Cryptographic Distinctness (Layer IV)**: The predicate \$\\mathrm{Indep}(\\mathcal{O})\$ proves only distinctness of cryptographic identities \$(C\_i \\neq C\_j \\land K\_i \\neq K\_j)\$, not physical or causal independence of upstream sensing channels. Formalizing verifiable hardware-attested physical channel separation (e.g., via remote attestation or independent sensor-physics invariants) to rule out correlated single-source failures remains open.  
5. **Joint Adversarial Error Bounds Beyond \$\\mathrm{RS}(32,28)\$ Decoding Radius (Layer I & II)**: While \$\\mathrm{RS}(32,28)\$ guarantees exact correction for \$w\_H(e) \\le 2\$ and SHA-256 provides computational tamper detection on full pages/frames, a unified probabilistic/adversarial failure-rate bound for multi-byte bursts (\$w\_H(e) \\ge 3\$) across interleaved KV-cache and external range-paged segments has not been formally derived.  
6. **Machine-Checked Formal Verification (Lean 4 / Coq)**: All Stage 1–40 and PIX-001–014 invariants are currently backed by deterministic falsification suites, cross-ISA differential execution (x86-64, AArch64, RISC-V, WASM32), and binary disassembly audits. Full mechanized proofs—covering non-overflow of Q16.16 accumulators, correctness of the integer Moore/Hopcroft minimizer, Sheaf \$H^1\$ admission soundness, Pareto non-contamination, and verified compilation from C11 to target machine code—remain an open formal-methods milestone.