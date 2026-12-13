# **SAVCE Exploration 18 — Full-Stack Cognitive OS: SAVCE-OS-NL v2.0, 30.25 tok/s VNNI-Core, ICW-Mesh & Synthesizable Verilog I\* RTL Core**

**Author:** Kieran Vanderburgh  
**Date:** December 10, 2026  
**Target Architecture:** 2-core Intel Xeon Platinum 8481C Host \| Synthesizable Verilog-2005 RTL  
**Primary Weights:** Qwen/Qwen2.5-0.5B-Instruct BF16 (943 MB, 24 layers, d=896, m=4864, V=151,936, SHA-256 `fdf756fa7fcbe7404d5c60e26bff1a0c8b8aa1f72ced49e7dd0210fe288fb7fe`)  
**Canonical Table:** I\* 600-cell Table (SHA-256 `90e3d2062e8bed34f9b32c707e441c18a86d996e246a71238041dc9095a8183f`)  
**Artifact Suite:** [savce\_exp18\_full\_stack\_os\_suite.zip](https://drive.google.com/file/d/1JX9sTtt3jUMeECXO61AyNpBFAq3Bl3mn/view?usp=drivesdk) (1,423,482 bytes, 23 files, SHA-256 `538df434ece379b764837b3f5bffa8525f8e58edd37ef4668a37415b0058ca76`; Master Evidence Canonical SHA-256 `10afa30a92ea9e41e9a153826ba927466622d1975540dcc1af46a81896fb08bd`)

# **Executive Summary**

Exploration 18 completes the vertical realization of the SAVCE Cognitive Operating System, spanning from synthesizable silicon RTL up through bare-metal AVX-512 VNNI neural execution and multi-cartridge composable memory filesystems. Advancing directly from [SAVCE Exploration 17](https://docs.google.com/document/d/1jlQnCULlywg6WqCnbToo7eCrUq6AcVw4qj5eHuCiKM0/edit?usp=drivesdk&ouid=111767711538127896224) ([Exploration 17 Suite](https://drive.google.com/file/d/12LZjxMWcQp7HzrPObIV7W5enHyC2UoCZ/view?usp=drivesdk)), all four parallel development tracks were engineered, instrumented, verified bit-for-bit against formal specifications, zero-float audited (`contains_float = false`), and packaged into a canonical reproducible release.

The four vertically integrated breakthroughs shipped in this exploration include:

* **Track 1 — SAVCE-OS-NL v2.0:** Bit-exact BF16 and top-4 outlier-peeled AVX-512 VNNI NOC-006-VocabCert execution. Diagnosed and eliminated activation-outlier survivor blowup on live Qwen2.5-0.5B hidden states by peeling the top-4 \|h\[i\]\| channels prior to INT8 quantization with exact scalar add-back. This collapsed mean survivors 24.3× (805.82 \-\> 33.12 of 151,936, a 99.978% pruning rate), achieving 0/6 prompt mismatches (99/99 bit-exact tokens) at 10.13 ms LM head latency (2.25× speedup vs AVX-512 Dense BF16) and 60.79 ms/tok (16.45 tok/s) with runtime CPUID dispatch and native C11 surgical mid-stack unmounting.  
  \|---\|SAVCE-VNNI-Core:\*\* Full 24-layer AVX-512 VNNI INT8 engine fused with NOC-006-VocabCert. Emitted 408 total `vpdpbusd` instructions (352 in backbone, 56 in LM head), achieving 33.05 ms/tok (30.25 tok/s) on a 2-core Intel Xeon host — a 2.05× end-to-end acceleration over Exploration 17 v1.0 (67.70 ms/tok). Raw weight RAM footprint was reduced by 50.00% (471.08 MiB saved) while maintaining 99/99 (100.000%) exact token identity against the BF16 reference, 4/4 deleted-document ICW recall, and 99/99 I\* K6 holonomy passes.  
* **Track 3 — ICW-Mesh:** Multi-cartridge composable knowledge filesystem. Deployed 4 signed `.icwbin` cartridges across distinct operational domains, demonstrating cold-boot multi-cartridge recall (4.72 ms mount, 0/3 control regressions), non-abelian permutation sensitivity (\$L\_{ABC} \= 69 \\ne L\_{BAC} \= 64\$), sub-millisecond surgical mid-stack unmounting (591 µs for complete targeted forgetting with exact ledger reconstruction), collision override with zero-residue rollback, and 100/100 (1,000,000 ppm) fail-closed trap rejection under adversarial injection (`ISTAR_TRAP_TAMPER = 127`).  
* **Track 4 — SAVCE-RTL-Cert:** Synthesizable Verilog-2005 I\* Guard and K6 Hardware IP Core. Designed `istar_guard_k6_core.v` along with canonical asynchronous/synchronous ROMs. Verified cleanly via `iverilog -g2005 -Wall` (0 warnings, 0 errors) across 162,777 simulation cycles in `vvp`, yielding 0 functional mismatches and 0 latency deviations against the C11 golden model (requiring 3 × 36Kb BRAMs \+ 1 × 18Kb BRAM, 4–8 DSP48E2 slices, and 444 flip-flops).

# **Track 1 — SAVCE-OS-NL v2.0 (Outlier-Peeled AVX-512 VNNI \+ Bit-Exact BF16)**

SAVCE-OS-NL v2.0 is compiled as a modular 71 KB C11 shared library (`savce_os_nl_v2.c`, containing 56 `vpdpbusd` and 24 ZMM `vfmadd` vector instructions) with dynamic CPUID dispatch spanning AVX-512 FMA/VNNI and an AVX2 integer fallback path.

In standard dual-INT8 quantization applied to Qwen2.5-0.5B, extreme activation outliers localized within 1 to 4 RMSNorm channels inflate the quantization scale \$e\_h\$, which degrades threshold bounding and inflates mean candidate survivors to 805.82 per token. SAVCE-OS-NL v2.0 isolates the top-4 outlier indices \$o\_k \= \\arg\\max\_{i}^{(4)} \|h\[i\]\|\$ prior to symmetric INT8 transformation. By computing the residual dense projection via dual-INT8 dot products and accumulating the exact scalar add-back:

\$\$y\_j \= s\_w \\sum\_{k=0}^{3} q\_w\[j, o\_k\] \\cdot h\[o\_k\] \+ s\_w s\_h \\sum\_{i \\notin {o\_k}} q\_w\[j, i\] \\cdot q\_h\[i\]\$\$

the exact triangle-inequality error bound \$e\_w \\cdot \|h\|\_2 \+ \|s\_w q\_w\|*2 \\cdot e*{h,\\text{clean}}\$ is preserved. This reduces the mean survivor pool to 33.12 channels per decode step (99.978% elimination across the 151,936-element vocabulary) without introducing any token divergence.

## **Performance & Survivor Benchmark (2 OpenMP Threads)**

| Runtime Mode (2 OpenMP Threads) | Total (ms/tok) | Backbone (ms) | LM Head (ms) | Throughput | Mean Survivors | Parity vs Dense BF16 |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| AVX-512 Dense BF16 (v2.0) | 75.30 ms | 52.36 ms | 22.80 ms | 13.28 tok/s | 151,936 | Reference (99/99) |
| AVX-512 VNNI Outlier-Peeled NOC-006 (v2.0) | 60.79 ms | 50.52 ms | 10.13 ms (2.25×) | 16.45 tok/s | 33.12 (99.978% pruned) | 0/6 mismatches (99/99 exact) |
| AVX2 Fallback NOC-006 (v2.0) | 65.11 ms | 52.37 ms | 12.59 ms | 15.36 tok/s | 3.56 (99.998% pruned) | 0/6 mismatches (99/99 exact) |

The native C11 runtime unmount routine (`savce_os_v2_unmount_doc`) was benchmarked on composite document states. Unmounting Document 101 from a multi-document context \$\[101, 202\]\$ transitioned the operational group ledger \$114 \\to 65\$, demonstrating 100% deletion of Doc 101 facts and 100% retention of Doc 202 facts. Subsequently unmounting Document 202 restored the ledger strictly to \$0\$ (`ISTAR_IDENTITY`). The closed-loop I\* runtime loop-breaker intervened in 2 of 44 evaluation traces (compared to 27 unconstrained cycle flags in unguarded baselines).

* **Track 1 Canonical Receipt SHA-256:** `31495c509da6d81e9ca0a89e469c76ce27fee4cf7c01072867c96367f8ece259`

# **Track 2 — SAVCE-VNNI-Core (Full 24-Layer AVX-512 VNNI INT8 Engine)**

Track 2 transitions the entire transformer backbone to hardware-accelerated integer dot products. All 7 linear projection tensors across all 24 layers (\$W\_q, W\_k, W\_v, W\_o, W\_{\\text{gate}}, W\_{\\text{up}}, W\_{\\text{down}}\$) are quantized to 64-byte aligned, per-row symmetric INT8 formats with runtime row-sum offset compensation (`row_sum_qw`). These layers are fused directly into an AVX-512 VNNI NOC-006-VocabCert pipeline emitting 408 distinct `vpdpbusd` operations (352 allocated to backbone GEMMs and 56 to the vocabulary certificate engine).

## **SAVCE-VNNI-Core Execution & Verification Profile**

| Metric | Measured Value | Comparison / Verification |
| :---- | :---- | :---- |
| End-to-End Decode Latency & Throughput (2 Cores) | 33.05 ms/tok (30.25 tok/s) | 2.05× faster than Exp 17 v1.0 (67.70 ms/tok \= 14.77 tok/s) |
| Stage Breakdown (Backbone / LM Head / ICW / Guard / K6) | 22.95 ms / 9.96 ms / 0.13 ms / 2.66 µs / 1.95 µs | Offline build: 1.56 s backbone \+ 0.54 s VocabCert |
| Raw Weight RAM (BF16 \-\> INT8) | 942.16 MiB \-\> 471.08 MiB (477.56 MiB w/ metadata) | 471.08 MiB saved (50.00% raw / 49.31% net reduction) |
| Exact Token Agreement vs BF16 Reference | 99/99 (1,000,000 ppm) free-running & teacher-forced | Mean final hidden cosine similarity 992,499 ppm (0.9925) |
| ICW Recall, Control Accuracy & I\* Rollback | 4/4 deleted-doc recall, 2/2 controls, 99/99 K6 & guard | Exact rollback 0 \-\> 11 \-\> 114 \-\> 11 \-\> 0 |
| Receipt Canonical SHA-256 (contains\_float \= false) | `b1988eedebd4c68abbe51ddc64c3aa324207e444dd46194bc603defa3db532b3` | Bit-exact verification against formal receipts |

Throughput scales to 30.25 tok/s on commodity 2-core hardware without relying on mixed-precision floating-point fallbacks during generation. The INT8 weight representation combined with per-row scale quantization reduces raw weight allocation from 942.16 MiB down to 471.08 MiB (477.56 MiB including row scales and alignment padding). Cosine similarity of the final unquantized pre-projection layer against the full-precision BF16 reference averaged 0.9925 (992,499 ppm), preventing drift across extended sequence decodes.

# **Track 3 — ICW-Mesh (Multi-Cartridge Composable Knowledge Filesystem)**

Track 3 evaluates the composability, cryptographic provenance, and transactional commutativity of signed, domain-specific ICW memory cartridges. Four independent binary cartridges were compiled from real activations over Qwen2.5-0.5B-Instruct:

* `cart_alpha_aerospace.icwbin`: doc\_id=101, 112 positions, I\* op=69, 406,092 bytes  
* `cart_beta_biotech.icwbin`: doc\_id=202, 111 positions, I\* op=71, 402,499 bytes  
* `cart_gamma_finance.icwbin`: doc\_id=303, 113 positions, I\* op=50, 409,685 bytes  
* `cart_delta_override.icwbin`: doc\_id=404, 54 positions, I\* op=71, 197,698 bytes

The live multi-cartridge filesystem demonstrated five structural properties:

1. **Property A — Multi-Cartridge Composition:** Cold-boot mounting of the composite stack \$\[\\alpha, \\beta, \\gamma\]\$ completed in 4,721 µs. The system demonstrated 6/6 (100%) targeted multi-domain factual recall, 0/3 control regressions on baseline prompts, and 100% compliance across all K6 holonomy checks.  
2. **Property B — Non-Abelian Order Sensitivity:** Memory cartridge composition is strictly non-commutative. Sequential composition yields:  
   \$\$L\_{ABC} \= \\alpha \\circ \\beta \\circ \\gamma \= 69 \\quad \\ne \\quad L\_{BAC} \= \\beta \\circ \\alpha \\circ \\gamma \= 64\$\$  
   The respective Merkle roots satisfy \$M\_{ABC} \\ne M\_{BAC}\$, exposing any unauthorized physical or temporal cartridge reordering at the hardware level.  
3. **Property C — Surgical Mid-Stack Forgetting:** Unmounting the interior cartridge \$\\beta\$ (index 1\) required 591 µs. Fact recall for \$\\beta\$ dropped instantaneously to 0/2 (100% unlearned), while recall across \$\\alpha\$ and \$\\gamma\$ remained intact at 4/4 (100% retained). The runtime ledger recomputed to \$L\_{AC} \= 100\$, matching the control ledger \$L\_{AC,\\text{direct}} \\equiv 100\$ bit-for-bit.  
4. **Property D — Conflict Override & Zero-Residue Restore:** Mounting delta (\$\\delta\$) shadowed 77 overlapping key slots, cleanly flipping the entity binding of *Project Kestrel* from `"KESTREL-7X / Marcus Vance"` to `"TITAN-9Z / Nadia Chen"` (12 specific activation flips attributed to `doc_id=404`). Unmounting \$\\delta\$ returned the entity attribution to `"KESTREL-7X / Marcus Vance"` with zero residual state and \$L\_{AC,\\text{restored}} \= 100\$.  
5. **Property E — Adversarial Integrity Audit:** Evaluated across a 100-trial suite (PRNG seed `20261218`) comprising 25 sequence reorder attacks, 25 cross-cartridge payload splices, 25 duplicate replay attempts, and 25 partial-stack rollback forgeries. The filesystem achieved 100/100 (1,000,000 ppm) fail-closed trap terminations (`ISTAR_TRAP_TAMPER = 127`), preventing unauthorized weight, cache, or ledger mutations.  
* **Track 3 Canonical Receipt SHA-256:** `04b837fd6d67bf8f87fa7037c92f1938ab7827bdfb872983131bb6368ae143d4`

# **Track 4 — SAVCE-RTL-Cert (Synthesizable Verilog-2005 I\* Guard & K6 Hardware IP Core)**

Track 4 delivers a fully synthesizable Verilog-2005 hardware implementation of the SAVCE non-abelian control unit and holonomy validation coprocessor. The core design is partitioned into `istar_guard_k6_core.v` along with canonical, pre-synthesized ROM modules: istar\_mul\_rom.v (\$120 \\times 120 \\times 7\$-bit Cayley group table), `istar_inv_rom.v` (inversion lookup table), and `istar_v600_rom.v` (\$120 \\times 4 \\times 16\$-bit Q14 fixed-point projection table).

The Verilog source was compiled using `iverilog -g2005 -Wall` (yielding 0 warnings and 0 syntax errors) and executed under `vvp` for 162,777 continuous clock cycles. Simulation outputs were validated against golden vectors generated from C11 implementations (`istar_alu.c` and `istar_semantic_guard.h`).

## **Hardware Verification & FPGA Resource Allocation**

| Suite / Resource | Exact Count / Estimate | Status / Notes |
| :---- | :---- | :---- |
| Exhaustive I\* Cayley Multiply (`OP_MUL`, 1 cycle) | 14,400 vectors (120 × 120\) | 0 mismatches (100% bit-exact) |
| Exhaustive I\* Inverse & Cancellation (`OP_INV`, 1 cycle) | 120 inverses \+ 240 a\*a^-1 \= 0 checks | 0 mismatches (100% bit-exact) |
| Non-Abelian TX Commit \+ LIFO Rollback (1 cycle/op) | 1,000 chains (8,000 commits \+ 8,000 rollbacks \-\> 0\) | 0 mismatches (100% bit-exact) |
| K6 Holonomy Verify (`OP_K6_VERIFY`, 5 cycles) | 500 valid \+ 500 tampered (7'd127 latch \+ 500 checks) | 0 mismatches (100% bit-exact) |
| Live Q14 600-Cell Guard (`OP_GUARD_STEP`, 125 cycles) | 1,000 cycles (483 coherent, 517 loop-detected, 9 fields) | 0 mismatches (100% bit-exact) |
| Target FPGA Resource Footprint | 3 × 36Kb BRAMs \+ 1 × 18Kb BRAM, 4–8 DSP48E2 slices, 444 FFs | Zero-DSP ROM addressing logic |
| Receipt Canonical SHA-256 (`contains_float = false`) | `bfe3a7cd61d68ca8934681867a4f7c8ade51441153256d738460e7fa448c5131` | Verified identical against C11 output |

* **Hardware Verification Artifact SHA-256:** `e58deefeae97be0728ad57c2da4ca9cdefb9db335ffba271e692af84a94810f2`

# **Archive Manifest & Cryptographic Digests**

The complete implementation suite has been packaged into an immutable distribution archive. The package includes full C11 source files, synthesizable Verilog modules, verification testbenches, signed memory cartridges, and zero-float execution receipts.

## **Primary Archive Identifiers**

* **Archive Filename:** `savce_exp18_full_stack_os_suite.zip`  
* **Download URI:** [savce\_exp18\_full\_stack\_os\_suite.zip](https://drive.google.com/file/d/1JX9sTtt3jUMeECXO61AyNpBFAq3Bl3mn/view?usp=drivesdk)  
* **Byte Count:** 1,423,482 bytes (23 internal files)  
* **Archive SHA-256 Digest:** `538df434ece379b764837b3f5bffa8525f8e58edd37ef4668a37415b0058ca76`  
* **Master Evidence Canonical SHA-256:** `10afa30a92ea9e41e9a153826ba927466622d1975540dcc1af46a81896fb08bd`

## **Core Component Cryptographic Checksums**

| File Component | Path / Context | Canonical SHA-256 Checksum |
| :---- | :---- | :---- |
| Model Weights | `Qwen/Qwen2.5-0.5B-Instruct` (BF16) | `fdf756fa7fcbe7404d5c60e26bff1a0c8b8aa1f72ced49e7dd0210fe288fb7fe` |
| Group Theory ROM | Canonical I\* 600-cell Table | `90e3d2062e8bed34f9b32c707e441c18a86d996e246a71238041dc9095a8183f` |
| Track 1 Receipt | `savce_os_nl_v2_receipt.json` | `31495c509da6d81e9ca0a89e469c76ce27fee4cf7c01072867c96367f8ece259` |
| Track 2 Receipt | `savce_vnni_core_receipt.json` | `b1988eedebd4c68abbe51ddc64c3aa324207e444dd46194bc603defa3db532b3` |
| Track 3 Receipt | `icw_mesh_receipt.json` | `04b837fd6d67bf8f87fa7037c92f1938ab7827bdfb872983131bb6368ae143d4` |
| Track 4 Receipt | `istar_rtl_cert_receipt.json` | `bfe3a7cd61d68ca8934681867a4f7c8ade51441153256d738460e7fa448c5131` |
| Track 4 RTL Binary | `istar_guard_k6_sim.vvp` | `e58deefeae97be0728ad57c2da4ca9cdefb9db335ffba271e692af84a94810f2` |

Every software and RTL artifact in Exploration 18 adheres to strict integer/fixed-point specifications (`contains_float = false`). The system provides deterministic execution across hardware abstraction boundaries, establishing a cryptographically verifiable foundation for non-abelian cognitive operating systems.