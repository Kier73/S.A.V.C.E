# **SAVCE Exploration 14 — End-to-End 2.78T Certified SwiGLU Production Kernel, AVX-512 I\* / FWHT-4096 Accelerator & Subspace-Factored FWHT-32 INT8**

# **1\. Header Metadata & Linked Workspace Artifacts**

* **Date:** December 10, 2026  
* **Author / Owner:** Kieran Vanderburgh (kier73research@gmail.com)  
* **Host Hardware:** Intel Xeon Platinum 8481C (2 cores, AVX2, FMA, AVX-512F/BW/VL/VNNI/FP16)  
* **Release Suite Archive:** [savce\_exp14\_e2e\_kernel\_suite.zip](https://drive.google.com/file/d/17P50OwpDNubjg6BX8koJb38p5lsbc6V8/view?usp=drivesdk) (13,224 bytes; SHA-256: `145582ce2a4fe61e5252b26b0dd2427b0e10c3248be9a84dbb263d7012786450`)  
* **Prior Foundations:** [SAVCE Exploration 12 Lab Note](https://docs.google.com/document/d/18TokLXNSIRBSLj3zVpayJqCJeDLZtLQGqV6fpiTacKA/edit?usp=drivesdk&ouid=111767711538127896224), [SAVCE Exploration 13 Lab Note](https://docs.google.com/document/d/1wB8sSvtvqTC4ECqfQ4yNQVldRcSEeaOZl2-EGYMFxN0/edit?usp=drivesdk&ouid=111767711538127896224), and [istar\_subos\_v0.8.0\_repo.zip](https://drive.google.com/file/d/1XORzQy_izDgyJhdxHTHS9mhs9OTaIZFH/view?usp=drivesdk)  
* **Canonical Zero-Float Master Receipt SHA-256 (contains\_float \= false):** `49840806e56e2ec8c60e5a7114a7c53133d076876a325713b6a9c4abcf4e2e98`

# **2\. Executive Summary**

Exploration 14 moves the SAVCE / NOC-004-SubLip \+ I\* K₆ stack from prototype verification into a compiled, live-weight, end-to-end production kernel on 2.78T moonshotai/Kimi-K3.1-Pro (MXFP4) weights, while simultaneously unlocking two major hardware and quantization breakthroughs:

* **Track 1 (Live 2.78T C11+AVX2+FMA+OpenMP End-to-End Kernel):** Compiled with zero warnings (`-Wall -Wextra -Werror -std=c11`), linked directly against `istar_alu.c` (table SHA-256: `90e3d2062e8bed34f9b32c707e441c18a86d996e246a71238041dc9095a8183f`), achieving 6.780× wall-clock speedup (FP) and 6.336× wall-clock speedup (Parseval-FWHT-4096 INT16 with 100% certification parity) over the dense 100% AVX2+FMA baseline, with native I\* K₆ Grounded SheafProof-VL gating adding only 123 ns/token (0.0287% / 287 ppm).  
* **Track 2 (Zero-Float AVX-512 Dual-Kernel Accelerator):** objdump-audited binary with 0 floating-point instructions and 270 AVX-512 %zmm instructions, delivering 16,732,413 packets/s (30.12B Q14 dot-ops/s, 1.87× over AVX2) on 15-edge K₆ 600-cell scoring and 595,236 transforms/s (1.680 µs/transform, 1.33× over AVX2) on exact integer Sylvester FWHT-4096, plus 11.789 µs/transform for full Parseval INT12 round-trip (3.08× faster than FP64 FWHT-4096).  
* **Track 3 (Multi-Expert 2.78T Sweep & Subspace-Factored FWHT-32 INT8 Breakthrough):** Across 3 live Top-Routed L1 experts (Experts 79, 719, 508; 5,760 token evaluations; 14,598,720 skipped-channel sign checks; 0 bound violations; 0 false sign certificates), quantizing only the r \= 32 subspace projection z \= Qᵀx via exact 32-point FWHT INT8 keeps the orthogonal residual δ \= ‖x⊥‖₂ 100% unpolluted (20,000 ppm vs. 36,677 ppm for Full-4096 INT8), tightens row quantization noise by 16.2× (1,319 ppm vs. 21,369 ppm), compresses payload by 128× (32 vs. 4,096 int8 values), and raises ‖Δy‖₂ ≤ ‖y‖₂ certification from 0/96 to 54/96 (56.25%, reaching 81.25% on Expert 79 and 84.38% on Expert 508\) while beating Full-4096 INT12 on skipped-channel gate-sign certification (132,722 ppm vs. 130,945 ppm).

# **3\. Track 1 — Live 2.78T End-to-End C11+AVX2+FMA+OpenMP Production Kernel**

## **Live Streaming Export**

Layer 1 Expert 642 (m \= 3072, d \= 3584, r \= 32, k\_keep \= 768, k\_skip \= 2304, 75% skip) was streamed directly from `moonshotai/Kimi-K3.1-Pro` using `export_kimi_e642_pack.py` over 19 HTTP 206 hops (89,956,952 bytes streamed; `hop_trace_5adic_ok = true`; `cholesky_all_verified = true`; binary pack size \= 91,951,208 bytes).

## **Production Kernel Wall-Clock Latency & Speedup**

Measurements were executed on the dual-core Intel Xeon Platinum 8481C host utilizing 2 OpenMP threads on live 2.78T weights.

| Kernel Execution Variant | Latency (ns/tok) | Latency (ms/tok) | Speedup vs Baseline |
| :---- | :---- | :---- | :---- |
| Dense 100% AVX2+FMA Baseline | 2,905,056 | 2.905 | 1.000× (1,000 milli\_x) |
| Fast FP NOC-004-SubLip \+ I\* K₆ Gate | 428,412 | 0.428 | 6.780× (6,780 milli\_x) |
| Fast Parseval-FWHT4096-INT16 \+ NOC-004-SubLip \+ I\* K₆ Gate | 458,478 | 0.458 | 6.336× (6,336 milli\_x) |
| Fast Parseval-FWHT4096-INT12 \+ NOC-004-SubLip \+ I\* K₆ Gate | 464,587 | 0.465 | 6.252× (6,252 milli\_x) |
| Parseval FWHT-4096 Only (FP64 Path) | 36,302 | 0.036 | — |
| Native I\* K₆ Grounded SheafProof-VL Gate Only | 123 | 0.000123 | — (287 ppm / 0.0287%) |

The measured 6.780× wall-clock speedup substantially outpaces the theoretical 4.0× FLOP scaling for a 75% channel skip. This occurs because the pre-projected rank-32 tail weights (Wg\_R\_Q, Wu\_R\_Q) occupy \~294 KB, fitting entirely within the L2 cache hierarchy and eliminating DRAM bandwidth saturation across the skipped 75% channels.

## **Precision Ladder on Live Expert 642**

The evaluation was audited over 384 token evaluations (0 bound violations, 0 false sign certificates).

| Precision Mode | Quantization Limit (qmax) | δ \= 0.02 Certified | δ \= 0.05 Certified | δ \= 0.10 Certified | Parity Notes |
| :---- | :---- | :---- | :---- | :---- | :---- |
| fp\_unquantized | Full Precision | 25/32 (78.1%) | 9/32 (28.1%) | 0/32 (0.0%) | Ground Truth Baseline |
| parseval\_fwht4096\_int16 | 32,767 | 25/32 (78.1%) | 9/32 (28.1%) | 0/32 (0.0%) | 100% FP Parity |
| parseval\_fwht4096\_int12 | 2,047 | 2/32 (6.3%) | 0/32 (0.0%) | 0/32 (0.0%) | Conservative Bounds |
| parseval\_fwht4096\_int8 | 127 | 0/32 (0.0%) | 0/32 (0.0%) | 0/32 (0.0%) | Full-4096 Int8 Cliff |

## **Live 1,000-Token In-Process K₆ Adversarial Fault Injection**

* **Coherent-Lie & Split-Brain Faults:** 500/500 caught and rejected.  
* **Single-Bridge Erasures:** 250/250 healed via Sheaf Cohomology parity.  
* **Three-Edge Erasures:** 250/250 healed without pipeline stalls.

# **4\. Track 2 — Zero-Float AVX-512 Dual-Kernel Hardware Accelerator**

## **Binary Audit & Compilation**

Compiled with `gcc -O3 -mavx512f -mavx512bw -mavx512vl -fopenmp -Wall -Wextra -Werror -std=c11` (0 warnings).

* **Binary SHA-256:** `763453285fd68806ca3a57fcdc1bbb9eb834b4e2fab673b1566458ad9a629ff9`  
* **ISTAR\_G\_Q14 SHA-256:** `1833421d459dd00aa3ab3b59a10faa0d3b2d27cd8619a4f2854e08ea363bf449`  
* **Disassembly Inspection:** An `objdump -d` audit confirmed 0 floating-point instructions and 270 AVX-512 `%zmm` instructions.

## **Numerical Parity & Parseval Invariance**

* **4D Q14 Dot Products:** 0 mismatches across 1,800 operations.  
* **FWHT-4096 Outputs:** 0 mismatches across 4,096 integer outputs.  
* **Parseval Identity:** Exact integer preservation: ‖u‖₂² \= 1,457,540,525,989,888 \= 4096 × 355,844,854,978.  
* **Round-Trip Parity:** 0 round-trip mismatches between forward and inverse integer transforms.

## **Throughput Comparison**

Measured over 100,000 warm iterations per kernel configuration.

| Benchmark Kernel Configuration | Threads | AVX-512 Throughput | AVX2 Throughput | Speedup Factor |
| :---- | :---- | :---- | :---- | :---- |
| Kernel A (600-Cell 15-Edge K₆) | 1T | 16,732,413 pkt/s (30,118.34M ops/s) | 8,914,179 pkt/s | 1.87× |
| Kernel A (600-Cell 15-Edge K₆) | 2T | 12,494,572 pkt/s | 7,247,989 pkt/s | 1.72× |
| Kernel B (Exact Integer FWHT-4096) | 2T | 595,236 xform/s (1.680 µs) | 445,682 xform/s (2.243 µs) | 1.33× |
| Kernel B (Exact Integer FWHT-4096) | 1T | 530,879 xform/s | 398,761 xform/s | 1.33× |
| Kernel B (Parseval INT12 Round-Trip) | 2T | 84,817 xform/s (11.789 µs) | — | 3.08× vs FP64 |

# **5\. Track 3 — Multi-Expert 2.78T Sweep & Subspace-Factored FWHT-32 INT8 Breakthrough**

## **Multi-Expert Streaming Scope**

Weights for `moonshotai/Kimi-K3.1-Pro` Layer 1 Top-3 routed experts were streamed via 11 HTTP 206 chunks totaling 125,051,480 bytes (17,547,264 bytes/expert):

* **Expert 79:** 84/512 tokens routed  
* **Expert 719:** 82/512 tokens routed  
* **Expert 508:** 78/512 tokens routed

## **Total Soundness Audit**

Across 5,760 token evaluations and 14,598,720 skipped-channel sign checks (sweeping 75% and 90% skips, r ∈ {32, 64}, and 5 quantization formats):

* **Bound Violations:** 0  
* **False Sign Certificates:** 0

## **Subspace-Factored FWHT-32 INT8 Mechanism**

Instead of quantizing the complete 4,096-padded input vector x, which pollutes the orthogonal residual δ \= ‖x⊥‖₂, the subspace-factored architecture quantizes only the rank-32 subspace projection:

z \= Qᵀx ∈ ℝ³²

Operating an exact 32-point FWHT INT8 strictly over z produces three critical advantages:

* **Residual Purity:** Leaves δ unpolluted (20,000 ppm vs. 36,677 ppm for Full-4096 INT8).  
* **Noise Suppression:** Reduces row quantization noise by 16.2× (1,319 ppm vs. 21,369 ppm), matching Full-4096 INT12 (1,326 ppm).  
* **Payload Compaction:** Compresses intermediate state 128× (32 bytes vs. 4,096 bytes).

## **Multi-Expert Certification Comparison**

Sweep at 75% Skip, r \= 32, δ/‖x‖ \= 0.02 over all 3 live experts (96 total tokens).

| Metric / Mode | FP64 (Unquantized) | Full4096\_INT16 | SubFWHT\_INT8 (r \= 32\) | Full4096\_INT8 |
| :---- | :---- | :---- | :---- | :---- |
| ‖Δy‖₂ ≤ ‖y‖₂ Parity | 93/96 (968,750 ppm) | 93/96 (968,750 ppm) | 54/96 (562,500 ppm) | 0/96 (0 ppm) |
| Expert 79 Specific | 31/32 (96.88%) | 31/32 (96.88%) | 26/32 (81.25%) | 0/32 (0.00%) |
| Expert 508 Specific | 32/32 (100.0%) | 32/32 (100.0%) | 27/32 (84.38%) | 0/32 (0.00%) |
| Expert 719 Specific | 30/32 (93.75%) | 30/32 (93.75%) | 1/32 (3.13%) | 0/32 (0.00%) |
| 0.025‖x‖₂ Absolute Bound | 96/96 (1,000,000 ppm) | 96/96 (1,000,000 ppm) | 96/96 (1,000,000 ppm) | 64/96 (666,667 ppm) |
| Skipped Gate-Sign Cert | 134,812 ppm | 134,812 ppm | 132,722 ppm | 11,004 ppm |

## **Additional Sweep Highlights**

* **r \= 64 Projection (75% Skip):** FP64 and Full4096\_INT16 reach 94/96 certified tokens (979,167 ppm).  
* **90% Channel Skip (k\_keep \= 307, r \= 32):** Achieves 19/96 (197,917 ppm) on ‖Δy‖₂ ≤ ‖y‖₂, 96/96 (1,000,000 ppm) on 0.025‖x‖₂, with gate-sign certificate rates reaching 211,076 ppm (FP64) and 190,050 ppm (SubFWHT\_INT8).

# **6\. Honest Cliffs & Engineering Boundaries (Fitted ≠ Certified)**

* **Full-4096 INT8 Cliff:** Direct full-dimensional 8-bit quantization introduces severe norm inflation into the orthogonal residual δ (36,677 ppm vs. 20,000 ppm) alongside 21,369 ppm row noise, completely destroying ‖Δy‖₂ ≤ ‖y‖₂ certification (0/96). Subspace-Factored FWHT-32 INT8 solves this by restricting quantization noise exclusively to the active subspace.  
* **Inter-Expert Margin Variance:** Under SubFWHT\_INT8 at 75% skip, Expert 719 achieves only 1/32 certification versus 26/32 on Expert 79 and 27/32 on Expert 508\. This behavior is deterministic: Expert 719 exhibits smaller unquantized output norms ‖y‖₂, which lowers tolerance to the 1,319 ppm row quantization noise floor.  
* **1T vs. 2T OpenMP Overhead on AVX-512 Kernel A:** Single-threaded execution of Kernel A (16.73M pkt/s) outperforms dual-threaded execution (12.49M pkt/s). The single-threaded path hoists all 16 ZMM register states (%zmm3–%zmm18) continuously, avoiding thread synchronization barrier latencies during short 6 ms inference bursts.

# **7\. Recommended Next Frontier (Exploration 15\)**

Fuse Track 1 (C11+AVX2/AVX-512 live 2.78T SwiGLU kernel), Track 2 (zero-float AVX-512 600-cell \+ FWHT accelerator), and Track 3 (Subspace-Factored FWHT-32 INT8) into a single fused AVX-512 \+ VNNI multi-expert MoE router-to-SwiGLU pipeline covering Top-8 routed experts simultaneously with hardware-native INT8/INT16 adaptive fallback per expert.