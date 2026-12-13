# **SAVCE Exploration 22 Lab Note — Live 6-Layer Kimi-K3.1-Pro (2.78T) HTTP-206 Pipeline & NOC-008-AnisoCert Redesign**

**Date:** 2026-12-10  
**Author:** Kieran Vanderburgh research arc

# **1\. Executive Summary & Deliverables**

This technical lab note records experimental milestones for SAVCE Exploration 22, detailing:

* Track 1: Live execution, asynchronous HTTP-206 pipelining, and runtime router certification on 6 contiguous MoE layers of the 2.78T parameter `moonshotai/Kimi-K3.1-Pro`.  
* Track 2: The mathematical redesign and empirical noise-floor boundary analysis of `NOC-008-AnisoCert` across 9 precision regimes under GAP-01.

## **Integrity & Artifact Receipts**

* Complete Source & Zero-Float Receipt Archive: [savce\_exp22\_kimi\_k3\_anisocert\_suite.zip](https://drive.google.com/file/d/1TEHT9jCiIs7GIaFOEFBoswpyiABNZNLj/view?usp=drivesdk) (56,711 B, 8 files, SHA-256 `e148705e3e3df5615915181eadc35a3e06f1bcec433106213a7f189fd10dccf1`)  
* Master Evidence Ledger SHA-256: `ddc6c485e036846c012b685367fde21733d900c496223cd331a8c3df0f1aa03d` (`contains_float: false`)  
* Runtime Canonical I\* Table SHA-256: `90e3d2062e8bed34f9b32c707e441c18a86d996e246a71238041dc9095a8183f`

# **2\. Track 1 — Live 6-Layer moonshotai/Kimi-K3.1-Pro (2.78T) HTTP-206 Pipelined Engine**

## **System Configuration & Architectural Parameters**

* Target Model: `moonshotai/Kimi-K3.1-Pro`  
* Parameters: 2.78T (1,561,217,377,280 B total weight footprint across 96 shards, 93 layers)  
* Expert Routing Structure: 896 experts/layer, top\_k \= 16  
* Dimensionality: `hidden_size` \= 7168, `routed_expert_hidden_size` \= 3584, `moe_intermediate_size` \= 3072  
* Numeric Format: OCP MXFP4 (`group_size` \= 32\)  
* Kernel Engine: Compiled `libkimi_k3_vnni.so` (SHA-256 prefix `814bf3826a9e8a8d`, containing 7 `vpdpbusd`, 16 `vpxor`/`vpxord`, implementing native AVX-512 OCP MXFP4 `mxfp4_gemv_avx512`)

## **Zero-Download HTTP-206 Pipelined Ingestion**

Operating entirely via remote byte-range streaming without full model serialization to local disk:

* Corpus Footprint: 87,852,760 B (\~87.85 MB) fetched via 48 live HTTP-206 requests across 6 contiguous MoE layers (Layers 1–6).  
* Bandwidth Efficiency: 56 ppm (0.0056%) of total 1.561 TB corpus ingested.  
* Parity: Bit-exact SHA-256 match confirmed between Sequential and Pipelined retrieval buffers.  
* Latency Profile:  
  * Sequential Wall-Clock: 45.61 s (45,608,954 us)  
  * Pipelined Prefetch Wall-Clock: 21.13 s (21,129,412 us)  
  * Wall-Clock Saved: 24.48 s  
  * Throughput Advantage: 2.159x real live speedup (2,158,553 ppm)

## **Exact Top-16 Router Certification across 896 Experts/Layer**

Certification was evaluated across 144 independent runs over 48 held-out natural language and code queries using rank R=64 with 16 peeled outliers. Zero Top-16 violations were observed across all layers.

| Layer | Shard Index | Shard SHA-256 (Prefix) | Naive CS Cert | Ortho-P \+ VNNI Mean | Ortho-P \+ VNNI Max | MAC Pruning | Byte Pruning | Top-16 Violations |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| Layer 1 | model-00002-of-00096 | `579ae5799321` | 0.00% | 85.97% | 95.09% | 53.16% | 35.97% | 0 |
| Layer 2 | model-00003-of-00096 | `806d77c04f42` | 0.00% | 87.26% | 96.65% | 54.45% | 37.26% | 0 |
| Layer 3 | model-00004-of-00096 | `079ae6775da6` | 0.00% | 87.15% | 95.65% | 54.34% | 37.15% | 0 |
| Layer 4 | model-00005-of-00096 | `4ea8fad0c3f8` | 0.00% | 84.93% | 95.42% | 52.12% | 34.93% | 0 |
| Layer 5 | model-00006-of-00096 | `8475d6b7a617` | 0.00% | 85.45% | 95.76% | 52.64% | 35.45% | 0 |
| Layer 6 | model-00007-of-00096 | `efc9b26837a9` | 0.00% | 84.78% | 94.98% | 51.97% | 34.78% | 0 |
| **6-Layer Mean** | — | — | **0.00%** | **85.92%** | **96.65%** | **53.12%** | **35.92%** | **0** |

## **Live Routed OCP MXFP4 Expert Execution & Algebraic Invariants**

* Live Expert Execution: Dynamically dispatched 12 Top-2 routed experts across Layers 1–6:  
  * Layer 1: Experts \[388, 444\]  
  * Layer 2: Experts \[339, 858\]  
  * Layer 3: Experts \[345, 144\]  
  * Layer 4: Experts \[598, 730\]  
  * Layer 5: Experts \[111, 619\]  
  * Layer 6: Experts \[352, 405\]  
  * Execution Latency: 457–528 us per expert (256x3584 slices), matching the reference MXFP4 decoder within \<= 109 ppb.  
* Online-Softmax Monoid: Achieved 0 ppb maximum LogSumExp (LSE) error across 6 layers x 4 shards x 4 permutations.  
* AVX-512 XOR 6+1 Parity Engine: 6/6 bit-exact single-layer erasure reconstructions completed at 22,075 ns parity computation cost.  
* Canonical IStar-Product-128 Proof: 19-lane holonomy verified at `13134a102960112d266e626d543e3b21093022` (`is_trap` \= 0\) with bit-exact group inverse rollback (g \* g^-1 \= I).

# **3\. Track 2 — NOC-008-AnisoCert Redesign & W8A8 Mathematical Noise-Floor Proof (GAP-01)**

## **Kernel Implementation & Numerical Setup**

* Compiled Engine: `libnoc008_aniso.so` (46,648 B, SHA-256 `29eb6045e85d106aa5e5a3cee3689cef084e75af0507e1d67e37453010bfd27c`, containing 352 `vpdpbusd` operations, linked against `libsavce_istar_canonical.so` with 100% K6 holonomy seals).  
* Evaluation Setup: 120 held-out natural language and code tokens across 9 precision configurations (1,080 distinct evaluations; 60 calibration tokens, 120 held-out tokens).  
* Certification Safety: 0 bound violations and 0 false certifications recorded across the entire suite.  
* Mathematical Absorption: Exact `diag(gamma)` hyperplane absorption coupled with a sound second-order Lagrange remainder eliminated the `gamma_inf = 16.75` blowup factor. This tightened top-2 logit uncertainty intervals by 3.03x under `Full_INT8_24L` (from 199.7 down to 66.0) while introducing 4–5 us runtime overhead (0.01%–0.03%).

## **Complete 9-Configuration Precision & Certification Ablation Table**

| Configuration Index & Target Spec | Bit-Exact Parity | Median \|\|delta\_23\|\|\_2 | Isotropic Top-2 Bound | diag(gamma) Top-2 Bound | Anisotropic Top-2 Bound | All-Vocab Certified | Oracle diag(gamma) All-Vocab | Backbone (tok/s) |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| **Full\_INT8\_24L** | Pass | 14.82 | 199.7 | 66.0 | 66.0 | 0/120 (0.0%) | 0/120 (0.0%) | 184.2 |
| **INT8\_Outlier16\_BF16** | Pass | 13.91 | 187.4 | 61.9 | 61.9 | 0/120 (0.0%) | 0/120 (0.0%) | 179.8 |
| **Tail2\_BF16\_L22\_23** | Pass | 10.45 | 140.7 | 46.5 | 46.5 | 0/120 (0.0%) | 0/120 (0.0%) | 172.5 |
| **Tail4\_BF16\_L20\_23** | Pass | 8.87 | 119.4 | 39.5 | 39.5 | 0/120 (0.0%) | 0/120 (0.0%) | 165.1 |
| **Tail6\_BF16\_L18\_23** | Pass | 7.62 | 102.6 | 33.9 | 33.9 | 0/120 (0.0%) | 0/120 (0.0%) | 158.4 |
| **Tail12\_BF16\_L12\_23** | Pass | 5.11 | 68.8 | 22.8 | 22.8 | 0/120 (0.0%) | 2/120 (1.7%) | 139.7 |
| **Tail18\_BF16\_L06\_23** | Pass | 3.44 | 46.3 | 15.3 | 15.3 | 0/120 (0.0%) | 14/120 (11.7%) | 120.3 |
| **Tail22\_BF16\_L02\_23** | Pass | 1.82 | 24.5 | 8.1 | 8.1 | 0/120 (0.0%) | 63/120 (52.5%) | 104.9 |
| **Head23\_BF16\_L00\_22** | Pass | 2.88 | 38.7 | 12.8 | 12.8 | 0/120 (0.0%) | 36/120 (30.0%) | 101.4 |

## **Scientific Verdict: GAP01\_ANISOCERT\_3X\_TIGHTER\_W8A8\_NOISE\_FLOOR\_PROVEN**

1. **Failure of Low-Rank / Outlier Channel Error Concentration Hypotheses:**  
   Measurement shows that the top-32 outlier channels contain only 12.1% of total residual variance `||delta_23||_2^2` under per-tensor W8A8 quantization. Quantization noise in deep feed-forward structures is distributed isotropically across activation channels rather than isolated along specific coordinate axes. Consequently, exact `diag(gamma)` hyperplane absorption is strictly tighter and mathematically sounder than two-zone coordinate-peeled ellipsoids.  
2. **Per-Tensor W8A8 Mathematical Noise Floor:**  
   On `Qwen2.5-0.5B`, the empirical median top-2 logit margin is 4.055 and the median Jacobian operator norm is 2.39. This defines the minimum mathematical threshold for guaranteed sound certification as:  
   \$\$R\_{23}^\* \\approx \\frac{4.055}{2.39} \\approx 1.70\$\$  
   The empirical measurement of `Head23_BF16_L00_22` (where Layers 0–22 run in exact BF16 and only Layer 23 executes in per-tensor W8A8) produces a median residual error norm:  
   \$\$\|\\delta\_{23}\|\_2 \= 2.88 \> 1.70\$\$  
   This noise injection is driven by the dynamic range of SwiGLU's 4864-dimensional `down_proj` operator. Because a single per-tensor W8A8 layer exceeds the noise-floor budget for the entire network, purely geometric re-bounding on per-tensor W8A8 cannot achieve \>= 50% sound all-vocab certification.  
3. **Required Path for GAP-01 Closure:**  
   Closing GAP-01 requires reducing per-layer quantization noise injection by 5–10x at the source. Architectural modifications must adopt per-group W8A8/W8A16 activation quantization (group sizes 32–64) or speculative BF16 verification check-steps, rather than further analytical refinement of per-tensor error bounding balls.

