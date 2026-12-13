# SAVCE × PIX v2 Master Architecture & Execution Plan: EmbeddingGemma-2 Translation, Four-Gap Closure, and Autonomous Local Swarm

## 1\. Architectural Baseline and Objectives

This plan defines the dependency-ordered engineering roadmap to evolve the certified SAVCE × PIX v1 baseline (`CONSOLIDATION_V1_CERTIFIED_PASS`, Gates 1–3, Ledger `#27`; `GATE4_KIT_CERTIFIED_PASS`, Gate 4A `seccomp-bpf`, Gate 4B Verilog-2005 RTL \+ `iverilog`/`Yosys` equivalence, Gate 4C/4D portable ARM64/RISC-V & network harness, Ledger `#28`) into a complete, substrate-agnostic, self-improving Virtual Layer runtime on a local machine.

Every milestone is gated by deterministic entry/exit criteria, binary invariants, and formal/empirical verification rather than calendar estimates. All architectural primitives are grounded in verified prior assets recovered from Google Drive (`2026-11-20` to `2026-12-12`).

### Core Non-Negotiable Invariants

1. **Zero-Float Hot Path**: The runtime execution plane executes exclusively integer arithmetic (`int8_t`/`int32_t`/`int64_t`/Q16 fixed-point and packed base-3 trits). Floating-point formats (`bfloat16`, `float32`) exist strictly inside the offline Host Conversion Airlock.  
2. **Immutable Base, Sparse Mutable Delta**: Base model weights live on disk as `O_RDONLY` `pread()`\-paged `.eg2ext` cartridges. Online adaptation occurs solely through integer Fisher-gated Copy-on-Write (CoW) delta pages logged to the `SAV7` Write-Ahead Log (WAL).  
3. **Cross-Substrate Bit-Exactness**: Identical inputs and WAL epochs must produce bit-identical `SHA-256` state hashes across x86\_64, ARM64, RISC-V, WASM, and synthesized Verilog-2005 RTL.  
4. **Zero-Trust Promotion**: Autonomous swarm agents have unrestricted exploration freedom, but no candidate kernel, adapter, or algebra modification may enter the canonical Virtual Layer without passing the 5-Gate Verification Kernel.

## 2\. Prior Drive Asset Map Across the Four Real Gaps

| Real Gap | Verified Prior Drive Assets | Capabilities Transplanted Directly | Target Milestone |
| :---- | :---- | :---- | :---- |
| **Gap 1: Real Semantic Backbone at Scale** | [SAVCE Exploration 24](https://docs.google.com/document/d/1z2GVgGol1gQyjENcuP2T1pND99w-Ia7N5NAGwHRPnOU/edit?usp=drivesdk&ouid=111767711538127896224), [SAVCE Exploration 20](https://docs.google.com/document/d/1I8GZPVyGks6RMWwacUptOqA57HQlO2zLs1auANIxvyw/edit?usp=drivesdk&ouid=111767711538127896224), [V.I.P Synthesis Blueprint](https://docs.google.com/document/d/19InS1BSusvGaKYuPQXk4JqP9uO5UWmSlW3zX-iPSPAA/edit?usp=drivesdk&ouid=111767711538127896224), [VL-I-main](https://drive.google.com/drive/folders/1dhTy2tnNniWaLa5CvRuLxJaVX3Vq0Srv), [In-Formation-Space-main](https://drive.google.com/drive/folders/1lgV63VT75uMDIxgKUgceL5jPcotajPIH), [G-CPU](https://drive.google.com/drive/folders/1DEsA2l0uwWYNhYAPn5qYo00ZLl3nprRI) | Fixed 8-byte SafeTensors alignment (`612,180,776`), Theorem C (`gelu_pytorch_tanh` bounds), Theorem D+ (`W_tilde` CenteredRMSNorm absorption, `32/32` Matryoshka cert), `NOC-006-VocabCert` `4 MiB` cold-shard vocab, associative `Online-Softmax` monoid, FWHT \+ 5-trits/byte ternary codec, 24-byte FNS seeds, single-pass Doc-to-LoRA, `1T`\-param virtual MoE paging. | **M1** |
| **Gap 2: Persistent Transport & Network Physics** | [FileVisor-main](https://drive.google.com/drive/folders/1TVMGSFNMVKBEtnwfoycTpKyh1cuWunr-), [In-Formation-Space-main](https://drive.google.com/drive/folders/1lgV63VT75uMDIxgKUgceL5jPcotajPIH), [vDNA-Lang Stage 4](https://docs.google.com/document/d/1PJJtqR0DkT61T69E1bi1WnLv7YADlsNk3RPmwIoj67o/edit?usp=drivesdk&ouid=111767711538127896224), [Exp 24 Archive](https://drive.google.com/file/d/1fVhY7lzqJ2yFEoSfQszE6xQJunXdzycE/view?usp=drivesdk) | `RemoteHTTPSource` (`HTTP 206` \+ `RevisionPin` \+ `OperationLedger`), `libhttp206_prefetch.so` (`98.05%` Ortho-P prune, `2.12%` bandwidth, `3/3` HTTP-503 AVX2 XOR heals), `PMC-001/VRU-001` `os._exit(73)` mTLS failover (`0` replayed layers), `vIPC` 32-byte zero-copy binary socket envelope with \$F\_2\$ affine syndrome. | **M2** |
| **Gap 3: Long-Horizon Memory Compaction** | [compact-provenance-bundles](https://drive.google.com/drive/folders/11JDDCY2MxGqgiD3NMZUokIfUj3SEdj3q), [VL-K-main](https://drive.google.com/drive/folders/1Edk6X1LDWg-3LXeKAm8Ueq31fCnkQldf), [Navigable-Compute-main](https://drive.google.com/drive/folders/13aYePH6G5lw9FMS-Osx8-fDxyqSRchRd), [E-CPU-main](https://drive.google.com/drive/folders/1gvFQIxiPBb05Kso5D2L50eYpviVBrev5), [G-CPU](https://drive.google.com/drive/folders/1DEsA2l0uwWYNhYAPn5qYo00ZLl3nprRI) | `compact_provenance.py` bundle compaction, `VL-K` observable quotient (`35,840 B -> 743 B`, \$10^{12}\$ steps in `53` compositions), `coalescent_fleet.py` grow-only content-addressed causal proof DAG, `33.55M` co-resident contexts in `896 MiB`, holographic ECC memory. | **M3** |
| **Gap 4: Real Environment Adapters & OS/Kernel** | [Structural-Vision-main](https://drive.google.com/drive/folders/1DQen8iJ8kUJZ0NyzjywqnR2eLl4wQKQ6), [I\* Sub-OS v0.1](https://drive.google.com/file/d/1wXoeH101c474UbDJqFAYUJAKJAPDAhak/view?usp=drivesdk), [G-CPU Browser Relay](https://docs.google.com/document/d/1cGohlH4R5amTDjmcuB0O7tsJvxZ407C_TuaiLxHKn5M/edit?usp=drivesdk&ouid=111767711538127896224), [Cross-Codebase Architecture](https://docs.google.com/document/d/1YhJ3cc8xV4RqBNtUZAXHNxIm-AynBzJpp1DKNkS-Q_E/edit?usp=drivesdk&ouid=111767711538127896224) | Modality adapters (`bytes`, `html`, `image`, `json_data`, `table`, `text`, `auto`) \+ \$O(d)\$ `stream_observer.py`, 7-bit non-Abelian \$I^\*\$ (\` | I\* |

## 3\. Milestone M0: Foundation Lock & Workspace Layout

### Entry Criteria

- Certified v1 archives (`44_savce_pix_consolidation_v1`, `45_savce_pix_gate4_hw_kernel_rtl_kit`) and local `eg2_config.json`, M1 BF16 anchor pages, and BF16 SafeTensors adapters are present and hash-verified.

### Deliverables

- Canonical build directory tree separating offline airlock tooling (`airlock/`), zero-float C11 runtime libraries (`runtime/`), Verilog-2005 RTL (`rtl/`), transport & adapters (`ingress/`), compaction & provenance (`memory/`), and swarm orchestration (`swarm/`).  
- Automated `objdump` / symbol-table static purity verifier (`audit_zero_float.py`) rejecting any runtime `.so` or executable containing x87, SSE/AVX float, or `libm` float symbols.

### Exit Criteria

- Baseline `libsavce_core` and Gate 4A/4B/4C tests pass with unchanged `SHA-256` digests.

## 4\. Milestone M1: Complete `EmbeddingGemma-2` Translation into `.eg2ext` Zero-Float Runtime

### Target Model Geometry (`eg2_config.json`)

- **Text Tower (`embedding_gemma2_text`)**: 24 layers, `hidden_size = 512`, `intermediate_size = 2048`, `embedding_dim = 768` (Matryoshka slices `128/256/512/768`), `vocab_size = 262,144`, `max_position_embeddings = 262,144`, `hidden_activation = "gelu_pytorch_tanh"`, `rms_norm_eps = 1e-6`, `num_attention_heads = 4`. Attention alternates 5 `sliding_attention` layers (`window = 512`, `head_dim = 256`, `kv_heads = 2`, `rope_theta = 10,000`) with 1 `full_attention` layer at indices `05, 11, 17, 23` (`head_dim = 512`, `kv_heads = 1`, `rope_theta = 1,000,000`).  
- **Vision Tower (`gemma4_vision`)**: 16 layers, `hidden_size = 768`, `intermediate_size = 3072`, 12 heads (`head_dim = 64`), `patch_size = 16`, `pooling_kernel_size = 3`, 280 soft tokens/image, axial RoPE (`rope_theta = 100.0`).  
- **Audio Tower (`gemma4_audio`)**: 12 layers, `hidden_size = 1024`, 8 heads, `silu`, `output_proj_dims = 1536`, `conv_kernel_size = 5`, `attention_logit_cap = 50.0`.

### Two-Zone Translation Architecture

#### Zone 1: Offline Host Conversion Airlock (`eg2_airlock.py`)

1. **SafeTensors Ingestion**: Parse `model.safetensors` (`1.49 GB` BF16) and LoRA/procedural SafeTensors (`eg2_procedural_expanded_v1.1.safetensors`, `eg2_trained_lora_gcpu_v1.0.safetensors`) using the verified 8-byte header-offset alignment (`612,180,776`) and cross-check against the 3 M1 4 KiB BF16 anchor pages.  
2. **FWHT Outlier Spreading & Ternary Packing**: Apply in-place radix-2 Fast Walsh-Hadamard Transform (from `G-CPU`) to weight rows before AbsMean ternary quantization `{-1, 0, +1}`, packing **5 trits per byte** (`1.60 bits/weight`, base-3 encoding `0..242`) alongside per-channel Q16 integer scales.  
3. **Theorem D+ Absorption**: Fold `diag(1 + gamma_final)` into `W_tilde = W_proj * diag(1 + gamma_final)` offline to eliminate the `16.75x` final CenteredRMSNorm scale wall and preserve `32/32` Matryoshka certification (`128/256/512/768`).  
4. **Cold-Shard Vocab Emission**: Partition the `262,144 × 512` token table into 4 KiB-aligned `NOC-006-VocabCert` shards (`4 MiB` peak runtime RAM).  
5. **`.eg2ext` Binary Format**:  
   - Fixed 4 KiB header: magic `EG2X`, schema version, layer topology, Matryoshka slice descriptors, Theorem C/D+ checksums, page table offset, and `SHA-256` manifest digest.  
   - 4 KiB-aligned payload pages readable directly via `O_RDONLY` `pread()` with zero heap deserialization.

#### Zone 2: Zero-Float C11 Runtime (`libeg2_runtime.so`)

- **Ternary Add/Sub GEMV**: Unpacks 5 trits/byte on the fly into `int32_t` accumulators with zero hardware multiplications in the inner loop, followed by Q16 per-channel integer rescaling.  
- **Exact Integer CenteredRMSNorm**: Computes `int64_t` sum-of-squares and exact integer `isqrt64` (bit-identical across all ISAs and Verilog RTL).  
- **Theorem C Q16 GeGLU LUT**: 256-entry piecewise-linear Q16 integer table for `gelu_pytorch_tanh` bounded by `sup|GELU'_tanh| <= 1.128994` and `0.5 * sup|GELU''_tanh| <= 0.398943`.  
- **Dual-Frequency Q16 RoPE**: Precomputed Q16 `cos`/`sin` tables for `theta = 10,000` (sliding) and `theta = 1,000,000` (full).  
- **Associative Integer `Online-Softmax` Monoid**: Implements `(m, l, o)` monoid fold in fixed-point integer arithmetic so attention tiles stream in arbitrary shard order with `0 ppm` permutation divergence.  
- **Integer LoRA & `V.I.P` CoW Residual Fusion**: Applies sparse quantized adapters `y = x + ((alpha_q16 * B(A(x))) >> 16)` from CoW delta pages (including 24-byte FNS procedural seeds and single-pass Doc-to-LoRA cartridges) with zero mutation of the `.eg2ext` base and zero-leak unmount (`libicw_tree_v5` contract).

### Exit Criteria

- `libeg2_runtime.so` passes `audit_zero_float.py` (`0` float instructions in hot path).  
- Exact `SHA-256` bit-parity between C11 `libeg2_runtime.so` and Python pure-integer reference across all Matryoshka dimensions (`128/256/512/768`).  
- `0 ppm` divergence across 32 random shard permutations of the associative `Online-Softmax` monoid.  
- Real BF16 SafeTensors (`eg2_procedural_expanded_v1.1.safetensors`, `eg2_trained_lora_gcpu_v1.0.safetensors`) successfully quantized through the airlock and fused as CoW delta cartridges.

## 5\. Milestone M2: Persistent Transport & Network Physics (`vIPC` \+ `FileVisor`)

### Components

1. **Local Binary IPC (`libvipc_transport.so`)**:  
   - Fixed **32-byte zero-copy binary envelope** over POSIX Unix-domain sockets: `magic(2)`, `version(1)`, `flags(1)`, `msg_type(2)`, `payload_len(2)`, `monotonic_nonce(8)`, `etag_pin(8)`, `f2_syndrome(4)`, `crc32c(4)`.  
   - Embedded \$F\_2\$ affine parity syndrome detects single-bit and burst corruption in constant time; monotonic nonces reject replay attacks.  
   - Crash-resilient checkpointing tested under `os._exit(73)` abrupt termination with `0` replayed frames on reconnection.  
2. **Range-First Storage & WAN Bridge (`filevisor_range_bridge.py`)**:  
   - `HTTP 206 Partial Content` server/client pinned by cryptographic `RevisionPin` ETags and backed by an append-only `OperationLedger`.  
   - Implements XOR parity stripe healing (`3/3` recovery under simulated `HTTP 503` shard drops) for `.eg2ext` page fetches without downloading full model files.

### Exit Criteria

- `100%` detection of injected single-bit flips, truncated frames, and replayed nonces in `vipc_bench`.  
- `0` replayed frames across `os._exit(73)` failover recovery.  
- `100%` byte-exact `.eg2ext` page reconstruction under simulated `HTTP 503` shard drop via XOR healing.

## 6\. Milestone M3: Long-Horizon Memory Compaction & Causal Provenance

### Components

1. **`VL-K` Observable Quotient Compactor (`libvlk_compactor.so`)**:  
   - Folds unbounded `SAV7` WAL streams and Fisher CoW delta logs into fixed-size **observable quotient epochs** (`state_digest`, `fisher_diagonal_q16`, `net_cow_delta_hash`, `step_range`, `parent_quotient_hash`).  
   - Preserves exact algebraic composition: replaying `Epoch_0 -> Epoch_N` produces the identical final state digest as replaying all raw steps `0..T`, while collapsing storage by orders of magnitude.  
2. **Coalescent Causal Proof DAG & Provenance Bundles (`coalescent_proof_dag.py`)**:  
   - Grow-only content-addressed Merkle DAG linking raw WAL segments, quotient epochs, Fisher CoW cartridges, and verification certificates (`compact-provenance-bundles` schema).  
   - Supports \$O(\\log N)\$ inclusion proofs and pruning of superseded raw WAL pages once their quotient epoch is sealed and audited.

### Exit Criteria

- Compaction verified over `>= 10,000` sequential state transitions with `0` bit divergence between full replay and compacted quotient replay.  
- Measurable storage reduction `>= 20x` on long-horizon WAL logs with intact Merkle inclusion verification.

## 7\. Milestone M4: Environment Adapters & Non-Abelian OS/Kernel Containment

### Components

1. **Unified Modality Ingress (`structural_vision_ingress.py`)**:  
   - Implements typed adapters (`bytes`, `text`, `json_data`, `table`, `html`, `auto`) feeding a pure-integer Q16 \$O(d)\$ predict-before-update `StreamObserver`.  
   - Emits surprise-gated normalized integer feature vectors so the swarm and `.eg2ext` index allocate compute only to novel structural deltas.  
2. **`I*` Non-Abelian Holonomy Engine (`libistar_holonomy.so` \+ `istar_holonomy.v`)**:  
   - Exact 120-element binary icosahedral group \$I^*\$ multiplication table (`16 KiB`, L1-resident) with 8-lane parallel \$(I^*)^8\$ `uint64_t` holonomy state (`4.3e16` states).  
   - `BarringtonCompiler` policy engine compiling bounded-depth permission predicates into non-Abelian group-word programs.  
   - Syscall-trace holonomy enforcer paired with Gate 4A `seccomp-bpf` (and local-machine Linux eBPF/LSM `istar_lsm.ko` hook specification).  
   - Synthesizable Verilog-2005 RTL (`istar_holonomy.v`) verified via `iverilog` and `Yosys` synthesis \+ formal equivalence against `libistar_holonomy.so`.

### Exit Criteria

- `100%` group-law verification (closure, associativity, identity, exact inverses across all `120 × 120 = 14,400` pairs in \$I^\*\$).  
- `100%` trap rate on unauthorized syscall sequences with `0` false positives on valid workloads.  
- `iverilog` \+ `Yosys` RTL simulation matches C11 `libistar_holonomy.so` bit-for-bit across randomized \$(I^\*)^8\$ traces.

## 8\. Milestone M5: Autonomous Local-Machine Self-Improving Agent Swarm

### Architecture: Asymmetric Freedom Behind a 5-Gate Verification Kernel

| Plane | Subsystems | Role in Continuous Self-Improvement |
| :---- | :---- | :---- |
| **Plane 1: Continuous Ingestion & Memory** | `FileVisor` `HTTP 206`, `Structural-Vision` adapters, `.eg2ext` index, `V.I.P` transient CoW LoRA | Continuously ingests Drive repos, local git commits, arXiv papers, and ISA manuals; filters via \$O(d)\$ surprise; compiles temporary domain expertise into unmountable CoW cartridges. |
| **Plane 2: Speculative Evolution & Orchestration** | `SAVCE-Fleet-Host` `[VL-TASK]` DAG scheduler, `vDNA-Lang` `OP_MEMBRANE_FORK_EVAL`, 2I-Feistel reversible state, `OP_CROSSOVER_SPLICE` | Forks parallel candidate kernels/architectures across specialized swarm roles (Scout, Kernel Synthesizer, Red-Team Fuzzer, Formal Prover, Provenance Curator); uncomputes failed branches with zero residual state. |
| **Plane 3: 5-Gate Zero-Trust Verification Kernel** | Gate A (`seccomp-bpf` \+ \$(I^\*)^8\$), Gate B (`objdump` zero-float), Gate C (cross-ISA/RTL `SHA-256`), Gate D (`dual_auditor` \+ `K_5` Byzantine `vIPC`), Gate E (Lean 4 / Yosys \+ Provenance Ledger) | Deterministically approves or rejects every candidate mutation; promotes only verified improvements into the immutable canonical baseline. |

### Specialized Swarm Agent Roles

1. **Scout & Cartographer**: Scans Drive archives and external internet sources via `FileVisor` byte-range fetches; extracts candidate algorithms (SIMD ternary kernels, quantization schemes, compaction quotients, RTL optimizations) into structured RFCs.  
2. **Kernel & Compiler Synthesizer**: Emits candidate C11, AVX-512/NEON/RVV, WASM, WGSL, and Verilog-2005 implementations targeting hot-path bottlenecks measured by local profiling.  
3. **Adversarial Red-Team & Fuzzer**: Executes boundary fuzzing (`200,000+` trials), network/socket corruption (`tc netem` \+ bit-flips), abrupt `os._exit(73)` crash tests, and Byzantine worker faults.  
4. **Formal Prover**: Extends Lean 4 (`0`\-sorry proof spine) and `Yosys` equivalence proofs for algebraic and RTL invariants.  
5. **Compaction & Provenance Curator**: Seals `VL-K` observable quotient epochs, maintains the coalescent proof DAG, and publishes signed bundles to the master ledger.

### Exit Criteria for Local Swarm Bootstrap

- Live end-to-end evolutionary campaign executes `OP_MEMBRANE_FORK_EVAL` across `>= 4` competing C11 ternary kernel candidates (including deliberately poisoned float and logic-tampered candidates).  
- The 5-Gate Verification Kernel rejects `100%` of poisoned candidates with zero residual state (verified by 2I-Feistel rollback hash) and promotes the fastest bit-exact candidate with a signed `compact-provenance-bundles` artifact and `K_5` Byzantine quorum receipt.

## 9\. Immediate In-Environment Build Scope vs. Local-Machine Extensions

| Capability | Built & Certified in Current Environment | Extended on User's Local Physical Machine |
| :---- | :---- | :---- |
| **M1: `.eg2ext` Airlock & Runtime** | Full `eg2_airlock.py` \+ zero-float `libeg2_runtime.so` \+ real SafeTensors/M1 anchor ingestion \+ Theorem C/D+ \+ `Online-Softmax` monoid \+ Matryoshka `128/256/512/768` parity. | Run airlock on full `1.49 GB` `model.safetensors` \+ Vision/Audio towers; enable native AVX-512 VNNI / Apple NEON / RVV intrinsics. |
| **M2: `vIPC` \+ `FileVisor`** | Compiled `libvipc_transport.so` (32-byte \$F\_2\$ syndrome) \+ `os._exit(73)` recovery \+ `filevisor_range_bridge.py` (`HTTP 206` \+ `RevisionPin` \+ XOR 503 healing). | Bind across physical LAN/WAN nodes with mTLS certificates and `tc netem` kernel impairment tests. |
| **M3: `VL-K` Compaction & Proof DAG** | Compiled `libvlk_compactor.so` \+ `coalescent_proof_dag.py` verified over `10,000+` steps with exact replay parity. | Continuous background compaction daemon over multi-gigabyte local `SAV7` WALs. |
| **M4: `Structural-Vision` \+ `I*` Holonomy** | `structural_vision_ingress.py` (\$O(d)\$ observer) \+ `libistar_holonomy.so` (`120`\-elem \$I^*\$, \$(I^*)^8\$) \+ `istar_holonomy.v` (`iverilog` \+ `Yosys` equivalence). | Compile and load Linux eBPF/LSM `istar_lsm.ko` kernel hook; synthesize RTL to physical FPGA bitstream. |
| **M5: 5-Gate Swarm Orchestrator** | Full `swarm_orchestrator.py` with `OP_MEMBRANE_FORK_EVAL`, 2I-Feistel rollback, `K_5` Byzantine `vIPC` quorum, and live 4-candidate evolutionary campaign. | Connect live local LLM/coding agents \+ continuous Drive/arXiv/GitHub Scout daemons \+ Lean 4 theorem prover toolchain. |

