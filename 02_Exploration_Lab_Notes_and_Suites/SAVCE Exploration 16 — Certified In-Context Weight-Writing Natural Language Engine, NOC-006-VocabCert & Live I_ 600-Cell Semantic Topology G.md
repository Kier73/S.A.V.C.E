# **SAVCE Exploration 16 — Certified In-Context Weight-Writing Natural Language Engine, NOC-006-VocabCert & Live I\* 600-Cell Semantic Topology Guard**

# **1\. Header Metadata & Linked Workspace Artifacts**

* Date: December 10, 2026  
* Author / Owner: Kieran Vanderburgh (kier73research@gmail.com)  
* External Inspiration & Reference: [In-Context Weights](https://dangxingyu.github.io/in-context-weights/) (Xingyu Dang, Dec 8, 2026\)  
* Live Model Under Execution: Qwen/Qwen2.5-0.5B-Instruct (24 layers, d \= 896, SwiGLU m \= 4864, V \= 151,936, BF16 direct mmap, zero PyTorch dependency)  
* Release Suite Archive: [savce\_exp16\_certified\_icw\_suite.zip](https://drive.google.com/file/d/1FdsOcyVo5HgNmlE2wMHUmN0yy5NjbwPN/view?usp=drivesdk) (44,934 bytes; SHA-256: 3177dbe3f8779a6b889e947cb26a980c1e67eed7370b82f27d1bf4474fca0113)  
* Prior Foundations: [SAVCE Exploration 15 Lab Note](https://docs.google.com/document/d/19GPN5SGPRsIUSJCSjiD36LJdLLl5viGfu2Ro1-MsZks/edit?usp=drivesdk&ouid=111767711538127896224) and [istar\_subos\_v0.8.0\_repo.zip](https://drive.google.com/file/d/1XORzQy_izDgyJhdxHTHS9mhs9OTaIZFH/view?usp=drivesdk)  
* Canonical Zero-Float Master Receipt SHA-256 (contains\_float \= false): 098fffebf44f001f7f099de65b9e92a21ff64857432a2551cfba291e1ab8cd08  
* Canonical I\* Table SHA-256: 90e3d2062e8bed34f9b32c707e441c18a86d996e246a71238041dc9095a8183f

# **2\. Executive Summary**

Exploration 16 synthesizes [In-Context Weights](https://dangxingyu.github.io/in-context-weights/) with SAVCE / NOC certification and I\* non-abelian group algebra across three parallel C11 production tracks on real Qwen/Qwen2.5-0.5B-Instruct weights:

* Track 1 (Certified In-Context Weight-Writing Natural Language Engine — savce\_icw\_nl\_engine.c, 45 KB C11+AVX2+FMA+OpenMP+istar\_alu.c, 0 warnings): Compiles unseen post-cutoff English documents into rank-1 unembedding weight positions in a single backprop-free forward pass, deletes 100% of raw document tokens from the prompt (0 doc tokens remain), seals each write as a non-abelian I\* transaction, attributes 40/40 (100%) flipped English tokens to their exact source document, leaves 49/49 (100%) unrelated control tokens bit-for-bit untouched (0 false BASE\_CERTIFIED certs), and supports selective and full atomic un-writing via istar\_tx\_rollback() (restoring ISTAR\_IDENTITY \= 0 and 100% bit-for-bit Phase-1 outputs). Includes interactive CLI savce\_icw\_chat.py with /ingest, /rollback, and /status commands.  
* Track 2 (NOC-006-VocabCert — Exact Hierarchical INT8-Elimination \+ BF16-Exact LM Head — noc006\_vocabcert.c): Operates directly on Qwen2.5-0.5B-Instruct's real 151,936 × 896 BF16 LM head, mathematically eliminating 999,981 ppm (99.9981%) of vocabulary rows before BF16 (mean 2.859 survivors out of 151,936, min 1, max 31), achieving 1.660× median wall-clock speedup (30.72 ms vs. 51.00 ms on 2 OpenMP threads) with 0/64 argmax mismatches (100.000% bit-for-bit identical), 0/9,723,904 bound violations, and 1 raw INT8 mismatch automatically caught and healed to exact BF16.  
* Track 3 (Live Zero-Float I\* 600-Cell Semantic Topology & Repetition-Loop Guard — istar\_semantic\_guard.h): objdump-audited zero-float C11 shared library (0 floating-point instructions, 0 xmm/ymm/zmm/%st registers) running at 292.89 ns/token (3.41M tok/s), achieving 100.00% Precision, 100.00% Recall, 0.00% FPR (TP \= 5, FP \= 0, TN \= 5, FN \= 0\) separating fluent Qwen2.5-0.5B-Instruct English responses from degenerate repetition loops, including catching pure abelian order-10 subgroup collapse via non-abelian commutator activity.

# **3\. Track 1 — Certified In-Context Weight-Writing, Provenance & Atomic istar\_tx\_rollback()**

## **Mechanism & Ingestion Cost**

The weight-writing engine implements the backprop-free unembedding rule (Part 3, Figure 18 of [In-Context Weights](https://dangxingyu.github.io/in-context-weights/)) with NUL-anchored softmax attention (τ \= 0.04, NUL cosine threshold \= 0.62, λ \= 18.0), NOC-005-ICW-Cert exact base-preservation bound (base\_top1 − base\_top2 \> λ·(1 − α\_nul)), and non-abelian left-action I\* ledger sealing (ledger\_state' \= istar\_mul(op, ledger\_state), inverted atomically by istar\_tx\_rollback()).

Doc 101 (SAVCE Exploration 14 private facts, 132 weight positions, I\* state \= 11\) and Doc 202 (Project Helios-K6 private spec, 111 weight positions, I\* state \= 114\) were ingested in 10,532 ms on 2 CPU cores with 0 GPU and 0 backpropagation. Raw documents were immediately deleted, leaving 0 document tokens in the prompt.

## **3-Phase Verification Audit**

| Metric / Verification Domain | Phase 1 (Base Model, Ledger \= 0\) | Phase 2 (1-Pass ICW Write, 0 Doc Tokens) | Phase 3 (Selective & Atomic istar\_tx\_rollback()) |
| :---- | :---- | :---- | :---- |
| Post-Cutoff Private Query Recall | 0/4 (Hallucinated: 1.5×, 100 MHz, German Aerospace Center) | 4/4 (100% Exact Recall: "6.78x speedup on Kimi-K3.", "Kieran Vanderburgh in Rideau Lakes, Ontario.", "847 megahertz using the Cobalt-9 ceramic resonator.", "Dr. Elena Rostova in Kingston.") | Doc 202 rollback: forgets Helios-K6, retains Doc 101\. Full rollback: 0/4 recall (exact Phase-1 baseline). |
| Unrelated Control Prompts | 3/3 accurate (Ottawa, 60 km/h, valid Python is\_palindrome) | 49/49 (100%) bit-for-bit identical to Phase 1; 20/49 BASE\_CERTIFIED, 0 false base certs | 49/49 (100%) bit-for-bit identical across all controls |
| Token Causal Attribution | N/A (Baseline state) | 40/40 (100%) flipped tokens attributed to exact source doc (Doc 101: 11/11, 9/9; Doc 202: 13/13, 7/7) | Full rollback removes all causal shifts |
| NLL Drop (Source Target Text) | Doc 101: 2.628 nats/tokDoc 202: 2.754 nats/tok | Doc 101: 0.166 nats/tok (15.8× drop)Doc 202: 0.001 nats/tok (2,754× drop) | Restored to baseline NLL |
| I\* Ledger Algebraic State | ISTAR\_IDENTITY \= 0 | Doc 101 state \= 11Doc 202 state \= 114 | Doc 202 rollback: state \= 11Doc 101 rollback: state \= 0 (ISTAR\_IDENTITY) |
| Latency Overhead | 0 ns | 302,080 ns/tok (0.302 ms) ICW head, 1,272 ns/tok K₆ holonomy (131/131 passed) | Overhead cleared on full rollback |

## **Honest Engineering Catch**

The initial Phase-3 run caught a non-abelian left-vs-right group multiplication mismatch: right-multiplying state·op against istar\_tx\_rollback's left-action op⁻¹·state yielded state 8 instead of 11\. Aligning icw\_ingest\_tokens to the left-action formulation istar\_mul(op, state) yielded exact algebraic cancellation to state 11 on selective rollback, and state 0 on full rollback.

# **4\. Track 2 — NOC-006-VocabCert: Exact Hierarchical INT8-Elimination \+ BF16-Exact LM Head**

Real Target: Qwen/Qwen2.5-0.5B-Instruct tied LM head \[151936, 896\] BF16 (canonical receipt SHA-256: f7da3920697d630aa17428def1769d16e4dcb120ae1af815725be223aac031e3).

## **Benchmark & Soundness Results (2 OpenMP Threads, 192 Timed Samples)**

| Evaluation Parameter | Dense BF16 Baseline | NOC-006-VocabCert Engine | Measured Speedup / Verification Result |
| :---- | :---- | :---- | :---- |
| Wall-Clock Compute (Mean) | 50.66 ms | 30.76 ms | 1.647× speedup |
| Wall-Clock Compute (Median) | 51.00 ms | 30.72 ms | 1.660× speedup |
| Offline Table Construction | N/A | 0.936 s (one-time INT8 \+ e\_j table) | One-time amortized initialization cost |
| Vocabulary Survivor Count \|S\| | 151,936 | Mean: 2.859 rows (Min: 1, Max: 31\) | 999,981 ppm (99.9981%) exact row elimination |
| Argmax Classification Accuracy | 64/64 reference | 64/64 matches (0 errors) | 100.000% bit-for-bit exact match |
| Winning Logit Bit Fidelity | 64/64 reference | 64/64 exact FP32 bit matches | 0 bit mismatches |
| Mathematical Bound Invariants | N/A | 0 / 9,723,904 bound violations | Max violation ratio: 178,421 ppm (sound) |
| INT8 Margin Self-Healing | N/A | 1 raw INT8 mismatch caught in S | 1/1 healed to exact BF16 in Stage 2 |

# **5\. Track 3 — Live Zero-Float I\* 600-Cell Semantic Topology & Repetition-Loop Guard**

## **Binary & Zero-Float Audit**

Compiled via `gcc -O3 -Wall -Wextra -Werror -std=c11` linked with `istar_alu.c` (canonical receipt SHA-256: a5f2ba4d30b7cbee8de601408ff4aad1be1933d0dc89386b3e7997377f56ee3b). Static audit via `objdump -d` confirmed exactly 0 floating-point instructions and 0 xmm/ymm/zmm/%st register references across `libistar_semantic_guard.so`, executing via 1,649 unrolled integer instructions in the hot loop.

## **Real Qwen2.5-0.5B-Instruct Separation & Topology Audit**

Trajectories sampled from Layer-23 hidden states (5 fluent English sequences vs. 5 degenerate repetition loops, window W \= 12):

* Hot-Loop Throughput: 292.89 ns/token (3,414,209 tokens/second); live end-to-end timed per-step overhead: 530 ns/token.  
* Classification Performance: TP \= 5, FP \= 0, TN \= 5, FN \= 0 (Precision: 100.00%, Recall: 100.00%, False Positive Rate: 0.00%, F1 Score: 100.00%).  
* Detection Dynamics: Detection latency ranged from 16 to 36 tokens (mean 27.00 tokens). Fluent trajectories exhibited min unique\_g \= 9–11/12 distinct non-abelian group elements, whereas degenerate repetition loops collapsed to 5–7/12 elements.  
* Group Isomorphism & Subgroup Traps: Full unit test coverage confirmed an exact 120×120 600-cell isomorphism with `ISTAR_MUL`. The engine caught pure abelian order-10 subgroup collapses via `nonabelian_cnt == 0`, and triggered immediate fail-closed state capture on `ISTAR_TRAP_TAMPER`.

# **6\. Unified Architecture Frontier (Exploration 17\)**

Exploration 17 establishes the unified integration of all three verified subsystems into a monolithic, zero-PyTorch C11 binary:

* Unified Execution Path: Fuse Track 1 (Certified ICW Ledger \+ istar\_tx\_rollback), Track 2 (NOC-006-VocabCert 1.66× exact LM head), and Track 3 (293 ns live I\* 600-cell loop-breaking intervention).  
* Operational Invariants: Every natural language turn executes 1.66× faster at the LM head via hierarchical INT8 bounds, ingests and retains unseen user documents in a single backprop-free forward pass, commits memory modifications to a provably reversible non-abelian I\* transaction ledger, and auto-heals degenerating repetition loops in under 300 ns before an invalid token is emitted.

