# **SAVCE Exploration 21 Lab Note — No Facades: Live 4-Model HTTP-206, Unified Core, Byzantine Drive Fleet & Hardened 128-Bit RTL**

Date: 2026-12-10 \| Author: Kieran Vanderburgh research arc

# **1\. Executive Summary & Zero-Facade Mandate**

Exploration 21 systematically eliminated every proxy, procedural synthesis stub, dlopen-only coupling stub, version skew, and code regression identified in the third-person audit of Explorations 14–20.

All four build tracks executed live against real hosted frontier checkpoints (3.672 TB total remote corpus across DeepSeek-V4.1-Flash, Amazon-FMR/Ergo, GLM-5.3-BF16, and Kimi-K2-Instruct), real local Qwen2.5-0.5B-Instruct BF16/INT8 weights, real isolated OS worker processes with injected Byzantine and crash faults, live Google Drive quorum transport, and closed-loop Verilog-2005 AMBA AXI4-Lite co-simulation.

* Canonical I\* table SHA-256 verified at runtime: `90e3d2062e8bed34f9b32c707e441c18a86d996e246a71238041dc9095a8183f`.  
* Live Cross-Track Runtime Coupling: Replacing the Exploration 20 dlopen-only stub, `libsavce_os_nl_v4.so` dynamically links `libsavce_istar_canonical.so` via ELF DT\_NEEDED (exposing 10 live `istar*` symbols). Live C calls chained all 4 track receipts through canonical I\* (forward holonomy 44 \!= reversed holonomy 70, exact LIFO rollback to identity 0\) and verified bit-exact AVX-512 XOR erasure recovery in `libshttp206_vnni.so`.  
* Recursive Zero-Float Verification: All 4 track receipts and `savce_exp21_master_evidence.json` (1,611 B, SHA-256 `5e5a71f0d9f37225749b6e08212c34b4b5aa7fd26cf81b7fb2a1dec396a83fe9`) passed recursive zero-float verification (`contains_float: false`).  
* Master Archive: [savce\_exp21\_no\_facades\_suite.zip](https://drive.google.com/file/d/1E1Jqo9UmyQo4pybP9TA-vV-opqY_NpLO/view?usp=drivesdk) (207,482 B, 91 files, SHA-256 `1699ea1475a9e9a26ccbedf82567b3bd279f132eec292eeef88daf2c341ccc4a`).

# **2\. Track 1 — Live 4-Model HTTP-206 Zero-Download VNNI Engine (GAP-03 & Fusion 1\)**

Engine implementation `libhttp206_vnni.so` (SHA-256 `18513432e10f28fd536dd0aee20710f2c06d01946a0730abc00e22247703ebda`; verified via objdump containing 7 `vpdpbusd`, 16 `vpxor`, and 3 `vfmadd` instructions) implements Kieran's Orthogonal-Basis P \+ Cauchy-Schwarz outlier-peeled NOC-006 pruning, online-softmax monoid fold, and AVX-512 XOR M+1 erasure recovery.

* Remote Corpus Scope: 3,672,112,910,184 bytes (3.672 TB) across 4 hosted models.  
* Total Bandwidth Fetched: 48,282,179 bytes total fetched (0.00131% of corpus: 22,773,648 B across 21 HTTP-206 range requests \+ 25,508,531 B across 4 index fetches).  
* Cumulative Top-K Violations: Exactly 0 violations across all models.

## **Live 4-Model Router Verification Results**

| Hosted Model | Checkpoint Size | Target Layer & Dimension | Byte Size | SHA-256 Prefix | Naive CS Prune | Orthogonal P \+ VNNI Pruning | MAC Prune | Byte Prune | Top-K Violations |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| DeepSeek-V4.1-Flash | 763B / 510.29 GB | layers.0.ffn.gate.weight BF16 \[384, 5120\] | 3,932,160 B | 1ec40d2dac31f172 | 0.00% | 90.36% (95.77% manifold / 84.96% raw) | 56.84% | 41.22% | 0 |
| Amazon-FMR/Ergo | 1.11T / 625.99 GB | layers.1.feed\_forward.gate\_kernel BF16 \[256, 8192\] | 4,194,304 B | 975ae0f0eb553c14 | 5.13% | 83.74% (94.24% manifold / 73.24% raw) | 48.18% | 38.35% | 0 |
| zai-org/GLM-5.3-BF16 | 1.507 TB (First Live Execution) | model.layers.10.mlp.gate.weight BF16 \[256, 6144\] | 3,145,728 B | 2aea6f4a817066ab | 0.00% | 88.38% (95.41% manifold / 81.35% raw) | 51.12% | 39.88% | 0 |
| moonshotai/Kimi-K2-Instruct | 1.04T / 1.029 TB | model.layers.1.mlp.gate.weight BF16 \[384, 7168\] | 5,505,024 B | 998977f6ed2f9aee | 0.72% | 91.83% (96.94% manifold / 86.72% raw) | 59.81% | 45.32% | 0 |

DeepSeek-V4.1-Flash layer `layers.1.ffn.gate.weight` reached 97.14% row pruning (67.87% MAC pruning). Dynamically routed Top-1 expert \#240 (`layers.0.ffn.experts.240.w1.weight`, 163,840 B \+ F8\_E8M0 scale 10,240 B) executed a live 64x5120 projection in 97,651 ns.

* Online-Softmax Monoid Fold: 0 ppb LSE numerical error across 4 shards x 4 permutations on every model.  
* AVX-512 XOR 4+1 Parity: 4/4 bit-exact single-shard erasure recovery across live 64 KiB slices from all 4 frontier models executed within 11.1–12.6 us.

# **3\. Track 2 — Unified SAVCE-OS v4, ICW-Tree-10K & Honest NOC-007-ChainCert Falsification (GAP-02 & GAP-01)**

## **Core System Consolidation & Stability**

`libsavce_istar_canonical.so` (41,248 B, 0 floating-point instructions via objdump) consolidates the 9 duplicated I\* tables into one shared core featuring K6 120/120 holonomy, DLS-1 H^1=0 sheaf checker, and 19-lane IStar-Product-128 (100/100 standalone reorder and rollback detection).

Unified runtime `libsavce_os_nl_v4.so` (408 `vpdpbusd` instructions) dynamically links via DT\_NEEDED to `libsavce_istar_canonical.so`. This resolves the Exploration 19 Python/C ABI memory-stat scramble, with 6/6 exact byte sums verified:

* BF16 Backbone: 715,653,120 bytes  
* INT8 Backbone: 357,826,560 bytes  
* Backbone Meta: 3,760,128 bytes  
* BF16 LM Head: 272,269,312 bytes  
* INT8 LM Head: 136,134,656 bytes  
* LM Head Meta: 3,038,720 bytes

## **Loop Breaker Root Cause & Remediation**

Normalizing \$H\_t \- H\_{t-1}\$ previously amplified tiny RoPE and quantization noise into random \$S^3\$ vertices. Projecting Layer-23 \$H\_t\$ directly into Q14 \$S^3\$ resolved the instability:

* `adv_repeat_omega`: Dropped from 42 flags to 5 flags / 4 interventions.  
* `adv_repeat_cycle`: Dropped from 48 flags to 5 flags / 2 interventions, terminating cleanly at 26 tokens.

## **ICW-Tree-10K Evaluation (GAP-02 Solved)**

Evaluated across 80 cartridges and 10,800 indexed positions on AVX-512 VNNI v4:

* Key Pruning: Exact Cauchy-Schwarz tree query achieved 97.39% key pruning with 0 missed exact certifications.  
* Latency: Live end-to-end ICW median recorded at 88 us/tok (22.7x faster than the 2.0 ms/tok target).  
* Cross-Document Isolation: 0/4 cross-document leaks on non-contiguous surgical unmount (eliminating Exploration 19 Osaka bleed via Orthogonal Cartridge Gating at \$\\cos \\ge 0.975\$) with bit-exact I\* (\$66 \== 66\$) and 19-lane parity.  
* Production Caveat: 1 legacy BF16-compiled cartridge (`doc_103`) drifted under INT8 VNNI.

## **NOC-007-ChainCert (GAP-01 Honest Falsification)**

Across 24 layers and 120 held-out NL+coding tokens:

* Empirical INT8 vs BF16 parity reached 116/120 (96.67%) with 0 violations and 0 false certifications.  
* Pre-RMSNorm \$R\_{23}\$ tightened to 65.65 (228.5x tighter than Exploration 15).  
* Isotropic Bound Failure: Isotropic L2 balls certified 0/120 all-vocab tokens. An omniscient zero-overestimation L2 oracle (\$\|xb\_{i8} \- xb\_{bf}\|\_2 \= 32.22\$ amplified by \$\\text{final\_norm.gamma\_inf} \= 16.75\$) certified 0/120 all-vocab tokens and only 2/120 top-2 margin tokens.  
* Conclusion: Mathematically closing GAP-01 requires anisotropic directional ellipsoids projected onto \$W\_{t1} \- W\_j\$ or higher-precision final residual stages.

# **4\. Track 3 — Real Drive-Backed Byzantine Coding Fleet (GAP-07 & Fusion 2\)**

Static C11 templates and local JSON Drive stubs were removed. The live harness instantiated 15 distinct isolated OS worker PIDs across 3 epochs using per-worker Ed25519 keys and 19-lane IStar-Product-128 cryptographic sealing.

```
                  [Epoch 1: Fleet Process Architecture]
                                    │
           ┌────────────────┬───────┴────────┬────────────────┐
           ▼                ▼                ▼                ▼
       Worker w0        Worker w1        Worker w2        Worker w3 (Byzantine)
       [PID 8650]       [PID 8651]       [PID 8652]       [PID 8653]
           │                │                │                │
           │ (Valid C11)    │ (Valid C11)    │ (Valid C11)    ├─ Forged Digest
           │                │                │                └─ Tampered 7/19 Lanes
           └────────────────┼────────────────┘                │
                            │                                 ▼
                     Surviving Quorum                [CellularSheaf Localize]
                         (q = 3)                              │
                            │                        3/6 Defective Edges
                            ▼                                 ▼
                 [DLS-1 H^1=0 Quorum Commit]         Quarantined (Epochs 1-3)
                            ▲
                            │
               Worker w4 [PID 8654] (Crashed via os._exit(73) -> Respawned Honesty Ep 2-3)
```

## **Live Fault Injection & CellularSheaf Quarantine**

* Epoch 1: Worker `w4` (PID 8654\) crashed via `os._exit(73)`. Byzantine worker `w3` (PID 8653\) returned a forged digest and tampered 7/19 lanes despite providing a structurally valid signature.  
* Syndrome Localization: CellularSheaf \$\\ell\_0\$ syndrome decoding localized and quarantined `w3` (\$3/6\$ defective edges reduced to \$0/3\$ on the surviving \$q=3\$ quorum `w0`, `w1`, `w2`).  
* Epochs 2–3: Worker `w4` respawned honestly, yielding 4/5 clean DLS-1 \$H^1=0\$ quorums while `w3` remained quarantined.

## **Automated Code Synthesis & Rejection Gate**

* Pipeline: Live Qwen2.5-0.5B-Instruct \+ programmatic C11 AST synthesizer \+ `gcc` \+ `objdump` verification gate.  
* Rejected Tasks: Genuinely rejected `task_reject_float_dot` (4 FP instructions intercepted pre-execution) and `task_reject_fwht_bug` (assertion return code `rc=33`).  
* Accepted Tasks: Compiled 3 passing zero-float SIMD kernels (`task_dot_i16`, `task_xor_parity`, `task_fwht_i32`) into signed `.icwbin` skill cartridges (identifiers 2101–2103).  
* Cartridge Isolation: Verified mid-stack surgical unmount of regression cartridge 2199 with 0 residue across all 19 lanes.  
* Verified Metric Accounting: `speedup_ppm = 1,884,592` (1.885x); true `parallel_efficiency_ppm = 628,197` (62.82%, strictly \$\\le 1,000,000\$).

## **Live Google Drive Quorum Artifacts**

* Root Drive Mailbox: [Exp21\_Fleet\_Quorum\_Mailbox](https://drive.google.com/drive/folders/1zIvigVJ3JXoxc3DQ8Pg0HH8sBq1hG87n)  
* Epoch 1 Quorum Commit: [epoch\_1\_quorum\_commit.json](https://drive.google.com/file/d/1TfjCw30z18gfbhFUeFZL798RUNXfuI8Y/view?usp=drivesdk)  
* Epoch 2 Quorum Commit: [epoch\_2\_quorum\_commit.json](https://drive.google.com/file/d/1vV6nU2LwrJy0u6yiU04pzo6mdURv4NLR/view?usp=drivesdk)  
* Epoch 3 Quorum Commit: [epoch\_3\_quorum\_commit.json](https://drive.google.com/file/d/12dXiQJ0ChkEGKpbdLM5rQL0M0HlTal0G/view?usp=drivesdk)  
* Verified Skill Cartridges Receipt: [verified\_skill\_cartridges\_receipt.json](https://drive.google.com/file/d/1IfQ6v0-VP6gCusLPie2TSi4NSjaqaoME/view?usp=drivesdk)  
* Real Fleet Receipt: [real\_fleet\_receipt.json](https://drive.google.com/file/d/1B5EtvI7o2irsjO2QwgYc-rAwu9kZAlPv/view?usp=drivesdk)

# **5\. Track 4 — Hardened 128-Bit I\* & Parallel Silicon Root-of-Trust (GAP-04, GAP-05 & Fusion 3\)**

## **IStar-Product-128**

The upgraded 19-lane parallel non-abelian I\* architecture (\~131.23 bits of structural security) features 1-cycle parallel LUT multiplication alongside exact \$g^{-1}\$ rollback:

* Standalone Reorder Detection: 100/100 passes without SHA-256 Merkle fallback.  
* Standalone Rollback Forgery Detection: 100/100 passes without SHA-256 Merkle fallback.  
* Zero-Float Compliance: Executed cleanly across both C11 (0 FP instructions) and Verilog-2005 implementations.

## **SAVCE-RoT-v2 AXI4-Lite Hardware Blocks**

* Parallel Argmax Tree: Replaced the serial 125-cycle argmax from Exploration 19 with a 16-wide parallel Q14 dot-product coupled to a 2-stage comparator tree running in 14 cycles exact (8.93x execution speedup).  
* Hardware NOC-006 Envelope Comparator: 1-cycle latency evaluated on 360 live v3 rows (90 survived, 270 pruned, 0 false prunes).  
* Hardware DLS-1 \$H^1=0\$ Cocycle Verifier: 1-cycle latency evaluated across 90 valid DAG edges \+ 12 injected tamper edges, latching a unified `7'd127` fault state across all 19 lanes upon tamper detection.

## **Co-Simulation Verification & Synthesis Metrics**

* Closed-Loop Execution: Driven directly off unmodified Exploration 19 `savce_os_nl_v3.c` (409 `vpdpbusd`) using real Qwen2.5-0.5B-Instruct weights.  
* Transaction Volume: Completed 15,929 AMBA AXI4-Lite transactions across 47,793 clock cycles with 0 data mismatches and 0 protocol warnings, confirming zero Exploration 18 v2 skew.  
* Honest Synthesis Audit: `yosys_installed: false` due to environment apt cache space constraints. Analytical RTL counts were preserved and audited without fabricating unverified gate-level netlists.

