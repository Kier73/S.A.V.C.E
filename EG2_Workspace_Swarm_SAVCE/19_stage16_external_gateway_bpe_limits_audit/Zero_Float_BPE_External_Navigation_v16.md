# Stage 16.4 — Zero-Float Byte-Level BPE External Tokenizer & 5-adic `VPOPCNTQ` Document Navigator

## 1\. Objective & Binary Verification

Track 4 eliminates fixed toy vocabularies in SAVCE by introducing a pure-integer, zero-float **Byte-Level BPE Tokenizer (`vocab_size = 2,304`)** coupled with a **5-adic Ultrametric Concept Tree \+ 512-bit `VPOPCNTQ` Proof-of-Retrieval Navigator** in `bin/eg2_ext_nav_tokenizer_v16`.

- **Compiler**: `gcc -std=c11 -O3 -march=sapphirerapids -mno-avx512fp16 -Wall -Werror`  
- **Zero-Float Audit (`objdump -d`)**: `0` floating-point instructions (`0` scalar/vector FP ops, `0` x87 ops, `0` FP moves)  
- **Dynamic Linkage (`readelf -d`)**: `libc.so.6` only (`0` `libm`)  
- **Hardware ISA Emitted**: `18` AVX-512 `vpopcntq` instructions and `56` Intel SHA-NI (`sha256rnds2`, `sha256msg1`, `sha256msg2`) instructions  
- **JSON Report Integrity**: `stage16_4_report.json` strictly satisfies `contains_float == False` (all ratios and throughputs stored as scaled integers)

## 2\. External Corpus & Lossless Byte-Level BPE Stress Test

We fetched 10 live external public documents via Python (`User-Agent: Mozilla/5.0 (compatible; Google-Agent; +https://developers.google.com/crawling/docs/crawlers-fetchers/google-agent)`), covering IETF RFCs (`RFC 8259` JSON, `RFC 3629` UTF-8, `RFC 4648` Base64, `RFC 6234` SHA-256), `RFC 9110` HTTP Semantics HTML, live IETF Datatracker JSON API, and Wikipedia REST API JSON summaries (BPE, p-adic numbers, AVX-512, Ultrametric spaces), and combined them with a Unicode math/JSON/hex-digest stress payload, a raw 0x00–0xFF binary stress file, and the local SAVCE C11 SIMD source (`src/eg2_ext_nav_tokenizer_v16.c`):

- **Total Corpus**: `13` documents, `368,780` bytes (`360 KiB`, exceeding the `200 KiB` floor)  
- **BPE Vocabulary**: `256` base bytes \+ `2,048` deterministic integer-frequency merges \= `2,304` tokens (trained in `332 ms` using incremental doubly-linked occurrence lists with deterministic `(freq DESC, pair_key ASC)` tie-breaking)  
- **Compression Ratio**: `368,780` bytes \$\\rightarrow\$ `102,642` tokens (`bytes_per_token_x1000 = 3592`, i.e., `3.592` bytes/token)  
- **Lossless Round-Trip**: `0` OOV tokens, `0` byte mismatches across all 13 documents including multi-byte Unicode math symbols and raw 0x00–0xFF binary bytes (`decode(encode(x)) == x`)  
- **Throughput (`AVX512_VPOPCNTQ_SHANI`)**:  
  - Encode: `5.244 MiB/s` (`1,530,510 tok/s`)  
  - Decode: `379.822 MiB/s` (`110,850,597 tok/s`)  
- **3-Mode Bit-Exact Parity (`SCALAR_REF`, `AVX2_SIMD`, `AVX512_VPOPCNTQ_SHANI`)**:  
  - Token IDs: **bit-exact identical** (`true`)  
  - Token stream SHA-256: **bit-exact identical** (`cb210f40d5ff23d4687702a0a1c87e601bfc498a51688182d05e6233bbcc179b`)  
  - Decoded byte stream SHA-256: **bit-exact identical** (`faa80f4ec018d61c11ff36ecd874b340789b6e154d5eadb566270874b8a382a7`)  
  - 5-adic Index Merkle Root SHA-256: **bit-exact identical** (`00bd1d6a4ffb683bb55a5c3107c68447608630ae2c38b0cfb9b14f11c1e2872b`)

## 3\. Live 5-adic Ultrametric \+ `VPOPCNTQ` Document Navigation

All 13 tokenized documents were chunked into `1,597` overlapping `128`\-token windows (`stride = 64`), fingerprinted into 512-bit sparse DF-filtered token \+ bigram signatures (64-byte aligned contiguous leaf arrays), and indexed into a 3-level 5-adic ultrametric concept tree (`5^3 = 125` leaves) with admissible `union_sig` branch-and-bound pruning and per-chunk SHA-NI Proof-of-Retrieval digests.

- **16 Real Technical Navigation Queries** (loaded from `corpus/nav_queries.tsv` to prevent source leakage):  
  - **Top-1 Retrieval Precision**: `12 / 16` (`7,500 bps` / `75.00%`)  
  - **Top-3 Retrieval Precision**: `14 / 16` (`8,750 bps` / `87.50%`)  
  - **SHA-NI Proof-of-Retrieval Verification**: `16 / 16` (`100%` cryptographically verified)  
- **Median Lookup Latency (1,597 chunks \+ SHA-256 proof check)**:  
  - `SCALAR_REF`: `8,036 ns` (`8.0 us`)  
  - `AVX2_SIMD`: `9,503 ns` (`9.5 us`)  
  - `AVX512_VPOPCNTQ_SHANI`: `25,842 ns` (`25.8 us`, reflecting single-vector `_mm512_reduce_add_epi64` horizontal reduction overhead in virtualized Sapphire Rapids execution; all three modes return bit-exact identical rankings and digests)

## 4\. Verified Artifact SHA-256 Hashes

| Artifact | SHA-256 |
| :---- | :---- |
| `bin/eg2_ext_nav_tokenizer_v16` | `90f0ef8a84f195450c04506a1a9eb48d17298ef72059ef816947a9f053d0356b` |
| `src/eg2_ext_nav_tokenizer_v16.c` | `1f8624baaf227d56f42d504a14d169692bd60a7d49374a66da6b8101ce68ddc0` |
| `stage16_4_report.json` | `ff8f46c251d19fc34700f9a9f23ff4d4fc82ec8df940ea9ea8929803736357aa` |
| BPE Merge Table (2,048 merges) | `53e5054aaf54bf8b439e26ede2a25b3c630efc5837832673857e12fa61a4e314` |
| Token Stream (102,642 tokens) | `cb210f40d5ff23d4687702a0a1c87e601bfc498a51688182d05e6233bbcc179b` |
| Decoded Byte Stream (368,780 B) | `faa80f4ec018d61c11ff36ecd874b340789b6e154d5eadb566270874b8a382a7` |
| 5-adic Index Merkle Root (1,597 chunks) | `00bd1d6a4ffb683bb55a5c3107c68447608630ae2c38b0cfb9b14f11c1e2872b` |

