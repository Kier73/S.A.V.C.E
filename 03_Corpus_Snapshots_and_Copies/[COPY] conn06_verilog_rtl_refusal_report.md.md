# Cross-Corpus Connection \#6: Stage 11 Synthesizable Verilog-2001 RTL (`ONP-001`/`INTENT-001`) \<-\> AlgoSolve Cutset Oracles & R-CPU / libm17 Refusal Gates

**Date:** December 6, 2026  
**Pipeline:** Unmodified `adapters/hardware_synth` (`moore_quotient.py` \-\> `verilog_lower.py` \-\> `rtl_verify.py`)  
**Simulator & Runtimes:** Native `iverilog` 11.0 (`-g2001 -Wall`) \+ `vvp`, Python 3.11.2, Node.js `v18.20.4`

## 1\. Executive Summary

Both core refusal and complexity-verification primitives were lowered through the unmodified Stage 11 `ONP-001 -> INTENT-001 -> Verilog-2001` pipeline and verified with **0 mismatches across 4,581 simulated clock cycles**, **0 inferred latches**, **0 `iverilog -g2001 -Wall` warnings**, and **8,516 independently verified pairwise distinguishability witnesses**:

| Machine | Domain Sources | Source \-\> Quotient States | Compression | Register / Port Widths | Cycles Verified | Exhaustive Edge Cover | Inferred Latches | Mismatches (Py / RTL / JS) |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| `conn06_rcpu_k3_golay_refusal` | `qam_gate.py`, `rcpu_m17_link_calibrator.py`, `golay.c` | `80 -> 13` | `80/13` (`6.1538x`) | `4b` state, `4b` act, `3b` obs | `2,320` | `117/117` (`100%`) | `0` | `0` |
| `conn06_algosolve_2sat_rns_verifier` | `p_eq_np_cascade_experiment.py`, `gcpu_complexity_accel_v24.py` | `104 -> 15` | `104/15` (`6.9333x`) | `4b` state, `3b` act, `3b` obs | `2,261` | `120/120` (`100%`) | `0` | `0` |

## 2\. Design (A): R-CPU \$K\_3\$ QAM & libm17 Golay(24,12,8) Chase-II Refusal FSM

- **Grounded Contract:** Implements Strict Invariant II (`rcpu_m17_link_calibrator.py:302-312`), `QAMRefusalGate` quorum & null-zone refusal (`qam_gate.py:101-160`), and `libm17` Golay(24,12,8) Chase-II soft-margin guard `M17_GOLAY_MIN_MARGIN = 0.5 * 0xFFFF` (`golay.c:175-275`).  
- **State Space & Quotient Compression:** The full telemetry Moore machine tracks `(mode, quorum_ok, false_cnt in 0..3, unk_seen, last_quad in 0..3)` across **80 states** and **9 actions**. Under the refusal-verdict intention projection `F = ("gate_code",)` (`0=REFUSE_FALSE`, `1=REFUSE_UNKNOWN`, `2=COMMIT_TRUE`, `3=REFUSE_QUORUM`, `4=ACCUM_PENDING`), `INTENT-001` collapses all 4 quadrant telemetry copies and all 32 quorum-failed sub-states into **13 minimal quotient states** (`7 -> 4` state bits, **3,160** verified pairwise witnesses).  
- **Domain-Coupled Physical Burst Verification:** All 4 terminal verdicts (`COMMIT_TRUE`, `REFUSE_FALSE`, `REFUSE_UNKNOWN` via genuine Chase-II margin tie, and `REFUSE_QUORUM`) were driven from real QPSK IQ \+ Golay(24,12,8) Chase-II evaluations, followed by 100% edge coverage (`117/117` transitions) and a 2,048-cycle PRNG stress trace (`2,320` total cycles).  
- **Receipt (`vl.hardware-realizer.v1`):**  
  - `rtl_sha256`: `4608df97d891e5bd8ea66edf8b28e156cda11916adc9671e5819d5a0d3e6c052`  
  - `tb_sha256`: `e02cd24583242d85c61755b212e5ebf2fdc75f0329b425d00259b1bcc324d8d1`  
  - `trace_digest`: `86ebe22b87dd888fb48d76294f3f2d3b1bc151b069fec5292944eabd7b1b25c6`  
  - `receipt_digest`: `a5c3e99c8b86fbc5ad3edbe0f882429850a1a1a3569684e6cdb9aa98647d0272`

## 3\. Design (B): AlgoSolve 2-SAT Cutset Coset Oracle & G-CPU Goldilocks RNS Verifier FSM

- **Grounded Contract:** Combines the AlgoSolve Stage 4–5 hypergraph independent-set 2-SAT cutset oracle (`solve_2sat_tarjan` over \$W={w\_1,w\_2}\$, \$V={v\_1,v\_2}\$ with parity-coset satisfiability \$w\_1 \\oplus w\_2 \= 1\$ from `p_eq_np_cascade_experiment.py`) with G-CPU's `GoldilocksRNSALU` automatic carry-free routing (`<= 122` \-\> `GMAIL_RNS_15015_ELIGIBLE`, `> 122` \-\> `GOLDILOCKS_RNS_192BIT`, plus fail-closed `RNS_CRT_FAULT` from `gcpu_complexity_accel_v24.py`).  
- **State Space & Quotient Compression:** The full source machine tracks `(mode, cutset_prefix, rns_route, aux_trace_slot)` across **104 states** and **8 actions**. Projecting onto `F = ("verdict_code",)` (`0=PRUNE_2SAT_UNSAT`, `1=ACCEPT_SAT_GMAIL_RNS`, `2=ACCEPT_SAT_GOLDILOCKS_RNS`, `3=REFUSE_INCOMPLETE_CUTSET`, `4=REFUSE_RNS_CRT_FAULT`, `5=PENDING_EVAL`), `INTENT-001` automatically collapses all 4 trace-slot epochs, all faulted pending states, and the symmetric coset pairs `(0,0) ~ (1,1)` and `(0,1) ~ (1,0)` into **15 minimal quotient states** (`7 -> 4` state bits, **5,356** verified pairwise witnesses).  
- **Domain-Coupled Verification:** All 6 cutset/RNS scenarios (`COSET_00_UNSAT_GMAIL_RNS`, `COSET_01_SAT_GMAIL_RNS`, `COSET_10_SAT_GOLDILOCKS_192BIT`, `COSET_11_UNSAT_GOLDILOCKS_192BIT`, `INCOMPLETE_CUTSET_REFUSE`, `GOLDILOCKS_CRT_FAULT_REFUSE`) were verified against live `solve_2sat_tarjan` and `GoldilocksRNSALU.mul`, followed by 100% edge coverage (`120/120` transitions) and a 2,048-cycle PRNG stress trace (`2,261` total cycles).  
- **Receipt (`vl.hardware-realizer.v1`):**  
  - `rtl_sha256`: `319802caef5dcac9e899403f0158a07d1aaa83077664b84c8b945463cad4388c`  
  - `tb_sha256`: `0ec54bbf14ca1454c0d64396f78de01ae1222151db41f9f2069e31a684639861`  
  - `trace_digest`: `75f932e14e509d3cf0d54f868a4a2dbfef4028002afb05028abb6aa228342500`  
  - `receipt_digest`: `03b628ffaf35bd65b4cb3f7f3395fcd4ee997ea600944cafb3af34d567990aaa`

## 4\. Static Verilog-2001 Lint & 5-Runtime Parity Audit

Both RTL modules passed strict static Verilog-2001 synthesizability checks:

- **Zero inferred latches:** Every `always @(*)` block assigns an explicit pre-`case` default and every `case` statement has a `default:` branch (`15/15` in Design A, `17/17` in Design B).  
- **Strict sequential discipline:** All state registers use `always @(posedge clk or negedge rst_n)` with non-blocking (`<=`) assignments only, zero `#` delays, and zero `initial` blocks in RTL.  
- **5-Runtime Bit-Exact Parity:** `python_domain_reference` \== `python_moore_source_onp001` \== `python_moore_quotient_intent001` \== `verilog_2001_iverilog_vvp` \== `nodejs_v18.20.4`, with matching canonical SHA-256 `trace_digest` on both machines.