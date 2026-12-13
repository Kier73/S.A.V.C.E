# **Exploration 09 Lab Note — Complete Dual-Side Sylvester FWHT-64 Prism Factorization, 600-Cell Continuous-Medium K₄ Sheaf Immunity (Theorem T-26), and Dynamic Non-Abelian DLS-1 Bianchi Conservation & 1-Shot Nilpotent Self-Healing (Theorem T-27)**

## **Technical Metadata Block**

* **Date:** December 9, 2026  
* **Folder:** 02\_Exploration\_Lab\_Notes\_and\_Suites inside Substrate Agnostic Virtual Computation Explorations  
* **Master Index:** [00\_SAVCE\_Master\_Index\_and\_Continuity\_Log](https://docs.google.com/document/d/1hGXeSwteIxio1GDS-jlZiJl00aLFCSiKHdWOjiCdt8I/edit)  
* **Theorem Compendium:** [SAVCE\_Theorem\_Compendium\_v1.0](https://docs.google.com/document/d/1xdQQv3xLdu7_6A2gVQuFd0qI7nZO_IrMy6KHKU_ommA/edit)  
* **Agent Function Guide:** [SAVCE\_Throughline\_Audit\_and\_Agent\_Function\_Guide\_v1.0](https://docs.google.com/document/d/1Ig2ZIURcuClLxGmH0u37JXUTfggr5mSnzke0B2efA-I/edit)  
* **Reproducible Archive:** savce\_exploration\_09\_suite.zip (contains savce\_exploration\_09\_evidence.json, savce\_dual\_fwht\_prism\_codec.c, savce\_pg5\_fwht64\_forward.v, savce\_k4\_2i\_self\_healer.v, savce\_09c\_fwd64\_verify.c, savce\_09c\_healer\_verify.c, README\_SUITE\_09.txt)  
* **Execution Host:** Linux 4.19.0-gvisor x86\_64, Python 3.10.16, GCC 12.2.0 (-O3 \-Wall \-Wextra \-Werror \-std=c99)  
* **Master Zero-Float Receipt (savce.exploration-09-evidence.v1):** 62e3bac3d0cb6ce4850d913183d1e5fdfcd23d176360b9a2c79bc4ee9ea0ceff (contains\_float \== False)

# **Section 1: Exploration 09A — Dual-Side Sylvester FWHT-64 Factorization & Physical-Medium 600-Cell K₄ Sheaf Immunity (Theorem T-26)**

## **1.1 Complete Pure-Arithmetic Dual-Side FWHT-64 Factorization of Forward Prism I₆₃**

The forward PG(5, F₂) geometric incidence matrix satisfies the discrete character identity:

I₆₃\[h, p\] \= (1 \+ (-1)^(h · p)) / 2

Embedding an arbitrary 63D input vector u\_A into a 64-element sequence u\_pad with u\_pad\[0\] \= 0 allows exact reconstruction of the incidence transformation via a single 64-point Sylvester Fast Walsh-Hadamard Transform (FWHT-64). This entirely eliminates ROM lookup tables, hardware multipliers, and dynamic permutation networks.

* **Pure-Arithmetic Input Addressing:** The 56 data points P₅₆ map contiguously to indices w\[8..63\]. The flag points map to dyadic powers w\[4..7\], w\[2..3\], and w\[1\].  
* **Pure-Arithmetic Output Addressing:** Total sum S \= w\[0\] is produced directly at the DC tap:  
  * H₃₂ (B₃₂, 32 outputs): u\_B\[r\] \= (S \+ w\[2r \+ 1\]) \>\> 1 (all odd indices)  
  * H₁₆ (B₁₆, 16 outputs): u\_B\[32 \+ r\] \= (S \+ w\[4r \+ 2\]) \>\> 1 (indices ≡ 2 mod 4\)  
  * H₈ (B₈, 8 outputs): u\_B\[48 \+ r\] \= (S \+ w\[8r \+ 4\]) \>\> 1 (indices ≡ 4 mod 8\)  
  * H₇ (B₇, 7 outputs): u\_B\[56 \+ r\] \= (S \+ w\[8(r \+ 1)\]) \>\> 1 (indices ≡ 0 mod 8\)  
* **Exact Verification:**  
  * 1,000 arbitrary non-zero-mean 63D integer vectors: max\_err \= 0\.  
  * 1,000 zero-mean 63D integer vectors (w\[0\] \== 0): max\_err \= 0\.  
  * Forward addition/subtraction operations drop from 1,953 (63 × 31\) to 384 (zero-mean) or 447 (general-mean), achieving a 5.09× and 4.37× reduction respectively, requiring 0 ROM bytes.  
* **Compiled Zero-Float C99 Dual-FWHT Homodyne ReGLU Benchmark (savce\_dual\_fwht\_prism\_codec.c):**  
  * Bit-exact verification: 0 / 1,000 forward-inverse round-trip errors; 0 / 280,000 Homodyne ReGLU mismatches.  
  * Throughput: 1,339,473 blocks/s over 500,000 28D blocks (373.28 ms), representing a 2.05× acceleration over Exploration 08A's naive matrix prism (652,719 blocks/s) with zero ROM usage.

## **1.2 Exposing the Scalar-Index K₄ SNR Cliff & Proving 600-Cell Quaternion-Encoded K₄ Sheaf Immunity in B₃₂**

Auditing discrete scalar-index K₄ sheaf encodings (indices 0..119 in B₁₆\[8..13\]) under additive channel noise σ\_w and 4-bit INT4 quantization demonstrated catastrophic failure: any single LSB perturbation flips index k to k ± 1, producing an unrelated binary icosahedral element in 2I.

By mapping all 6 gauge edges of K₄ directly to 4D unit 600-cell quaternions within B₃₂ (occupying 6 × 4D \= 24 of 28 dimensions) alongside Voronoi nearest-vertex decoding and a refusal threshold R\_vor \= 0.30 \< 1/(2φ) \= 0.3090, physical-medium noise immunity is guaranteed.

| Medium Regime | Scalar K₄ Clean FP | Scalar K₄ Attack Loc | 600-Cell K₄ Clean FP | 600-Cell K₄ Clean K₃ Refuse | 600-Cell K₄ Attack Loc |
| :---- | :---- | :---- | :---- | :---- | :---- |
| Clean (σ\_w \= 0.00) | 0 / 500 (0.0%) | 500 / 500 (100.0%) | 0 / 500 (0.00%) | 0 / 500 (0.0%) | 500 / 500 (100.0%) |
| Noise σ\_w \= 0.01 | 483 / 500 (96.6%) | 34 / 500 (6.8%) | 0 / 500 (0.00%) | 0 / 500 (0.0%) | 500 / 500 (100.0%) |
| Noise σ\_w \= 0.03 | 500 / 500 (100.0%) | 1 / 500 (0.2%) | 0 / 500 (0.00%) | 0 / 500 (0.0%) | 500 / 500 (100.0%) |
| Noise σ\_w \= 0.06 | 500 / 500 (100.0%) | 0 / 500 (0.0%) | 0 / 500 (0.00%) | 0 / 500 (0.0%) | 500 / 500 (100.0%) |
| Noise σ\_w \= 0.10 | 500 / 500 (100.0%) | 0 / 500 (0.0%) | 7 / 500 (1.40%) | 66 / 500 (13.2%) | 403 / 500 (80.6%) |
| Noise σ\_w \= 0.15 | 500 / 500 (100.0%) | 0 / 500 (0.0%) | 71 / 500 (14.20%) | 333 / 500 (66.6%) | 102 / 500 (20.4%) |
| Noise σ\_w \= 0.20 | 500 / 500 (100.0%) | 0 / 500 (0.0%) | 63 / 500 (12.60%) | 428 / 500 (85.6%) | 15 / 500 (3.0%) |
| B-side 4-bit INT4 | 499 / 500 (99.8%) | 1 / 500 (0.2%) | 0 / 500 (0.00%) | 0 / 500 (0.0%) | 500 / 500 (100.0%) |

* **Empirical Boundary Analysis:** Across σ\_w ∈ \[0.00, 0.06\] and standard B-side INT4 quantization, the 600-cell K₄ embedding maintains 0.00% false positive rates under clean traffic and 100.0% causal order-swap localization. At σ\_w ≥ 0.10 per coordinate (4D Euclidean noise standard deviation \= 0.20, 3σ ≈ 0.60 ≈ 1/φ \= 0.618), noise vectors begin crossing the Voronoi boundary into adjacent 600-cell vertices, leading to 1.40% false positives at σ\_w \= 0.10 and transitioning to an 85.6% safe fail-closed state (K₃.UNKNOWN refusal) at σ\_w \= 0.20.

# **Section 2: Exploration 09B — Dynamic Non-Abelian DLS-1 Evolution, Discrete Bianchi Identity & 1-Shot Nilpotent Self-Healing (Theorem T-27)**

## **2.1 Exact Discrete Non-Abelian Bianchi Identity on K₄**

For any arbitrary 2I⁶ connection U \= (e₀, e₁, e₂, e₃, e₄, e₅) defined on the 1-skeleton of K₄, let the triangular face holonomies (Wilson loops) be defined as:

W₀ \= e₁⁻¹ · e₃ · e₀  
W₁ \= e₂⁻¹ · e₄ · e₀  
W₂ \= e₂⁻¹ · e₅ · e₁  
W₃ \= e₄⁻¹ · e₅ · e₃

Transporting W₃ to basepoint 0 via e₀ yields W₃^(0) \= e₀⁻¹ · W₃ · e₀. The total boundary product around the 3-simplex satisfies:

W₀⁻¹ · W₂⁻¹ · W₁ · W₃^(0) \= 1 ∈ 2I

This discrete Bianchi identity holds unconditionally across all configurations. Verification test: 10,000 / 10,000 (100.00%) bit-exact identity evaluations across uniformly random 2I⁶ assignments.

## **2.2 Dynamic Non-Abelian DLS-1 Conjugacy Conservation & 1-Shot Nilpotent Surgery**

Under dynamic, time-varying local vertex gauge transformations U\_{t+1}(u → v) \= g\_v(t) · U\_t(u → v) · g\_u(t)⁻¹:

* **Flatness Invariance:** Flat connections remain strictly flat over arbitrary transformation sequences (1,000 / 1,000 trials evaluated across 20 dynamic gauge updates).  
* **Conjugacy Class Invariance:** Each triangular Wilson loop transforms strictly by conjugation: W\_{t+1} \= g\_u · W\_t · g\_u⁻¹. The zero-float trace 2w \= (a, b) in Z\[φ\] is an invariant scalar across all 9 conjugacy classes of 2I (1,000 / 1,000 trials). Consequently, local gauge transformations cannot create, obscure, or cancel causal holonomy obstructions.  
* **1-Shot Nilpotent Surgery H(U):** Upon single-edge corruption, computing the inverse holonomy over the affected cycle allows instant edge reconstruction:  
  * e₀ ← e₀ · W₀⁻¹  
  * e₁ ← e₁ · W₀  
  * e₅ ← e₅ · e₃ · W₃⁻¹ · e₃⁻¹

This surgery recovers the uncorrupted base connection U\_ref in a single evaluation without determining the global vertex gauge fields:

* Tested across 1,000 trials following 20 dynamic gauge twists: 1,000 / 1,000 exact fault edges isolated; 1,000 / 1,000 pre-fault reference states U\_ref restored; 1,000 / 1,000 global flatness states re-established (W₀ \= W₁ \= W₂ \= W₃ \= 1).

## **2.3 Honest 2-Edge Collusion Boundary on K₄ vs. Structural Immunity on K₅**

During verification suite development, an audit catch was logged: sampling via rng.integers(1, 120\) accidentally included the identity element (index 119 in two\_i\_group()), introducing two zero-fault test vectors. Enforcing indices strictly within the 119 non-identity elements isolated the boundary behaviors:

| Attack Class | K₄ (4V, 6E, 4F) Refused | K₄ 1-Edge Mimic | K₅ (5V, 10E, 10F) Refused | K₅ 1-Edge Mimic |
| :---- | :---- | :---- | :---- | :---- |
| Random 2-Edge Faults (2,000 trials) | 1,980 / 2,000 (99.00%) | 20 / 2,000 (1.00%) | 2,000 / 2,000 (100.00%) | 0 / 2,000 (0.00%) |
| Adversarial Face-Canceling Collusion (500 trials, W(0,1,2)=1) | 0 / 500 (0.00%) | 500 / 500 (100.00%) | 500 / 500 (100.00%) | 0 / 500 (0.00%) |

* **K₄ Topological Degeneracy:** The 1.00% mimic rate in K₄ corresponds to adjacent edge-pair perturbations that cancel across their shared face (approximately 1/119 probability). In adversarial face-canceling collusion, K₄ misinterprets the 2-edge fault as an uncorrupted single-edge displacement on e₄, which heals to a valid flat gauge configuration that is gauge-equivalent to vertex-1 re-gauging rather than pre-fault U\_ref.  
* **K₅ Rigidity Guarantee:** In K₅ (5 vertices, 10 edges, 10 triangular faces), every edge pair is bounded by at least two distinct faces. An adversarial 2-edge cancellation across one face induces curvature across 4 adjacent faces, completely separating 2-edge collusion from single-edge fault signatures (which trigger exactly 3 frustrated faces).

# **Section 3: Exploration 09C — Zero-Multiplier Verilog-2001 Forward FWHT-64 & Autonomous K₄ Self-Healer Silicon**

## **3.1 Combinational Forward PG(5, F₂) Prism (savce\_pg5\_fwht64\_forward.v)**

* **Architecture:** Synthesizable pure combinational forward incidence operator implemented in Verilog-2001 (31,013 bytes, SHA-256 verified).  
* **Resource Utilization:** 447 addition/subtraction nodes, 0 hardware multipliers, 0 ROM tables, and 0 sequential latches.  
* **Verification:** Validated using Verilog-to-C structural parsing compiled via GCC C99 (-O3 \-Werror) against 2,000 arbitrary 63D integer input frames (126,000 scalar outputs): 0 / 126,000 mismatches.

## **3.2 1-Shot Nilpotent Self-Healing K₄ Gauge Core (savce\_k4\_2i\_self\_healer.v)**

* **Architecture:** Synthesizable combinational self-healing engine (7,859 bytes, SHA-256 verified) operating on binary icosahedral connections in 2I.  
* **Addressing & Logic:** Employs shift-subtract BRAM address mapping ((a \<\< 7\) \- (a \<\< 3\) \+ b) with 0 multipliers and 0 latches.  
* **Interface Specification:**  
  * heal\_status \[1:0\]: 2'b00 \= FLAT, 2'b01 \= HEALED\_1SHOT, 2'b10 \= REFUSE\_MULTI\_EDGE.  
  * isolated\_edge \[2:0\]: Index of corrected edge (0..5).  
  * e0\_out..e5\_out \[6:0\]: Healed output group elements in 2I. Multi-edge corruptions trigger fail-closed suppression, preventing corrupted state emissions.  
* **Verification:** Validated across 3,000 clean, single-edge, and double-edge fault regimes (24,000 total output bytes) against compiled C99 testbenches: 0 / 24,000 mismatches.

