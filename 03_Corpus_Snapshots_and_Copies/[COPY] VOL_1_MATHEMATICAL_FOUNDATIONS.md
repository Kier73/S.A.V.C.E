# Virtual Layer Technical Documentation Suite — Volume 1
# Mathematical & Theoretical Foundations

---

## Document Scope & Cross-Volume Navigation

This volume formalizes the complete mathematical theory, number-theoretic formulations, algebraic structures, algorithmic proofs, and closed-form state navigation theorems implemented in the Virtual Layer C99 SDK and its theoretical prototypes (`Observing Structure`, `mmiotic`).

### Cross-Volume Navigation Matrix

| Document | Filename / Link | Technical Scope |
|:---|:---|:---|
| Master Index | [`INDEX.md`](./INDEX.md) | Global architecture taxonomy, symbol glossary, DAG, coordinate spaces |
| **Volume 1** | **[`VOL_1_MATHEMATICAL_FOUNDATIONS.md`](./VOL_1_MATHEMATICAL_FOUNDATIONS.md)** *(This Document)* | **Sensors, Codonics, Feistel, Law Synthesizers, FGraph, 2-Adic Predict** |
| Volume 2 | [`VOL_2_SUBSTRATES_AND_VIRTUAL_ARCHITECTURES.md`](./VOL_2_SUBSTRATES_AND_VIRTUAL_ARCHITECTURES.md) | C99 runtime, vCPU (64-bit), RV32IM guest core, vGPU grid, memory layouts |
| Volume 3 | [`VOL_3_AUTONOMOUS_LAW_AND_ORBIT_ENGINES.md`](./VOL_3_AUTONOMOUS_LAW_AND_ORBIT_ENGINES.md) | Quantitative arbiter, EIG curiosity, parametric theorems, MMIO profiling |
| Volume 4 | [`VOL_4_DEVELOPMENT_ARTIFACTS_AND_VERIFICATION_MATRIX.md`](./VOL_4_DEVELOPMENT_ARTIFACTS_AND_VERIFICATION_MATRIX.md) | Generational ledger (Gen 1–3), 14-tier test matrix (670 tests), parity ledger |

### Mathematical Engine Subsystem Taxonomy

$$\begin{array}{|l|l|l|l|}
\hline
\textbf{Subsystem Engine} & \textbf{Implementation} & \textbf{Mathematical Core} & \textbf{Complexity} \\
\hline
\text{1. Continuous Sensor Distillation} & \texttt{vl\_signal}, \texttt{vl\_live\_sensor} & \text{von Neumann, Toeplitz Matrix, } \phi_{64} \text{ Diffusion, } H_\infty & O(N) \text{ time}, O(1) \text{ space} \\
\text{2. Quaternionic Codonics \& } S^3 & \texttt{vl\_feistel} \text{ (CRT/Quat)} & \text{Coprime CRT Ring, Exponential Map } \mathfrak{su}(2) \to S^3, \text{Slerp} & O(m) \text{ time}, O(1) \text{ space} \\
\text{3. Time-Keyed Feistel Codec} & \texttt{vl\_feistel}, \texttt{vl\_quines} & \text{16-Round Balanced Ladder, } \tau_{\text{gen}} \text{ Schedule, Feistel-CTR} & O(R) = O(1) \text{ time}, O(1) \text{ space} \\
\text{4. Closed-Form Law Synthesizers} & \texttt{vl\_ground}, \texttt{vl\_nav} & 7 \text{ Families, Divide-and-Conquer } G(t), \text{Kitamasa, Wallbreaker} & O(1)/O(\log t) \text{ fwd}, O(\log M) \text{ inv} \\
\text{5. Functional Graph Orbit} & \texttt{vl\_fgraph}, \texttt{observe\_fgraph.py} & \text{Brent Cycle Detection } (\mu, \lambda), \text{Knuth Hash Inversion} & O(\mu+\lambda) \text{ disc}, O(1) \text{ nav/inv} \\
\text{6. 2-Adic Trajectory Prediction} & \texttt{vl\_predict}, \texttt{E32\_prophecy.py} & \text{Affine Landing } x_j = \frac{3^j n + c_j}{2^{S_j}}, \text{Doob Tilt } \rho^k, \text{Borel-Cantelli} & O(1) \text{ step-skip}, O(1) \text{ space} \\
\hline
\end{array}$$

---

## 1. Continuous Sensor Distillation & Free Information Harvesting

```
+---------------------------------------------------------------------------------------------------+
|                               Continuous Sensor Distillation Pipeline                              |
|                                                                                                   |
|  [External Hardware Telemetry Streams]                                                            |
|  - MMIO Bus Read Latency Jitter (Delta t_read)                                                    |
|  - CPU Hardware Performance Counter Deltas (TSC, APERF, MPERF)                                    |
|  - Audio / Analog PCM Waveforms                                                                   |
|  - Network Packet Arrival Interval Deltas                                                         |
|         |                                                                                         |
|         v                                                                                         |
|  +---------------------------------------------------------------------------------------------+  |
|  | Hardware Clock Calibration & Nanosecond Mapping                                             |  |
|  | - CPUID Leaf 0x15 / 0x16 / 10ms Reference Window Timer Calibration                          |  |
|  | - Exact 128-bit Integer Scaling: tau_ns = floor((cycles * 10^9) / f_TSC) via vl_muldiv64     |  |
|  | - Monotonicity Clamping Invariant: tau_t = max(tau_raw, tau_{t-1} + 1)                      |  |
|  +---------------------------------------------------------------------------------------------+  |
|         |                                                                                         |
|         v                                                                                         |
|  +---------------------------------------------------------------------------------------------+  |
|  | Stage 1: Generalized Pairwise von Neumann Unbiasing                                         |  |
|  | (0, 1) -> 0,  (1, 0) -> 1,  (0, 0) and (1, 1) -> Discard                                    |  |
|  | Output Bitstream: Exact Bernoulli Parameter P(bit = 1) = 0.5                                 |  |
|  +---------------------------------------------------------------------------------------------+  |
|         |                                                                                         |
|         v                                                                                         |
|  +---------------------------------------------------------------------------------------------+  |
|  | Stage 2: 2-Universal Toeplitz Matrix Linear Hash Extraction                                 |  |
|  | y_i = Parity64( Row_i(T) & x ),  Row_i(T) = (seed_hi << (64-i)) | (seed_lo >> i)           |  |
|  | Leftover Hash Lemma Bounds Residual Bias to <= 2^{-64}                                      |  |
|  +---------------------------------------------------------------------------------------------+  |
|         |                                                                                         |
|         v                                                                                         |
|  +---------------------------------------------------------------------------------------------+  |
|  | Stage 3: Prime Modulo Non-Linear Golden Ratio Diffusion                                     |  |
|  | w_t = ((s_{t-1} ^ X_t) * phi_64) mod 2^64,   where phi_64 = 0x9E3779B97F4A7C15ULL           |  |
|  | t_t = ROTL64((Delta_tau_t * phi_64) mod 2^64, 13)                                           |  |
|  | s_t = w_t ^ t_t ^ ROTR64(w_t, 17)                                                           |  |
|  +---------------------------------------------------------------------------------------------+  |
|         |                                                                                         |
|         v                                                                                         |
|  +---------------------------------------------------------------------------------------------+  |
|  | Online Min-Entropy Estimation & Accumulation Monitor                                        |  |
|  | H_inf = -log2(p_max) in Q24.8 fixed point: H_{inf, Q8} = floor(256 * (-log2(p_max)))       |  |
|  | Output Tuple: (s_t, tau_t, H_inf, flags) with Certified Quality Threshold H_{inf, Q8} >= 1792  |
|  +---------------------------------------------------------------------------------------------+  |
+---------------------------------------------------------------------------------------------------+
```

### 1.1 Mathematical Formulation of Sensed Free Information

Let external hardware physical telemetry be modeled as a continuous time-series stream of raw observations:

$$\mathcal{S}_{\text{raw}} = \left\{ (\mathbf{x}_t, \tau_{\text{raw}, t}) \;\middle|\; \mathbf{x}_t \in \{0, 1\}^B, \, \tau_{\text{raw}, t} \in \mathbb{R}^+ \right\}_{t=0}^T$$

**Free Information Definition**: Information generated externally to the virtual processor and consumed at zero computational creation cost. The continuous ingestion engine translates $\mathcal{S}_{\text{raw}}$ into a normalized discrete computational noise tuple stream $\mathcal{S}$ preserving temporal continuity:

$$\mathcal{S} = \left\{ (s_t, \tau_t) \;\middle|\; s_t \in \{0, 1\}^{64}, \, \tau_t \in \mathbb{N}, \, \tau_t \ge \tau_{t-1} + 1 \right\}$$

### 1.2 Multi-Tier Hardware Calibration & Jitter Normalization

To ensure sub-nanosecond timestamp precision without floating-point runtime dependencies, the hardware clock frequency $f_{\text{TSC}}$ is calibrated across four hierarchical tiers (`vl_signal_calibrate_tsc`):

1. **Tier 1 (CPUID Leaf `0x15` — Crystal Clock & Core Crystal Ratio)**:
   $$f_{\text{TSC}} = \frac{f_{\text{crystal}} \cdot \text{EBX}}{\text{EAX}}$$
   where $f_{\text{crystal}}$ is resolved as:
   $$f_{\text{crystal}} = \begin{cases} \text{ECX} & \text{if } \text{ECX} > 0 \\ 24{,}000{,}000\,\text{Hz} & \text{if Intel Skylake / Kaby Lake / Coffee Lake / Ice Lake} \\ 19{,}200{,}000\,\text{Hz} & \text{if Intel Goldmont / Tremont} \\ 25{,}000{,}000\,\text{Hz} & \text{if Intel Haswell-EP / Broadwell-EP} \end{cases}$$

2. **Tier 1b (CPUID Leaf `0x16` — Processor Base Frequency)**:
   $$f_{\text{TSC}} = (\text{EAX} \ \& \ \text{0xFFFF}) \cdot 10^6\,\text{Hz}$$

3. **Tier 2 (Reference Timer Window Calibration)**:
   A reference time window $\Delta t_{\text{ref}} \approx 10\,\text{ms}$ bracketed by high-precision OS counters (`QueryPerformanceCounter` on Windows, `CLOCK_MONOTONIC_RAW` on POSIX):
   $$f_{\text{TSC}} = \left\lfloor \frac{(c_1 - c_0) \cdot f_{\text{ref}}}{\Delta \text{ticks}_{\text{ref}}} \right\rfloor$$
   where $c_0, c_1$ are hardware cycle counts (`__rdtsc()`) sampled at the start and end of the window.

4. **Tier 4 (Fallback Baseline)**:
   $$f_{\text{TSC}} = \text{VL\_DEFAULT\_TSC\_HZ} = 2{,}500{,}000{,}000\,\text{Hz} \quad (2.50\,\text{GHz})$$

#### Exact 128-Bit Integer Scale Conversion (`vl_muldiv64`)

The continuous nanosecond mapping function converts elapsed cycle counts into integer nanoseconds without precision loss or intermediate 64-bit overflow:

$$\tau_{\text{ns}}(\text{cycles}) = \left\lfloor \frac{\text{cycles} \cdot 10^9}{f_{\text{TSC}}} \right\rfloor$$

Evaluated via exact 128-bit unsigned integer arithmetic:
- On platforms supporting native 128-bit types (`__SIZEOF_INT128__`):
  $$\tau_{\text{ns}} = (\text{uint64\_t})\left( \frac{(\text{unsigned \_\_int128})\text{cycles} \cdot 10^9}{f_{\text{TSC}}} \right)$$
- On 32/64-bit platforms without compiler `__int128`, product $U \cdot V$ is decomposed into four 32-bit limbs:
  $$U = u_1 \cdot 2^{32} + u_0, \quad V = v_1 \cdot 2^{32} + v_0$$
  $$P_{00} = u_0 v_0, \quad P_{01} = u_0 v_1, \quad P_{10} = u_1 v_0, \quad P_{11} = u_1 v_1$$
  $$\text{Mid} = (P_{00} \gg 32) + (P_{01} \ \& \ \text{0xFFFFFFFF}) + (P_{10} \ \& \ \text{0xFFFFFFFF})$$
  $$\text{Prod}_{\text{lo}} = (P_{00} \ \& \ \text{0xFFFFFFFF}) \mid (\text{Mid} \ll 32)$$
  $$\text{Prod}_{\text{hi}} = P_{11} + (P_{01} \gg 32) + (P_{10} \gg 32) + (\text{Mid} \gg 32)$$
  followed by 128-by-64 bit-by-bit restoring division.

#### Monotonicity Clamping Invariant

$$\tau_t = \max\left( \tau_{\text{raw}}(\text{cycles}_t), \, \tau_{t-1} + 1 \right)$$

Guarantees strictly positive time progression $\Delta \tau_t = \tau_t - \tau_{t-1} \ge 1$ across hardware counter roll-backs, thread migrations, and virtualization interrupts.

### 1.3 3-Stage Entropy Distillation Pipeline

```
Raw Entropy Bits (Bernoulli p) 
             |
             v
[Stage 1: von Neumann Unbiasing]  ===> Extracts pure unbiased bits: P(b=1) = 0.5
             |
             v
[Stage 2: 2-Universal Toeplitz]   ===> Hashes 64-bit blocks via linear GF(2) parity
             |
             v
[Stage 3: Golden Ratio Diffusion] ===> Injects time delta & non-linear diffusion
             |
             v
Distilled Stream Word (s_t, tau_t)
```

#### Stage 1: Generalized Pairwise von Neumann Unbiasing

For an input bitstream $(b_1, b_2, b_3, \dots)$ generated by an independent and identically distributed (i.i.d.) source with unknown bias parameter $P(b_i = 1) = p \in (0, 1)$:

$$\begin{array}{|c|c|c|l|}
\hline
\textbf{Bit Pair } (b_{2k-1}, b_{2k}) & \textbf{Probability} & \textbf{Extracted Bit} & \textbf{Action} \\
\hline
(0, 1) & (1 - p)p & 0 & \text{Emit bit } 0 \\
(1, 0) & p(1 - p) & 1 & \text{Emit bit } 1 \\
(0, 0) & (1 - p)^2 & \emptyset & \text{Discard (no emit)} \\
(1, 1) & p^2 & \emptyset & \text{Discard (no emit)} \\
\hline
\end{array}$$

**Unbiasing Proof**:
$$P(\text{output} = 0) = \frac{P((0, 1))}{P((0, 1)) + P((1, 0))} = \frac{(1 - p)p}{(1 - p)p + p(1 - p)} = \frac{p(1 - p)}{2p(1 - p)} = \frac{1}{2}$$
$$P(\text{output} = 1) = \frac{P((1, 0))}{P((0, 1)) + P((1, 0))} = \frac{p(1 - p)}{2p(1 - p)} = \frac{1}{2}$$
The output bitstream is strictly unbiased with Bernoulli parameter $p_{\text{out}} = 0.5$.

#### Stage 2: 2-Universal Toeplitz Matrix Hash Extraction

Let $x \in \mathbb{F}_2^{64}$ be the input vector. A linear extraction mapping $h: \mathbb{F}_2^{64} \to \mathbb{F}_2^{64}$ is defined by a $64 \times 64$ Toeplitz matrix $T$ parameterized by a 127-bit seed $(\text{seed}_{\text{hi}}, \text{seed}_{\text{lo}})$:

$$T = \begin{pmatrix} 
t_0 & t_{-1} & t_{-2} & \cdots & t_{-63} \\
t_1 & t_0 & t_{-1} & \cdots & t_{-62} \\
t_2 & t_1 & t_0 & \cdots & t_{-61} \\
\vdots & \vdots & \vdots & \ddots & \vdots \\
t_{63} & t_{62} & t_{61} & \cdots & t_0 
\end{pmatrix}$$

The $i$-th row $\operatorname{Row}_i(T) \in \{0, 1\}^{64}$ ($0 \le i \le 63$) is generated via bitwise shifts:
$$\operatorname{Row}_0(T) = \text{seed}_{\text{lo}}$$
$$\operatorname{Row}_i(T) = (\text{seed}_{\text{hi}} \ll (64 - i)) \mid (\text{seed}_{\text{lo}} \gg i) \quad (1 \le i \le 63)$$

The hash output vector $y \in \mathbb{F}_2^{64}$ is evaluated via 64-bit parallel bitwise AND and parity reduction:
$$y_i = \bigoplus_{j=0}^{63} \left( T_{i, j} \wedge x_j \right) = \operatorname{Parity}_{64}\left( \operatorname{Row}_i(T) \ \& \ x \right)$$
$$y = \sum_{i=0}^{63} y_i \cdot 2^i$$

**Leftover Hash Lemma Bound**: For any two distinct inputs $x \neq x'$, the pairwise collision probability over uniformly chosen seeds satisfies:
$$P_{T}(T x = T x') = 2^{-64}$$

#### Stage 3: Non-Linear Prime Modulo Diffusion (Golden Ratio Accumulator)

The golden ratio fractional prime multipliers for 64-bit and 32-bit integer rings:

$$\phi_{64} = \left\lfloor 2^{64} \cdot \frac{\sqrt{5} - 1}{2} \right\rfloor = \text{0x9E3779B97F4A7C15ULL} = 11{,}400{,}714{,}819{,}323{,}198{,}485$$
$$\phi_{32} = \left\lfloor 2^{32} \cdot \frac{\sqrt{5} - 1}{2} \right\rfloor = \text{0x9E3779B9U} = 2{,}654{,}435{,}769$$

Given prior state $s_{t-1} \in \mathbb{Z}_{2^{64}}$, new sample word $X_t \in \mathbb{Z}_{2^{64}}$, and elapsed nanoseconds $\Delta \tau_t = \tau_t - \tau_{t-1}$:

1. **Non-Linear State-Sample Interaction**:
   $$w_t = \left( (s_{t-1} \oplus X_t) \cdot \phi_{64} \right) \pmod{2^{64}}$$

2. **Time Delta Prime Modulation & Rotation**:
   $$t_t = \operatorname{ROTL}_{64}\left( (\Delta \tau_t \cdot \phi_{64}) \pmod{2^{64}}, \, 13 \right)$$

3. **Multi-Directional Non-Linear Bit Diffusion**:
   $$s_t = w_t \oplus t_t \oplus \operatorname{ROTR}_{64}(w_t, 17)$$

where $\operatorname{ROTL}_{64}(x, k) = (x \ll k) \mid (x \gg (64 - k))$ and $\operatorname{ROTR}_{64}(x, k) = (x \gg k) \mid (x \ll (64 - k))$.

### 1.4 Online Min-Entropy Estimation ($H_\infty$) in Q24.8 Format

Given a sliding window of byte observations with empirical frequency table $\{c_0, c_1, \dots, c_{255}\}$ where $\sum_{i=0}^{255} c_i = N_{\text{total}}$:

$$p_{\max} = \frac{\max_{0 \le i \le 255} c_i}{N_{\text{total}}}$$

The Renyi min-entropy $H_\infty(X)$ represents the worst-case unpredictability of the distribution:

$$H_\infty(X) = -\log_2(p_{\max}) = -\frac{\ln(p_{\max})}{\ln 2} \quad (\text{bits per byte}, \, 0 \le H_\infty \le 8.0)$$

**Q24.8 Fixed-Point Integer Representation**:
$$H_{\infty, \text{Q8}} = \left\lfloor 256 \cdot \left( -\frac{\ln(p_{\max})}{\ln 2} \right) \right\rfloor$$

$$\begin{array}{|l|l|l|}
\hline
\textbf{Entropy Quality} & H_\infty \textbf{ (bits/byte)} & H_{\infty, \text{Q8}} \textbf{ Value} \\
\hline
\text{Zero Entropy (Constant)} & 0.0 & 0 \\
\text{Degraded / Low Entropy} & < 4.0 & < 1024 \\
\text{Conditioned Noise} & \ge 7.0 & \ge 1792 \\
\text{Maximal Uniform Entropy} & 8.0 & 2048 \\
\hline
\end{array}$$

**Entropy Accumulation Metric**:
$$\Delta H = H_\infty(X_t) \cdot \Delta \tau_t$$
A sample is flagged as cryptographically conditioned (`VL_SIGNAL_FLAG_ENTROPY_OK`) iff $H_{\infty, \text{Q8}} \ge 1792$.

---

## 2. Quaternionic Codonics & $S^3$ Residue Mapping

```
Integer State Word x in [0, M)
             |
             v
+-----------------------------------------------------------------------------------------------+
| Stage 1: Prime-Residue Decomposition (Chinese Remainder Theorem)                              |
| r_i = x mod p_i  for coprime moduli {p_1, p_2, p_3}                                           |
| Reconstruction: x = ( sum_{i=1}^3 (r_i * y_i mod p_i) * M_i ) mod M                          |
+-----------------------------------------------------------------------------------------------+
             |
             v  Residue Vector (r_1, r_2, r_3)
+-----------------------------------------------------------------------------------------------+
| Stage 2: Toroidal Phase Angle Projection on T^3                                               |
| theta_i = 2 * pi * r_i / p_i,    theta = (theta_1, theta_2, theta_3) in T^3                   |
| ||theta|| = sqrt(theta_1^2 + theta_2^2 + theta_3^2)                                           |
+-----------------------------------------------------------------------------------------------+
             |
             v  Phase Vector theta in su(2)
+-----------------------------------------------------------------------------------------------+
| Stage 3: Lie Group Exponential Map exp: su(2) -> S^3                                          |
| w = cos(||theta|| / 2)                                                                        |
| (x, y, z) = (theta / ||theta||) * sin(||theta|| / 2)                                          |
| Result: Unit Quaternion q = (w, x, y, z) on 3-Sphere S^3 (||q|| = 1.0)                        |
+-----------------------------------------------------------------------------------------------+
             |
             v  Unit Quaternions q_0, q_1 on S^3
+-----------------------------------------------------------------------------------------------+
| Stage 4: Riemannian Geodesic Interpolation (Slerp)                                            |
| Slerp(q_0, q_1, u) = ( sin((1-u)Omega) / sin(Omega) ) q_0 + ( sin(u*Omega) / sin(Omega) ) q_1 |
| Collinear Fallback to Nlerp when cos(Omega) > 0.9995                                          |
+-----------------------------------------------------------------------------------------------+
```

### 2.1 Prime-Residue Codonic Ring Decomposition (Chinese Remainder Theorem)

Let $R = \mathbb{Z} / M\mathbb{Z}$ be a composite modular ring decomposed over $m$ pairwise coprime moduli $\{p_1, p_2, \dots, p_m\}$ with $\gcd(p_i, p_j) = 1$ for all $i \neq j$.

$$\text{Total Ring Modulus: } M = \prod_{i=1}^m p_i$$

By the Chinese Remainder Theorem (CRT), the ring isomorphism holds:
$$R \cong \mathbb{Z}/p_1\mathbb{Z} \times \mathbb{Z}/p_2\mathbb{Z} \times \dots \times \mathbb{Z}/p_m\mathbb{Z}$$

#### Standard Default Moduli Bases

1. **3-Moduli Basis ($S^3$ Geometric Embedding)**:
   $$\{p_1, p_2, p_3\} = \{65521, 65519, 65497\}$$
   $$M = 65521 \cdot 65519 \cdot 65497 = 281{,}108{,}074{,}383{,}239 > 2^{48.00}$$

2. **4-Moduli Basis (64-Bit State Word Embedding)**:
   $$\{p_1, p_2, p_3, p_4\} = \{65521, 65519, 65497, 65479\}$$
   $$M = 65521 \cdot 65519 \cdot 65497 \cdot 65479 = 18{,}406{,}675{,}602{,}699{,}577{,}481 > 2^{63.99}$$

3. **Fermat / Mersenne Residue Basis**:
   $$\{p_1, p_2, p_3\} = \{2^{31}-1, \, 65537, \, 257\} = \{2147483647, \, 65537, \, 257\}$$
   $$M = (2^{31}-1) \cdot 65537 \cdot 257 = 36{,}170{,}086{,}419{,}038{,}337 > 2^{55.00}$$

#### Forward Decomposition & Precomputed Basis Weights

**Forward Residue Projection**:
$$x \in [0, M) \mapsto \mathbf{r} = (r_1, r_2, \dots, r_m), \quad r_i = x \bmod p_i$$

**Precomputed Basis Constants**:
$$M_i = \frac{M}{p_i}$$
$$y_i \equiv M_i^{-1} \pmod{p_i} \quad \text{computed via Extended Euclidean Algorithm}$$
$$W_i = (M_i \cdot y_i) \pmod M$$

**Reconstruction Theorem**:
$$x = \left( \sum_{i=1}^m \left[ ((r_i \cdot y_i) \bmod p_i) \cdot M_i \right] \right) \bmod M$$

**Proof of Zero-Overflow Evaluation**:
For every lane $i$, let $k_i = (r_i \cdot y_i) \bmod p_i$. Since $0 \le k_i \le p_i - 1$:
$$k_i \cdot M_i \le (p_i - 1) \cdot \frac{M}{p_i} = M - \frac{M}{p_i} < M$$
Each intermediate term is strictly smaller than $M \le 2^{64}$. Accumulation via pairwise 64-bit modular addition (`vl_mod_add64`):
$$\operatorname{AddMod}(a, b, M) = \begin{cases} a + b & \text{if } a + b < M \\ a + b - M & \text{if } a + b \ge M \end{cases}$$
guarantees bit-exact reconstruction in $O(m)$ arithmetic operations with zero integer overflow.

### 2.2 Projection from Residue Space to the 3-Sphere $S^3$

The unit 3-sphere $S^3$ is embedded in the quaternion algebra $\mathbb{H}$:

$$S^3 = \left\{ q = w + x\mathbf{i} + y\mathbf{j} + z\mathbf{k} \in \mathbb{H} \;\middle|\; \|q\|^2 = w^2 + x^2 + y^2 + z^2 = 1 \right\}$$

Given a 3-residue vector $(r_1, r_2, r_3) \in \mathbb{Z}_{p_1} \times \mathbb{Z}_{p_2} \times \mathbb{Z}_{p_3}$:

1. **Toroidal Phase Angle Mapping**:
   $$\theta_1 = \frac{2\pi r_1}{p_1}, \quad \theta_2 = \frac{2\pi r_2}{p_2}, \quad \theta_3 = \frac{2\pi r_3}{p_3}, \quad \boldsymbol{\theta} = (\theta_1, \theta_2, \theta_3) \in \mathbb{T}^3 \subset \mathbb{R}^3$$

2. **Phase Vector Euclidean Norm**:
   $$\|\boldsymbol{\theta}\| = \sqrt{\theta_1^2 + \theta_2^2 + \theta_3^2}$$

3. **Lie Algebra Exponential Map $\exp: \mathfrak{su}(2) \to S^3$**:
   For $\|\boldsymbol{\theta}\| \ge 10^{-12}$:
   $$w = \cos\left(\frac{\|\boldsymbol{\theta}\|}{2}\right)$$
   $$x = \frac{\theta_1}{\|\boldsymbol{\theta}\|} \sin\left(\frac{\|\boldsymbol{\theta}\|}{2}\right), \quad y = \frac{\theta_2}{\|\boldsymbol{\theta}\|} \sin\left(\frac{\|\boldsymbol{\theta}\|}{2}\right), \quad z = \frac{\theta_3}{\|\boldsymbol{\theta}\|} \sin\left(\frac{\|\boldsymbol{\theta}\|}{2}\right)$$
   For $\|\boldsymbol{\theta}\| < 10^{-12}$:
   $$q = (1, 0, 0, 0)$$

**Norm Invariant**:
$$\|q\|^2 = \cos^2\left(\frac{\|\boldsymbol{\theta}\|}{2}\right) + \left( \frac{\theta_1^2 + \theta_2^2 + \theta_3^2}{\|\boldsymbol{\theta}\|^2} \right) \sin^2\left(\frac{\|\boldsymbol{\theta}\|}{2}\right) = \cos^2\left(\frac{\|\boldsymbol{\theta}\|}{2}\right) + \sin^2\left(\frac{\|\boldsymbol{\theta}\|}{2}\right) = 1$$

### 2.3 Quaternion Rotation Representations on $S^3$

The unit quaternion group $S^3$ forms the double cover of the special orthogonal group $\operatorname{SO}(3)$:

$$\operatorname{Spin}(3) \cong S^3, \quad \rho: S^3 \to \operatorname{SO}(3), \quad \rho(q)(\mathbf{v}) = q \, \mathbf{v} \, q^*$$
where $\mathbf{v} = 0 + v_x\mathbf{i} + v_y\mathbf{j} + v_z\mathbf{k} \in \operatorname{Im}(\mathbb{H})$ and $q^* = w - x\mathbf{i} - y\mathbf{j} - z\mathbf{k}$.

**Inner Product and Geodesic Metric**:
$$\langle q_1, q_2 \rangle = w_1 w_2 + x_1 x_2 + y_1 y_2 + z_1 z_2$$
$$d_{S^3}(q_1, q_2) = \arccos\left( |\langle q_1, q_2 \rangle| \right)$$

### 2.4 Riemannian Geodesic Navigation & Slerp

#### Spherical Linear Interpolation (Slerp)

For two unit quaternions $q_0, q_1 \in S^3$ and interpolation parameter $u \in [0, 1]$:

$$\operatorname{Slerp}(q_0, q_1, u) = \frac{\sin((1 - u)\Omega)}{\sin\Omega} q_0 + \frac{\sin(u\Omega)}{\sin\Omega} q_1, \quad \Omega = \arccos(\langle q_0, q_1 \rangle)$$

**Shortest Arc Traversal (Antipodal Identification)**:
$$\text{If } \langle q_0, q_1 \rangle < 0 \implies q_1 \leftarrow -q_1, \quad \langle q_0, q_1 \rangle \leftarrow -\langle q_0, q_1 \rangle$$

#### Collinear Fallback (Nlerp)

When $\cos\Omega > 0.9995$ ($\Omega \to 0$), the denominator $\sin\Omega \to 0$ introduces numerical instability. The engine falls back to Normalized Linear Interpolation:

$$\operatorname{Nlerp}(q_0, q_1, u) = \frac{(1 - u)q_0 + u q_1}{\|(1 - u)q_0 + u q_1\|}$$

---

## 3. Time-Keyed Bijective Feistel Permutations

```
                         Plaintext State Word W = (L_0, R_0)
                                    |          |
                      +-------------+          |
                      |                        v
                      |        +-----------+  |
                      |        | Round 0   |  |
                      |        | F(R_0,K_0)|<-+
                      |        +-----+-----+  |
                      |              |        |
                      v              v        |
                    ( + )<-----------+        |
                      |                       |
                      +----------\ /----------+
                                  X
                      +----------/ \----------+
                      |                       |
                    L_1 = R_0               R_1 = L_0 ^ F(R_0, K_0)
                      |                       |
                     ...                     ...  (16 Rounds)
                      |                       |
                    L_16                    R_16
                      |                       |
                      +-----------+-----------+
                                  |
                        Ciphertext Word C = (L_16, R_16)
```

### 3.1 Balanced 16-Round Feistel Network Architecture

Let $W \in \{0, 1\}^{64}$ be partitioned into equal 32-bit half-words $W = (L_0, R_0)$.

**Forward Permutation (Sealing $\mathcal{E}$)**:
For rounds $r = 0, 1, \dots, R-1$ (with default $R = 16$):
$$L_{r+1} = R_r$$
$$R_{r+1} = L_r \oplus F_{32}(R_r, K_r)$$

$$\mathcal{E}(W, \tau, \sigma) = (L_R \ll 32) \mid R_R$$

**Inverse Permutation (Opening $\mathcal{D}$)**:
For rounds $r = R-1, R-2, \dots, 0$:
$$R_r = L_{r+1}$$
$$L_r = R_{r+1} \oplus F_{32}(L_{r+1}, K_r)$$

$$\mathcal{D}(C, \tau, \sigma) = (L_0 \ll 32) \mid R_0$$

### 3.2 Non-Linear Round Functions $F_{32}$ and $F_{16}$

#### 32-Bit Half-Word Round Function $F_{32}(x, K)$

$$F_{32}(x, K) = \left[ (\operatorname{ROTL}_{32}(x, 3) \oplus K) \cdot \phi_{32} \pmod{2^{32}} \right] \oplus \operatorname{ROTL}_{32}(x \oplus K, 11) \oplus \left( (K \gg 31) \ll 31 \right)$$
where $\phi_{32} = \text{0x9E3779B9U}$.

#### 16-Bit Half-Word Round Function $F_{16}(x, K)$ (32-bit Words)

$$\operatorname{rot}_{16}(x) = (x \ll 3) \mid (x \gg 13) \pmod{2^{16}}$$
$$\operatorname{mixed}_{32} = (\operatorname{rot}_{16}(x) \oplus K) \cdot (\phi_{32} \ \& \ \text{0xFFFF})$$
$$\operatorname{nonlin}_{16} = ((x \oplus K) \ll 5) \mid ((x \oplus K) \gg 11) \pmod{2^{16}}$$
$$F_{16}(x, K) = \left( \operatorname{mixed}_{32} \oplus (\operatorname{mixed}_{32} \gg 16) \oplus \operatorname{nonlin}_{16} \right) \pmod{2^{16}}$$

### 3.3 Time-Parameterized Key Schedule

Subkey $K_r \in \{0, 1\}^{32}$ at round $r$ is parameterized strictly by generation timestamp $\tau_{\text{gen}}$ and master seed $\sigma$:

$$\tau^{(r)} = \operatorname{ROTL}_{64}\left( \tau_{\text{gen}}, \, (7(r + 1)) \bmod 64 \right)$$
$$\operatorname{mixed}_r = \sigma \oplus \tau^{(r)} \oplus \left( (r + 1) \cdot \phi_{64} \pmod{2^{64}} \right)$$
$$h_r = \left( (\operatorname{mixed}_r \oplus (\operatorname{mixed}_r \gg 33)) \cdot \phi_{64} \right) \pmod{2^{64}}$$
$$K_r = \lfloor h_r \gg 32 \rfloor$$

### 3.4 Exact Bit-Reversibility Proof & Unsealing Condition

**Theorem (Bijective Reversibility & Time Unsealing)**:
Let $\mathcal{E}(w, t)$ denote Feistel sealing and $\mathcal{D}(c, t)$ denote Feistel opening. Then:
$$\mathcal{D}(\mathcal{E}(w, t_1), t_2) = w \iff t_1 = t_2$$

**Formal Algebraic Proof**:

1. **Involutive Round Reversibility**:
   Consider round step $r$. By definition of sealing:
   $$L_{r+1} = R_r, \quad R_{r+1} = L_r \oplus F(R_r, K_r)$$
   In opening, given $(L_{r+1}, R_{r+1})$ and round key $K_r$:
   $$\operatorname{recovered\_}R_r = L_{r+1} = R_r$$
   $$\operatorname{recovered\_}L_r = R_{r+1} \oplus F(L_{r+1}, K_r) = (L_r \oplus F(R_r, K_r)) \oplus F(R_r, K_r)$$
   Since the XOR operation $\oplus$ forms an abelian 2-group on $(\mathbb{F}_2^w, \oplus)$ where every element is its own inverse ($a \oplus b \oplus b = a$):
   $$\operatorname{recovered\_}L_r = L_r \oplus 0 = L_r$$
   This identity holds identically for every round $r \in [0, R-1]$ independent of whether $F$ is invertible.

2. **Key Schedule Identity ($t_1 = t_2$)**:
   If $t_1 = t_2$, then for every round index $r \in [0, R-1]$:
   $$K_r(t_1) = K_r(t_2)$$
   Opening executes the exact inverse round sequence with keys $(K_{R-1}, K_{R-2}, \dots, K_0)$, recovering $(L_0, R_0) = w$ bit-identically.

3. **Avalanche Divergence ($t_1 \neq t_2$)**:
   If $t_1 \neq t_2$, there exists at least one round key $K_r(t_1) \neq K_r(t_2)$ due to the rotational dispersion $\operatorname{ROTL}_{64}(\tau, 7(r+1) \bmod 64)$.
   By the Strict Avalanche Criterion (SAC) of $F_{32}$, each output bit flips with probability $p_{\text{flip}} \approx 0.5$, propagating across 16 rounds into pseudorandom noise:
   $$P(\mathcal{D}(\mathcal{E}(w, t_1), t_2) = w) = 2^{-64} \approx 5.421 \times 10^{-20} \quad (\text{for } t_1 \neq t_2) \quad \blacksquare$$

### 3.5 Arbitrary-Length Buffer Feistel-CTR Stream Mode

For an arbitrary byte buffer of length $L = 8B + k$ bytes ($0 \le k < 8$):

```
Plaintext Buffer:  [ Block 0 (8B) ] [ Block 1 (8B) ] ... [ Block B-1 (8B) ] [ Tail (k bytes) ]
                         |                 |                     |                    |
Time Keys:            tau + 0           tau + 1             tau + (B-1)          tau + B
                         |                 |                     |                    |
Feistel Transform:  Feistel-64        Feistel-64            Feistel-64           Feistel-CTR
                         |                 |                     |                    |
Ciphertext Buffer: [ Cipher 0 (8B)] [ Cipher 1 (8B)] ... [ Cipher B-1 (8B)] [ Cipher Tail (k)]
```

1. **Full 64-Bit Blocks ($i = 0, 1, \dots, B-1$)**:
   $$C_i = \mathcal{E}_{64}(P_i, \, \tau + i, \, \sigma)$$

2. **Tail Bytes ($k \in [1, 7]$)**:
   $$\operatorname{CTR\_MASK} = \mathcal{E}_{64}(\text{0xAA55AA55AA55AA55ULL} \oplus k, \, \tau + B, \, \sigma)$$
   $$C_{8B + b} = P_{8B + b} \oplus \left( \lfloor \operatorname{CTR\_MASK} \gg (8b) \rfloor \ \& \ \text{0xFF} \right) \quad (0 \le b < k)$$

Guarantees $L_{\text{cipher}} = L_{\text{plain}}$ with zero padding byte overhead and zero block-boundary leakage.

---

## 4. Closed-Form Law Synthesizers

```
+-----------------------------------------------------------------------------------------------+
|                             7 Canonical Generating Law Families                               |
|                                                                                               |
|  1. AFFINE / STEP / LINEAR / CONSTANT (VL_LAW_AFFINE)                                         |
|     X_t = (x0 + step * t) mod M                                                               |
|     Forward: O(1)    Inverse: O(log M) via Extended GCD                                       |
|                                                                                               |
|  2. LINEAR CONGRUENTIAL / GEOMETRIC (VL_LAW_LCG)                                              |
|     X_{t+1} = (a * X_t + c) mod M  ==>  X_t = (a^t * x0 + c * G(t, a, M)) mod M              |
|     Forward: O(log t)    Inverse: O(log M) 2-Adic Wallbreaker or bounded scan (cap 65536)     |
|                                                                                               |
|  3. LFSR / GF(2) LINEAR RECURRENCES (VL_LAW_LFSR)                                             |
|     s_t = XOR_{j=1}^L c_j * s_{t-j}                                                           |
|     Forward: O(L^2 log t) via Kitamasa in GF(2)    Inverse: O(L) Direct State Recovery       |
|                                                                                               |
|  4. C-FINITE RECURRENCES OVER GF(q) (VL_LAW_CFIN)                                             |
|     s_t = sum_{j=1}^L c_j * s_{t-j} mod q                                                     |
|     Forward: O(L^2 log t) via Kitamasa Poly-Mul    Inverse: O(q) BSGS / Orbit                 |
|                                                                                               |
|  5. FUNCTIONAL GRAPH ORBIT (VL_LAW_FGRAPH)                                                    |
|     x_t = orbit[ t < mu ? t : mu + ((t - mu) mod lam) ]                                       |
|     Forward: O(1)    Inverse: O(1) via Precomputed Multiplicative Hash Table                  |
|                                                                                               |
|  6. k-REGULAR SEQUENCE AUTOMATA (VL_LAW_KREG)                                                 |
|     x(t) = u^T * A_{d_0} * A_{d_1} * ... * A_{d_{m-1}} * v mod q                              |
|     Forward: O(D^2 log_k t)    Inverse: Digit-Trie Traversal                                  |
|                                                                                               |
|  7. MODULUS-STRATIFIED RESIDUE-CLOCK (VL_LAW_STRAT)                                           |
|     t = m * q + r  ==>  x(t) = SubLaw_r(q)                                                    |
|     Forward: O(Cost(SubLaw))    Inverse: Sieve Reconstruction                                 |
+-----------------------------------------------------------------------------------------------+
```

### 4.1 Exact Mathematical Equations for All 7 Canonical Law Families

$$\begin{array}{|l|l|l|l|}
\hline
\textbf{Family Enum} & \textbf{Generating Recurrence} & \textbf{Closed-Form Forward } x_t & \textbf{Inverse } t = f^{-1}(X) \\
\hline
\text{1. Affine} & x_{t+1} = (x_t + d) \bmod M & x_t = (x_0 + d \cdot t) \bmod M & O(\log M) \text{ via ExtGCD} \\
\text{2. LCG} & x_{t+1} = (a x_t + c) \bmod M & x_t = a^t x_0 + c G(t, a, M) \bmod M & O(\log M) \text{ 2-Adic / bounded scan} \le 65536 \\
\text{3. LFSR} & s_t = \bigoplus_{j=1}^L c_j s_{t-j} & \text{Kitamasa in } \mathbb{F}_2[x] / P(x) & O(L) \text{ State Inverse} \\
\text{4. CFIN} & s_t = \sum_{j=1}^L c_j s_{t-j} \bmod q & \text{Kitamasa in } \mathbb{F}_q[x] / P(x) & O(q) \text{ BSGS} \\
\text{5. FGraph} & x_{t+1} = f(x_t) & \text{orbit}[\mu + ((t - \mu) \bmod \lambda)] & O(1) \text{ Hash Table} \\
\text{6. KReg} & \mathbf{v}_{j+1} = \mathbf{A}_{d_j} \mathbf{v}_j & \mathbf{u}^T \left( \prod \mathbf{A}_{d_j} \right) \mathbf{v} \bmod q & \text{Digit-Path Search} \\
\text{7. Strat} & x(t) = \mathcal{L}_{t \bmod m}(\lfloor t/m \rfloor) & \text{SubLaw}_{t \bmod m}(\lfloor t / m \rfloor) & \text{Residue Sieve} \\
\hline
\end{array}$$

#### Family 1: Affine Progression (`VL_LAW_AFFINE`)
$$X_t = (x_0 + d \cdot t) \pmod M$$
- **Constant Sub-Case**: $d = 0 \implies X_t = x_0$.
- **Linear Ramp Sub-Case**: $M = 0 \implies X_t = x_0 + d \cdot t$ (in $\mathbb{Z}$).
- **Step / Piecewise Affine**: Affine over partitioned time intervals $[t_k, t_{k+1})$.
- **Forward Complexity**: $O(1)$ operations via `vl_mul_mod64(d, t, M) + x0`.
- **Inverse Navigation ($t = f^{-1}(X)$)**:
  - If $M = 0$: $t = \frac{X - x_0}{d}$ if $d \mid (X - x_0)$, else unreachable (`VL_ERR_NOT_FOUND`).
  - If $M > 0$: Let $g = \gcd(d, M)$. A solution exists iff $(X - x_0) \equiv 0 \pmod g$.
    $$t \equiv \left( \frac{X - x_0}{g} \right) \cdot \left( \frac{d}{g} \right)^{-1} \pmod{\frac{M}{g}}$$
    Computed in $O(\log M)$ time using the Extended Euclidean Algorithm (`vl_nav_ext_gcd64`).

#### Family 2: Linear Congruential Generator / Geometric (`VL_LAW_LCG`)
$$X_{t+1} = (a X_t + c) \pmod M$$
Unfolding the recurrence $t$ times:
$$X_t = a^t x_0 + c \sum_{i=0}^{t-1} a^i \pmod M = \left( a^t x_0 + c \cdot G(t, a, M) \right) \pmod M$$
- **Inverse Navigation ($t = f^{-1}(X)$)**: For full 2-adic moduli ($M = 2^k$, $a \equiv 1 \bmod 4$, $c$ odd), `vl_find_lcg_2adic` recovers $t$ in $O(\log M)$. For general moduli, `vl_find_lcg_bsgs` performs a bounded linear scan $t < \min(\text{max\_order}, 65536, M)$ (`src/vl_nav.c:532`); the proven recoverable point $t = 4242$ is certified bit-exact by Tier 11 `bench_c5_navigation_astronomical`.

### 4.2 Divide-and-Conquer Geometric Summation $G(t, a, M)$ in $O(\log t)$

The standard geometric series formula $G(t) = \frac{a^t - 1}{a - 1}$ fails when $\gcd(a - 1, M) \neq 1$. The divide-and-conquer algorithm evaluates $G(t, a, M) = \sum_{i=0}^{t-1} a^i \bmod M$ unconditionally for all $a, M$:

$$\begin{aligned}
G(0, a, M) &= 0 \\
G(1, a, M) &= 1 \bmod M \\
G(2k, a, M) &= \sum_{i=0}^{2k-1} a^i = \sum_{i=0}^{k-1} a^i + a^k \sum_{i=0}^{k-1} a^i = G(k, a, M) \cdot (1 + a^k) \pmod M \\
G(2k+1, a, M) &= 1 + a \sum_{i=0}^{2k-1} a^i = \left( a \cdot G(2k, a, M) + 1 \right) \pmod M
\end{aligned}$$

**Iterative Bitwise Algorithm (`vl_geom_sum_mod`)**:
```
Algorithm: Divide-and-Conquer Geometric Summation
Input: Multiplier a, exponent t, modulus M
Output: G(t, a, M) = sum_{i=0}^{t-1} a^i mod M

1. G_acc = 0, A_acc = 1, G_base = 1, A_base = a mod M
2. while t > 0:
3.     if (t & 1) == 1:
4.         G_acc = (G_acc + A_acc * G_base) mod M
5.         A_acc = (A_acc * A_base) mod M
6.     G_base = (G_base * (1 + A_base)) mod M
7.     A_base = (A_base * A_base) mod M
8.     t = t >> 1
9. return G_acc
```
**Complexity**: Evaluates $G(t, a, M)$ in $\le 2 \log_2 t$ modular multiplications without requiring modular invertibility of $a-1$.

### 4.3 Kitamasa Modular Polynomial Exponentiation in $O(L^2 \log t)$

For a C-finite linear recurrence $s_t = \sum_{j=1}^L c_j s_{t-j} \pmod q$ of order $L \le 64$ with characteristic polynomial:
$$P(x) = x^L - \sum_{j=1}^L c_j x^{L-j} \in \mathbb{F}_q[x]$$

To compute state $s(t)$ at astronomical coordinate $t \ge 10^{15}$:
1. Compute the polynomial remainder $R(x) = x^t \bmod P(x)$ where $\deg(R) < L$:
   $$x^t \equiv \sum_{i=0}^{L-1} R_i x^i \pmod{P(x)}$$
   via binary exponentiation of polynomials:
   $$R^{(k+1)}(x) = \left( R^{(k)}(x) \cdot R^{(k)}(x) \right) \bmod P(x)$$
2. Multiply two degree-$(L-1)$ polynomials $A(x) \cdot B(x)$ in $O(L^2)$ time to obtain $T(x)$ of degree $2L-2$.
3. Reduce degree from $2L-2$ down to $L-1$ using recurrence $x^k \equiv \sum_{j=0}^{L-1} c_{L-1-j} x^{k-L+j} \pmod{P(x)}$ in $O(L^2)$ time.
4. Evaluate state $s(t)$ via inner product with initial seed samples $(s_0, s_1, \dots, s_{L-1})$:
   $$s(t) = \sum_{i=0}^{L-1} R_i \cdot s_i \pmod q$$

**Complexity Comparison**:
$$\begin{array}{|l|l|l|}
\hline
\textbf{Method} & \textbf{Time Complexity} & \textbf{Space Complexity} \\
\hline
\text{Step-by-Step Emulation} & O(t \cdot L) & O(L) \\
\text{Companion Matrix Exponentiation} & O(L^3 \log t) & O(L^2) \\
\textbf{Kitamasa Modular Exponentiation} & \mathbf{O(L^2 \log t)} & \mathbf{O(L)} \text{ (Zero Heap)} \\
\hline
\end{array}$$

### 4.4 2-Adic Bit-Lifting Discrete Log Solver ("The Wallbreaker")

**Problem**: For a full-period affine LCG $X_{t+1} = (a X_t + c) \bmod 2^r$ where $a \equiv 1 \pmod 4$ and $c \equiv 1 \pmod 2$, invert target state $X$ to recover coordinate $t = f^{-1}(X)$ in $o(\sqrt{M})$ time.

```
Target State X mod 2^r
         |
         v
[Linearize Recurrence]: d0 = (a-1)*x0 + c,  dX = (a-1)*X + c mod 2^r
         |
         v
[Discrete Log Ratio]:  R = dX * d0^{-1} == a^t mod 2^r
         |
         v
[2-Adic Bit-Lifting Loop for k = 0 to r-3]:
  Evaluate residue: res = R * a^{-s_k} mod 2^{k+3}
  If res == 1 mod 2^{k+3}       ==> Bit b_k = 0
  If res == 1 + 2^{k+2} mod 2^{k+3} ==> Bit b_k = 1, s_{k+1} = s_k | (1 << k)
         |
         v
[Direct Coordinate Recovery]: t = s in O(r) = O(log M) bit-steps!
```

**Mathematical Derivation & Proof**:

1. **Affine Linearization**:
   $$(a - 1)X_t + c = a^t \left( (a - 1)x_0 + c \right) \pmod{2^r}$$
   Let $d_0 = (a - 1)x_0 + c \bmod 2^r$ and $d_X = (a - 1)X + c \bmod 2^r$.
   Since $a \equiv 1 \pmod 4$, $a - 1$ is even; since $c$ is odd, $d_0$ and $d_X$ are odd integers, hence invertible in $\mathbb{Z}/2^r\mathbb{Z}$.

2. **Discrete Logarithm Formulation**:
   $$R = d_X \cdot d_0^{-1} \equiv a^t \pmod{2^r}$$

3. **2-Adic Valuation Lemma**:
   For any multiplier $a \equiv 1 \pmod 4$, there exists an odd integer $u$ such that $a = 1 + 4u$.
   By induction on $k \ge 0$:
   $$a^{2^k} \equiv 1 + 2^{k+2} u_k \pmod{2^{k+3}} \quad (u_k \text{ odd}) \implies a^{2^k} \equiv 1 + 2^{k+2} \pmod{2^{k+3}}$$

4. **Bit-by-Bit Lifting**:
   Let the exponent be binary expanded as $t = \sum_{i=0}^{r-3} b_i 2^i$. Suppose bits $b_0, b_1, \dots, b_{k-1}$ are recovered, with partial sum $s_k = \sum_{i=0}^{k-1} b_i 2^i$.
   Multiplying $R$ by $a^{-s_k} \pmod{2^r}$:
   $$R \cdot a^{-s_k} \equiv a^{t - s_k} \equiv a^{b_k 2^k + \sum_{i=k+1}^{r-3} b_i 2^i} \equiv \left( a^{2^k} \right)^{b_k} \pmod{2^{k+3}}$$
   Evaluating modulo $2^{k+3}$:
   $$R \cdot a^{-s_k} \equiv \begin{cases} 1 \pmod{2^{k+3}} & \implies b_k = 0 \\ a^{2^k} \equiv 1 + 2^{k+2} \pmod{2^{k+3}} & \implies b_k = 1 \end{cases}$$

5. **Complexity**: Recovers each bit $b_k$ in $O(1)$ operations $\implies$ Total time $O(r) = O(\log M)$ bit-steps, auxiliary memory $O(1)$ space.

---

## 5. Functional Graph Orbit Decomposition

```
x_0 ---> x_1 ---> ... ---> x_{mu-1} ---> x_{mu} ---> x_{mu+1} ---> ... ---> x_{mu+lam-1}
                                           ^                                    |
                                           |                                    |
                                           +------------------------------------+
                                                     Cycle Period lambda
|<------------ Pre-period mu ------------>|<----------- Cycle lambda ----------->|
|<------------------------ Total Materialized Orbit ---------------------------->|
```

### 5.1 Orbit Structure on Finite Sets

Let $f: X \to X$ be an arbitrary deterministic state map over a finite state space $|X| \le 2^{64}$. For any initial seed $x_0 \in X$, the generated trajectory $x_t = f^t(x_0)$ is eventually periodic:

- **Pre-Period (Transient Tail)**:
  $$\mu = \min \left\{ i \ge 0 \;\middle|\; \exists j > i, \, f^i(x_0) = f^j(x_0) \right\}$$
- **Cycle Length (Attractor Period)**:
  $$\lambda = \min \left\{ p \ge 1 \;\middle|\; f^\mu(x_0) = f^{\mu + p}(x_0) \right\}$$
- **Materialized Orbit Table**:
  $$\Omega = \{ x_0, x_1, \dots, x_{\mu + \lambda - 1} \}, \quad |\Omega| = \mu + \lambda$$

### 5.2 Brent's Cycle Detection Algorithm ($O(1)$ Memory)

Brent's algorithm replaces Floyd's two-pointer method with power-of-two teleportation, reducing total transition evaluations by up to $36\%$.

```
Algorithm: Brent Cycle Detection & Orbit Decomposition (vl_fgraph_brent_cycle)
Input: Step function callback f, initial state x0, max_search bound
Output: Pre-period mu, cycle length lam

1. [Fixed Point Check]
   x1 = f(x0)
   if x0 == x1: return mu = 0, lam = 1

2. [Phase 1: Discover Cycle Length lam via Power-of-Two Teleportation]
   power = 1, lam = 1, tort = x0, hare = x1, steps = 1
   while tort != hare:
       if steps >= max_search: return VL_ERR_TIMEOUT
       if power == lam:
           tort = hare
           power = power << 1
           lam = 0
       hare = f(hare)
       lam = lam + 1
       steps = steps + 1

3. [Phase 2: Discover Pre-Period mu via Lockstep Stride]
   tort = x0, hare = x0
   for i = 0 to lam - 1:
       hare = f(hare)
       steps = steps + 1
   mu = 0
   while tort != hare:
       tort = f(tort)
       hare = f(hare)
       mu = mu + 1
       steps = steps + 2
       if steps >= max_search: return VL_ERR_TIMEOUT

4. return mu, lam
```

**Complexity Bounds**:
- **Space Complexity**: $O(1)$ auxiliary memory (stores only 5 integer registers: `tort`, `hare`, `power`, `lam`, `mu`).
- **Time Complexity**: $\le (\mu + \lambda) \cdot \left(1 + \frac{1}{\ln 2}\right) \approx 2.44(\mu + \lambda)$ evaluations of $f$ (strictly superior to Floyd's $3(\mu + \lambda)$).

### 5.3 Closed-Form Far-Orbit Indexing & Inverse Hash Inversion

#### Forward State Evaluation in $O(1)$

$$f^t(x_0) = \begin{cases} \operatorname{orbit}[t] & \text{if } t < \mu \\ \operatorname{orbit}\left[ \mu + ((t - \mu) \bmod \lambda) \right] & \text{if } t \ge \mu \end{cases}$$

Computes state at astronomical coordinates ($t = 10^{15}$ or $t = 2^{60}$) in $< 5\,\text{ns}$ via direct array indexing.

#### Inverse Coordinate Lookup via Knuth Multiplicative Hash Table

A zero-heap 4096-slot hash table (`vl_fgraph_inv_table_t`) indexed by Knuth's multiplicative golden ratio hash:

$$h(k) = \left( (k \cdot \phi_{64}) \oplus (k \gg 32) \right) \ \& \ \text{0x0FFF}$$

Maps target state value $X \mapsto t_{\text{earliest}}$ using open addressing linear probing.
- Returns smallest coordinate $t$ if $X \in \Omega$.
- Returns explicit `VL_ERR_NOT_FOUND` if target state is off-orbit.

---

## 6. Piecewise 2-Adic Valuation & Trajectory Prediction

```
Residue Class r mod 2^D
         |
         | (Low-bit trajectory stable while m_i >= 2^{v_i+1})
         v
+-------------------------------------------------------------------------------+
| Valuation Invariant: v_i = v_2(3 * x_{i-1} + 1)                               |
| Cumulative Factor:   S_j = sum_{i=1}^j v_i                                    |
| Affine Offset:       c_0 = 0, c_i = 3 * c_{i-1} + 2^{S_{i-1}}                 |
| Affine Formula:      x_j = (3^j * n + c_j) / 2^{S_j}                           |
+-------------------------------------------------------------------------------+
         |
         | Strict Drop Check: 2^{S_j} - 3^j > 0  AND  c_j < (2^{S_j} - 3^j) * n_min
         v
[Certified O(1) Step-Skip Jump] ===> Landing x_j < n provably exact!
```

### 6.1 Accelerated 2-Adic Dynamical Map

The accelerated $3x+1$ dynamical map over odd integers $n \in 2\mathbb{N} + 1$:

$$T(v) = \frac{3v + 1}{2^{v_2(3v + 1)}}$$
where $v_2(x) = \operatorname{ctz}(x)$ is the 2-adic valuation (number of trailing zero bits).

### 6.2 Residue Trajectory Class Partitioning

Let $M = 2^D$ be a power-of-two modulus ($8 \le M \le 65536$).
For any odd residue $r \in [1, M)$, the low-bit valuation sequence $v_1, v_2, \dots, v_j$ is invariant for all $n \equiv r \pmod M$ provided the remaining modular window satisfies:

$$m_i \ge 2^{v_i + 1}, \quad m_0 = M, \quad m_i = \frac{m_{i-1}}{2^{v_i}}$$

### 6.3 Exact Affine Landing Theorem

**Theorem (Affine Trajectory Certificate)**:
For every member $n \equiv r \pmod M$ of a stable residue class, the exact state after $j$ accelerated steps is given by the affine identity:

$$x_j = \frac{3^j n + c_j}{2^{S_j}}$$
where:
$$S_j = \sum_{i=1}^j v_i$$
$$c_0 = 0, \quad c_j = 3 c_{j-1} + 2^{S_{j-1}} = \sum_{k=0}^{j-1} 3^{j - 1 - k} 2^{S_k}$$

#### Strict Drop Invariant

$$x_j < n \iff \frac{3^j n + c_j}{2^{S_j}} < n \iff c_j < \left( 2^{S_j} - 3^j \right) n$$

Because $2^{S_j} - 3^j > 0$ and $c_j > 0$, the inequality is monotonically satisfied for all $n \ge n_{\min} = r + M$.

#### 128-Bit Exact Arithmetic Implementation (`predict_affine_landing`)

To evaluate numerator $3^j n + c_j$ for $n < 2^{62}$ without integer overflow:
$$\operatorname{prod}_{\text{lo}} = 3^j \cdot n, \quad \operatorname{prod}_{\text{hi}} = \operatorname{MulHi}_{64}(3^j, n)$$
$$\operatorname{num}_{\text{lo}} = \operatorname{prod}_{\text{lo}} + c_j, \quad \operatorname{num}_{\text{hi}} = \operatorname{prod}_{\text{hi}} + (\operatorname{num}_{\text{lo}} < \operatorname{prod}_{\text{lo}} ? 1 : 0)$$
$$\operatorname{Landing} = \begin{cases} \operatorname{num}_{\text{hi}} \gg (S_j - 64) & \text{if } S_j \ge 64 \\ (\operatorname{num}_{\text{hi}} \ll (64 - S_j)) \mid (\operatorname{num}_{\text{lo}} \gg S_j) & \text{if } S_j < 64 \end{cases}$$

### 6.4 Doob Martingale Tilt Bound & Almost-Sure Drop Theorem

Let $S_k = \sum_{i=1}^k v_i$ be the cumulative 2-adic valuation after $k$ steps. Under the 2-adic probability measure $P(v = m) = 2^{-m}$, the moment generating function is tilted:

$$\mathbb{E}\left[ e^{\theta v} \right] = \sum_{m=1}^\infty 2^{-m} e^{\theta m} = \frac{e^\theta / 2}{1 - e^\theta / 2} = \frac{e^\theta}{2 - e^\theta} \quad (\text{for } \theta < \ln 2)$$

**First Crossing Time**:
$$T^* = \min \left\{ t \ge 1 \;\middle|\; S_t > t \log_2 3 \right\}$$
where $\log_2 3 \approx 1.5849625$.

**Doob Martingale Survivor Bound**:
The fraction of surviving non-dropping trajectories of length $k$:
$$f(k) = \frac{|S_k|}{4^k} \le \rho^k$$
where $\rho = \inf_{\theta > 0} \mathbb{E}[e^{\theta(v - \log_2 3)}] \approx 0.9995 < 1$.

**Almost-Sure Drop Theorem**:
By the Borel-Cantelli Lemma over 2-adic congruence slabs:
$$\sum_{k=1}^\infty f(k) \le \sum_{k=1}^\infty \rho^k = \frac{\rho}{1 - \rho} < \infty \implies P\left( \delta(n) = \infty \;\middle|\; n \text{ odd} \right) = \lim_{k \to \infty} f(k) = 0$$

#### The Exact Proof Boundary (The Honest Gap)
- **What is proven**: Measure-theoretic density-1 convergence ($P(\text{drop}) = 1$) and verified 0-mismatch execution up to $2^{71}$.
- **The Gap**: An arithmetic measure-zero non-dropping trajectory cannot be excluded by statistical measures $f(k)$ alone, as a non-dropper and a dropper of depth $k$ share identical residue prefixes modulo $2^{2k+1}$.

---

## 7. Cross-Module Mathematical Index & Verification Ledger

$$\begin{array}{|l|l|l|l|}
\hline
\textbf{Mathematical Construct} & \textbf{Exact Equation / Theorem} & \textbf{C99 Source Location} & \textbf{Verified Test Suite} \\
\hline
\text{von Neumann Unbiasing} & (0,1)\to 0, (1,0)\to 1, P(\text{bit}=1)=0.5 & \texttt{vl\_signal.c:254} & \texttt{test\_m4\_live\_sensor.c} \\
\text{Toeplitz Matrix Hash} & y_i = \operatorname{Parity}_{64}(\operatorname{Row}_i(T) \ \& \ x) & \texttt{vl\_signal.c:341} & \texttt{test\_m4\_live\_sensor.c} \\
\text{Golden Ratio Diffusion} & s_t = w_t \oplus t_t \oplus \operatorname{ROTR}(w_t, 17) & \texttt{vl\_signal.c:380} & \texttt{test\_m4\_live\_sensor.c} \\
\text{Min-Entropy Fixed Point} & H_{\infty, \text{Q8}} = \lfloor 256 \cdot (-\log_2 p_{\max}) \rfloor & \texttt{vl\_signal.c:401} & \texttt{test\_m4\_live\_sensor.c} \\
\text{CRT Reconstruction} & x = \sum (r_i y_i \bmod p_i) M_i \bmod M & \texttt{vl\_feistel.c:327} & \texttt{test\_milestone1.c} \\
\text{Quaternion } S^3 \text{ Map} & q = \cos(\theta/2) + \hat{\theta}\sin(\theta/2) & \texttt{vl\_feistel.c:360} & \texttt{test\_milestone1.c} \\
\text{Geodesic Slerp} & \operatorname{Slerp}(q_0, q_1, u) = \frac{\sin((1-u)\Omega)}{\sin\Omega}q_0 + \frac{\sin(u\Omega)}{\sin\Omega}q_1 & \texttt{vl\_feistel.c:433} & \texttt{test\_milestone1.c} \\
\text{Feistel Key Schedule} & K_r = \lfloor ((\text{mix} \oplus (\text{mix}\gg 33))\phi_{64}) \gg 32 \rfloor & \texttt{vl\_feistel.c:36} & \texttt{test\_milestone1.c} \\
\text{Feistel Bijectivity} & \mathcal{D}(\mathcal{E}(w, t_1), t_2) = w \iff t_1 = t_2 & \texttt{vl\_feistel.c:52} & \texttt{test\_milestone1.c} \\
\text{Geometric Sum Recurrence} & G(2k) = G(k)(1+a^k) \bmod M & \texttt{vl\_nav.c:120} & \texttt{test\_milestone1.c} \\
\text{Kitamasa Polynomial Mod} & x^t \bmod P(x) = \sum R_i x^i & \texttt{vl\_nav.c:164} & \texttt{test\_milestone5\_vgpu.c} \\
\text{2-Adic LCG Wallbreaker} & R a^{-s_k} \equiv 1 + b_k 2^{k+2} \pmod{2^{k+3}} & \texttt{vl\_nav.c:446} & \texttt{test\_adversarial\_math.c} \\
\text{Brent Cycle Discovery} & \text{Teleport } 2^k, \text{ Lockstep Stride } \lambda & \texttt{vl\_fgraph.c:44} & \texttt{test\_r1\_fgraph.c} \\
\text{2-Adic Prophecy Landing} & x_j = (3^j n + c_j) / 2^{S_j} & \texttt{vl\_predict.c:47} & \texttt{test\_r5\_predict.c} \\
\hline
\end{array}$$

---
*End of Volume 1 Technical Documentation.*
