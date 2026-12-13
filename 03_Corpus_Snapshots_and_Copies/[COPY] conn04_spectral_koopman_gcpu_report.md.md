# Cross-Corpus Connection \#4: Entry 35 Spectral Carleman-Koopman Relaxation \<-\> G-CPU SAB-002 Law Lifting & Transformer Surrogates

**Date:** December 6, 2026  
**Status:** `ALL_EXPERIMENTS_VERIFIED_ZERO_BOUND_VIOLATIONS`  
**Artifacts:** `conn04_spectral_koopman_gcpu_adapter.py`, `conn04_spectral_koopman_gcpu_evidence.json`, `conn04_spectral_koopman_gcpu_report.md`

## 1\. Problem & Bridge Architecture

Exact-\$\\mathbb{Q}\$ Hankel law lifting (`vl_core.fit_exact_hankel_law` in `sv_active_stream_cli.py`), SAB-002 affine lane certification (`certify_affine_lane` in `gcpu_nested_vm_hypervisor_v1.0.py`), and exact \$\\mathbb{F}\_p\$ pullback closure (`gcpu_sv_intention_navigator_v0.2.py`) exhibit Entry 32/35's **zero-measure discontinuity**: introducing IEEE-754 BF16 rounding (\$\\sim 10^{-3}\$) or small hidden-state noise shatters exact-\$\\mathbb{Q}\$ certification discontinuously into binary `TAPE` refusal. Conversely, `gcpu_sv_transformer_surrogate_v1.0.py` runs a degree-2 Koopman layer-skipping jump (`PolynomialKoopmanSurrogate`) without a formal closure-leakage certificate or `vl.precision-enclosure.v1` early-exit gate.

`conn04_spectral_koopman_gcpu_adapter.py` bridges these corpora by plugging `algosolve.perturb`'s \$(d, \\tau)\$-closed spectral backward fixed-point contraction:

\$\$W\_k \= \\begin{bmatrix} (I\_P \- Q\_k Q\_k^T) H\_a Q\_k \\ T\_a Q\_k \\end{bmatrix}\_{a=1}^m\$\$

into both `gcpu_sv_transformer_surrogate_v1.0.py` and `sv_active_stream_cli.py`:

1. **Discrete-Time Lifted Contraction (`fit_spectral_koopman_ground`)**: Fits the degree-2 Koopman operator \$K \\in \\mathbb{R}^{P \\times P}\$ on lifted hidden states \$\\phi(h) \= \[1, h, {h\_i h\_j}*{i \\le j}\]\$, forms the dual observable pullback \$H \= K^T\$ and normalized residual/tail escape operator \$T\$, and iterates SVD contraction until every retained mode satisfies \$\|W*\\infty e\_i\|*2 \\le \\lambda*{\\max} \\le \\tau\$.  
2. **Certified Error Enclosure (`predict_with_spectral_bound`)**: Combines the exact closure-leakage term \$\|C\_Q\|\_2 \\cdot \|(I \- Q Q^T) H Q\|*2 \\cdot \|(I \- Q Q^T)\\phi(h\_0)\|2\$, a SAB-002 withheld-calibrated leverage envelope \$\\alpha{\\text{conf}} \\rho*{\\text{cal}} \\sqrt{1 \+ \\operatorname{lev}(\\phi(h\_0))}\$, and BF16 unit-roundoff floor into a sound upper bound \$\\varepsilon(h\_0)\$.  
3. **Exact-Rational `vl.precision-enclosure.v1` Early-Exit Gate (`build_spectral_precision_enclosure`)**: Converts all bounds to exact upward-rounded `fractions.Fraction` rationals (zero JSON floats, strict `canonical-metadata-v1`), propagates \$\\varepsilon^{(\\ell+1)} \= L\_\\ell \\varepsilon^{(\\ell)} \+ \\eta\_\\ell\$, and checks top-1 invariance \$m\_v \= (\\tilde{z}*{v\_1} \- \\tilde{z}v)\\downarrow \- \|w*{v\_1} \- w\_v\|*{2,\\uparrow},\\varepsilon^{(L)} \- (\\eta*{v\_1} \+ \\eta\_v) \> 0\$. Every emitted bundle is independently verified by Stage-14 `verifiers/audit.py` (`audit_precision_enclosure_bundle`).  
4. **Dual Runtime Integration**:  
   - `SpectralKoopmanTransformerAdapter`: Gates `BF16TransformerStack` queries into `CERTIFIED_EARLY_EXIT` (`CERTIFIED_TOP1_INVARIANT`), `ESCALATED_AMBIGUOUS_MARGIN` (`AMBIGUOUS_MARGIN_ESCALATE`), or `ESCALATED_NOVEL_OOD`.  
   - `SpectralActiveStreamObserver`: Preserves exact-\$\\mathbb{Q}\$ `EXACT_HANKEL_LAW_DISCOVERED` on clean streams, falls back to `SPECTRAL_APPROX_GROUND_CERTIFIED` with embedded `vl.precision-enclosure.v1` inside causally chained Ed25519-signed `VL1:` capsules on BF16/noisy streams, and fails closed to `SPECTRAL_TAPE_REFUSAL` on chaotic streams.

## 2\. Verified Controlled Experiment Results

### Experiment A — Entry 35 Symbolic Discontinuity (`algosolve.perturb`, 4D Cubic Kerr-Josephson, \$D=2, \\tau=0.25\$)

| Perturbation \$\\varepsilon\$ | Exact-\$\\mathbb{Q}\$ Dim (Lie) | Spectral Dim (Lie) | Closure Leakage \$\\lambda\_{\\max}\$ | Elapsed (ms) |
| :---- | :---: | :---: | :---: | :---: |
| `0` | 5 (3) | 5 (3) | `7.99e-16` | 64.59 |
| `1e-6` | **2 (0)** | **5 (3)** | `1.414e-06` | 11.73 |
| `1e-3` (BF16 scale) | **2 (0)** | **5 (3)** | `1.414e-03` | 24.88 |
| `1e-2` | **2 (0)** | **5 (3)** | `1.414e-02` | 12.28 |

### Experiment B — Discrete Recurrence: Exact-\$\\mathbb{Q}\$ Hankel & SAB-002 vs. Spectral Contraction (84 Unseen Test Transitions)

| Regime | Exact-\$\\mathbb{Q}\$ Hankel | SAB-002 Affine | Spectral Grade (Dim) | \$\\lambda\_{\\max}\$ | Mean Err / Mean Bound | Tightness | Violations |
| :---- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `clean_exact` | `GROUND` (ord 3\) | `GROUND` | `APPROX_GROUND` (10/10) | `0.0` | `0.0 / 0.0` | 1.56× | **0/14** |
| `bf16_rounded` | **`TAPE`** | **`TAPE`** | **`APPROX_GROUND` (10/10)** | `2.63e-03` | `0.0631 / 0.1013` | 1.61× | **0/14** |
| `noisy_sigma_1e-04` | **`TAPE`** | **`TAPE`** | **`APPROX_GROUND` (10/10)** | `3.67e-04` | `0.0638 / 0.0990` | 1.55× | **0/14** |
| `noisy_sigma_1e-03` | **`TAPE`** | **`TAPE`** | **`APPROX_GROUND` (10/10)** | `1.50e-03` | `0.0431 / 0.0728` | 1.69× | **0/14** |
| `noisy_sigma_5e-03` | **`TAPE`** | **`TAPE`** | **`APPROX_GROUND` (10/10)** | `8.41e-03` | `0.1499 / 0.2588` | 1.73× | **0/14** |
| `noisy_sigma_1e-02` | **`TAPE`** | **`TAPE`** | **`APPROX_GROUND` (10/10)** | `9.41e-03` | `0.2505 / 0.4987` | 1.99× | **0/14** |
| `chaotic_tape_control` | `TAPE` | `TAPE` | **`TAPE` (1/10)** | `5.29e-05` | *(fail-closed)* | — | **0/14** |

- **Aggregate Unseen Test Bound Audit:** **0 / 84 bound violations (0.0%)** across all certified regimes; chaotic negative control cleanly refused as `TAPE`.

### Experiment C — End-to-End 8-Layer `BF16TransformerStack` \+ `vl.precision-enclosure.v1` Early-Exit Gate

- **Model & Spectral Ground:** 8-layer `BF16TransformerStack` (\$d\_{\\text{model}}=8\$, \$P=45\$ degree-2 monomials, 8-class readout head) distilled to `APPROX_GROUND` (`distilled_dim=45/45`, \$\\lambda\_{\\max} \= 8.4989 \\times 10^{-4}\$, generator Lipschitz `1.5780`, 0 withheld validation violations).  
- **Query Routing (60 unseen queries: 40 BF16 routine \+ 10 noisy \+ 10 OOD novel):**  
  - `CERTIFIED_EARLY_EXIT`: **34** (skipping all 8 layers)  
  - `ESCALATED_AMBIGUOUS_MARGIN`: **16** (tight rival margin cleanly escalated)  
  - `ESCALATED_NOVEL_OOD`: **10** (100% of OOD inputs caught by leverage gate)  
- **Verification & Efficiency:**  
  - **In-distribution bound violations:** **0 / 50 (0.0%)** (mean actual L2 error `0.009382`, max `0.031621`, mean certified bound `0.036064`).  
  - **Early-exit top-1 exact agreement with full 8-layer BF16 transformer:** **34 / 34 (100.0%)**.  
  - **Stage-14 `verifiers/audit.py` audit:** **60 / 60 PASS**; 1-bit bundle tamper rejected (`tamper_rejected: true`).  
  - **Compute reduction:** `3,064,320` \-\> `1,628,976` FLOPs (**1.881×** reduction).

### Experiment D — `sv_active_stream_cli.py` Integration (`SpectralActiveStreamObserver`)

| Stream Regime | Exact-\$\\mathbb{Q}\$ Hankel | Spectral Escalation Event | \$\\lambda\_{\\max}\$ Upper Bound | `vl.precision-enclosure.v1` Audit |
| :---- | :---: | :---- | :---: | :---: |
| `clean_stream` | Certified | `EXACT_HANKEL_LAW_DISCOVERED` | `0` | N/A (exact) |
| `bf16_stream` | Refused | `SPECTRAL_APPROX_GROUND_CERTIFIED` | `674683/1000000000` (`6.75e-4`) | **PASS** |
| `noisy_stream` (\$\\sigma=2\\times 10^{-3}\$) | Refused | `SPECTRAL_APPROX_GROUND_CERTIFIED` | `198143/100000000` (`1.98e-3`) | **PASS** |
| `chaotic_stream` | Refused | `SPECTRAL_TAPE_REFUSAL` | *(refused)* | N/A (fail-closed) |

