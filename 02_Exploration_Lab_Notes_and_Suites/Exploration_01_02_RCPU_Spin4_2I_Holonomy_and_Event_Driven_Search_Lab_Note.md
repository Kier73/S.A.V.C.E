# **Exploration 01–02 Lab Note — R-CPU Triplet S³ Equator Guard, Exact 2I Barrington Circuits, Zero-Float Spin(4) \= 2I × 2I Holonomy Consensus, and Event-Driven Resonant-to-Search Architecture**

## **Metadata & Execution Provenance**

* **Date:** December 9, 2026  
* **Folder:** [Substrate Agnostic Virtual Computation Explorations](https://drive.google.com/drive/folders/13RhYkoC7zTMyn4tpufvx8ADlvya4Sqej)  
* **Master Index:** [00\_SAVCE\_Master\_Index\_and\_Continuity\_Log](https://docs.google.com/document/d/1hGXeSwteIxio1GDS-jlZiJl00aLFCSiKHdWOjiCdt8I/edit)  
* **Reproducible Evidence & Patch Archive:** [savce\_explorations\_01\_02\_suite.zip](https://drive.google.com/file/d/17pfTPgTtCdR5yzKyZZtKzcBBIsyktmwc/view)  
* **Target Repository Audited:** `kier73/r-cpu` (commit `73d5299dd729dce91cbe17b1bcb629bc4c95db5b`)  
* **Cross-Corpus Anchors:** `conn03_su2_5adic_rcpu_fabric_report.md`, `rcpu_m17_link_calibrator.py`, RE-001/RE-002 (`resonance_equivalence.py`, `active_resonance.py`), V.I.P `WeakFormLocalRGAtlas`, Lab Note 02 & Lab Note 06  
* **Execution Host:** Linux 4.19.0-gvisor x86\_64, Python 3.10.16  
* **Baseline R-CPU Test Suite:** 73 / 73 PASS (0.648 s)  
* **Patched R-CPU Test Suite:** 76 / 76 PASS (0.544 s)  
* **Master Zero-Float Receipt (`savce.explorations-01-02-evidence.v1`):** `8c9f84404ca47e41e5048719710946eb01f26729934d11c3a58ea6e852d8220b` (`contains_float == False`)

# **Section 1: Triplet-0.1 Double-Cover (S³ vs. SO(3)) & Equator Discontinuity Audit (`rcpu/triplet.py`)**

## **1.1 Full 10-Opcode SO(3) Equivariance Check**

We evaluated antipodal quaternion pairs R and \-R across all 10 `QuaternionOpcode` implementations within `TripletProgram`. In physical SO(3) kinematics, R and \-R represent identical spatial orientations (`assess_return` classifies the transition as IDENTITY with 0.000e+00 rad residual), despite separating by a geodesic distance of 2π rad on the unit 3-sphere S³.

* **SO(3)-Equivariant (8 opcodes, `pair_norm` \= 0.000e+00 rad, status `IDENTITY`):** `IDENTITY`, `COLLAPSE`, `CONSTANT`, `CONJUGATE`, `LEFT_MULTIPLY`, `RIGHT_MULTIPLY`, `PHASE_LEFT`, `PHASE_RIGHT`.  
* **Signed-S³ Non-Equivariant (2 opcodes, status `DIVERGE`):**  
  * `SCALAR_PHASE`: Non-equivariant due to direct dependence on quaternion scalar projection (`pair_norm` \= 1.928 rad at the nominal evaluation state; peaks at 2 · gain\_rad \= 3.000 rad at w \= ±1, and identically vanishes at w \= 0).  
  * `HEMISPHERE_SELECT`: Discontinuous branch selector conditioned on sign(w) (`pair_norm` \= 1.622 rad; induces an abrupt branch inversion across w \= 0).

## **1.2 Equator Discontinuity Blind Spot & Exact Spherical-Cap Guard**

When `HEMISPHERE_SELECT` switches between the identity operation (1, 0, 0, 0\) and a π-rotation (0, 1, 0, 0\) along the trajectory q(δ) \= (sin(δ/2), cos(δ/2), 0, 0), numerical finite-difference estimation `estimate_feistel_round_amplification(step_rad=1e-5)` reports a benign amplification gain of 1.00 at δ \= 2.00e-5 rad (where q.w \= 1.000e-5). However, an admissible physical input perturbation of 3.0e-5 rad (substantially below the standard contract bound `max_input_error_rad` \= 0.05) causes q.w to cross zero, triggering a full π \= 3.141593 rad branch jump (`DIVERGE`).

Exact geometric condition: On S³, the geodesic distance from a state quaternion q to the equator {w \= 0} is arcsin(\|q.w\|). An SO(3) physical perturbation bounded by ε\_in displaces q along S³ by at most ε\_in / 2\. Therefore, an uncontrolled sign flip across the equator is strictly impossible if and only if  
\|q.w\| \> sin(ε\_in / 2).

Monte Carlo stress validation was executed across N \= 10,000 trials (50% concentrated equator-stressing, ε\_in \= 0.02 rad, guard threshold sin(0.01) \= 0.010000):

* **Unprotected `HEMISPHERE_SELECT`:** 408 / 10,000 (4.08%) silent `DriftContract` breaches where local error exceeded admissible bounds.  
* **Equator-Guarded `HEMISPHERE_SELECT` (\|q.w\| ≤ sin(ε\_in / 2\) → `DEFER`):** 0 / 10,000 (0.0000%) silent breaches; 2,809 conservative deferrals executed to protect downstream contract invariants.

# **Section 2: Exact Reversible Barrington Circuits in TwoIInterpreter (2I over Z\[φ\])**

We audited `two_i_group()` and `two_i_multiplication_table()` in `rcpu/triplet.py` to evaluate the algebraic structure of the binary icosahedral group 2I embedded in doubled golden ring coordinates Z\[φ\] \= {a \+ b·φ : a, b ∈ Z}, where φ \= (1 \+ √5) / 2:

* The group consists of \|2I\| \= 120 exact unit quaternions. Every element g ∈ 2I evaluates as a direct single commutator \[h, k\] \= h · k · h⁻¹ · k⁻¹, confirming \|\[2I, 2I\]\| \= 120 (2I is a perfect group).  
* **Order distribution:** {order 1: 1, order 2: 1, order 3: 20, order 4: 30, order 5: 24, order 6: 20, order 10: 24}.  
* **Honest Double-Cover Finding:** Commutators of order-5 elements inside 2I yield elements of orders {1: 48, 6: 120, 10: 120}—never order 5\. Because 2I is the non-split central double cover of the alternating group A₅ by {±1}, self-conjugate Barrington branch recursion cannot close at order 5\. Instead, recursion closes strictly at order 10 (trace 2w \= φ, exact coordinate pair (0, 1)), with explicit verified conjugators u · c · u⁻¹ \= a and v · c · v⁻¹ \= b located in 2I.

Executing inside the unmodified `rcpu.triplet.TwoIInterpreter` (interleaving constant group multiplications with identity permutations on dual registers):

* **2-input reversible Barrington AND (8 Feistel rounds):** 4 / 4 PASS forward & reverse, exact `PhaseClock` restoration (1.25 → 1.25).  
* **2-input universal reversible Barrington NAND (10 Feistel rounds):** 4 / 4 PASS forward & reverse.  
* **3-input nested Barrington AND((x₁ & x₂) & x₃) (28 Feistel rounds):** 8 / 8 PASS forward & reverse.

# **Section 3: Passive Thermal Capture, 4-Regime RC Observability & PSA-0.1 vs. V.I.P Weak-Form Slope**

## **3.1 Live Remote gVisor Passive Capture (`rcpu.thermal`)**

* Executed `capture_passive_session(sample_count=10, interval_s=0.1)`, `write_capture`, and `read_capture` on Linux 4.19.0-gvisor x86\_64.  
* **Virtualization Boundary:** `/sys/class/thermal` and `/sys/class/powercap` are virtualized out of the sandbox (0 thermal zones, 0 RAPL domains reported). In contrast, `/proc/stat` CPU busy fractions read cleanly (nominal load captured at 0.0 idle). Monotonic cadence jitter around the 100.0 ms target demonstrated stable runtime characteristics: min \= 101.17 ms, median \= 101.38 ms, max \= 101.96 ms.  
* **Tamper Proofing:** A single-character modification to the telemetry stream triggered immediate validation failure (`ValueError: capture sample digest mismatch`), confirming receipt integrity.

## **3.2 First-Order Thermal RC Baseline Across 4 Physical Regimes**

Validation trials ran across 20 random seeds per regime with an initial train fraction of 0.70:

| Regime | Mean RC Test RMSE | Mean Persistence RMSE | RC Wins | Median Fitted τ | Structural Verdict |
| :---- | :---- | :---- | :---- | :---- | :---- |
| **A. Matched 1-RC (τ \= 15 s)** | 0.0523°C | 0.4376°C | 20 / 20 | 15.6 s | Exact parameter & prediction recovery |
| **B. 2-RC Hidden Chassis (Stationary)** | 0.4623°C | 0.6580°C | 20 / 20 | 8.4 s | Beats persistence, but RMSE degrades 8.8× due to unmodelled slow mode |
| **C. 2-RC Hidden Chassis (Load Shift)** | 0.3343°C | 0.7534°C | 20 / 20 | 29.2 s | 1-step conditioning on T\_k masks chassis drift while biasing τ by \~5× |
| **D. Fan-Kick Regime Switch (t \= 145 s)** | 0.8183°C | 0.5837°C | 0 / 20 | 15.6 s | Catastrophic inversion (RE-001 delayed-impostor boundary) |

## **3.3 PSA-0.1 Endpoint Slope vs. V.I.P Weak-Form Integral Slope**

Evaluation of polynomial test function φ₂(τ) \= (1 \- τ²)² against jittered sample timestamps (±15% uniform jitter, 300 Monte Carlo trials per configuration, 0 / 3,600 bound violations):

| Window W | Noise σ | PSA-0.1 RMSE | Weak-Form RMSE | RMSE Cut | PSA Interval Bound | WF Interval Bound | Curved RC Bias (PSA vs. WF) |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| **W \= 5** | 0.18 | 0.05761 | 0.13005 | \-125.7% | 0.27033 | 0.57557 | \-0.00433 vs. \-0.00108 (4.0× less) |
| **W \= 11** | 0.18 | 0.02627 | 0.02402 | \+8.6% | 0.10807 | 0.20612 | \-0.02224 vs. \-0.00887 (2.5× less) |
| **W \= 21** | 0.18 | 0.01251 | 0.00837 | \+33.1% | 0.05399 | 0.10164 | \-0.06481 vs. \-0.02704 (2.4× less) |
| **W \= 41** | 0.18 | 0.00656 | 0.00287 | \+56.2% | 0.02700 | 0.05067 | \-0.14224 vs. \-0.05836 (2.4× less) |

**Architectural Takeaways:**

1. PSA-0.1 endpoint differencing provides L₁-optimal performance for worst-case adversarial interval bounds (1.9× tighter across all tested window lengths W) and dominates on short observation windows (W \< 11).  
2. The V.I.P weak-form integral estimator φ₂ dominates decisively on noisy stochastic sequences (W ≥ 21, cutting empirical RMSE by 33% to 56%) and suppresses curvature-induced midpoint bias along nonlinear thermal trajectories by 2.4× to 4.0×.

# **Section 4: Scaling Zero-Float 2I & Spin(4) \= 2I × 2I Holonomy Consensus (K \= 5..100) \+ libm17 Golay(24,12,8)**

## **4.1 Single-Generator vs. Aperiodic Single-2I Scaling**

The chord distance spectrum for the 600-cell polytope embedded in S³ evaluates across the discrete set:  
{0.618034, 1.0, 1.175571, 1.414214, 1.618034, 1.732051, 1.902113, 2.0}.

* **Single-Generator 2I Saturation:** Because \-1 ∈ 2I is central, cyclic conjugation sequences of the form u₀^p · u₁ · u₀^(-p) factor through the projective quotient 2I / {±1} ≅ A₅ (maximum element order 5). This algebraic ceiling limits unique single-shot Byzantine holonomy signatures to 5, resulting in degraded fault localization (62.5% localization at K \= 8 emitters).  
* **Aperiodic 2I Sequences (Thue-Morse 2-gen / TM×RS 4-gen / LCG Hash-2I):** Aperiodic word sequences fully bypass the period-5 ceiling up to K \= 16 emitters (16/16 unique signatures, minimum pairwise distance D\_r1 \= 1.0000, separation margin P\_sep \= 0.6180, 0.000% signature leakage, 100.00% localization at noise σ \= 0.10, and 99.78% at σ \= 0.20). In contrast, continuous SU(2) orthogonal-equator schedules under `conn03` achieve only 69.43% localization at K \= 16, σ \= 0.10.  
* **Finite-Group Boundary on Single 2I (\|2I\| \= 120):** Scaling beyond K \= 16 on a single 2I manifold exposes birthday collisions across the 120 available group elements (yielding 30/32 unique signatures at K \= 32, 56/64 at K \= 64, and 76/100 at K \= 100). Multi-dissenter collision rates reach 1.60% to 3.33% for r ∈ {2, 3}, bounded by the theoretical random collision floor of 2 / 120 \= 1.67%. Static vote schedules (`sched1 = [c] * K`) cause period-5 aliasing under majority-1 bit configurations at K \= 32 (12 / 24 votes mis-localized to emitter \#0).

## **4.2 Zero-Float Spin(4) \= 2I × 2I Product Gate**

Consensus is lifted to dual parallel 2I channels:

(q\_A, q\_B) ∈ 2I × 2I \= Spin(4)

This formulation establishes an exact bridge to the Spin(4) geometry utilized in `resonance_atlas.py`. Enforcing joint acceptance where both independent channels fall within geodesic radius R\_ch \= 0.50 completely eliminates the birthday collision wall and suppresses pairwise collisions up to K \= 100:

| Emitters K | Unique r=1 | Joint D\_r1 | Joint P\_sep | r=2 Collision % | r=3 Collision % | 1-Shot Localization (σ \= 0.20) |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| **16** | 16 / 16 | 1.4142 | 1.1756 | 0.000% | 0.000% | 100.00% |
| **32** | 32 / 32 | 0.8740 | 0.8740 | 0.000% | 0.033% | 100.00% |
| **64** | 64 / 64 | 0.8740 | 0.6180 | 0.000% | 0.033% | 99.98% |
| **100** | 100 / 100 | 0.8740 | 0.6180 | 0.000% | 0.033% | 99.98% |

*(Reference Baseline: `conn03` continuous SU(2) orthogonal-equator drops to 39.47% localization at K \= 32, σ \= 0.10 due to 1D great-circle packing density decaying as O(1/K).)*

## **4.3 Symmetric Aperiodic Spin(4) \+ libm17 Golay(24,12,8) Chase-II Integration**

Assigning both s0 and s1 to independent, deterministic aperiodic LCG schedules over 2I × 2I eliminates vote-pattern aliasing. Across all 12 operational permutations of K ∈ {16, 32, 64, 100} and channel noise σ ∈ {0.05, 0.10, 0.20}:

* **Unanimous 0xA5A payload:** 24 / 24 codeword symbols authorized; exact Chase-II soft decoding produces `0xa5a` (`TRUE`).  
* **Byzantine Fault Injection (emitter \#(K-3) corrupts stream with 0x5A5):** 24 / 24 corrupted symbols rejected, 0 leakage to output register, and the Byzantine source was isolated with 24 / 24 votes (100.0% precision) at K \= 100, σ \= 0.20.  
* **Verified Schedule Seeds:** K \= 16 (seed 749046, D\_r1 \= 1.176), K \= 32 (seed 790749, D\_r1 \= 1.000), K \= 64 (seed 617142, D\_r1 \= 0.874), K \= 100 (seed 338949, D\_r1 \= 0.618).

# **Section 5: Event-Driven Resonant Receiver → Explicit Runtime Search Architecture**

**Telemetry Benchmark Profile:** 400 ticks across 20 evaluation seeds consisting of Stationary Regime A (t \= 0..149, τ \= 15 s, eq \= 35 \+ 28u) subjected to 3 injected 4.5σ single-tick spikes; Fan-Kick Regime B transition (t \= 150..324, τ \= 6 s, eq \= 32 \+ 14u); Byzantine emitter \#7 fault injection across a 16-emitter Spin(4) consensus quorum (t \= 250..324); and High-Load Regime C transition (t \= 325..399, τ \= 10 s, eq \= 40 \+ 22u).

## **Failure Modes and Structural Pivot**

* **Naive V1 Failure (Unclipped CUSUM \+ Uncertified Recompilation):** Achieved full RMSE of 0.5660°C (inferior to Always-Passive compiled tracking at 0.5199°C) with 4.55 false alarms per 150 ticks in Regime A. Root causes:  
  1. Unfiltered 4.5σ transient spikes propagated into the lag term T\_obs\[t-1\] on subsequent cycles, tripping the CUSUM detector.  
  2. Unchecked parameter re-fitting over contaminated 14-tick windows corrupted the compiled passive model prior.  
* **Event-Driven V2 Architecture (Huber-Clipped CUSUM \+ Certified Held-Out Gating \+ Spin(4) Consensus):**  
  * *Mismatch Metric:* Normalized error is bounded prior to accumulation:  
    z\_clip \= min(3.0, \|T\_obs\[t\] \- pred\| / σ\_nom)  
    S\_t \= max(0, S\_{t-1} \+ (z\_clip \- 1.4))  
    The trip threshold is set to h \= 6.5. A single-tick 4.5σ spike and its reflection contribute at most 2 · (3.0 \- 1.4) \= 3.2 \< 6.5, eliminating isolated false triggers.  
  * *Certified Recompilation Gate:* Upon triggering, the system falls back to a 0-order persistence baseline during the observation window. A candidate RC fit across 14 samples must demonstrate superior prediction accuracy against the existing compiled prior on 6 held-out validation samples before runtime activation.  
  * *Quorum Isolation:* Spin(4) quorum faults are isolated and quarantined within a single tick, preventing spurious thermal search triggers.

| Architecture | Full RMSE | Post-Switch RMSE | Search Fits / Run (Duty %) | Compute Cut vs. Active | Phase-1 False Alarms | Shift Latency (S1 / S2) | Byzantine Quarantine |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| **Always-Passive Compiled** | 0.5199°C | 0.6343°C | 0.00 (0.00%) | — | 0.00 | Missed (0 / 20\) | None |
| **Always-Active Explicit Search** | 0.2026°C | 0.0980°C | 380.00 (95.24%) | 1.0× | — | Continuous | None |
| **Naive V1 (Unclipped, Uncertified)** | 0.5660°C | — | 1.85 (0.46%) | 205.4× (unstable) | 4.55 / 150 | 0.00 / 1.90 ticks | 20 / 20 (100%) |
| **Event-Driven V2 (Huber \+ Certified)** | 0.3211°C | 0.2065°C | 5.30 (1.33%) | 71.7× | 1.05 / 150 | 3.10 / 3.00 ticks | 20 / 20 (100%) |

*Telemetry Summary for V2:* 86 valid updates certified; 20 ill-conditioned fits rejected by the held-out validation check, preventing prior pollution.

# **Section 6: Verified Patch Summary for kier73/r-cpu (`rcpu_triplet_s3_equator_guard.patch`)**

The remediation patch is archived in `savce_explorations_01_02_suite.zip` and verified against `kier73/r-cpu`:

1. **State Guard Hook (`rcpu/triplet.py`):** Added optional `state_guard: Callable[[Quaternion, float], bool] | None = None` and `accepts_state_uncertainty()` interface method to `TripletInstruction`. The condition is evaluated during `TripletInterpreter.execute()` in parity with `accepts_phase()`.  
2. **Equator Margin Computation:** Implemented `is_so3_equivariant` property, dynamic margin bounds:  
   equator\_margin(input\_error\_bound\_rad) \= sin(min(π, ε\_in) / 2\)  
   and uncertainty propagation on `ProgramInstruction`. These hooks ensure that `compile()` routes `HEMISPHERE_SELECT` executions to `ReturnStatus.DEFER` whenever ε\_in \> 0 and \|q.w\| ≤ sin(ε\_in / 2), while preserving exact evaluation paths when ε\_in \= 0\.  
3. **Regression Test Suite:** Executed test suite covering all 73 existing base unit tests alongside 3 newly incorporated verification suites (`S3EquatorGuardRegressionTests`):  
   **76 / 76 PASS (0.544 s, exit code 0\)**

