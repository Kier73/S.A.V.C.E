# Stage 15.2 Findings: 400M+ Multi-Layer 5-adic Ultrametric MoE Scaling & Speculative Coalescing on Live Silicon

## Verdict: DRAM-Wall Hypothesis Confirmed (3-Factor Multiplicative Silicon Law)

Scaling our zero-float 5-adic Ultrametric Ternary MoE from `67.65M` weights (Stage 14.4, `16 MiB` L3-resident, `6.68x` speedup) to **`454.03M` ternary weights (`108.25 MiB` packed, exceeding the `105 MiB` L3 cache on Intel Xeon Platinum 8481C Sapphire Rapids)** confirms the DRAM-wall prediction and demonstrates genuine multiplicative compounding between 5-adic MoE sparsity, L3 branch residency, and `K=4, B=5` branch-local speculative expert coalescing:

- **Single-Thread (`avx512_1t`)**: **`2,324.92 tok/s`** — **`34.73x`** over iso-capacity Dense `454M` (`66.94 tok/s`), **`4.28x`** over `1x` Natural MoE (`543.64 tok/s`), and **`1.88x`** net speedup **on top of** `1x` Branch-Local MoE (`1,237.06 tok/s`).  
- **Dual-Thread (`avx512_2t`)**: **`2,935.22 tok/s`** — **`38.88x`** over iso-capacity Dense `454M` (`75.50 tok/s`), **`4.03x`** over `1x` Natural MoE (`727.78 tok/s`), and **`2.53x`** net speedup **on top of** `1x` Branch-Local MoE (`1,158.20 tok/s`).

---

## 1\. Architecture & Build Verification

- **Hardware**: Intel Xeon Platinum 8481C (Sapphire Rapids), 2 cores, AVX-512 VNNI (`vpdpbusd`), Intel `SHA-NI` (`sha256rnds2`), L1d `48 KiB`, L2 `2 MiB`, L3 `105 MiB`.  
- **Model Geometry**: `6` Transformer MoE layers × `16` ternary BitNet experts/layer (`96` experts total), `D_MODEL = 1024`, `D_FF = 2304`, `VOCAB_SIZE = 1024`, 2-bit packed ternary weights (`u = w + 1 in {0, 1, 2}` for `{-1, 0, +1}`).  
  - **Total Target Weights**: `454,033,408` ternary weights (`113,508,352` bytes \= **`108.25 MiB`** packed, exceeding the `105 MiB` L3 boundary).  
  - **Active Working Set per Token (Top-2/16 × 6 layers)**: `12` experts \= `14,155,776` bytes (**`13.50 MiB`**) \+ `0.25 MiB` shared output head `W_out`.  
  - **L2-Resident 1-Layer Self-Draft**: `D_FF = 512` (`0.25 MiB` packed FFN \+ `0.25 MiB` shared `W_out` \= **`0.50 MiB`**, 100% resident in the `2 MiB` L2 cache).  
- **Build & Zero-Float Binary Audit**:  
  - Compiled with `gcc -std=c11 -O3 -march=native -Wall -Werror -pthread` into `lib/libeg2_ultrametric_moe_400m_v15.so` and `bin/ultrametric_moe_400m_v15`.  
  - `objdump -d` floating-point instruction count: **`0`** in `.so`, **`0`** in `bin`.  
  - Hardware ISA verified in `.so`: `89` `vpdpbusd` (AVX-512 VNNI) instructions and `32` `sha256rnds2` (Intel SHA-NI) instructions.  
  - `readelf -d` NEEDED libraries: only `libc.so.6` (and `libeg2_ultrametric_moe_400m_v15.so` for `bin`) — **zero `libm` dependency**.  
  - Report artifact `stage15_2_report.json`: **`contains_float == false`** (recursively verified `0` JSON float values).

---

## 2\. Controlled Head-to-Head Silicon Benchmark (`454.03M` Iso-Capacity)

| Regime | `avx512_1t` (tok/s) | `avx512_1t` vs Dense | `avx512_2t` (tok/s) | `avx512_2t` vs Dense | Coalescing / Active Set |
| :---- | ----: | ----: | ----: | ----: | :---- |
| **(a) Dense `454M` Baseline** (96 experts/tok) | `66.936` (`14,939 µs`) | `1.000x` | `75.499` (`13,245 µs`) | `1.000x` | `108.25 MiB`/tok (DRAM-bound, `7.6–8.6 GB/s`) |
| **(b1) `1x` MoE Natural** (Top-2/16, 16-exp stream) | `543.638` (`1,839 µs`) | `8.121x` | `727.775` (`1,374 µs`) | `9.639x` | `13.50 MiB`/tok (`108 MiB` stream footprint) |
| **(b2) `1x` MoE Branch-Local** (Top-2/16, 1-branch) | `1,237.064` (`808 µs`) | `18.481x` | `1,158.202` (`863 µs`) | `15.340x` | `13.50 MiB` L3-hot working set |
| **(c) Speculative `K=4, B=5` MoE** (L2 1L draft) | **`2,324.924`** (`430 µs`) | **`34.733x`** | **`2,935.220`** (`340 µs`) | **`38.877x`** | **`5.000x` coalescing** (`2.000` unique exp/layer vs `10` slots) |

### Key Coalescing & Overhead Measurements

- **Branch-Local Expert Coalescing (`B=5`)**: **`5.000x`** (`2.000` unique experts loaded per layer per 5-token batch vs `10` total slots; `288` unique loads vs `1,440` slots across 24 verification batches).  
- **Natural 16-Expert Coalescing (`B=5` diagnostic)**: **`1.105x`** (`1,302` unique loads vs `1,440` slots), proving that exact 5-adic branch isolation is what unlocks coalescing.  
- **L2-Resident Draft Overhead**: `2.52 ms` out of `51.61 ms` (**`4%`** of total decode time in `avx512_1t`) and `6.61 ms` out of `40.88 ms` (**`16%`** in `avx512_2t`).  
- **Net Speculative Gain on Top of MoE**:  
  - vs `1x` Branch-Local MoE: **`1.879x`** (`avx512_1t`), **`2.534x`** (`avx512_2t`).  
  - vs `1x` Natural MoE: **`4.276x`** (`avx512_1t`), **`4.033x`** (`avx512_2t`).

---

## 3\. Strict Invariant Verification (All `0` Violations)

| Invariant | Scope | Measured Result |
| :---- | :---- | :---- |
| FIPS 180-4 SHA-NI Attestation | NIST `"abc"` \+ 200B multi-block | **PASS** (`sha256_shani == sha256_scalar`) |
| Cross-Branch Leakage | `2,048` tokens × `6` layers (`12,288` routes) | **`0`** leakages |
| Ultrametric Strong Triangle Inequality | `2,048` token/centroid triples | **`0`** violations / `2,048` checks |
| Ultrametric Isosceles Principle | `827` non-equilateral triples | **`0`** violations / `827` checks |
| 3-Mode Parity (`scalar_ref` / `avx512_1t` / `avx512_2t`) | `8` 1x tokens \+ `B=5` coalesced batch | **`0`** route, **`0`** logit (`max_diff=0`), **`0`** SHA-NI digest mismatches |
| Lossless Speculative Verification (`K=4, B=5` vs `1x`) | `64` autoregressive tokens (`65,536` logits) | **`0`** token mismatches, **`0`** max logit diff, **`0`** digest mismatches |

---

## 4\. Silicon Law Discovered at 400M+ Scale

Crossing the `105 MiB` L3 boundary reveals a **3-Factor Multiplicative Scaling Law** plus an **Acceptance-Rate Threshold**:

1. **MoE Sparsity Exceeds Theoretical 8x at DRAM Scale (`8.12x–9.64x`)**: Once total weights exceed L3 (`108.25 MiB > 105 MiB`), dense execution stalls on DRAM bandwidth (`~7.6–8.6 GB/s`), lifting Top-2/16 sparsity from `6.68x` (Stage 14.4) to `8.12x–9.64x`.  
2. **Ultrametric Branch Isolation Unlocks an L3 Residency Dividend (`1.59x–2.28x`)**: Zero-leakage 5-adic routing pins a branch-local sequence to `13.50 MiB` inside L3, pushing `1x` decode to `15.34x–18.48x` over Dense.  
3. **Speculative Coalescing Converts Bandwidth-Bound GEMV into L1-Amortized GEMM (`1.88x–2.53x` on top of L3-hot 1x BL, `4.03x–4.28x` on top of 1x Natural)**: Loading each `1.125 MiB` expert once for `B=5` tokens (`5.00x` coalescing) eliminates `80%` of L3/DRAM weight traffic and amortizes dual-thread synchronization overhead (making `avx512_2t` overtake `avx512_1t` at `2,935 tok/s`).  
4. **Empirical Acceptance-Rate Threshold**: In an ablation with degraded draft acceptance (`24.78%`, `1.97` tokens/batch), `K=4, B=5` still beat `1x` Natural MoE (`1.70x–1.80x`) but fell below L3-hot `1x` Branch-Local (`0.77x–0.91x`) despite `4.90x` coalescing. Thus, beating L3-hot `1x` Branch-Local requires **both** 5-adic branch coalescing **and** mean accepted tokens/batch `> ~2.6` (`1t`) / `> ~2.2` (`2t`).