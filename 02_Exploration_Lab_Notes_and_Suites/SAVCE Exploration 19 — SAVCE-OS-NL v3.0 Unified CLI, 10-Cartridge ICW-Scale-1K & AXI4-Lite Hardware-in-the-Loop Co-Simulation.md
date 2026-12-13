# **SAVCE Exploration 19 — SAVCE-OS-NL v3.0 Unified CLI, 10-Cartridge ICW-Scale-1K & AXI4-Lite Hardware-in-the-Loop Co-Simulation**

Kieran Vanderburgh \| Date: December 10, 2026 \| SAVC

| E Engineering Lab Note |
| :---- |

# **Executive Summary**

Exploration 19 unifies the entire SAVCE stack into a single interactive Cognitive OS runtime (SAVCE-OS-NL v3.0), scales composable ICW-Mesh knowledge memory 10× to 1,350 stored positions across 10 simultaneous signed cartridges, and proves bit-exact hardware-in-the-loop AXI4-Lite co-simulation driven by a live multi-turn Qwen/Qwen2.5-0.5B-Instruct trace. All three tracks were built, benchmarked on 2 Intel Xeon Platinum 8481C cores, strictly zero-float audited (contains\_float \= false), and archived in [savce\_exp19\_v3\_scale\_axi4\_suite.zip](https://drive.google.com/file/d/1RiTl77SnXlROpP3k2N8bZGovOrBxXHbs/view?usp=drivesdk) (70,612 bytes, 15 files, ZIP SHA-256 `88301bf3f25c71ee2b468697b17016aff84cd310415074bc677e6c0d5e730b5b`; Master Evidence Canonical SHA-256 `af14d4970314c2dcf4f235f50924a8c7c9b6e6d8edbd51d6d50e03929719bc64`), building directly on [SAVCE Exploration 18](https://docs.google.com/document/d/1WFKt6I7VwKs55l3vmCOajOuQoNsOdIjzu_ZIs8eomf4/edit?usp=drivesdk&ouid=111767711538127896224) ([Exploration 18 Suite](https://drive.google.com/file/d/1JX9sTtt3jUMeECXO61AyNpBFAq3Bl3mn/view?usp=drivesdk)).

Three tracks completed with zero mismatches:

* **Track 1 — SAVCE-OS-NL v3.0 Unified Cognitive OS & Interactive CLI (`savce_os_nl_v3.c` \+ `savce_os_v3_cli.py`):** Fuses the 24-layer AVX-512 VNNI INT8 backbone (408 emitted `vpdpbusd` instructions, 50% weight RAM savings), Top-4 Outlier-Peeled AVX-512 VNNI NOC-006-VocabCert, native C11 multi-cartridge mount/shadow/unmount, and live closed-loop I\* 600-cell loop breaking into an 82 KB zero-warning C11 library \+ interactive CLI. Passed 10/10 functional turns (236/236 K6 holonomy checks) at 27.01 tok/s (37.02 ms/tok) with mean 55.58 survivors (999,634 ppm \= 99.9634% exact pruning, 17.8× tighter than unpeeled VNNI-Core).  
* **Track 2 — ICW-Scale-1K (10-Cartridge, 1,350-Position Live Stress Test):** Cold-boot mounted 10 signed domain `.icwbin` cartridges simultaneously (1,350 stored / 1,037 active positions, 4,887,310 B total) in 24.2 ms with 10/10 (100%) cross-domain recall, 0/3 control regressions, sub-millisecond 555 µs/tok ICW retrieval, and 4/4 non-contiguous surgical forgetting (unmounting doc\_ids 102, 105, 107, 109\) with 6/6 remaining recalled and exact algebraic I\* ledger equality (8 \== 8).  
* **Track 3 — SAVCE-RTL-AXI4 (Synthesizable AMBA AXI4-Lite Slave & Live Qwen2.5-0.5B Hardware-in-the-Loop Co-Simulation):** Wrapped `istar_guard_k6_core.v` in a synthesizable 32-bit AXI4-Lite peripheral (`istar_axi4lite_slave.v`) and drove it through 11,055 real AXI4-Lite bus transactions (34,222 cycles in `iverilog -g2005 -Wall` \+ `vvp`, 0 warnings, 0 mismatches) using a live 201-token Qwen/Qwen2.5-0.5B-Instruct trace (197/197 live Q14 guard steps including 27 live LOOP\_DETECTED flags, 92/92 live per-token K6 seals, 2/2 ICW commits \+ 2/2 LIFO rollbacks 0 \-\> 11 \-\> 114 \-\> 11 \-\> 0, and 20/20 tamper traps latching 7'd127 \+ 20/20 clean clear\_trap recoveries).

# **Track 1 — SAVCE-OS-NL v3.0 Unified Cognitive OS**

The unified runtime was compiled with:  
`gcc -O3 -mavx512f -mavx512bw -mavx512vl -mavx512vnni -mfma -fopenmp -shared -fPIC -Wall -Wextra -Werror -std=c11`  
producing an 82 KB library emitting 408 `vpdpbusd` instructions with zero warnings. The interactive driver CLI (`savce_os_v3_cli.py`) orchestrates live lifecycle commands (`/mount`, `/unmount`, `/ingest`, `/rollback`, `/ledger`, `/stats`) alongside real-time token generation and closed-loop I\* intervention.

| Turn | Scenario | Result | Tokens | Throughput | Mean Survivors | I\* Ledger |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| T01–T03 | Multi-Cartridge Recall (Alpha Aerospace, Beta Biotech, Gamma Finance) | 3/3 PASS | 63 | 27.1–27.6 tok/s | 41.5–161.1 | 69 (ABC) |
| T04–T05 | Control Prompts (ctrl\_canada \-\> Ottawa, ctrl\_math \-\> 60 km/h) | 2/2 PASS (0 ICW flips) | 16 | 27.2 tok/s | 1.3–1.7 | 69 (ABC) |
| T06–T07 | Surgical Mid-Stack Unmount(Beta 202\) \-\> Beta Forgotten, Gamma Retained | 2/2 PASS | 44 | 26.9–27.2 tok/s | 9.6–161.1 | 100 (AC) |
| T08 | Mount Delta(404) Conflict Override \-\> "TITAN-9Z / Nadia Chen" | PASS | 19 | 26.81 tok/s | 107.9 | 69 (ACD) |
| T09 | Unmount Delta(404) Zero-Residue Restore \-\> "KESTREL-7X / Marcus Vance" | PASS | 18 | 27.56 tok/s | 71.2 | 100 (AC) |
| T10 | Unmount Remaining (Gamma 303 \+ Alpha 101\) \+ Arithmetic Control (12\*15=180) | PASS | 11 | 27.55 tok/s | 1.5 | 0 (ISTAR\_IDENTITY) |
| T11–T12 | Adversarial Repetition Loop (Unguarded 44 tok vs Guarded Breaker) | Cleanly broke & terminated at 21 tok | 65 | 26.1–26.7 tok/s | 1.6–2.0 | 0 |

## **Track 1 Performance Metrics**

* **Functional Evaluation:** 10/10 functional pass across all operational branches.  
* **Token Budget & Holonomy:** 236 total tokens generated; 236/236 K6 holonomy invariant checks validated bit-exact.  
* **Inference Throughput:** Sustained 27.01 tok/s (37.02 ms/tok latency).  
* **NOC Pruning Efficiency:** Mean 55.58 survivor tokens per step (maximum 1,633; 999,634 ppm pruned).  
* **Receipt Digest:** Canonical SHA-256 `cb7584fa50780d31ef9549e3ca66960cc6aada51823be1383ebb02782da2c936`.

# **Track 2 — ICW-Scale-1K (10-Cartridge, 1,350-Position Stress Test)**

A 10-domain cartridge cluster was generated and signed under FP32 `.icwbin` formatting across `doc_id` allocations 101 through 110: Aerospace, Biotech, Finance, Robotics, Energy, Maritime, Telecom, Quantum, Materials, and Logistics (4,887,310 bytes aggregate; 1,350 stored positions; 1,037 active non-masked positions).

| Cartridges | Stored Pos | Active Pos | Mount \+ Verify (µs) | ICW Mean (µs/tok) | Median / P95 (µs/tok) | ns / Stored Pos |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| 2 | 264 | 229 | 4,045 | 131 | 129 / 141 | 497 |
| 4 | 535 | 437 | 7,697 | 275 | 241 / 273 | 514 |
| 6 | 802 | 636 | 13,333 | 344 | 344 / 357 | 429 |
| 8 | 1,087 | 845 | 21,610 | 455 | 447 / 499 | 419 |
| 10 | 1,350 | 1,037 | 31,125 (24,235 cold-boot) | 548 (555 full 10-cart run) | 541 / 582 | 406 |

## **Non-Contiguous Surgical Unmount Verification**

A stress challenge unmounted 4 non-contiguous cartridges (`doc_id` 102, 105, 107, 109\) in 32,295 µs total execution time:

* **Unmounted Partitions:** 0/4 hits across unmounted domains (100% forgotten, exactly 0 cross-attributed token flips).  
* **Retained Partitions:** Cartridges 101, 103, 104, 106, 108, and 110 produced 6/6 hits (100% verbatim factual recall).  
* **Algebraic State Identity:** Non-abelian I\* ledger permutation trajectory followed:  
  `64 -> 101 -> 57 -> 0 -> 8`  
  This matched the fresh, cold mount of `[101, 103, 104, 106, 108, 110]` identically (`8 == 8`), producing the exact matching Merkle root:  
  `c6e4538489fa908533f093da151f136e31761d8691046ed1ac681a37822835df`  
* **Receipt Digest:** Canonical SHA-256 `ee62041923887dc79475b4fb6a28f47b576a8ef43a0edafb2b0268b695106d3d`.

# **Track 3 — SAVCE-RTL-AXI4 (AMBA AXI4-Lite Slave & Live Qwen2.5-0.5B Co-Simulation)**

The core guard logic (`istar_guard_k6_core.v`) was wrapped into a synthesizable, standard-compliant AMBA AXI4-Lite 32-bit peripheral (`istar_axi4lite_slave.v`). The addressable register map encompasses:

* `0x00`: `CTRL` (Reset, Step, Commit, Rollback, Clear Trap)  
* `0x04`: `STATUS` (Busy, Guard Valid, Trap Tamper, Loop Flag, Invariant Pass)  
* `0x08`: `OP_AB` (Packed I\* Operand Registers)  
* `0x0C`: `RESULT` (Latched Ledger Result)  
* `0x10`–`0x1C`: `Q14_0`..`Q14_3` (Quantized Fixed-Point Layer Metrics)  
* `0x20`–`0x34`: `K6_0`..`K6_5` (6-Element Holonomy Coordinates)  
* `0x38`: `K6_EXP` (Expected Target Holonomy Product)  
* `0x3C`: `GUARD_DETAIL` (Cell Occupancy and Curvature Metrics)

Verification was conducted via an end-to-end co-simulation testbench exercising 11,055 transactions across 34,222 clock cycles driven by an extracted multi-turn execution trace of `Qwen/Qwen2.5-0.5B-Instruct`.

| Verification Dimension | Exact Count | Result |
| :---- | :---- | :---- |
| AMBA AXI4-Lite Bus Transactions (3 AW/W skew modes \+ WSTRB \+ SLVERR) | 11,055 (1,965 writes, 9,090 reads) across 34,222 cycles | 0 BRESP/RRESP errors (8/8 pre-tests PASS) |
| Live Qwen2.5-0.5B Tokens Co-Simulated (qa\_doc101, qa\_doc202, adv\_loop) | 201 tokens (111 prefill \+ 90 generated) | Bit-exact match |
| Live Layer-23 Q14 600-Cell Guard Steps (all 9 fields) | 197/197 (170 coherent, 27 live LOOP\_DETECTED) \+ 3/3 resets | 0 mismatches |
| ICW Non-Abelian I\* Commits & LIFO Rollbacks | 2/2 commits (0 \-\> 11 \-\> 114), 2/2 rollbacks (114 \-\> 11 \-\> 0\) | 0 mismatches |
| Live Per-Token K6 Holonomy Seals (Valid) | 92/92 passed (k6\_ok \= 1, trap\_tamper \= 0\) | 0 mismatches |
| Injected Tamper K6 Seals & Latch Persistence | 20/20 trapped (7'd127), 20/20 held 127, 20/20 clear\_trap \-\> 0 | 0 mismatches |
| Receipt Canonical SHA-256 (contains\_float \= false) | e4f0b58e098982460befd5291a2dcf1df9fe5cde549b17b12dbda08ea4d16b07 | VERDICT=PASS (0 warnings) |

# **Archive Manifest**

All artifacts, test benches, C source files, Verilog RTL definitions, traces, and canonical receipts are packaged in [savce\_exp19\_v3\_scale\_axi4\_suite.zip](https://drive.google.com/file/d/1RiTl77SnXlROpP3k2N8bZGovOrBxXHbs/view?usp=drivesdk):

* **Package Size:** 70,612 bytes across 15 files  
* **ZIP Archive SHA-256:** `88301bf3f25c71ee2b468697b17016aff84cd310415074bc677e6c0d5e730b5b`  
* **Master Evidence Canonical SHA-256:** `af14d4970314c2dcf4f235f50924a8c7c9b6e6d8edbd51d6d50e03929719bc64`

## **Included Files**

1. `savce_os_nl_v3.c`: Core unified C11 runtime with AVX-512 VNNI acceleration.  
2. `savce_os_nl_v3.h`: Header definitions, data structures, and exported symbols.  
3. `savce_os_v3_cli.py`: Interactive CLI wrapper supporting cartridge lifecycles and prompt flows.  
4. `istar_axi4lite_slave.v`: Synthesizable IEEE 1364-2005 AMBA AXI4-Lite slave wrapper.  
5. `istar_guard_k6_core.v`: Low-level I\* non-abelian algebraic tracking core.  
6. `tb_istar_axi4lite.v`: Exhaustive bus skew and functional co-simulation testbench.  
7. `trace_qwen25_05b_live.hex`: 201-token extracted execution vectors from Qwen2.5-0.5B-Instruct.  
8. `icw_scale_1k_runner.c`: Benchmark harness for 10-cartridge 1,350-position scaling.  
9. `cartridges/`: Signed domain binaries (`doc_101.icwbin` through `doc_110.icwbin`).  
10. `receipt_track1_os_v3.json`: Execution receipt (SHA-256 `cb7584fa50780d31ef9549e3ca66960cc6aada51823be1383ebb02782da2c936`).  
11. `receipt_track2_scale_1k.json`: Execution receipt (SHA-256 `ee62041923887dc79475b4fb6a28f47b576a8ef43a0edafb2b0268b695106d3d`).  
12. `receipt_track3_axi4_sim.json`: Execution receipt (SHA-256 `e4f0b58e098982460befd5291a2dcf1df9fe5cde549b17b12dbda08ea4d16b07`).  
13. `master_canonical_evidence.json`: Audit log verifying integer compliance across all tracks.  
14. `build_and_verify.sh`: Script compiling C modules and running Verilog simulations.  
15. `README.md`: Reproduction instructions and system prerequisites.

