# **Exploration 07 Lab Note — Zero-Multiplier Verilog-2001 PG(5, F₂) Silicon Lowering (07B), R-CPU Falsification Obligations 7.1–7.3 (07C), and Three Emergent Cross-Substrate Branch Discoveries (07D)**

**Metadata Block**

* Date: December 9, 2026  
* Folder: 02\_Exploration\_Lab\_Notes\_and\_Suites inside Substrate Agnostic Virtual Computation Explorations  
* Master Index: [00\_SAVCE\_Master\_Index\_and\_Continuity\_Log](https://docs.google.com/document/d/1hGXeSwteIxio1GDS-jlZiJl00aLFCSiKHdWOjiCdt8I/edit)  
* Theorem Compendium: [SAVCE\_Theorem\_Compendium\_v1.0](https://docs.google.com/document/d/1xdQQv3xLdu7_6A2gVQuFd0qI7nZO_IrMy6KHKU_ommA/edit)  
* Reproducible Archive: savce\_exploration\_07\_suite.zip (in 02\_Exploration\_Lab\_Notes\_and\_Suites; contains savce\_pg5\_prism\_rx.v, savce\_pg5\_silicon\_top.v, savce\_07b\_rtl\_verify.c, savce\_exploration\_07\_evidence.json, README\_SUITE\_07.txt)  
* Execution Host: Linux 4.19.0-gvisor x86\_64, Python 3.10.16, GCC 12.2.0 (-O3 \-Wall \-Wextra \-Werror \-std=c99)  
* Master Zero-Float Receipt (savce.exploration-07-evidence.v1): 6b91074f79f272e613df0b9e7b0386c849416d6b5b584776ff7ceab6356224c4 (contains\_float \== False)

# **Section 1: Exploration 07B — Synthesizable Verilog-2001 Zero-Multiplier PG(5, F₂) 4-Channel Prism & Silicon Top**

## **1.1 Zero-Asterisk Hardware Lowering (Theorem T-19 to Silicon)**

The shift-only PG(5, F₂) RX matched filter is lowered into pure combinational Verilog-2001 RTL (savce\_pg5\_prism\_rx.v, 15,422 B, SHA-256 72b8580ddbb49c71ea1e88ef...) and coupled directly into savce\_q16\_16\_event\_core.v via savce\_pg5\_silicon\_top.v (2,119 B, SHA-256 18b74f88cbedf6df4a46a2eb...).

* Hardware Structural Audit:  
  * 0 hardware multipliers (strictly zero '\*' tokens across all non-comment RTL).  
  * 867 combinational add/sub nodes across 35 active 32-bit Q16.16 outputs:  
    * Channel 1 (B₇): 2 outputs \>\> 4  
    * Channel 2 (B₈): 4 outputs \>\> 5  
    * Channel 3 (B₁₆): 4 outputs \>\> 5  
    * Channel 4 (B₃₂): 25 outputs \>\> 5  
  * 40-bit sign-extended internal accumulators guaranteeing zero dynamic overflow.  
  * 0 inferred latches across all synthesized blocks.  
* Bit-Exact Verification Suite (Verilog-Parsed GCC C99 \-Werror vs. Python Reference):  
  * Executed across 5,000 total test frames: 2,500 clean 55D integer payloads and 2,500 frames injected with arbitrary non-divisible ±128 LSB medium noise (yielding 175,000 total 32-bit outputs).  
  * Clean 55D exact integer round-trip errors: 0 / 2,500 (0.0000%).  
  * Verilog-parsed C99 versus Python bit-exact mismatches: 0 / 175,000 (0.0000%).

# **Section 2: Exploration 07C — R-CPU Mathematical Foundations Falsification Obligations 7.1–7.3**

## **2.1 Obligation 7.1 — Superposition Nonlinearity Fidelity Bound**

Physical soft-clipping G\_d(x) \= tanh(α · x) / α was evaluated across drive amplitudes α ∈ {0.05, 0.20, 0.50, 1.00, 1.50} with 300 Monte Carlo trials per evaluation point (K \= 2, R \= 0.50, \|\|a\|\| \= 1.0, bound threshold R / (2K\|\|a\|\|) \= 0.1250).

| Drive α | Scalar IQ η\_NL | PG(5, F₂) Global η\_NL | PG(5, F₂) Ch 1 \-\> Ch 4 Leak | Scalar IQ Status | PG(5, F₂) Status |
| :---- | :---- | :---- | :---- | :---- | :---- |
| 0.05 | 0.001111 | 0.000067 | 1.23e-16 | PASS | PASS |
| 0.20 | 0.016836 | 0.001107 | 1.26e-16 | PASS | PASS |
| 0.50 | 0.085689 | 0.006764 | 1.22e-16 | PASS | PASS |
| 1.00 | 0.248782 | 0.025805 | 1.20e-16 | FALSIFIED | PASS |
| 1.50 | 0.412470 | 0.052326 | 1.24e-16 | FALSIFIED | PASS |

* Structural Finding: Distributing unit-norm payloads across 56 PG(5, F₂) simplices scales peak physical amplitude down by approximately 1/√56, suppressing η\_NL by 7.9× to 16.6×. Consequently, PG(5, F₂) remains bounded well into the α \= 1.50 saturation regime where scalar IQ is falsified at α \= 1.00. Concurrently, Theorem T-18 preserves orthogonality, maintaining Ch 1 to Ch 4 harmonic cross-talk at \~1.2e-16 across all drives.

## **2.2 Obligation 7.2 — Refusal-First Safety Empirical Test**

Evaluated under N \= 20,000 conflict bursts per noise level (10,000 r \= 1 and 10,000 r \= 2, totaling 80,000 conflict bursts across σ ∈ {0.05, 0.10, 0.20, 0.35} at K \= 16\) alongside 10,000 unanimous bursts per noise level. Monitored confusion probability P\_con, erasure probability P\_erase, and partial mutation events on K₃.UNKNOWN.

* Empirical Boundary on 2I² at R \= 0.50: While Linear IQ experiences catastrophic confusion (100.00% at σ \= 0.05), 2I² at R \= 0.50 exhibits non-zero confusion under elevated noise regimes (0.0500% at σ \= 0.20; 0.1450% at σ \= 0.35). This occurs because the 600-cell minimum chord separation is 1/φ \= 0.6180, which leaves an outer margin of 0.1180 beyond R \= 0.50.  
* Resolution via 600-Cell Voronoi Radius (R \= 0.30 \< 1/(2φ) \= 0.3090) and 3-Channel 2I³ Lift:

| Noise σ | Linear IQ P\_con | 2I² (R=0.50) P\_con | 2I² (R=0.30) P\_con | 2I³ (R=0.50) P\_con | 2I³ Unam Pass (R=0.30 / R=0.50) | K₃.UNK Partial Mutations |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| 0.05 | 100.000% | 0.0000% | 0.0000% | 0.0000% | 100.00% / 100.00% | 0 |
| 0.10 | 99.990% | 0.0000% | 0.0000% | 0.0000% | 100.00% / 100.00% | 0 |
| 0.20 | 96.675% | 0.0500% | 0.0050% | 0.0000% | 91.02% / 99.99% | 0 |
| 0.35 | 78.170% | 0.1450% | 0.0150% | 0.0000% | 23.29% / 88.23% | 0 |

Lifting to 2I³ (natively mappable inside PG(5, F₂)'s zero-multiplier sub-channels) achieves 0 / 80,000 (0.0000%) conflict confusion across all evaluated σ ∈ \[0.05, 0.35\], retaining 99.99% unanimous pass at σ \= 0.20 (88.23% at σ \= 0.35) and exactly zero partial register mutations on K₃.UNKNOWN.

## **2.3 Obligation 7.3 — 3-Vertex Cross-Domain Exact-Q Cellular Sheaf H¹ Fault Quarantine**

Coupled physical domains pwr.pdn.rapl (v₀), therm.die.core (v₁, dT \= 28 · P), and acoust.vrm.coil (v₂, A \= 5 · P) over exact rational arithmetic (fractions.Fraction) with incidence coboundary matrix D₀:

D₀ \= \[\[-28, 1, 0\], \[0, \-5, 28\], \[5, 0, \-1\]\]

Properties: rank(D₀) \= 2, dim H⁰ \= 1, dim H¹ \= 1\. The exact Fredholm dual 1-cocycle is y\* \= \[5, 1, 28\]ᵀ, satisfying D₀ᵀ y\* \= 0 identically.

* Baseline Consistent State: Calibrated state \[3/4, 21, 15/4\] yields coboundary c \= \[0, 0, 0\] with pairing ⟨y\*, c⟩ \= 0, verifying global H⁰ section consistency.  
* Isolated Single-Sensor Vertex Perturbations:  
  * Acoustic (+7): c \= \[0, 196, \-7\], isolates v₂ via incident boundary edges {1, 2}.  
  * Thermal (-3): c \= \[-3, 15, 0\], isolates v₁ via incident boundary edges {0, 1}.  
  * Power (+1/2): c \= \[-14, 0, 5/2\], isolates v₀ via incident boundary edges {0, 2}.  
  * In all 3/3 cases, faults isolate uniquely with ⟨y\*, c⟩ \= 0 because all vertex-originating deviations lie within im(D₀).  
* Edge Transport and Calibration Desynchronization:  
  * Injected calibration fault on e₁ (+11): c \= \[0, 11, 0\].  
  * Evaluation of Fredholm pairing yields ⟨y\*, c⟩ \= 11 ≠ 0, proving an authentic cohomological H¹ loop obstruction that cannot be produced by any vertex state assignment.

# **Section 3: Exploration 07D — Cross-Substrate Throughline Audit & Three Emergent Branch Discoveries**

Synthesizing foundational outcomes across Explorations 01–06 (Theorems T-01 through T-20) reveals three emergent structural throughlines.

## **3.1 Branch 07D-1: The Projective Square-Law Homodyne & Analog ReLU Transistor Theorem (Theorem T-21)**

Derived from T-18, T-19, and R-CPU physical detector foundations. Across every 2-point x₅-pair within PG(5, F₂), the 28D coarse subspace V₀ ⊕ V₁ ⊕ V₂ ⊕ V₃ assigns an identical bias c\_i to both elements, whereas Channel 4 (V₄, 28D) applies differential components \[+a\_i, \-a\_i\].

* Square-Law Homodyne Multiplication:  
  * For transfer characteristic φ(x) \= x² (modeling photodiode detection, RF envelope rectifiers, or thermal Joule heating P \= I²R):  
    (c \+ a)² \- (c \- a)² \= 4 · c · a  
  * The x₅-even common energy term (c² \+ a²) is annihilated by 32-element Hadamard balance B₃₂.  
  * Verified over 500 trials across 28 parallel channels (14,000 exact integer elementwise operations c\_i · a\_i) via (R₄ᵀ · u\_B\[0:32\]) \>\> 6, yielding max exact integer error \= 0 with zero digital multipliers required across TX, Prism, or RX.  
* Physical Diode and Neural ReLU Analog Transistor Gate:  
  * Applying scalar operator φ(x) \= max(0, x) to co-biased signals constructs a 28-channel zero-multiplier multiplicative transmission gate:  
    * OPEN State (c ≥ \|a\|): Produces linear pass-through with maximum deviation of 3.27e-13 across 500 trials.  
    * CLOSED State (c ≤ \-\|a\|): Produces full output attenuation with maximum residual of 4.26e-13.  
    * ZERO-BIAS State (c \= 0): Produces exact 50% distortionless linear transmission (maximum deviation 3.34e-13) governed by the identity ReLU(a) \- ReLU(-a) \= a.

## **3.2 Branch 07D-2: Non-Abelian 2I-Valued Cellular Sheaf Cohomology on K₄ (Theorem T-22)**

Derived from T-04, T-05, and T-07. Lifts Obligation 7.3's scalar Q-sheaf into a zero-float non-Abelian binary icosahedral group (2I) gauge connection over the complete tetrahedral sensor graph K₄ (4 vertices, 6 edges, 4 triangular faces; each edge bounded by exactly 2 faces; face holonomy defined via the Wilson loop W(u,v,w) \= U\_{w-\>u} · U\_{v-\>w} · U\_{u-\>v} ∈ 2I).

* Evaluated under 1,000 non-commuting causal order-swap attacks (transposing edge transports g\_a · g\_b to g\_b · g\_a for non-commuting elements in 2I):  
  * Abelian Q-Sheaf H¹ Detection Rate: 0 / 1,000 (0.00% detection; blinded by commutativity a \+ b \= b \+ a).  
  * Non-Abelian 2I Gauge Sheaf Detection Rate: 1,000 / 1,000 (100.00% detection).  
  * Exact 1-Shot Edge Localization: 1,000 / 1,000 (100.00% accuracy, isolated precisely by the intersection of the two frustrated triangular faces).

## **3.3 Branch 07D-3: Shattering the r \= 2 Double-Byzantine Birthday Wall via 3-Channel 2I³ (Theorem T-23)**

Derived from T-04, T-13, and PG(5, F₂) multi-channel capacity. Employs three parallel zero-multiplier channels to transport three independent 2I manifolds simultaneously (2I³, spanning 12 real coordinates or 24 exact Z\[φ\] integers, establishing 1,728,000 exact reachable states).

| K | C(K,2) Pairs | 2I² Unique (Exp 04A) | 2I³ Unique (1.73M) | 2I³ r=2 vs. r=0,1 Collisions | 2I³ Min P\_sep | 2I³ 1-Shot r=2 Loc (σ \= 0.10 / 0.20) |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| 16 | 120 | 119 / 120 | 120 / 120 | r0=0, r1=0 | 0.6180 (1/φ) | 100.00% / 100.00% |
| 32 | 496 | 468 / 496 | 495 / 496 | r0=0, r1=0 | 0.0000 | 99.85% / 99.80% |
| 64 | 2,016 | 1,879 / 2,016 | 2,013 / 2,016 | r0=0, r1=0 | 0.0000 | 99.85% / 99.95% |
| 100 | 4,950 | 3,978 / 4,950 | 4,944 / 4,950 | r0=0, r1=0 | 0.0000 | 99.80% / 100.00% |

At K \= 100 concurrent emitters (encompassing 4,950 candidate simultaneous double faults), 2I³ exhibits zero structural collisions against r \= 0 or r \= 1 signatures, maintaining 99.80% to 100.00% 1-shot simultaneous double-Byzantine localization using 24 exact Z\[φ\] integers.