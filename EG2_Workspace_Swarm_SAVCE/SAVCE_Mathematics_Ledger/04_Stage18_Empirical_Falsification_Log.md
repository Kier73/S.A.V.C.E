# 04 — Stage 18 Empirical Falsification Log (Combinations 2, 3, 4 & 5\)

**Logged:** 2026-12-11  
**Certification Receipt SHA-256:** `4cc8e5f6295c0e9f3f985686bb53bff75cafd9ceddfc27c0002ff3069990733c` (`STAGE18_CERTIFIED_PASS`)

This log extends `03_Mathematical_Formulations_Log_Stage1_to_Stage17.md` with the first live silicon falsification results for **four of the five** novel mathematical combinations proposed in `02_Recent_Advancements_and_Novel_Combinations.md`.

| Combination | Mathematical Structure | Status After Stage 18 | Key Empirical Result on Sapphire Rapids Silicon |
| :---- | :---- | :---- | :---- |
| **Comb. 1** | Bruhat–Tits 5-Adic Trees × Sheaf Laplacians \+ \$p\$-Adic Character Routing | **Queued for Stage 19** | Final unbuilt combination from the Stage 17.4 ledger. |
| **Comb. 2** | Exact Max-Plus (\$\\mathbb{TP}^{d-1}\$) Tropical–Ternary Integer Attention | **EMPIRICALLY VERIFIED** (`18.1`) | Eliminated `Q16.16` shifted-exp LUT completely (`41` `vpmaxsd`, `32` `vpminsd`, `0` FP). Beat LUT-softmax by `1.36×` attention-only / `1.15×` E2E at `L=512` (`10,241 tok/s`, `203.23×` KV-cache speedup, `max_logit_diff = 0`, `9.06%` vs `8.75%` Top-5 on `2,304`\-way vocab). |
| **Comb. 3** | \$2I\$-Twisted Directed Cooperative Sheaf Holonomy (`S_i, T_i ∈ {0} ∪ 2I`) | **EMPIRICALLY VERIFIED** (`18.2`) | Unlocked Deferred Limit 4 (`N=12 -> 11 -> 13` live mTLS 1.3 WAN under `5–100 ms` jitter). Rejected `4/4` multi-bridge Chimera traps where scalar Kuramoto hit `R = 0.94` via directed sheaf (\$E=24, H^1=6\$) \+ `276×` Fiedler \$\\lambda\_2\$ collapse (`169,000 -> 611` milli). |
| **Comb. 4** | Hardware GFNI \$\\text{GF}(2^8)\$ \$\\text{RS}(32,28)\$-Coded INT8 KV-Cache | **EMPIRICALLY VERIFIED** (`18.3`) | `18` `vgf2p8mulb` ops; `2,180 MB/s` encode, `5,688 MB/s` syndrome sweep (`719 ns`/4 KiB page); `9,472/9,472` (`100%`) recovery with `0` logit drift under 1-byte SEU and 2-byte Rowhammer bursts; `74/74` pages flagged `UNRECOVERABLE_FAULT` (`0` silent corruptions) under 3-byte faults. |
| **Comb. 5** | 2-Simplex (3-Body) Kuramoto–Sakaguchi \+ Kuramoto–Daido \$R\_2\$ | **EMPIRICALLY VERIFIED** (`18.3`) | Antipodal trap: \$R\_1=9,362\$ vs \$R\_2=65,535\$ (`ANTIPODAL_CHIMERA_HOLD`). Multi-bridge hazard (\$R\_1=59,082 \> 58,982\$): rejected via \$ |

## Verified Equations Added in Stage 18

1. **Tropical–Ternary Hilbert Projective Attention (`18.1`):**  
   - Score: \$s\_{t,k} \= \-d\_H(q\_t, k\_s) \= \-\\bigl(\\max\_i (q\_{t,i} \- k\_{s,i}) \- \\min\_i (q\_{t,i} \- k\_{s,i})\\bigr)\$  
   - Aggregation in \$\\mathbb{TP}^{d-1}\$: \$o\_{t,j} \= \\max\_{s \\le t},(s\_{t,k} \+ v\_{s,j})\$ (zero `exp`, zero division, zero LUT).  
2. **Directed \$2I\$-Twisted Cooperative Sheaf Laplacian (`18.2`):**  
   - Asymmetric restriction maps \$\\mathbf{S}\_i, \\mathbf{T}\_i \\in {0} \\cup 2I\$ over \$\\mathbb{Z}\[\\phi\]/2\$ (`120` elements, `13,320` non-commuting pairs) with role masks: `STANDARD` (\$\\mathbf{S}\_i, \\mathbf{T}\_i \\in 2I\$), `LISTEN` (\$\\mathbf{S}\_i \= 0, \\mathbf{T}\_i \\in 2I\$), `BROADCAST` (\$\\mathbf{S}\_i \\in 2I, \\mathbf{T}\_i \= 0\$), `ISOLATE` (\$\\mathbf{S}\_i \= \\mathbf{T}\_i \= 0\$).  
3. **\$\\text{GF}(2^8)\$ Reed–Solomon \$\\text{RS}(32,28)\$ KV-Cache Coding (`18.3`):**  
   - Field \$\\text{GF}(2)\[x\]/(x^8+x^4+x^3+x+1)\$ (`0x11B`), generator \$\\alpha \= 0\\text{x}03\$, matching Intel GFNI `vgf2p8mulb` bit-for-bit; corrects \$t=2\$ arbitrary byte errors per 32-byte block (`14.3%` parity).  
4. **2-Simplex Kuramoto–Sakaguchi \+ Kuramoto–Daido \$R\_2\$ (`18.3`):**  
   - Coupling: pairwise \$K\_1 \= 24,576\$ \+ unfrustrated-gated 3-body \$K\_2 \= 7,373\$ (\$\\sin(\\theta\_k \+ \\theta\_l \- 2\\theta\_j \- \\alpha)\$) in Q16.16; second-harmonic order parameter \$R\_2 \= \\left\|\\frac{1}{N}\\sum\_{j=1}^N e^{2i\\theta\_j}\\right\|\$ in Q16.16.