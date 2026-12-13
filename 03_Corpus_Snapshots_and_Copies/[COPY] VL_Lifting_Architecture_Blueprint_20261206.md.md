# Virtual-Layer Lifting Architecture Blueprint (2026-12-06)

**Scope:** Wave 16 Track 1 — Nov–Dec 2026 Drive Architecture Excavation & Virtual-Layer Lifting Blueprint  
**Verification Policy:** Every mechanism, file path, test count, and benchmark number below is verified directly from Drive source artifacts or live `pytest` execution on `VL-E Stage 14` (`the_virtual_layer_stage14_bundle.zip`).

---

## 1\. Live Verification Summary (`VL-E Stage 14` Active Lifting & External Bus)

Executed live in sandbox (`Python 3.11.2`, `pytest 9.2.0`, peak process RAM `< 300 MiB`, zero heavy model downloads):

```
PYTHONPATH=python:. pytest -v \
  tests/test_phase9_stage5_active_lifting.py \
  tests/test_phase10_stage7_procedural_navigator.py \
  tests/test_phase12_stage9_pure_vl.py
```

| Test Module | Passed | Failed | Total | Notes / Exact Failure Cause |
| :---- | ----: | ----: | ----: | :---- |
| `tests/test_phase9_stage5_active_lifting.py` | 16 | 0 | 16 | Full 5-tier lifter, CAS lineage, Lean fiber quotient, wire codecs, fused 3D MoE, trace harvesting, Byzantine quarantine, nonlinear honesty (`LIFT_REFUSED_NONLINEAR_SUBSPACE`), cross-language auditors |
| `tests/test_phase10_stage7_procedural_navigator.py` | 6 | 0 | 6 | LFM3 2026 hybrid primitives, `vl.procedural-model-genome.v1` synthesis/compilation, inline projection & MoE router lifting, dual-head `RawFormatVLNavigator`, `AutopoieticRawNavigator` |
| `tests/test_phase12_stage9_pure_vl.py` | 3 | 4 | 7 | **Passed (3):** RV32 lifted blocks to WASM/C11 (`M9.1`), `ExternalMemoryBus` bounded RAM & SSRF controls (`M9.3`), adversarial security/concurrency/bit-exact determinism. **Failed (4, container environment gaps only):** `M9.1` & `M9.2` require precompiled native Rust `libvl_core.so` (`cargo`/`rustc` absent in container; `vl_wasm.wasm` is present); `M9.3` & `M9.4` require `ip` binary (`iproute2`) for unprivileged 3-namespace L3 TTL hop (`unshare`\+`nsenter` present, `ip` absent). Inside `test_m93_active_path_compute_multi_daemon_relays_tamper_and_mcp`, all multi-daemon HTTP relay, 2-hop Flash-Stream associative reduction, 4 MiB streaming vision `< 0.05%` local bytes, MCP, `vmm_pullback`, `sheaf_vote_aggregate`, and tamper refusal checks **passed** before reaching the Linux L3 hop call. |
| **Total** | **25** | **4** | **29** | Wall time: `46.09s` |

---

## 2\. Unified Nov–Dec 2026 Capability Inventory Mapped to the 5-Tier Lift Ladder

The governing lifting engine (`adapters/intelligence/lifting_and_distill.py::VirtualLayerModelLifter`) implements a fail-closed five-tier ladder sitting in front of any dense teacher model:

\$\$\\mathbf{C}*{\\text{VL}}(t) \= p*{\\text{lift}}(t),\\mathbf{C}*{\\text{VL-Ground}} \+ \\bigl(1 \- p*{\\text{lift}}(t)\\bigr)\\bigl(\\mathbf{C}*{\\text{teacher}} \+ \\mathbf{C}*{\\text{expand}}\\bigr)\$\$

| Lift Tier | Exact Contract in `VL-E Stage 14` | Verified Mechanisms Across Nov–Dec 2026 Corpus | Primary Source Artifacts |
| :---- | :---- | :---- | :---- |
| **Tier 0** `TIER0_CAS_RESULT_PIN` | Exact `(model_id, intention_id, input_digest)` CAS pin (`PageSpace`); \$O(1)\$ lookup with SHA-256 verification. | • **VL-E:** `VirtualLayerModelLifter._tier0_cas`, `ExternalWindowReceipt`, `vl.lift-receipt.v1`. • **G-CPU:** `gcpu_kernel_manifest.json` (`v3.7_tick71`, 792 tests), `BOOT_HEAD.json`, `control_unit_identity.json`, immutable SHA-256 transition history chain. • **E-CPU:** `RecoveryLineageCoordinator` high-water generation pinning & WAL replay (`vl.fleet-dispatch.v1`). | `lifting_and_distill.py`, `external_bus.py`, `gcpu_kernel_manifest.json`, `vle_stage14_convergence_evidence_20261206.json` |
| **Tier 1** `TIER1_FIBER_QUOTIENT` | Lean-grounded `FiberFactorization` quotient \$g\_{\\text{VL}} \\circ q\$ collapsing equivalent input fibers before compute. | • **VL-E:** `register_fiber_quotient`, `eval_discrete`, `Moore` quotient hardware lowering (`adapters/hardware_synth/moore_quotient.py`). • **Functional P vs BQP:** `affine_pauli_quotient.py` (exact \$\\mathbb{F}\_2^{2n}\$ symplectic pullback-closure \$W^+ \= \\operatorname{span}{H\_i \\circ A\_w}\$ collapsing \$2^{64}\$ Hilbert space to \$d\_W \\le 2n\$ in \$\<6\\text{ ms}\$); `bqp_unified_router.py` (\$\\mathbb{F}\_2\$ Centroid Algebra block splitter \+ isotropic subspace hunter \+ Gray-code Dickson Gauss-sum collapser at up to \$7.52\\text{B paths/s}\$); `AlgoSolve v7.0–v9.2` (`RadialCascade` Stage 2 zero-curvature \$\\mathbb{F}\_2\$ XOR/Clifford/Horn/2-Core absorption \+ `Perspective18` codimension-\$k\$ boundary lifts). • **Structural-Vision:** `structural_vision/quotient.py` exact finite future-observation partition refinement. • **R-CPU:** `GatedObservationCoordinator` QAM constellation refusal guard bands (`evidence_refused` on off-lattice energy). | `lifting_and_distill.py`, `affine_pauli_quotient.py`, `bqp_unified_router.py`, `ALGOSOLVE_V70_FRONTIER_ATLAS.md`, `Structural_Vision_README.md`, `RCPU_Readme.md` |
| **Tier 2** `TIER2_HANKEL_REALIZATION` | Exact rational weighted Hankel law (`vl.hankel PBG-005`) with monotone counterexample basis expansion. | • **VL-E:** `register_hankel_law`, `refine_hankel_with_counterexample`, `eval_word_hankel`, `KeyStateCapsule` (`VLKC`) 3-way exact navigation (`python_exact` / `node_wasm` / `gcpu_drive`). • **Functional P vs BQP:** `algosolve/hankel.py`, `algosolve/koopman.py`, `algosolve/rational_koopman.py`, `algosolve/perturb.py` (Entry 35 Spectral Carleman-Koopman relaxation resolving the \$\\varepsilon=10^{-6}\$ zero-measure \$\\mathbb{Q}\$-Lie rank discontinuity via iterative SVD backward fixed-point contraction). • **G-CPU:** `zero_gpu_feasibility_envelope_20261206.json` Tier C Koopman depth-skip (6/24 active layers on routine tokens, `13.6 MiB` RAM working set, `827.7 tok/s` analytical envelope). | `lifting_and_distill.py`, `ENTRY_35_SPECTRAL_CARLEMAN_PERTURBATION.md`, `algosolve_v9.2_cascade_droplet.zip`, `zero_gpu_feasibility_envelope_20261206.json` |
| **Tier 3** `TIER3_SUBSPACE_OPERATOR` | Monotone `SHAPE-010` orthonormal Gram-Schmidt subspace operator with mandatory linearity witness verification and honest refusal (`LIFT_REFUSED_OFF_SUBSPACE`, `LIFT_REFUSED_NOVEL`, `LIFT_REFUSED_NONLINEAR_SUBSPACE`). | • **VL-E:** `StructuralLinearOperator`, `ProceduralGroundWeightProvider`, `ProceduralModelGenome` (`vl.procedural-model-genome.v1`), `RawFormatVLNavigator` (dual-head relational graph-attention perceiver-navigator), `compile_structural_operator_from_matrix` (activation-weighted \$\\Sigma\_X \= \\mathbb{E}\[x x^\\top\]\$ error bound). • **VL-E \+ G-CPU Wave 14 Convergence:** Zero-disruption LoRA rank growth (\$r: 8 \\to 16\$, `max_abs_err = 0.0`) and MRL dimension lift (\$d: 128 \\to 256\$, `max_abs_err_128d_embedding = 0.0`, `vl.eg2-fleet-expansion.v1`). • **Structural-Vision:** `OnlineObserver` \$O(d)\$ predict-before-update fast/slow trace residual router producing structural-surprise signals. • **G-CPU:** `gcpu_ternary_v8_inference_v1.0.js` (1.58-bit ternary 5-trit/byte \+ FWHT \+ LoRA in `26.4 MiB` V8 RAM; `91,012.5 ops/s` for 128d LoRA). | `lifting_and_distill.py`, `weight_store.py`, `vle_stage14_convergence_evidence_20261206.json`, `Structural_Vision_README.md`, `zero_gpu_feasibility_envelope_20261206.json` |
| **Tier 4** `TIER4_TEACHER_FALLBACK` | Invokes dense neural teacher **only** on Tier 0–3 refusal; harvests verified traces to expand Tiers 0–3 monotonically. | • **VL-E:** `UniversalHttpWeightProvider`, `ExternalBusSafetensorsWeightProvider`, all-format wire codecs (`FP8 E4M3`, `UE8M0`, `NVFP4`, `MXFP4`, `AWQ/GPTQ INT4`), `slice_fused_3d_expert_offsets`, 2026 frontier token mixers (`GDN`, `ShortConv`, `mHC` Birkhoff residuals), `MultiModelTraceHarvester` with Byzantine quarantine. • **E-CPU / ThinkTank (Waves 13–14):** AVX-512 VNNI Group-32/64 INT4 kernels (`_mm512_dpbusd_epi32`), persistent lock-free pthread barrier fusion (`4` barriers vs. `7` OpenMP barriers), lossless `0.5B -> 1.5B` speculative decoding (`10.288 tok/s` standalone 2T pthread 1.5B), dynamic block-32 activation-sparsity falsification. • **E-CPU Distributed Fabric:** `ecpu_internet_distributed_fabric_v1.0.py` (14/14 tests passed, `16,777,216` loci across `127.0.0.0/8` workers) \+ `vl.cloud_coherence` exact-\$\\mathbb{Q}\$ cellular sheaf \$H^1\$ auditor (`10` constraints, `0` obstructions on coherent failover). • **R-CPU:** Physical localhost wave substrates (`acoust.air.iq`, `pwr.pdn.rapl`, `therm.die.core`, `rf.bus.mem`) gated by E-CPU digital authority. | `weight_store.py`, `external_bus.py`, `cloud_coherence.py`, `thinktank_qwen15b_dram_overhang_evidence_20261206.json`, `thinktank_persistent_pthread_qwen15b_specdec_20261206.json`, `thinktank_sparse_vnni_overhang_evidence_20261206.json`, `nov_dec_2026_ecpu_distributed_synthesis_20261206.json` |

---

## 3\. Why Wave 15 Hit the Local Machine Wall: Exact \$M\_{\\text{local}}\$ vs. \$C\_{\\text{VL}}\$ Accounting

The Virtual Layer's foundational invariant in `python/vl/external_bus.py` is:

\$\$M\_{\\text{local}}(t) \= \\sum\_{w \\in \\mathcal{C}*{\\text{LRU}}} \|w\| ;\\le; B*{\\text{local}} ;\\ll; \\sum\_{i} \|\\mathcal{E}\_i\|\$\$

Simultaneously, `lifting_and_distill.py` defines amortized compute cost:

\$\$\\mathbf{C}*{\\text{VL}}(t) \= p*{\\text{lift}}(t),\\mathbf{C}*{\\text{VL-Ground}} \+ \\bigl(1 \- p*{\\text{lift}}(t)\\bigr)\\bigl(\\mathbf{C}*{\\text{teacher}} \+ \\mathbf{C}*{\\text{expand}}\\bigr)\$\$

### What Happened When Running Multiple Local `TIER4` Models Simultaneously

On the sandbox host (`Intel Xeon 6985P-C`, `2 vCPU`, `504 MiB` L3 cache, `7,947 MiB` total RAM, `0 MiB` swap), Waves 13–15 measured exact local memory and bandwidth walls for dense `TIER4` models:

| Local Model / Workload | Precision | Weight Footprint | Measured Process RSS / Peak HWM | L3 Ratio (`504 MiB`) | Measured Decode Throughput | Regime |
| :---- | :---- | ----: | ----: | ----: | ----: | :---- |
| `SmolLM2-135M-Instruct` | BF16 / INT4 | `269.0 MB` / `~78 MB` | L3-resident | `0.51x` / `0.15x` | L3-bound baseline | L3-Cache-Resident |
| `Qwen2.5-0.5B-Instruct` | Group-64 INT4 | `265.25 MiB` (`278.14 MB`) | `353.0 MiB` RSS / `429.96 MiB` HWM | `0.53x` (INT4) / `1.87x` (BF16) | `32.29 tok/s` (2T Pthread) | Split (INT4 L3 / BF16 DRAM) |
| `Qwen2.5-1.5B-Instruct` | Group-64 INT4 | `828.59 MiB` (`868.84 MB`) | `1,194.02 MiB` RSS / `1,194.02 MiB` HWM | `1.64x` | `9.48–10.29 tok/s` (2T Pthread B1); `1.91 tok/s` (Cholesky GPTQ 1T) | True DRAM-Bound (`8.24 GB/s` eff.) |
| `Qwen2.5-1.5B-Instruct` | BF16 AVX-512 | `3,087.47 MB` | `> 3.1 GiB` | `5.84x` | `1.28 tok/s` (1T) / `1.00 tok/s` (2T) | Severe DRAM Wall (`3.08 GB/s`) |
| `EmbeddingGemma-2` (full safetensors) | Dense BF16/FP32 | `1,488.92 MB` (`1,376` tensors) | `> 1.5 GiB` if fully materialized | `2.82x` | N/A (encoder) | DRAM-Bound unless Range-paged (`26.4 MiB` V8 ternary) |

### Root-Cause Diagnosis of the Wave 15 Wall

1. **Violated \$M\_{\\text{local}} \\le B\_{\\text{local}}\$:** Materializing 3 dense `TIER4` models simultaneously in local RAM (e.g., `1.5B` target \+ `0.5B` draft \+ a third `TIER4` embedder/verifier or BF16 copy) drove \$M\_{\\text{local}}\$ past `1.6–4.7+ GiB`—exceeding the `504 MiB` L3 cache by \$3\\text{--}9\\times\$ and pushing against the `7.9 GiB` container ceiling with zero swap.  
2. **Stuck at \$p\_{\\text{lift}}(t) \= 0\$:** Running dense token-by-token autoregressive inference (even with AVX-512 VNNI \+ persistent pthreads \+ speculative decoding) keeps \$p\_{\\text{lift}}(t) \= 0\$, forcing **100% of tokens** to pay \$\\mathbf{C}\_{\\text{teacher}}\$ on every layer.  
3. **Post-Hoc Sparsity Falsification Confirmed the Dense Weight Ceiling:** Wave 14 ThinkTank \#2 (`thinktank_sparse_vnni_overhang_evidence_20261206.json`) honestly falsified post-hoc block-32 activation skipping on dense `Qwen2.5-0.5B`: at the `< 2%` perplexity degradation knee (\$\\tau\_{\\text{down}} \= 0.01\$), only `0.23%`–`0.78%` of `down_proj` blocks skip, saving merely `0.07%`–`0.36%` of body DRAM traffic (`0.127`–`0.697 MB/tok`) while *slowing* end-to-end throughput (`0.721x`–`0.942x`). Dense pretrained transformers resist post-hoc block skipping.  
4. **Speculative Decoding Overhead on 2 vCPUs:** Wave 14 ThinkTank \#1 (`thinktank_persistent_pthread_qwen15b_specdec_20261206.json`) showed that even with `0.5B` drafting for `1.5B` (`K=2`, \$\\alpha \= 0.4694\$, `1.909 tok/step`), holding both models in RAM (`~1.62 GiB` combined RSS) yielded `6.017 tok/s` wall-clock—**slower** than standalone `1.5B` 2T pthread (`10.288 tok/s`) because `verify_share_pct = 72.53%` still streamed the full dense `1.5B` weights from DRAM.

**Conclusion:** Optimizing local dense `TIER4` GEMV kernels hits a hard physical memory-bandwidth wall (\$\\sim 8.24\\text{ GB/s}\$ on 2 vCPUs). Breaking the wall requires **driving \$p\_{\\text{lift}}(t) \\to 1\$** and **enforcing \$M\_{\\text{local}}(t) \\le B\_{\\text{local}}\$** via the Virtual Layer.

---

## 4\. The Exact Steps Needed to Change the World (Lifting `TIER4` Neural Compute Off the Machine)

Below is the strict separation between what is **Already Proven** in the Nov–Dec 2026 corpus and what is **Genuinely Missing (Open Mathematical & Engineering Gates)** across the four required pillars.

### Pillar 1: Native Quotient / Hankel / Butterfly / Factorized-GSM Pretraining (Not Post-Hoc Compression)

* **Already Proven:**  
  * Post-hoc SVD/Gram-Schmidt `StructuralLinearOperator` compilation with activation-weighted error bounds \$\\Sigma\_X \= \\mathbb{E}\[x x^\\top\]\$ (`weight_store.py::compile_structural_operator_from_matrix`).  
  * `ProceduralModelGenome` (`vl.procedural-model-genome.v1`) compilation and verification (`test_phase10_stage7_procedural_navigator.py` — 6/6 passing).  
  * Exact \$\\mathbb{F}\_2^{2n}\$ symplectic observer-quotient (`affine_pauli_quotient.py`) and Spectral Carleman-Koopman perturbation (`algosolve/perturb.py`) for structured/dynamical operators.  
  * 1.58-bit ternary \+ FWHT \+ LoRA execution in `26.4 MiB` V8 RAM (`zero_gpu_feasibility_envelope_20261206.json`).  
  * **Negative proof:** Post-hoc block-32 activation skipping on dense pretrained `Qwen2.5-0.5B` yields `< 0.4%` DRAM savings at `< 2%` PPL loss (`thinktank_sparse_vnni_overhang_evidence_20261206.json`).  
* **Genuinely Missing (Open Gates):**  
  * **Gate M1 (Native Structured Pretraining):** Train a generative language/reasoning backbone *from step 0* whose linear layers are parameterized directly as composable **Butterfly \+ Low-Rank Quotient \+ Hankel/SSM/GDN** operators (or block-sparse MoE \+ native 1.58-bit ternary weights with explicit \$L\_0\$/group-32 activation sparsity regularization) rather than dense \$M \\times N\$ matrices.  
  * **Gate M2 (Spectral-Quotient Inductive Bias Proof):** Establish an empirical scaling law showing perplexity parity with a dense `1.5B–7B` baseline at \$\\le 15%\$ active parameter bandwidth per token, where at least `50%` of layers collapse to exact Tier 2 Hankel/Koopman transitions on low-entropy tokens without PPL drift (`< 1.0%` held-out PPL delta).

### Pillar 2: Surprise-Gated `TIER0–3` Active Lifting with Zero-Disruption Rank-Growth Distillation

* **Already Proven:**  
  * `VirtualLayerModelLifter` 5-tier fail-closed routing with honest nonlinear refusal (`LIFT_REFUSED_NONLINEAR_SUBSPACE`, `LIFT_REFUSED_OFF_SUBSPACE`, `LIFT_REFUSED_NOVEL`) — 16/16 tests passing in `test_phase9_stage5_active_lifting.py`.  
  * `Structural-Vision` `OnlineObserver` \$O(d)\$ predict-before-update fast/slow trace residual scoring.  
  * Exact zero-disruption LoRA rank growth (\$r: 8 \\to 16\$, `max_abs_err = 0.0`) and MRL dimension lift (\$d: 128 \\to 256\$, `max_abs_err = 0.0`) verified across Python and Node/WASM (`vle_stage14_convergence_evidence_20261206.json`).  
  * `MultiModelTraceHarvester` with Byzantine quarantine and `RawFormatVLNavigator` dual-head distillation.  
* **Genuinely Missing (Open Gates):**  
  * **Gate M3 (Continuous Token-Level Surprise Router Coupled to Live `TIER4`):** Wire `OnlineObserver` residual / next-token entropy \$H(p\_t)\$ directly into `VirtualLayerModelLifter` on real generative token streams so routine/syntactic/factual tokens resolve in `TIER0–3` (`< 2 ms`, `< 50 MiB` RAM) and `TIER4` is invoked **only** when residual surprise exceeds a calibrated threshold \$\\tau\_H\$.  
  * **Gate M4 (Online Non-Forgetting Distillation Loop):** Prove on a real `10,000+` token domain workload that `TIER4` residuals harvested on-the-fly distill into `TIER1–3` via zero-disruption rank growth (\$r \\to r \+ \\Delta r\$) and Hankel counterexample refinement (`refine_hankel_with_counterexample`), driving \$p\_{\\text{lift}}(t)\$ from `0.0` to \$\\ge 0.75\$ while keeping exact task accuracy within `1%` of `TIER4`\-only execution and bounding growth memory via periodic SVD consolidation.

### Pillar 3: Strict `ExternalMemoryBus` Bounded-RAM HTTP-Range / `mmap` Streaming for `3B–70B` Models

* **Already Proven:**  
  * `ExternalMemoryBus` enforcing \$M\_{\\text{local}}(t) \\le B\_{\\text{local}}\$ across `HttpRangeSpaceMount`, `PeerDaemonSpaceMount`, `FileRangeSpaceMount`, `MemoryMapSpaceMount`, and `LiveStreamSpaceMount`, with post-DNS IP-pinning SSRF guards (`test_m93_external_memory_bus_bounded_ram_and_ssrf_controls` **PASSED**; `4 MiB` streaming vision with `< 0.05%` local bytes and `peak_resident_bytes <= 32,768` **PASSED**).  
  * `ExternalBusSafetensorsWeightProvider` & `UniversalHttpWeightProvider` with `FP8`/`NVFP4`/`MXFP4`/`AWQ`/`GPTQ` wire codecs and `slice_fused_3d_expert_offsets` for MoE models (`weight_store.py`).  
* **Genuinely Missing (Open Gates):**  
  * **Gate M5 (Live `3B–70B` MoE/Sparse Streaming Under `< 300 MiB` Local RAM):** Execute an end-to-end real-weight forward pass of a `3B–70B` sharded Safetensors model (prioritizing sparse MoE where only `2/64` experts per layer are fetched via `slice_fused_3d_expert_offsets`) over `ExternalBusSafetensorsWeightProvider` with `max_local_bytes <= 256 MiB`, double-buffered async layer prefetching (overlapping HTTP-Range/mmap fetch of layer \$L+1\$ with AVX-512 compute of layer \$L\$), and verified bit-parity against reference logits.  
  * **Gate M6 (Bandwidth-Amortized Batching \+ KV-Offload):** Pair `ExternalMemoryBus` weight streaming with `TIER0–3` KV-cache compression/paging so remote Range latency is amortized across batched or speculative verification steps (avoiding Wave 14's `B=1` DRAM/network stall).

### Pillar 4: Cross-Host `E-CPU` \+ `VL-E` Sheaf-Verified Distributed Execution

* **Already Proven:**  
  * `ActivePathComputeFabric` multi-hop peer daemon relays (`VLDaemonHTTPServer` \+ `VLMcpServer` \+ `VLDaemonClient`) executing 2-hop Flash-Stream associative attention reductions (`max_err < 1e-12` vs. exact single-shot oracle) and `vmm_pullback` / `sheaf_vote_aggregate` with fail-closed `vl.path-compute-receipt.v1` tamper refusal (`test_phase12_stage9_pure_vl.py`).  
  * `vl.cloud_coherence` exact-\$\\mathbb{Q}\$ 1D cellular sheaf \$H^1\$ coherence auditor (`vl.workspace-coherence.v1`, `10` constraints, `0` obstructions on coherent failover; deterministic Gen-25 reconcile plan on \$H^1 \\neq 0\$).  
  * `ecpu_internet_distributed_fabric_v1.0.py` (`14/14` tests passed, `16,777,216` loci across `127.0.0.0/8` workers) \+ `vl.fab16m-mesh.v1` 3-way bit-identical parity (`gcpu_drive` / `node_wasm` / `python_exact`, `5,250` VM steps verified).  
* **Genuinely Missing (Open Gates):**  
  * **Gate M7 (Wide-Area Multi-Host `TIER4` Pipeline Split with Sheaf Verification):** Deploy `VLDaemon` peers across \$\\ge 2\$ physically distinct hosts (or cloud runners / GHA / G-CPU workers) hosting disjoint layer/expert shards of a `7B–70B` `TIER4` model, routing activations via associative Flash-Stream / pipeline hops and verifying cross-host state consistency via `vl.cloud_coherence` \$H^1 \= 0\$ receipts with Byzantine fault tolerance (quarantining any peer returning forged activations or stale generation digests).  
  * **Gate M8 (Native Rust `libvl_core.so` & Cross-Platform Transport Packaging):** Ship prebuilt `libvl_core.so` (x86\_64/arm64) alongside `vl_wasm.wasm` in the Stage 14+ distribution bundle and decouple Linux `iproute2`/netns L3 hop tests into a conditional capability marker so `VL-E` deploys zero-compile across constrained containers and edge hosts.

---

## 5\. Immediate Execution Order (Wave 16 → Wave 18\)

1. **Wave 16 Track 2 (Gate M5 — Zero-Download-Wall Streaming):** Run a `3B+` sharded MoE/dense `TIER4` forward pass strictly through `ExternalBusSafetensorsWeightProvider` with `M_local <= 256 MiB` and async layer prefetching, logging exact RSS HWM and logit parity.  
2. **Wave 17 (Gates M3 \+ M4 — Live Surprise-Gated Lifting):** Connect `Structural-Vision`'s `OnlineObserver` \+ `VirtualLayerModelLifter` in front of the streamed `TIER4` teacher on a `10k`\-token corpus; measure live \$p\_{\\text{lift}}(t)\$ growth via zero-disruption LoRA rank growth (\$r: 8 \\to 16 \\to 32\$) and Hankel refinement.  
3. **Wave 18 (Gates M1 \+ M7 — Native Structured Pretraining & Multi-Host Sheaf Split):** Train a small (`50M–150M`) native Butterfly/Hankel/1.58-bit-ternary student from scratch to validate Gate M1–M2 scaling laws, and split a `7B+` teacher across \$\\ge 2\$ remote `VLDaemon` \+ `E-CPU` peers verified by `vl.cloud_coherence` \$H^1 \= 0\$.