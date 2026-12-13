# Cross-Corpus Connection \#3: Note 8 SU(2)/SU(3) Consensus & Note 10 5-Adic Unwinding \<-\> R-CPU & FAB-16M

**Date:** December 6, 2026  
**Code:** `conn03_su2_5adic_rcpu_fabric_suite.py`  
**Benchmark Evidence:** `conn03_su2_5adic_rcpu_fabric_benchmarks.json`

## 1\. Source Audit & Architectural Gap

- **R-CPU (`qam_gate.py`, `rcpu_m17_link_calibrator.py`, Dec 4 Checkpoint Probe 4 / Theory 1):** `QAMRefusalGate` and `k3_qam_gate` evaluate linear Abelian IQ sums against quorum-scaled QPSK targets (\$K \\cdot s\$). Probe 4 proved that orthogonal conflicts (\$Q\_0 \+ Q\_1\$) suffer a \$4\\times\$ weaker error exponent (\$D\_{\\text{int}} \= D\_{\\min}/K\$), collapsing single-dissenter refusal as emitter count \$K\$ grows and erasing fault identity via permutation symmetry.  
- **VL-E Stage 14 (`path_hop.py`, `vl1_codec.py`, `fabric.py`):** `step_vl1_capsule` and `execute_gcpu_workspace_hop` append full JSON hop records into a growing `hop_trace` array inside `vl.relay-capsule/0.1` tokens, scaling linearly to \~167 KB at 1,000 hops while `FAB-16M` (`fabric.py`) enforces strict zero-float canonical receipts and \$O(1)\$ bounded RAM.

## 2\. Part A: R-CPU Upgrade to Sequential SU(2) / SU(3) Holonomy Consensus

Implemented drop-in `SU2HolonomyRefusalGate` (Orthogonal-Equator \$U\_0 \= \\exp(-i\\frac{\\pi}{2K}\\sigma\_z)\$, \$U\_1 \= \-i\\sigma\_x\$ on \$S^3 \\cong SU(2)\$, 4 real numbers) and `SU3GellMannHolonomyProtocol` (non-involutive rank-2 Gell-Mann generators \$\\lambda\_3, \\lambda\_8\$ vs. \$\\lambda\_1, \\lambda\_4, \\lambda\_6\$), retaining R-CPU's `DecisionStatus`, Kleene \$\\mathcal{K}\_3\$ error-interval refusal (\$\\epsilon \= 0.10\$), and libm17 Golay \$(24,12,8)\$ framing.

### A1. Interstitial-to-Unanimity Ratio (\$D\_{\\text{int}} / D\_{\\text{unam}}\$) & Monte Carlo Leakage (\$\\sigma \= 0.20, R \= 0.50, N \= 20{,}000\$)

| \$K\$ | Linear IQ \$D\_{\\text{int}}/D\_{\\text{unam}}\$ | \$SU(2)\$ \$D\_{\\text{int}}/D\_{\\text{unam}}\$ | \$SU(3)\$ \$D\_{\\text{int}}/D\_{\\text{unam}}\$ | Linear Leak (Norm / FixPow) | \$SU(2)\$ Leak (Crisp / \$\\mathcal{K}\_3\$) |
| ----: | ----: | ----: | ----: | ----: | ----: |
| 2 | 0.5000 | 1.0000 (2.0×) | 1.2278 | 22.38% / 0.92% | 0.000% / 0.000% |
| 4 | 0.2500 | 1.0000 (4.0×) | 1.4001 | 68.98% / 11.49% | 0.000% / 0.000% |
| 8 | 0.1250 | 1.0000 (8.0×) | 1.0889 | 89.47% / 41.29% | 0.000% / 0.000% |
| 16 | 0.0625 | 1.0000 (16.0×) | 1.6355 | 94.12% / 68.55% | 0.000% / 0.000% |
| 32 | 0.0312 | 1.0000 (32.0×) | 0.5859 | 95.26% / 83.06% | 0.000% / 0.000% |

### A2. Multi-Dissenter \$\\mathbb{Z}\_2\$ Parity Escape (\$K \= 8\$, \$r \\in {1, 2, 3}\$)

| Dissenters \$r\$ | Linear IQ (Norm) | \$SU(2)\$ Orth-Equator | \$SU(2)\$ Golden-Angle | \$SU(3)\$ Gell-Mann |
| ----: | ----: | ----: | ----: | ----: |
| 1 | 0.1768 | 1.4142 | 1.2762 | 0.9646 |
| 2 | 0.3535 | 0.3902 (\$\\mathbb{Z}\_2\$ dip) | 0.8854 (2.27× lift) | 1.0155 (2.60× lift) |
| 3 | 0.5303 | 1.4142 | 0.6047 | 1.3881 |

### A3. 1-Shot Byzantine Emitter Localization in 4 Real Numbers (\$N \= 10{,}000\$)

| \$K\$ | Abelian Chance (\$1/K\$) | \$SU(2)\$ \$\\sigma \= 0.02\$ | \$SU(2)\$ \$\\sigma \= 0.05\$ | \$SU(2)\$ \$\\sigma \= 0.10\$ |
| ----: | ----: | ----: | ----: | ----: |
| 2 | 50.00% | 100.00% | 100.00% | 100.00% |
| 4 | 25.00% | 100.00% | 100.00% | 99.99% |
| 8 | 12.50% | 100.00% | 99.98% | 95.73% |
| 16 | 6.25% | 100.00% | 94.68% | 69.43% |
| 32 | 3.12% | 98.73% | 68.24% | 39.47% |

- **End-to-End R-CPU M17 Golay \$(24,12,8)\$ \+ \$SU(2)\$ Integration (\$K \= 8, \\sigma \= 0.05\$):** Unanimous payload `0xa5a` authorized `24/24` symbols and decoded exact; Byzantine emitter `#5` injecting `0x5a5` was refused on `24/24` differing symbols (`0` leaked) and localized directly to emitter `#5`.

## 3\. Part B: VL-E Stage 14 Drop-In 5-Adic Integer Quaternion Hop-Trace Codec

Implemented `FiveAdicHopTraceCodec` (`vl.hop-trace-5adic.v1`) encoding causal FAB-16M / `path_hop.py` hops into 4 exact arbitrary-precision integers \$Q \= \\prod g\_{b\_t} \\in \\mathbb{Z}\[1, i, j, k\]\$ (\$g\_0 \= 1+2i\$, \$g\_1 \= 1+2k\$). Strictly zero-float (`_contains_float == False`), zero-codebook, and drop-in compatible with `vl.relay-capsule/0.1` and `vl.fab16m-mesh.v1`.

### B1. Compression, Exact Unwinding Latency & Peak RAM

| Hops | Stage 14 JSON `hop_trace` | `VL1:` (`zlib`\+b64) | 5-Adic JSON (4 ints) | 5-Adic Binary (`VL5Q`) | Exact Recovery | Mean Unwind | Peak RAM (Median) |
| ----: | ----: | ----: | ----: | ----: | ----: | ----: | ----: |
| 10 | 1,651 B | 402 B | 76 B (**21.7×**) | 24 B (**68.8×**) | 50 / 50 | 0.014 ms | 0.61 KiB |
| 100 | 16,624 B | 1,864 B | 201 B (**82.7×**) | 76 B (**218.7×**) | 50 / 50 | 0.642 ms | 1.33 KiB |
| 1,000 | 167,095 B | 15,935 B | 1,462 B (**114.3×**) | 599 B (**279.0×**) | 20 / 20 | 8.092 ms | 9.26 KiB |

### B2. 100% Step-0 Tamper Refusal (`5-ADIC_OBSTRUCTION`)

Tested 500 mutated traces per hop count (1,500 total across 10, 100, and 1,000 hops) spanning `+1` on `w`, `-1` on `x`, `+1` on random coordinate, random non-multiple-of-5 delta, and `+5` multiple-of-5 delta:

- **Total Refusal (`5-ADIC_OBSTRUCTION`):** **1,500 / 1,500 (100.00%)**  
- **Step-0 Refusal (with Lipschitz parity \+ \$N(Q) \= 5^K\$ guard):** **1,500 / 1,500 (100.00%)** (`500/500` at each of 10, 100, and 1,000 hops)  
- **Pure mod-5 peeling on Note 10's `+1` on `w`:** **300 / 300 (100.00%)** caught at step 0  
- **Stage 14 Drop-In Compatibility (100-hop `vl.relay-capsule/0.1`):** `zero_float_receipt_ok = true`, `exact_roundtrip_bits_match = true`, `tampered_capsule_step0_refused = true`.