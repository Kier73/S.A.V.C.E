# **01 — PIX-001 to PIX-013 Detailed Exploration Ledger**

# **Provenance & Verification Note**

All entries for **PIX-001 through PIX-010** are grounded directly in the primary reports and source files inside [In-Formation-Space-main](https://drive.google.com/drive/folders/1lgV63VT75uMDIxgKUgceL5jPcotajPIH) (Drive mirror last updated December 11, 2026). **PIX-011 through PIX-013** are not yet present in that Drive mirror; structured sync-ready templates are reserved at the end of this ledger so they can be populated without conjecture once synced.

# **PIX-001 — Pixel Token Grounds & Controlled 8x8 Ablation**

* **Date & Sources**: December 8, 2026 — [PIXEL\_TOKEN\_GROUNDS\_V0\_01.md](https://drive.google.com/file/d/1zQ3Oo-Y79QuPhxqtRjkTsvHyGVJNIUp4/view?usp=drivesdk), [PIXEL\_TOKEN\_ABLATION\_V0\_01.md](https://drive.google.com/file/d/1aj2UdFGarN-jinDC7bfk0CseIlg6BdYn/view?usp=drivesdk).  
* **Structural Data Contracts**: Establishes 4 distinct token objects (exact sample, derived patch, relational, temporal) and enforces 3 non-collapsible identity boundaries: (1) source bytes, (2) decoded raster, and (3) rendered frame.  
* **Controlled 8x8 Ablation Results**:  
  * Representation sequence length: scalar channels (192 positions) → RGB triplets (64 positions) → exact 2x2 tiles (16 positions, a 12x sequence reduction while preserving the lossless 1,536-bit payload).  
  * Conditional channel factorization `P(R) * P(G|R) * P(B|R,G)` outperforms independent channel heads on correlated grayscale by **3.934 bits** (empirical) and **3.884 bits** (matched PyTorch 3-seed: 2.130 vs. 6.013 bits across 9,676 vs. 9,644 parameters), while tying on independent channels (-0.0002 bits).  
    \|---\|Finding\*\*: Color histograms and 2x2 tile means suffice for coarse presence detection but fail horizontal-vs.-vertical orientation discrimination.  
* **Verification**: 5/5 stdlib tests passing.

# **PIX-002 — Token Dynamics & Multifield Dynamic Grounds**

* **Date & Sources**: December 8, 2026 — [PIXEL\_TOKEN\_DYNAMICS\_V0\_02.md](https://drive.google.com/file/d/1X61RkfcDK-xDg1rS_ZmODFYfMYU6CzFy/view?usp=drivesdk), [PIXEL\_MULTIFIELD\_DYNAMIC\_GROUNDS\_V0\_01.md](https://drive.google.com/file/d/1O8RoAcT-v3-2gbuzlwFuSeZbrm6ION-A/view?usp=drivesdk), [pixel\_multifield/README.md](https://drive.google.com/file/d/17S8S3r6U4fRJ1UbFkEm7ORywsqzhZRwf/view?usp=drivesdk).  
* **Cross-Codebase Composition**: Composes [VL-64-main](https://drive.google.com/drive/folders/17SEbUroocwrHMpHBL0JR7MQ5x6-UHbAI) (`ground_for_capture`, `opaque-bytes`), [FileVisor-main](https://drive.google.com/drive/folders/1TVMGSFNMVKBEtnwfoycTpKyh1cuWunr-) (`RangeObservation` \+ receipts), [Structural-Vision-main](https://drive.google.com/drive/folders/1DQen8iJ8kUJZ0NyzjywqnR2eLl4wQKQ6) (320 units / 736 relations in dynamics run; 2,688 nested 4x4, 8x8, and 16x16 RGBA units and 9,840 typed relations across 8 frames in multifield run), GSM-004/005, and [V.I.P](https://drive.google.com/drive/folders/1bD2q392LHa5Wvwh_NBHkm5pghzFQOmip).  
* **Experimental Scale & Positive Metrics**:  
  * 1,152 full-factorial scenes (4 palettes x 4 textures x 3 silhouettes x 3 opacities x 4 motions x 2 occlusion orders, \~81 MiB) plus a 15-scene / 120-frame Chromium 144.0.7559.96 one-factor sweep (100% accuracy across all 6 sensors).  
  * Validation-qualified selector reaches **100% held-out accuracy** across all 6 Intentions (691/230/231 train/val/test split), vs. 71.0% for a greedy tree on occlusion.  
  * GSM-004 recovers exact address geometry `[(0,2),(1,7),(3,4),(5,6)]` in 1,672 B vs. 32,768 B raw (**19.6x smaller**, 0 overrides).  
* **Honest Negative Results (Preserved Verbatim)**:  
  * V.I.P `WeakFormLocalRGAtlas` fails Gate 1 (residual 1.470 \> 0.400 threshold; remains `HYPOTHESIS`; 1-step MSE 0.0983 loses to linear baseline 0.0814).  
  * `KuramotoPLAM` reaches 90.31%, losing to direct masked-phase baseline at 94.69%.  
  * Physarum fragments at 15% budget (47 components, 0/15 connected).  
  * Allen-Cahn gain (+0.013 percentage points) is negligible.  
  * Sheaf H1 ratio is 2.326 with floor `w_min = 0.001`.  
* **Non-Negotiable Counterfactual Limits (External Navigation Anchor)**:  
  * Identical still frames with opposite hidden velocity cannot be separated passively; requires action `["tick"]`.  
  * Occluded vs. absent target cannot be separated passively; requires action `["reveal"]`.  
* **Verification**: CI run \#48116736332 — 18/18 conformance \+ 11/11 integration tests passing.

# **PIX-003 — Headless Browser Multi-Channel Sensing & Action-Conditioned Sufficiency**

* **Date & Sources**: December 8, 2026 — [PIXEL\_TOKEN\_BROWSER\_V0\_03.md](https://drive.google.com/file/d/1V5suHUDdiYbkc6UQ1mNPFQNqTuyVix5e/view?usp=drivesdk), [PIXEL\_ACTION\_CONDITIONED\_SUFFICIENCY\_V0\_01.md](https://drive.google.com/file/d/19U9w_Ns64fP-5xDPaLG4fsiaKCFi6I7n/view?usp=drivesdk).  
* **4-Channel Measurement Provider**: Headless Chromium (Playwright 1.57.0, 320x240, DPR 1, sRGB) separates: (1) PNG bytes via FileVisor, (2) header-only byte Ground via VL-64 (`header_only=true`, `PNG-IHDR-not-verified-image-decode`), (3) exact canvas `getImageData` readback, and (4) Pillow-decoded compositor screenshot. This exposes real compositor-vs.-backing-store divergence: max channel diff 142, MAE 8.374954, up to 1,536 differing pixels.  
* **Transition-Congruence Refinement**: Connects to `bridges/observation-equivalence/transition_congruence.py`. Six states (`initial`, `staged-red`, `staged-blue` are visually/DOM/accessibility identical; `result-red`, `result-blue` are distinct) under `{stage_click, arrow_right}` refine from 3 present-observation classes to **6 transition-stable classes in 2 rounds**.  
* **Replay Proof**: 12/12 FileVisor journal transition events replay cleanly without re-executing external browser actions.  
* **Verification**: CI run \#48127003882 — 9/9 tests passing.

# **PIX-004 — Affordance Discovery & Crash-Safe Replay**

* **Date & Sources**: December 8, 2026 — [PIXEL\_AFFORDANCE\_REPLAY\_V0\_01.md](https://drive.google.com/file/d/1tvcQzFZAjlf8FqgePHvMVQBWZrCW68Sr/view?usp=drivesdk).  
* **Affordance Contract**: Derives `ActionCandidate` strictly from visible accessible controls using a 3-state enabled contract (unknown is never coerced to enabled; hidden controls are excluded).  
* **Freshness & Pinning**: Pins PNG \+ DOM \+ accessibility tree \+ source revision \+ Ground \+ Intention. Explicitly refuses visually identical frames when the private source revision advances (**pixel equality \!= freshness**).  
* **Crash Recovery**: Built over FileVisor `OperationLedger`, `ArtifactStore`, and `JournalWriter`/`JournalReader`. In fault injection, a child process crashes via `os._exit(73)` after commit plus an uncommitted tail; the parent truncates the uncommitted tail and publishes the committed artifact without transition re-entry.  
* **Verification**: 9/9 CI tests passing.

# **PIX-005 — Five-State Action Lifecycle & Exactly-Once Discipline**

* **Date & Sources**: December 8, 2026 — [PIXEL\_ACTION\_LIFECYCLE\_V0\_01.md](https://drive.google.com/file/d/1E9EQD6IzE40OSxEFAjKrhqawTcn8EvrX/view?usp=drivesdk).  
* **Lifecycle Separation**: Explicitly separates 5 states: (1) admission, (2) dispatch/ack, (3) effect-owner receipt (`partial` / `committed` / `refused` / `indeterminate`), (4) successor observation (must match committed source revision and original Intention), and (5) result publication/ack.  
* **Safety Guarantees**: Blocks retries on indeterminate dispatch until authoritative absence proof is obtained; prevents source revision regression; survives crash after external commit (`os._exit(73)`) without redispatch.  
* **Verification**: CI run \#48144377385 — 8/8 tests passing in 0.093 s.

# **PIX-006 — Fail-Closed Multi-Observer Join**

* **Sources**: [observer\_join/README.md](https://drive.google.com/file/d/1Qv1Qa9JEsrxEey1_OtbtUhKrwinkJuon/view?usp=drivesdk), [join\_contract.py](https://drive.google.com/file/d/1vPRG06v5IOaz5B1tTHhUihXa9EGa2Aol/view?usp=drivesdk), [join\_session.py](https://drive.google.com/file/d/1Wp2_TZDV60ht1kIYzGWDtoDABADmCcCe/view?usp=drivesdk).  
* **Join Contract**: Implements fail-closed multi-observer joins (`SourcePin`, `JoinIntention`, `ObserverReturn`, `GroundMorphism` with per-value SHA-256 witnesses, `JoinSession` over FileVisor).  
* **Invariants**: Supports `current` vs. `snapshot` freshness; refuses mixed source pins, duplicate returns, and unwitnessed cross-Ground mappings; preserves contradictions as explicit conflict witnesses (forbidding majority voting or last-writer-wins); crash-resumes partial joins by replaying retained artifacts and fetching only missing observers.  
* **External Seam Notes**: Explicitly references GCI-004/005 for signed mTLS receipts and [E-CPU-main](https://drive.google.com/drive/folders/1gvFQIxiPBb05Kso5D2L50eYpviVBrev5) for cross-host high-water authority.  
* **Verification**: 12/12 CI tests passing.

# **PIX-007 — Streaming Active Vision & Structural Memory**

* **Date & Sources**: December 8, 2026 — [PIXEL\_STREAMING\_ACTIVE\_VISION\_V0\_01.md](https://drive.google.com/file/d/1D8ilogp8rIHBCKgHzrhGN_rED-Qx78S0/view?usp=drivesdk).  
* **Memory Separation**: Decouples a bounded FIFO rolling sensory cache from shared long-term `StructuralMemory` (entities, predicates, temporal episodes, conflicts, and external references — explicitly excluding raw pixel payloads).  
* **Arithmetic Workload Bounds**:  
  * 1080p30: 62.208M tokens/s (16.075 ns/token); 4,096-entry cache holds 65.8 microseconds.  
  * 4K60: 497.664M tokens/s (2.009 ns/token); 4,096-entry cache holds 8.23 microseconds.  
  * 8K60: 1.991B tokens/s (0.502 ns/token); 4,096-entry cache holds 2.06 microseconds.  
* **Bottleneck & Comparison**: Exposes the single shared-memory writer throughput ceiling `P * 10^9 / (t * c)` and compares [Structural-Vision-main](https://drive.google.com/drive/folders/1DQen8iJ8kUJZ0NyzjywqnR2eLl4wQKQ6) `OnlineObserver` against `SummerDeltaAttention`.  
* **Verification**: 24/24 CI tests passing.

# **PIX-008 — Structural Radiance (`PXRD` v1) Streaming Protocol**

* **Date & Sources**: December 9, 2026 — [PIXEL\_STRUCTURAL\_RADIANCE\_V0\_01.md](https://drive.google.com/file/d/1xU9DFQJJoV8tOYi9zJHsXyKTlvj5mC2Q/view?usp=drivesdk), [streaming\_radiance/README.md](https://drive.google.com/file/d/1DGgpVxEoJE7CC9okvJYO2xDdWvQQqf04/view?usp=drivesdk).  
* **Wire Protocol (`PXRD` v1)**: 12-byte binary prefix \+ canonical JSON header \+ payload-SHA-256 frames multiplexing lossless `source.raw`, independent `observer.*` projections (pinned to raw global sequence, byte offset, and digest), and terminal `stream.control` manifest.  
* **Sink & Transport Architecture**: Three sink modes (`MemorySourceSink`, `FileSourceSink`, and `ReferenceOnlySourceSink` for cursor-only persistent FileVisor sources). `FileVisorRangeStream` wraps `RemoteHTTPSource` with range-first HTTP 206 discovery and `RevisionPin` revalidation. `RadianceCheckpointStore` truncates post-checkpoint speculative tails on crash.  
* **1 MiB Python Reference Benchmark (3 reps)**:

| Chunk Size | Throughput | Wire Overhead | Rep Time |
| :---- | :---- | :---- | :---- |
| 256 B | 849,175 B/s | 11.41x overhead | 349 µs |
| 1 KiB | 3.29 MB/s | 3.60x overhead | 306 µs |
| 4 KiB | 13.15 MB/s | 1.65x overhead | 299 µs |
| 16 KiB | 39.32 MB/s | 1.16x overhead | 349 µs |

*(Silicon-accelerated in SAVCE Stage 21 Combination 9 to 1,035 MB/s via SHA-NI, a 26.35x speedup over Python.)*

* **Verification**: CI run \#48200481954 — 29/29 tests passing.

# **PIX-009 — 7-Layer Adaptive Observation Architecture & C/C++ ABI**

* **Sources**: [PIXEL\_ADAPTIVE\_OBSERVATION\_V0\_01.md](https://drive.google.com/file/d/1BUrPMnT-gKpfi0zBs2rhPRvrX0PVjpAy/view?usp=drivesdk), [pixel\_observer\_lane\_v1.h](https://drive.google.com/file/d/1KtYEV3rSJ5QMmZGNXTbNqgm26miNVMay/view?usp=drivesdk).  
* **7-Layer Stack**: (1) Source/radiance (`PXRD` / FileVisor) → (2) Modality adapters → (3) `AdaptiveTokenizer` → (4) Predictive/associative advisory context (Structural-Vision \+ `SummerDeltaAttention`) → (5) Intention scheduler → (6) Observer execution (Python lanes, V.I.P `ModelHypothesisLane`, and C11/C++17 `pixel_observer_lane_v1.h` ABI with integer-ppm confidence) → (7) Admission & `StructuralMemory`.  
* **Strict Guarantees**: Exact ordered member-unit coverage; independent witnesses required for critical predicates; explicit `CONFLICT` preservation; `HYPOTHESIS`\-until-verified gating; explicit `QUEUE_FULL` and deferral reporting under burst regimes.

# **PIX-010 — Predictive Adaptive Visual Language (PIX-009 \+ PIX-003 Composition)**

* **Date & Sources**: Merged PR \#430 (December 11, 2026\) — [PIXEL\_PREDICTIVE\_ADAPTIVE\_VISUAL\_LANGUAGE\_V0\_01.md](https://drive.google.com/file/d/1WtmaQk6QCl9GoUjGz1X3wA0_pdk03GzY/view?usp=drivesdk), [pix010.py](https://drive.google.com/file/d/1RHX8I_OYpHebc-wpAgewrGOHee5zPyE4/view?usp=drivesdk).  
* **Composition**: Composes PIX-009 `AdaptiveTokenizer` with PIX-003 transition-congruence refinement on a 64-state occluded 8x8 RGB world containing 4 byte-identical initial candidates.  
* **Intention-Conditioned Partition & Dispatch Savings (Same Initial RGB Digest)**:  
  * Current view: 1 equivalence class — 64 → 8 dispatches (**87.50% reduction**).  
  * Presence (`reveal`): 2 equivalence classes — 256 → 144 dispatches (**43.75% reduction**).  
  * Trajectory (`tick`, `reveal`): 3 equivalence classes — 576 → 143 dispatches (**75.17% reduction**), while keeping unobservable absent-left and absent-right states merged.  
* **Honest Accounting Boundary**: The `AdaptiveTokenizer` still inspects all source cells; savings apply strictly to downstream observer dispatches.  
* **Verification**: CI run \#48718976020 — 6/6 tests passing.

# **PIX-011, PIX-012, PIX-013 — Reserved Slots (Pending Drive Sync)**

| Target | Drive Status & Sync Condition | Required Fields to Populate Upon Sync |
| :---- | :---- | :---- |
| **PIX-011** | Not yet present in In-Formation-Space-main (Drive mirror last updated December 11, 2026; unsynced repository attachment could not be read). | Primary report link, core external navigation / structural data contracts, quantitative metrics & negative results, CI verification run & test count, and cross-codebase references. |
| **PIX-012** | Not yet present in In-Formation-Space-main (Drive mirror last updated December 11, 2026; unsynced repository attachment could not be read). | Primary report link, core external navigation / structural data contracts, quantitative metrics & negative results, CI verification run & test count, and cross-codebase references. |
| **PIX-013** | Not yet present in In-Formation-Space-main (Drive mirror last updated December 11, 2026; unsynced repository attachment could not be read). | Primary report link, core external navigation / structural data contracts, quantitative metrics & negative results, CI verification run & test count, and cross-codebase references. |

