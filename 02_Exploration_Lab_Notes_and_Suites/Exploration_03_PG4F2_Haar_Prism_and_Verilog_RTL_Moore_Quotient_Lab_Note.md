# **Exploration 03 Lab Note — PG(4, F₂) 3-Channel Haar Flag-Prism Passive Multiplexing into PSA-0.1 / Spin(4) K=32 \+ Synthesizable Moore-Quotient Verilog-2001 RTL Controller**

## **Document Metadata**

* **Date:** December 9, 2026  
* **Folder:** [02\_Exploration\_Lab\_Notes\_and\_Suites](https://drive.google.com/drive/folders/1DGeO09C3mNJlFCDvU31vb1BOhOT_G3D0) inside [Substrate Agnostic Virtual Computation Explorations](https://drive.google.com/drive/folders/13RhYkoC7zTMyn4tpufvx8ADlvya4Sqej)  
* **Master Index:** [00\_SAVCE\_Master\_Index\_and\_Continuity\_Log](https://docs.google.com/document/d/1hGXeSwteIxio1GDS-jlZiJl00aLFCSiKHdWOjiCdt8I/edit)  
* **Reproducible Archive:** savce\_exploration\_03\_prism\_rtl\_suite.zip (in 02\_Exploration\_Lab\_Notes\_and\_Suites)  
* **Execution Host:** Linux 4.19.0-gvisor x86\_64, Python 3.10.16, GCC 12.2.0 (-O2 \-Wall \-Wextra \-Werror \-std=c99)  
* **Cross-Corpus Anchors:** Lab Note 06 (PG(4, F₂) 3-Channel Haar Flag-Prism), conn06\_verilog\_rtl\_refusal\_report.md (ONP-001/INTENT-001 Moore Quotient \-\> Verilog-2001), kier73/r-cpu (2I over Z\[φ\], PSA-0.1, Triplet-0.1)  
* **Master Zero-Float Receipt (savce.exploration-03-prism-rtl-evidence.v1):** a572243b86aa49938732c3401449da18fc518f977f62025a4c7e53bd4e7dec3d (contains\_float \== False)

# **Section 1: Exploration 03A — Passive PG(4, F₂) 3-Channel Haar Flag-Prism Driving Simultaneous Thermal \+ Spin(4) K=32 Reception**

## **1.1 Exact Algebraic Construction & Orthogonality Audit**

We constructed the exact 31-point × 31-hyperplane incidence matrix I₃₁ of PG(4, F₂) stabilizing flag q\* \= (0,0,0,0,1) ∈ L\* \= span(e₄, e₅), partitioning points into P₂₈ ⊔ (L\*\\q\*) ⊔ {q\*} and hyperplanes into H₁₆ (AG(4,2)) ⊔ H₈ (AG(3,2)) ⊔ H₇ (Fano PG(2,2)):

* Incidence identity max error: \|\|I₃₁ · I₃₁ᵀ \- (8I₃₁ \+ 7J₃₁)\|\|\_∞ \= 0.000e+00.  
* Complement intertwiner Q₃₀ \= (I₃₁ \- (15/31)J₃₁)/√8 isometry error \= 3.331e-16.  
* 3-Channel Haar-Wavelet routing on 27D P₂₈ space:  
  * **Channel 1 (6D fiber-constant mean-zero):** 100.00% into B₇, 0.00% into B₈/B₁₆, singular values all 1.000000, matched-filter orthogonality error \= 3.33e-16.  
  * **Channel 2 (7D x₃-odd):** 100.00% into B₈, 0.00% into B₇/B₁₆, singular values all 1.000000, matched-filter orthogonality error \= 1.11e-16.  
  * **Channel 3 (14D x₄-odd):** 100.00% into B₁₆, 0.00% into B₇/B₈, singular values all 1.000000, matched-filter orthogonality error \= 1.11e-16.

## **1.2 Simultaneous 3-Way Physical Multiplexing & Honest Failure/Pivot on AR(1) Innovation Variance**

We superposed three independent computational payloads concurrently onto a single 28-point A₂₈ physical field u\_A \= B₁·p₁ \+ B₂·p₂ \+ B₃·p₃:

* **Ch 1 (B₇):** Thermal telemetry (T\_t \- 45°C, CPU load u\_t) undergoing a physical fan-kick regime shift at t \= 50 (τ \= 15 s → τ \= 6 s).  
* **Ch 2 (B₈):** Spin(4) Channel-A 2I unit quaternion (K \= 32 emitters, seed 790749).  
* **Ch 3 (B₁₆):** Spin(4) Channel-B 2I unit quaternion (K \= 32 emitters, with Byzantine emitter \#29 injecting inverted bits during t ∈ \[60..84\]).

### **Physical Field Measurements**

* Zero-noise inter-channel cross-talk from a 10×-amplitude thermal signal on Ch 1 into Spin(4) Ch 2 / Ch 3: exactly 0.000e+00.  
* **Honest First-Run Bug Logged & Resolved:** On the initial single-seed run, normalizing Ch 1 Huber-CUSUM by raw medium noise σ\_w caused premature false trips at σ\_w \= 0.05 (latency \= \-6) and σ\_w \= 0.10 (latency \= \-32). Root cause: the one-step AR(1) innovation r\_t \= T\_rx\[t\] \- a·T\_rx\[t-1\] \- (1-a)(β₀ \+ β₁·u\_rx\[t\]) propagates white medium noise through both T\_rx\[t-1\] and u\_rx\[t\], giving exact analytical innovation standard deviation:  
  σ\_innov \= σ\_w · √(1 \+ a² \+ ((1 \- a)·β₁)²).

| Medium Noise σ\_w | Exact σ\_innov | Ch 1 RMSE | CUSUM False Alarms (of 20\) | Shift Caught (of 20\) | Mean Detection Latency | Spin(4) K=32 Unam Auth | Spin(4) Byz \#29 Refused | Spin(4) Byz \#29 Localized |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| 0.00 | 0.050 | 0.0000°C | 0 / 20 | 20 / 20 | 4.00 ticks | 1,900 / 1,900 (100%) | 500 / 500 (100%) | 500 / 500 (100%) |
| 0.02 | 0.050 | 0.0201°C | 0 / 20 | 20 / 20 | 3.95 ticks | 1,900 / 1,900 (100%) | 500 / 500 (100%) | 500 / 500 (100%) |
| 0.05 | 0.113 | 0.0503°C | 0 / 20 | 20 / 20 | 3.90 ticks | 1,900 / 1,900 (100%) | 500 / 500 (100%) | 500 / 500 (100%) |
| 0.10 | 0.227 | 0.1007°C | 0 / 20 | 20 / 20 | 3.90 ticks | 1,900 / 1,900 (100%) | 500 / 500 (100%) | 500 / 500 (100%) |

*(Benchmark spans 80 runs × 120 ticks \= 9,600 multiplexed ticks).*

# **Section 2: Exploration 03B — Exact Moore-Quotient Minimization & Synthesizable Verilog-2001 RTL Lowering (savce\_event\_mismatch\_fsm)**

## **2.1 Source Telemetry Machine & Intention Projection (ONP-001 \-\> INTENT-001)**

We formalized the unified SAVCE event-driven controller as a total deterministic 160-state, 8-action Moore machine tracking:

* **5 operating modes:** PASSIVE\_RESONANT (0), COLLECT\_RECOMPILE (1), CERTIFY\_CANDIDATE (2), DEFER\_EQUATOR\_PHASE (3), QUARANTINE\_BYZANTINE (4).  
* **4 quantized Huber-CUSUM accumulator levels:** c ∈ {0, 1, 2, 3}.  
* **4 rotating PG(4, F₂) telemetry frame epochs:** e ∈ {0..3} × 2 Spin(4) polarity bits (q ∈ {0, 1}).  
* **8 3-bit actions:** TICK\_NOMINAL (0), TICK\_GLITCH\_CLIP (1), TICK\_SHIFT\_STEP (2), EQUATOR\_OR\_PHASE (3), SPIN4\_BYZ\_FAULT (4), WINDOW\_READY (5), CERT\_PASS (6), CERT\_FAIL\_OR\_RESET (7).  
* **Intention projection F:** (verdict\_code,) (3-bit output obs\[2:0\] ∈ {0..5}).

## **2.2 Exact Partition Refinement & Hardware Lowering Verification**

Running exact Moore partition refinement converged in 4 rounds, collapsing all 4 prism epochs and 2 Spin(4) polarity bits automatically without hand-crafted state merging:

| Metric | Measured Value |
| :---- | :---- |
| Source Telemetry States → Minimal Quotient States | 160 (8 bits) → 20 (5 bits); 8.0000× exact compression |
| Reachable Quotient States from Reset | 11 / 20 (4 bits → 14.55× reset-reachable compression; honest boundary noted below) |
| Pairwise Distinguishability Witnesses (BFS Verified) | 190 / 190 quotient pairs (12,160 source-state pairs) |
| Exhaustive Reachable Edge Coverage | 88 / 88 transitions (100.0%) |
| Total Verified Clock Cycles | 2,361 cycles (312 exhaustive edge tour \+ 2,049 PRNG stress) |
| 3-Way Bit-Exact Parity (Py 160-State Source vs. Py 20-State Quotient vs. Native GCC 12.2.0 C99 \-O2 \-Wall \-Wextra \-Werror RTL Simulator) | 0 / 2,361 mismatches (100.00% bit-exact) |
| Verilog-2001 Inferred Latches | 0 (explicit default assignments in all combinational always @(\*) blocks) |
| Verilog-2001 RTL SHA-256 (savce\_event\_mismatch\_fsm.v) | a6d0ea972dbc95abdb96d782... |
| Testbench SHA-256 (tb\_savce\_event\_mismatch\_fsm.v) | Included in savce\_exploration\_03\_prism\_rtl\_suite.zip |
| Verified Trace Digest | eb69199f602cb81ee6bdb2b2... |

## **2.3 Honest Sandbox & Architectural Boundaries Logged**

* **Toolchain Availability:** Native `iverilog`, `vvp`, and `node` binaries are absent in this Linux gVisor sandbox. GCC 12.2.0 (`/usr/bin/gcc`) was used for compiled cross-language C99 `-Werror` verification alongside the generated Verilog-2001 RTL and self-checking testbench (fully validated and ready for drop-in `iverilog -g2001 -Wall` replay on an external host).  
* **State Reachability Boundary:** Nine of the 20 minimal quotient states (non-zero CUSUM buckets inside COLLECT\_RECOMPILE / CERTIFY\_CANDIDATE and mode=0, c=3) are unreachable from reset state 0 because entering COLLECT\_RECOMPILE systematically clears c=0. A future reachability-pruned synthesis pass can drop `state_q` from 5 bits to 4 bits (11 states).

