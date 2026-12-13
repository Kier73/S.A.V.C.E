# Stage 15.3 — Asymmetric Chimera Sub-Cliques & Multi-Bridge Sheaf Cohomology (`v15`)

## 1\. Overview & Build Compliance

Stage 15.3 extends the integer cellular sheaf and spectral Fiedler detector on \$K\_7\$ to cleanly separate **six epistemic regimes**—resolving the critical mathematical boundary between **2-rogue internally discordant Byzantine corruption** (\$K\_5\$ isolation & commit) and **asymmetric minority-clique chimeras** (\$K\_3\$ vs \$K\_5\$ sharing bridge `2`, and multi-bridge \$K\_4\$ vs \$K\_5\$ sharing bridges `{2, 3}`).

> **Environment Note:** `/tmp/stage14_autonomous_loop/stage14_3_nonstationary_sheaf_resonance/` was not present in this fresh container filesystem, so the strictly 0-based `seq` 64-byte `wal_frame64_t` ABI (`src/wal64_abi.h`) and drop-in `bin/dual_auditor_v3` were built alongside `bin/ecpu_rcpu_asymmetric_chimera_v15` in pure C11 and verified for 3-way `head_sha256` parity.

### Binary & Hardware Verification Summary

| Verification Check | `bin/ecpu_rcpu_asymmetric_chimera_v15` | `bin/dual_auditor_v3` |
| :---- | :---- | :---- |
| Compiler Flags | `gcc -std=c11 -O3 -march=native -Wall -Werror` | `gcc -std=c11 -O3 -march=native -Wall -Werror` |
| Floating-Point Ops (`objdump -d`) | **0** | **0** |
| `libm` Dynamic Dependency (`ldd`) | **0** (`libc.so.6` only) | **0** (`libc.so.6` only) |
| Live Hardware Instructions | `vgf2p8mulb` (3), `rdtscp` (6), `clflushopt` (1) | Pure integer SHA-256 |
| WAL64 ABI Frame Size & Base | `64` bytes, strictly 0-based `seq` (`0..15`) | `16` frames audited, **`0` mismatches** |
| CWD-Independence (`/tmp`) | Verified (`--wal` \+ `--json`) | Verified (`--wal`) |
| `stage15_3_report.json` Float Check | `contains_float == False` | `overall_status == "PASS"` |

---

## 2\. Mathematical Formulation: Asymmetric & Multi-Bridge Sheaf Cohomology on \$K\_7\$

Let \$G \= K\_7\$ have vertex set \$V \= {0,1,2,3,4,5,6}\$, edge set \$E\$ (\$\|E\| \= 21\$), and 2-simplex (triangle) set \$T\$ (\$\|T\| \= 35\$). Each edge \$e=(i,j)\$ carries an integer coboundary energy \$E\_{ij} \\in \\mathbb{Z}*{\\ge 0}\$ and a consistency indicator \$w*{ij} \= \\mathbf{1}\[E\_{ij} \= 0\]\$ (signed transport \$\\sigma\_{ij} \= 2w\_{ij} \- 1 \\in {+1, \-1}\$), defining the consistency subgraph \$G\_c \= (V, E\_c)\$.

### Theorem (Exact Integer Fiedler Signature of Universal-Bridge Chimera Seams)

Let \$G\_c \= C\_\\alpha \\cup\_B C\_\\beta\$ be the union of two internally consistent maximal cliques \$C\_\\alpha, C\_\\beta\$ (\$E\_{\\text{int}}(C\_\\alpha) \= E\_{\\text{int}}(C\_\\beta) \= 0\$) covering \$V\$ with shared bridge set \$B \= C\_\\alpha \\cap C\_\\beta\$ (\$\|B\| \\ge 1\$) and disjoint non-bridge lobes \$A' \= C\_\\alpha \\setminus B\$, \$B' \= C\_\\beta \\setminus B\$. Then \$G\_c\$ is the graph join \$K\_{\|B\|} \+ (K\_{\|A'\|} \\sqcup K\_{\|B'\|})\$, and the combinatorial graph Laplacian \$L(G\_c) \= D \- A\$ has:

1. **Exact Integer Fiedler Eigenvalue:** \$\$\\lambda\_2\\big(L(G\_c)\\big) \= \|B\|\$\$  
   - Single-bridge asymmetric chimera (\$K\_3 \\cup\_{{2}} K\_5\$, \$\|B\|=1\$): \$\\lambda\_2 \= 1\$ (`65536` in Q16).  
   - Dual-bridge seam (\$K\_4 \\cup\_{{2,3}} K\_5\$, \$\|B\|=2\$): \$\\lambda\_2 \= 2\$ (`131072` in Q16).  
2. **Exact Nodal-Zero Bridge & Unbalanced Lobe Eigenvector:** \$\$v\_2(u) \= \\begin{cases} \+\|B'\| & u \\in A' \\ 0 & u \\in B \\ \-\|A'\| & u \\in B' \\end{cases}\$\$  
   - **Asymmetric \$K\_3\$ vs \$K\_5\$ (\$\|A'\|=2, \|B'\|=4, B={2}\$):** \$v\_2 \\propto (+2,+2,0,-1,-1,-1,-1)^T\$, exact \$2:1\$ lobe amplitude ratio, exact nodal zero at vertex `2` (`bridge_mask = 0x04`).  
   - **Multi-Bridge \$K\_4\$ vs \$K\_5\$ (\$\|A'\|=2, \|B'\|=3, B={2,3}\$):** \$v\_2 \\propto (+3,+3,0,0,-2,-2,-2)^T\$, exact \$3:2\$ lobe amplitude ratio, exact nodal zeros at BOTH vertices `2` and `3` (`bridge_mask = 0x0c`).  
3. **Triangle Frustration (\$H^1\$ Holonomy Count):** Every frustrated triangle \$(\\sigma\_{ij}\\sigma\_{jk}\\sigma\_{ki} \= \-1)\$ passes through a bridge vertex \$b \\in B\$ and spans a frustrated cross-seam edge \$(a, c) \\in A' \\times B'\$: \$\$\|\\mathcal{T}\_{\\text{frust}}\| \= \|A'\| \\cdot \|B\| \\cdot \|B'\|\$\$  
   - Single-bridge \$K\_3\$ vs \$K\_5\$: \$2 \\times 1 \\times 4 \= 8 / 35\$ frustrated triangles.  
   - Multi-bridge \$K\_4\$ vs \$K\_5\$: \$2 \\times 2 \\times 3 \= 12 / 35\$ frustrated triangles.  
4. **Separation from 2-Rogue Internally Discordant Byzantine Corruption:** When two rogues \${5, 6}\$ disagree with honest \$K\_5 \= {0,1,2,3,4}\$ *and* with each other (\$w\_{5,6} \= 0\$, \$E\_{5,6} \> 0\$), \$G\_c\$ is disconnected (\$\\lambda\_2 \= 0\$), has only **one** maximal clique of size \$\\ge 3\$ (\$K\_5\$, `quorum_mask = 0x1f`), and `bridge_mask = 0x00`. Even though \$K\_5\$ has 5 nodes in both Regime 2b and Regime 4, the presence of a second zero-energy maximal clique \$C\_\\alpha \= K\_3\$ sharing coherent bridge `2` cleanly separates Regime 4 (`ASYMMETRIC_CHIMERA_HOLD`) from Regime 2b (`COMMIT_WAL64` after isolating `rogue_mask = 0x60`).

In `ecpu_rcpu_asymmetric_chimera_v15.c`, \$\\lambda\_2\$ and \$v\_2\$ are computed in **pure integer arithmetic** via shifted power iteration on \$M \= 7I \- L(G\_c)\$ orthogonal to \$\\mathbf{1}\$ with 128-bit integer Rayleigh quotients (`__int128`), achieving exact Q16 convergence with zero floating-point instructions.

---

## 3\. Six-Regime Separation Results (Live Execution)

| Stage | Epistemic Regime | Action | Quorum / Rogue / Bridge | Edges (\$E\_c\$) | Frustrated Tris | \$\\lambda\_2\$ (Q16) | Integer Fiedler Vector \$v\_2\$ (Q16) | Kuramoto \$R\$ (Q16) / Ticks | Commits |
| :---- | :---- | :---- | :---- | ----: | ----: | ----: | :---- | ----: | ----: |
| 1 | Grounded Consensus (\$K\_7\$) | `COMMIT_WAL64` | `0x7f` / `0x00` / `0x00` | 21/21 | 0/35 | `458752` (\$7.0\$) | `[65536, 39322, -13107, -19661, -22282, -23593, -26214]` | `65422` / 3 (`PASS`) | 4 |
| 2a | 1-Rogue Byzantine (\$K\_6\$) | `COMMIT_WAL64` | `0x3f` / `0x40` / `0x00` | 15/21 | 0/35 | `0` (\$0.0\$) | `[10922, 10922, 10922, 10922, 10922, 10922, -65536]` | `65365` / 3 (`PASS`) | 4 |
| 2b | 2-Rogue Discordant (\$K\_5\$) | `COMMIT_WAL64` | `0x1f` / `0x60` / `0x00` | 10/21 | 5/35 | `0` (\$0.0\$) | `[13107, 13107, 13107, 13107, 13107, -32768, -32768]` | `65022` / 2 (`PASS`) | 4 |
| 3 | Global Uniform Paradox | `EPISTEMIC_ABSTAIN` | `0x00` / `0x00` / `0x00` | 0/21 | 35/35 | `0` (\$0.0\$) | `[65536, -10922, -10922, -10922, -10922, -10922, -10922]` | `2` / 40 (`FAIL`) | **0** |
| 4 | Asymmetric Chimera (\$K\_3\$ vs \$K\_5\$) | `ASYMMETRIC_CHIMERA_HOLD` | `0x00` / `0x00` / **`0x04`** | 13/21 | 8/35 | **`65536`** (\$1.0\$) | `[65536, 65535, 0, -32768, -32768, -32768, -32768]` | `29716` / 40 (`FAIL`) | **0** |
| 5 | Multi-Bridge Seam (\$K\_4\$ vs \$K\_5\$) | `MULTI_BRIDGE_CHIMERA_HOLD` | `0x00` / `0x00` / **`0x0c`** | 15/21 | 12/35 | **`131072`** (\$2.0\$) | `[65536, 65535, 0, 0, -43690, -43690, -43690]` | `55742` / 40 (`FAIL`) | **0** |
| 6 | Disambiguation & Collapse (\$K\_7\$) | `COMMIT_WAL64` | `0x7f` / `0x00` / `0x00` | 21/21 | 0/35 | `458752` (\$7.0\$) | `[65536, 39322, -13107, -19661, -22282, -23593, -26214]` | `65383` / 6 (`PASS`) | 4 |

- **Zero False Commits:** `0` WAL frames committed across Regimes 3, 4, and 5\.  
- **Targeted `CURIOSITY_QUERY` Emissions:**  
  - Regime 4 emitted a single-bridge query on bridge `2` (`0x04`) targeting all `8` cross-seam edges \${0,1} \\times {3,4,5,6}\$.  
  - Regime 5 emitted a dual-bridge query on bridges `{2, 3}` (`0x0c`) targeting all `6` cross-seam edges \${0,1} \\times {4,5,6}\$.  
- **Disambiguation Collapse:** Starting from polarized post-chimera phases, Regime 6 resolved the seam to \$K\_7\$ and collapsed the pure-integer Q0.16 Kuramoto bank to \$R \= 65383/65536 \\ge 65000/65536\$ (`RESONANCE_GATE_PASS`) in `6` ticks.

---

## 4\. Live Hardware Probes (`GFNI` RS(30,20) \+ `rdtscp` / `clflushopt`)

Across all 7 executed stages, the engine ran live hardware probes:

- **GFNI Reed-Solomon RS(30, 20\)** over \$\\mathrm{GF}(2^8) / (x^8 \+ x^4 \+ x^3 \+ x \+ 1)\$ (`0x11b`, primitive element \$g \= \\text{0x03}\$) via `_mm_gf2p8mul_epi8` (`vgf2p8mulb`):  
  - Encode latency: `336`–`430` TSC cycles (`rdtscp`).  
  - Parallel 10-root syndrome evaluation latency: `190`–`244` TSC cycles.  
  - Clean codeword non-zero syndromes: **`0 / 10`** across all 7 stages.  
  - 2-byte error-injection syndrome detection: **`9 / 10`** non-zero syndromes across all 7 stages.  
- **`clflushopt` \+ `sfence` WAL64 Persistence:** `48`–`49` average TSC cycles per 64-byte frame flush on committed stages.

---

## 5\. Three-Way `head_sha256` Parity & `dual_auditor_v3` Audit

Executed from `CWD=/tmp` to prove full CWD-independence:

- **WAL Path:** `/tmp/stage15_ultrametric_quorum/stage15_3_asymmetric_chimera_sheaf/stage15_3.wal` (`1024` bytes \= `16` \$\\times\$ `64`\-byte frames, `seq = 0..15`)  
- **Engine (`ecpu_rcpu_asymmetric_chimera_v15`):** `1abc2433f336a64f6ed1191be365e230c1b4cc0131d9c0fd7f3fab827fcbbd91`  
- **C Auditor (`dual_auditor_v3 --wal ...`):** `1abc2433f336a64f6ed1191be365e230c1b4cc0131d9c0fd7f3fab827fcbbd91` (`mismatches = 0`, exit code `0`)  
- **Python Independent Replay (`hashlib.sha256`):** `1abc2433f336a64f6ed1191be365e230c1b4cc0131d9c0fd7f3fab827fcbbd91` (`mismatches = 0`)  
- **Three-Way Parity:** **`TRUE`** (`overall_status = "PASS"`, `contains_float = False`).