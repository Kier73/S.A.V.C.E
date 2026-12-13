# Cross-Corpus Connection \#2: Opposite-Polarity SO(d) Rotations & Note 7's Multi-Degree Spectrum \<-\> Wave 14 Block-32 VNNI Sparsity & LoRA Mitosis

**Date:** December 6, 2026  
**Code:** `conn02_orthogonal_vnni_mitosis_bench.py`  
**Evidence:** `conn02_orthogonal_vnni_mitosis_evidence.json`  
**Corpus Anchors Verified:**

- Wave 14 Think Tank \#2 (`thinktank_sparse_vnni_overhang_evidence_20261206.json`, `ecpu_thinktank_sparse_vnni_overhang_v1.0.py`)  
- Paper 01 / AlgoSolve v9.2 (`PAPER_01_...`, `_jacobi_sym_eig` in `src/algosolve_kernels.c`, `find_hypergraph_independent_basis` in `algosolve/cubic.py`)  
- Note 7 (`the_geometry_of_error.md`, `00_INDEX_AND_SYNTHESIS.md`, `static_vs_dynamic_exceptions.py`)  
- Stage 13/14 Procedural LoRA (`procedural_safetensors.py`, `eg2_procedural_expanded_v1.1.safetensors`)

## Executive Summary

Two independent bottlenecks in Wave 14 and Stage 13/14 are resolved by exact geometric duals from Paper 01 and Note 7:

1. **Part A — Opposite-Polarity \$SO(d)\$ Energy Compaction:** Wave 13 used block-128 FWHT to flatten kurtosis for quantization, spreading energy uniformly across channels and driving block-32 VNNI skip rate to **0.00%**. Its exact dual—an offline, per-layer \$Q \\in SO(d)\$ variance-compaction rotation (Paper 01's cyclic Jacobi principal-axis alignment \+ greedy co-activation block-32 slab packing) folded into \$(W\_{\\text{down}} Q^\\top, Q W\_{\\text{up}})\$—preserves exact matrix products (`max_abs_err = 2.04e-14` to `5.11e-14` in FP64; `det(Q) = +1.0`) while collapsing the held-out block-32 VNNI overhang gap at \$\\tau \= 0.10\$ from **79.96% to 5.97%** on calibrated `qkv_in` (\$d=896\$) and from **77.30% to 2.02%** on `down_proj_in` (\$d=4864\$).  
2. **Part B — Multi-Scale Nested MRL Prefix (`64d, 128d, 256d`) Mitosis Gate:** `procedural_safetensors.py`'s single-threshold residual gate (`mean_256 >= 0.25`) suffers **100.0% false mitosis** on both fine-tail corpus scars (`128:256`) and 6.25% clustered static defects (reproducing Note 7's **Grassmannian Transparency**, collapsing scar residual from `0.9989` to `0.0187`, and **Echo-Chamber Inversion**, driving clean healing to `0.0%`). Evaluating the nested MRL residual spectrum `(64d, 128d, 256d)` jointly with batch dispersion (`median/mean`, `p95/median`) and split-half subspace coherence achieves **100.0% true-novelty recall**, **0.0% false-mitosis rate** across all 80 non-novelty episodes, and **100.0% clean healing**.

## Part A: Offline \$SO(d)\$ Energy-Concentrating Rotation vs. Block-32 VNNI Overhang

### Algebraic Folding & Exact Invariance Verification

For any linear bottleneck \$y \= W\_{\\text{down}}(W\_{\\text{up}} z)\$, folding \$Q \\in SO(d)\$ offline via \$\\tilde{W}*{\\text{up}} \= Q W*{\\text{up}}\$ and \$\\tilde{W}*{\\text{down}} \= W*{\\text{down}} Q^\\top\$ satisfies \$\\tilde{W}*{\\text{down}} \\tilde{W}*{\\text{up}} \= W\_{\\text{down}} (Q^\\top Q) W\_{\\text{up}} \= W\_{\\text{down}} W\_{\\text{up}}\$ with zero runtime cost on \$O(d)\$-invariant interfaces (`qkv_in`, `gate_up_in`, \$W\_O W\_V\$, and linear FFN/LoRA bottlenecks).

*Honest Architectural Boundary:* In SwiGLU (`down_proj(silu(W_gate x) * (W_up x))`), elementwise gating breaks \$O(d)\$ equivariance; only permutations \$P \\in S\_d\$ fold completely offline across the Hadamard gate, whereas \$SO(d)\$ folding at `down_proj_in` requires either fusing a lightweight block-64 tiled \$Q\$ at runtime or applying full offline \$SO(d)\$ folding to the \$O(d)\$-invariant linear interfaces (`qkv_in`, `gate_up_in`, `o_proj_in` via \$W\_O Q^\\top, Q W\_V\$).

| Verification Check | Dimension | `ortho_max_abs_err` | `det(Q)` | Folded Chain `max_abs_err` (FP64 / FP32) |
| :---- | :---: | :---: | :---: | :---: |
| Exact Cyclic Jacobi (Paper 01, 9 sweeps) | \$d=64\$ | `1.40e-14` | `+1.0` | LAPACK eig err `7.82e-14` |
| Tiled Cyclic Jacobi \$SO(d)\$ (`qkv_in`) | \$d=896\$ | `1.38e-14` | `+1.0` | `4.89e-14` / `3.34e-06` |
| Global \$SO(d)\$ \+ Slab Pack (`qkv_in`) | \$d=896\$ | `5.79e-14` | `+1.0` | `5.11e-14` / `4.53e-06` |
| Tiled Cyclic Jacobi \$SO(d)\$ (`down_proj_in`) | \$d=4864\$ | `1.71e-14` | `+1.0` | `4.22e-14` / `2.74e-06` |
| Global \$SO(d)\$ \+ Slab Pack (`down_proj_in`) | \$d=4864\$ | `2.67e-15` | `+1.0` | `2.04e-14` / `3.10e-06` |

### Held-Out Block-32 Overhang Ablation (\$\\tau \= 0.10\$, Calibrated Strictly on `T_cal = 161`, Tested on Shifted `T_val = 127`)

#### Regime A1: `qkv_in` (\$d \= 896\$, 28 blocks of 32; Wave 14 Qwen2.5-0.5B ref: elem `87.93%`, blk32 `8.91%`, gap `79.02%`)

| Method | Mean Kurtosis | Elem `< 0.10` | Block-32 Skip | Overhang Gap | Skipped-GEMV Cos (\$\\tau=0.10\$) |
| :---- | :---: | :---: | :---: | :---: | :---: |
| 1\. Unrotated (Original) | 57.43 | 89.05% | 9.08% | 79.96% | 0.98542 |
| 2\. Wave 13 FWHT-128 (Spread) | **3.38** (17.0× drop) | 30.15% | **0.00%** | 30.15% | 1.00000 |
| 3\. Perm-Only: Freq Sort | 57.43 | 89.05% | 13.53% | 75.52% | 0.97947 |
| 4\. Perm-Only: Co-Act Pack | 57.43 | 89.05% | 14.57% | 74.48% | 0.97869 |
| 5\. Tiled Cyclic Jacobi \$SO(896)\$ | 85.04 | 94.50% | **68.08%** | **26.42%** | 0.93976 |
| 6\. Global \$SO(896)\$ \+ Slab Pack | **237.68** (4.14× rise) | 97.92% | **91.96%** | **5.97%** | 0.95978 |

At conservative \$\\tau \= 0.05\$, Global \$SO(896)\$ \+ Slab Pack lifts block-32 skip from **0.00% to 87.12%** (gap `59.06% -> 8.59%`).

#### Regime A2: `down_proj_in` (\$d \= 4864\$, 152 blocks of 32; Wave 14 Qwen2.5-0.5B ref: elem `93.04%`, blk32 `31.00%`, gap `62.04%`)

| Method | Mean Kurtosis | Elem `< 0.10` | Block-32 Skip | Overhang Gap | Skipped-GEMV Cos (\$\\tau=0.10\$) |
| :---- | :---: | :---: | :---: | :---: | :---: |
| 1\. Unrotated (Original) | 72.08 | 94.16% | 16.87% | 77.30% | 0.96690 |
| 2\. Wave 13 FWHT-128 (Spread) | **3.22** (22.4× drop) | 31.81% | **0.00%** | 31.81% | 1.00000 |
| 3\. Perm-Only: Freq Sort | 72.08 | 94.16% | 60.69% | 33.47% | 0.92362 |
| 4\. Perm-Only: Co-Act Pack | 72.08 | 94.16% | 61.02% | 33.14% | 0.92309 |
| 5\. Tiled Cyclic Jacobi \$SO(4864)\$ | 73.14 | 94.20% | **67.70%** | **26.50%** | 0.93314 |
| 6\. Global \$SO(4864)\$ \+ Slab Pack | **590.74** (8.20× rise) | 99.29% | **97.28%** | **2.02%** | 0.91765 |

## Part B: Multi-Scale Nested MRL Prefix (`64d, 128d, 256d`) Mitosis Gate & Note 7 Echo-Chamber Avoidance

Integrated directly with `procedural_safetensors.py`'s `OnlineSafetensorsExpander` (`d_in = d_out = 256`, initial `r = 8 -> 16`, Gemma unit-offset RMSNorm, InfoNCE contrastive loss, zero-disruption rank growth `max_abs_err = 1.33e-15`). Also verified on real `eg2_procedural_expanded_v1.1.safetensors` (`eg2_g_cpu`, `r = 12 -> 16`, `zero_disruption_max_abs_err = 3.55e-15`, `mrl_64d_cosine_invariance_err = 9.71e-17`).

### Gate Classification Across 5 Regimes (20 Trials × 5 Regimes \= 100 Episodes)

| Stream Regime | Baseline (`mean_256 >= 0.25`) | Multi-Scale MRL Gate (`64d, 128d, 256d`) | `med_64` / `med_128` / `mean_256` | `c2f` / `m2m` / `p95/med` / `coh` | Multi-Scale Action |
| :---- | :---: | :---: | :---: | :---: | :---- |
| 0\. Clean In-Distribution | 0.0% | **0.0%** | 0.171 / 0.176 / 0.217 | 0.78 / 0.95 / 1.58 / 0.10 | `HOLD_IN_DIST` (20/20) |
| 1\. True Global Novelty | 100.0% | **100.0%** | 0.845 / 0.846 / 0.833 | 1.01 / 1.02 / 1.12 / 0.64 | `APPROVE_GLOBAL_MITOSIS` (20/20) |
| 2a. Fine-Tail Corpus Scar (`128:256`) | **100.0% (FP)** | **0.0%** | 0.170 / 0.178 / 0.649 | **0.26** / 1.02 / 1.32 / 1.00 | `QUARANTINE_TAIL_SCAR` (20/20) |
| 2b. 6.25% Clustered Static Scar | **100.0% (FP)** | **0.0%** | 0.174 / 0.180 / 0.266 | 0.65 / **0.79** / **4.74** / 0.10 | `QUARANTINE_CLUSTER_SCAR` (20/20) |
| 3\. Dynamic i.i.d. Transient Noise | **100.0% (FP)** | **0.0%** | 0.506 / 0.526 / 0.595 | 0.85 / 0.99 / 1.31 / **0.11** | `DENOISE_TRANSIENT_NOISE` (20/20) |

- **False-Mitosis Suppression:** Baseline scar false-mitosis rate **100.0%** (overall false-mitosis rate **75.0%**) reduced to **0.0%** while maintaining **100.0% true-novelty recall**.  
- **Novel-Domain Benefit:** Approving `r=8 -> 16` on True Global Novelty reduces 15-step InfoNCE loss from **0.1609** (`r=8` held) to **0.1142** (`r=16` expanded, **\-29.0%**).

### Grassmannian Transparency & Echo-Chamber Inversion (6.25% Clustered Static Scar)

| Metric | Single-Threshold Baseline (`r=8 -> 16`) | Multi-Scale MRL Gate (`r=8` Quarantined) |
| :---- | :---: | :---: |
| Scar Residual Before Mitosis | 0.9989 | 0.9989 |
| Scar Residual After Gate Decision | **0.0187** (Grassmannian Transparency: \-98.1%) | **0.9989** (Scar remains exposed & quarantined) |
| Echo-Chamber Reinforcement Rate | **100.0%** (Absorbed scar attractor dominates) | **0.0%** |
| Clean Semantic Healing Rate | **0.0%** (Echo-Chamber Inversion) | **100.0%** |

