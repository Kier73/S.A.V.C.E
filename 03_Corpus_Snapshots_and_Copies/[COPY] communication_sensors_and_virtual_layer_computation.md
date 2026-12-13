# Communication, Sensors and Virtual Layer Computation

---

## §0. Cross-Document Signature and Communication-Sensor Type Universe

Inherits $\mathcal{E}$ (Epistemic Lattice), $T_{\text{total}}(\rho)$ (Inclusive Cost Functional), $G = (L, \Sigma, \Delta, I, O, C, E, \nu)$, and $\mathbf{Ax\ 0.1}$ (Equivalence $\not\implies$ Authority) from `Virtual_Layer_Formal_Conjectures.md`.

**Def 0.1 (Logical Observer-Host $H$).**  
A logical host is an identifiable operational observer locus:
$$H := (I, C, S, T, K, L)$$
with stable logical identity $I$, communication interfaces/adjacency $C$, operational state $S$ (possibly $S = \emptyset$), observation/transition relation $T$, permitted capability set $K$, and continuity/recovery lineage $L$. Its observational contract is:
$$\mathsf{O}_H: (X, S_H) \longrightarrow (Y, S'_H, X', E)$$
mapping input $X$ and host state $S_H$ to bounded observation $Y$, post-state $S'_H$, interacted information $X'$, and receipt $E$. Passive reads satisfy $(S'_H, X') = (S_H, X)$; active observations mutate $S_H$, $X$, or both.

**Def 0.2 (Identity–Placement–Failure–Authority Decoupling).**  
Let $\pi_t(H)$ denote the physical/virtual placement realizing $H$ at coordinate $t$. Then:
$$\pi_{t_1}(H) \neq \pi_{t_2}(H) \not\implies I(H_{t_1}) \neq I(H_{t_2}),\qquad \mathsf{Reachable}(H) \not\implies \mathsf{Auth}_{\text{rcv}}(H).$$
Logical host identity, placement node, correlated failure domain, consumed resource vector, and receiver authority form five mutually non-interchangeable coordinates.

**Def 0.3 (Seven-Domain Typed Temporal Latency Vector $\Lambda(p)$).**  
For path $p$ from source frame $\tau_s$ to receiver frame $\tau_r$, latency is a partial typed vector—never a collapsed scalar across incomparable clocks:
$$\Lambda(p) := \Big(\Delta_{\text{mono}}^{(a, s)},\ \Delta_{\text{wall}}^{(a)},\ \preceq_{\text{causal}},\ \Delta_{\text{sched}}^{(q)},\ \Delta_{\text{event}}^{(a)},\ \Delta_{\text{chem}}^{(a)},\ \phi_{\text{chronon}}^{\text{start, end}}\Big)$$
where $\Delta_{\text{mono}}^{(a, s)}$ is defined iff actor $a$ and monotonic segment $s$ match; $\Delta_{\text{wall}}^{(a)}$ is non-causal; $\preceq_{\text{causal}} \in \{<, >, =, \parallel\}$ is vector-clock order; and missing entries are $\bot \neq 0$.

---

## §1. Information-Theoretic Foundations of In-Transit Substrates

**Def 1.1 (Substrate-Inverted Computation Correspondence).**  
$$\text{State} \equiv \text{Signals in Transit},\qquad \text{Memory} \equiv \text{Propagation Delay / Buffers},\qquad \text{Execution} \equiv \text{State Transition on Arrival}.$$

**Def 1.2 (Physical Bandwidth-Delay Memory & Channel Survival).**  
For channel bandwidth $B$ ($\text{bit}\cdot\text{s}^{-1}$), path length $d$ ($\text{m}$), and phase velocity $v_p = c / n$:
$$C_{\text{phys}} := B \cdot \tau = B \cdot \frac{d}{v_p}.$$
*(Scale instantiation: fused silica $n \approx 1.468$, $v_p \approx 2.04 \times 10^8\ \text{m}\cdot\text{s}^{-1}$, $d = 6500\ \text{km}$, $\tau \approx 31.8\ \text{ms}$, $B = 100\ \text{Gbps} \implies C_{\text{fiber}} \approx 397.5\ \text{MB}$; 40-channel DWDM $\implies C_{\text{DWDM}} \approx 15.9\ \text{GB}$.)*  
Under Shannon-Hartley throughput $R = W \log_2(1 + P / (N_0 W))$ and per-cycle erasure probability $p_e$, a recirculating delay line of $M$ packets with period $\tau = \mathrm{RTT}$ satisfies:
$$\mathcal{P}_{\text{surv}}(k) = (1 - p_e)^k,\qquad t_{1/2} = \frac{\tau \ln 2}{M \cdot p_e},$$
requiring active regeneration (Cauchy Reed-Solomon $k$-of-$n$ or RNS striping across coprime $\tau_1, \dots, \tau_m$) at refresh interval $T_{\text{refresh}} < 1 / p_e$.

**Thm 1.1 (Anantharam–Verdú Queue Timing Capacity).**  
For a single-server queue with Poisson arrival rate $\lambda$ and exponential service rate $\mu > \lambda$, the payload-independent inter-arrival timing capacity is:
$$C_{\text{timing}}(\lambda, \mu) = \lambda \log_2\!\left(\frac{\mu}{\lambda}\right),\qquad \max_{\lambda} C_{\text{timing}} = \frac{\mu}{e \ln 2} \approx 0.5307\,\mu \quad [\text{bits/s}] \quad \text{at } \lambda = \frac{\mu}{e}.$$

**Def 1.3 (Ambient Protocol & Physical Substrate Operators).**  
1. **DNS Decaying Capacitor:** $\mathrm{TTL}_{\text{rem}}(t) := \max(0, \mathrm{TTL}_0 - (t - t_{\text{ins}}))$, with non-mutating presence read (`RD=0`) and RFC 2308 `NXDOMAIN` dual-polarity negative latch.
2. **RF Channel State & Passive Backscatter:** $Y(f) = H(f) X(f) + N(f)$ ($H(f) \in \mathbb{C}^{N_{\text{tx}} \times N_{\text{rx}}}$); battery-less impedance modulation $\Gamma = (Z_L - Z_0)/(Z_L + Z_0)$ realizes passive RF-wave logic.
3. **BGP Flap Dampening Hysteresis:** $\frac{dP}{dt} = -\lambda P + \sum_k \Delta P \cdot \delta(t - t_k)$ with thresholds $(P_{\text{reuse}}, P_{\text{suppress}})$ acting as an analog Schmitt trigger.
4. **TCP Sliding-Window Ring & AIMD:** Sequence space $\mathbb{Z}_{2^{32}}$, $W_{\text{eff}} = \min(W_{\text{cong}}, W_{\text{adv}})$, in-flight bytes $\mathrm{SND.NXT} - \mathrm{SND.UNA}$, additive increase $W \leftarrow W + W^{-1}$ / multiplicative drop $W \leftarrow \beta W$.

**Conj C1 (RNS Multi-Path Delay-Line Persistence Threshold).**  
Consider $m$ independent network delay loops with pairwise-coprime round-trip times $\tau_1, \dots, \tau_m$, per-hop erasure probabilities $p_1, \dots, p_m$, and $k$-of-$m$ redundant RNS moduli $(m_1, \dots, m_m)$ encoding state $x \in [0, \prod_{i=1}^k m_i)$. Let $T_{\text{reg}}$ be the regeneration latency. Persistent zero-RAM state retention over horizon $H \to \infty$ with failure probability $\le \delta$ is achievable iff the expected number of surviving channels per cycle satisfies $\sum_{i=1}^m (1 - p_i) > k + \sqrt{2 m \ln(H / (\delta \min_i \tau_i))}$ and inclusive regeneration work $T_{\text{total}}(\text{CRT-regen})$ remains bounded by $O(\sum_i B_i \tau_i)$ bandwidth-delay capacity.  
**Fals C1:** Exhibition of a correlated-loss network regime satisfying the independent-loss survival bound where RNS multi-path delay-line state suffers $O(1)$-horizon collapse without local RAM retention.

---

## §2. Network State-Space and Latent Path Capacity

**Def 2.1 (Composed Network State-Space & Latent Realizable Capacity — `CAPACITY-001`).**  
For network graph $G_{\text{net}} = (V, E)$ with local locus states $S_v$ and channel/queue states $Q_e$:
$$S_{\text{network}} := \left(\prod_{v \in V} S_v\right) \times \left(\prod_{e \in E} Q_e\right).$$
For an information-bearing structure $S$ with pre-existing transition relation $R_S$, language $\mathcal{L}$, and admissible encoder/decoder interface family $(\mathcal{E}_{\text{enc}}, \mathcal{O}_{\text{dec}})$, define **Latent Realizable Capacity**:
$$\operatorname{Cap}_{\mathcal{L}}(S) := \big\{(G, T) : \exists (\alpha, \beta) \in \mathcal{E}_{\text{enc}} \times \mathcal{O}_{\text{dec}},\ \forall x \in \mathrm{Dom}(G),\ \beta(R_S(\alpha(x))) = T(x)\big\}.$$

**Ax 2.1 (Capacity–Recognition–Admission Precedence).**  
$$(G, T) \in \operatorname{Cap}_{\mathcal{L}}(S) \quad\text{precedes}\quad \mathsf{Recognized}(G, T) \quad\text{precedes}\quad \mathsf{Admitted}_{\text{rcv}}(G, T),$$
with strict non-implication in the reverse direction for discovery and non-implication in the forward direction for authority.

**Prop 2.1 (Opaque-Path Affine Equivalence & Symbolic Orbit Jump — `CAPACITY-001`).**  
Let opaque paths $P_1: x \mapsto 7(3x+5)+11 \pmod{101}$ and $P_2: x \mapsto 21x + 46 \pmod{101}$ be E-CPU-unaware. Exhaustive finite-domain verification over $\mathbb{Z}_{101}$ certifies identical Ground digest $h(G_{P_1}) = h(G_{P_2})$ with distinct path-evidence digests $h(E_{P_1}) \neq h(E_{P_2})$, rejecting any single-point adversarial deviation (e.g., at $x = 88$). Certified `lcg_navigate` evaluates:
$$T^t(x_0) = a^t x_0 + b \sum_{k=0}^{t-1} a^k \pmod m$$
at $t = 10^{30} + 11$ in $O(\log t)$ without emitting $10^{30}$ frames.

**Obs C2.1 (Trivial-Decoder Attribution Exclusion).**  
If $\beta$ is unrestricted, any identity wire $R_S = \mathrm{id}$ vacuously satisfies $\beta(R_S(\alpha(x))) = T(x)$ by computing $T$ inside $\beta$. Valid attribution to $S$ requires strict resource separation: $C_{\text{work}}(\alpha) + C_{\text{work}}(\beta) \ll C_{\text{work}}(T)$ under the target complexity model.

**Conj C2 (Bounded-Decoder Latent Capacity Separation).**  
Restrict $(\alpha, \beta)$ to constant-depth ($\mathsf{AC}^0$) or $O(1)$-gate streaming encoders/decoders. There exist pre-existing heterogeneous Internet protocol compositions $R_S = R_{e_k} \circ \dots \circ R_{e_1}$ (combining routing, queue filtering, conditional caching, and packet-header transitions) for which $\operatorname{Cap}_{\mathcal{L}}(S)$ strictly exceeds the union of single-locus capacities $\bigcup_{j=1}^k \operatorname{Cap}_{\mathcal{L}}(R_{e_j})$ while maintaining $C_{\text{work}}(\alpha) + C_{\text{work}}(\beta) = o(C_{\text{work}}(T))$.  
**Fals C2:** Proof that under $\mathsf{AC}^0$/$O(1)$ codecs, all non-programmable Internet protocol compositions collapse to bounded-counter automata with zero super-additive capacity gain.

---

## §3. Native Protocol Grounds, Kernel Fabrics, and Capture-Time Attestation

**Def 3.1 (In-Network IPv4 Forwarding Ground — `PATH-GROUND-004`).**  
For unfragmented IPv4 UDP datagrams with sender TTL $u$ and $h$ L3 forwarding hops (RFC 1812 §5.3.1):
$$T(u) = u - 1,\qquad T^h(u) = u - h,\qquad \mathrm{Dom}(T^h) = \{(u, h) \in \mathbb{Z}^2 : 0 \le h < u \le 255\}$$
(strictly non-modular; $h \ge u \implies \mathsf{DROP}/\mathsf{REFUSE}$).
- **Inverse Topology Rebinding:** $u = \mathrm{TTL}_{\text{desired}} + h$.
- **Stage Typing (`ObserverPathStage`):**
  - Direct: $\mathsf{carrier} \to \mathsf{observe}(\text{rcv})$.
  - L2 Bridge (negative control, $\Delta\mathrm{TTL} = 0$): $\mathsf{carrier} \to \mathsf{observe}(\text{bridge}) \to \mathsf{carrier} \to \mathsf{observe}(\text{rcv})$.
  - $k$-Router L3 ($k \in \{1, 2\}$, $\Delta\mathrm{TTL} = -1/\text{hop}$): $\mathsf{carrier} \to \mathsf{transform}(r_1) \to \dots \to \mathsf{transform}(r_k) \to \mathsf{carrier} \to \mathsf{observe}(\text{rcv})$.

**Prop 3.1 (Intention-Relative Equivalence $\subsetneq$ Continuation Congruence).**  
For desired receiver observation $\mathrm{TTL}_{\text{obs}} = 31$, $(h=1, u=32) \sim_{I_{31}} (h=2, u=33)$. However, under continuation intention $I_{254}$, $(h=1) \mapsto u = 255 \in \mathrm{Dom}$ whereas $(h=2) \mapsto u = 256 \notin \mathrm{Dom}$, strictly separating their transition congruence classes.

**Def 3.2 (Capture-Time Chained Attestation — `PATH-GROUND-006`).**  
Given receiver-preissued 128-bit challenge $c$ and capture plan digest $d_{\text{plan}}$, each raw frame $F_i$ arriving at `AF_PACKET.recvfrom` is signed at acquisition time under P-256 leaf key $\mathrm{sk}_j$:
$$\sigma_i := \mathrm{Sign}_{\mathrm{sk}_j}\Big(\mathsf{schema} \,\|\, d_{\text{plan}} \,\|\, i \,\|\, \mathsf{iface} \,\|\, \mathsf{dir} \,\|\, H_{256}(F_i) \,\|\, t_{\text{mono}, i} \,\|\, H_{256}(\sigma_{i-1})\Big),$$
sealed by final session signature over $(n, \sigma_n, H_{256}(\text{raw\_trace}))$ ($n = 12$/observer, $48$ total signed events across $24$ native paths). Challenge $c$ is consumed atomically iff all $48$ signatures, raw packet continuity, and receiver policy `admit_capture` pass.

**Def 3.3 (Observation-Formed Kernel Loopback Truth Ground — `FAB-008`).**  
For finite table $v: \{0, \dots, 2^k - 1\} \to \{0, \dots, 2^w - 1\}$ ($k \in \{1,2,3,4\}$, $w \in \{1, 2\}$), pack $T := \sum_{i=0}^{2^k - 1} v_i \cdot 2^{w i}$. On empty-payload IPv4 UDP datagrams to `127.18.0.x`, a 7-instruction Linux classic BPF `SO_REUSEPORT` selector evaluates:
$$\mathrm{sock\_idx}(x) = \big(T \gg (w \cdot x)\big) \mathbin{\&} (2^w - 1)$$
guarded by a 16-instruction prefix/opcode/zero-payload filter. Compiling 72 native NAND observations yields full-adder table $T = \mathtt{0xe994}$, reducing byte-addition packet count by $9\times$ ($72 \to 8$; verified $65{,}536 / 65{,}536$ exact in $4.65\text{–}4.75\text{ s}$ with $0$ application payload bytes).

**Conj C3 (Autonomous In-Kernel Multi-Stage Composition without Userspace Gluing).**  
For any bounded-depth Boolean circuit $C$ of depth $d$ and fan-in $k \le 4$ compiled from observation-formed kernel tables $\{T_j\}$, replacing userspace carry-wiring with in-kernel eBPF/XDP tail-call or loopback packet-recirculation chaining preserves exact canonical Ground identity $h(G_C)$ while strictly reducing per-evaluation inclusive wall-time and syscall-boundary cost $T_{\text{host}}$ by $\Omega(d)$ once $d \ge d_0$, subject to kernel verifier instruction-count bounds.  
**Fals C3:** Demonstration that kernel packet-recirculation overhead (sk_buff allocation, loopback queueing, BPF guard re-evaluation) dominates userspace bit-wiring for all feasible circuit depths $d \le d_{\max}$ admitted by the Linux BPF verifier.

---

## §4. Sensor Co-Processing Algebra, Temporal Refraction, and Observed Orbits

**Def 4.1 (Sensor Frame, Spectral Entropy AutoFilter, and AR($p$) Column Law).**  
For $m$-channel window $X_t \in \mathbb{R}^{m \times W}$ normalized via $\tilde{x}_t = (x_t - \mu_x)/(\sigma_x + \eta)$:
1. **Spectral Entropy:** $P_k = |\mathrm{FFT}(x)_k|^2$, $p_k = P_k / (\sum_j P_j + \eta)$, $\bar{H}_s(x) = -\frac{1}{\log N}\sum_k p_k \log(p_k + \eta)$ routes streams across `PhaseLock` ($I_f, Q_f, A_f = \sqrt{I_f^2 + Q_f^2}$), `EventKernel` (Gaussian scale bank), and log-spaced Butterworth `FilterBank`.
2. **AR($p$) Column Law:** $x_t = \sum_{i=1}^p \phi_i x_{t-i} + \varepsilon_t$, solved via Levinson–Durbin on Toeplitz Yule-Walker $R\Phi = r$ in $O(Wp + p^2)$; characteristic roots $z_i$ of $z^p - \sum_{i=1}^p \phi_i z^{p-i} = 0$ satisfy stability $|z_i| < 1$ (AR(2) container: $\phi_2 < 1,\ \phi_2 > -1 \pm \phi_1$), memory depth $d_i = (1 - r_{\max})^{-1}$, half-life $h_2 = \frac{\ln 2}{-\ln r_{\max}}$.
3. **Szegő Innovation Floor & Effective Dimension:**
   $$\sigma_{\min}^2 = \exp\!\left(\frac{1}{2\pi}\int_{-\pi}^{\pi} \log S(\omega)\,d\omega\right),\qquad d_{\text{eff}} = \frac{(\sum_i \lambda_i)^2}{\sum_i \lambda_i^2}.$$

**Def 4.2 (Residual Cascade, Volatility Hedging, and Robust Multi-Channel Fusion).**  
1. **Cascade:** $x^{(0)} = x$, $x^{(\ell+1)} = x^{(\ell)} - \hat{x}^{(\ell)}$, $\hat{x} = \sum_{\ell=0}^{L-1} \hat{x}^{(\ell)}$, terminating when lag-1 autocorrelation $|\rho_1(x^{(\ell+1)})| < \tau$ ($\tau = 0.1$).
2. **Inverse-Variance Fusion with Degenerate Veto:** $w_i = 0$ if $\mathrm{Var}(\hat{x}_i) > 100 \cdot \mathrm{median}_j \mathrm{Var}(\hat{x}_j)$, else $w_i \propto (\sigma_i^2 + \eta)^{-1}$; Kelly variant $w_i \propto \mathrm{SNR}_i / (1 + \mathrm{SNR}_i)$.
3. **GARCH(1,1) Hedge & CUSUM Re-Enrollment:** $\sigma_t^2 = \omega + \alpha \varepsilon_{t-1}^2 + \beta \sigma_{t-1}^2$, $\hat{x}_{t+1}^{\text{hedged}} = \lambda_t \hat{x}_{t+1} + (1 - \lambda_t)\mu$ with $\lambda_t = (1 + \sigma_t^2/\sigma_0^2)^{-1}$; re-enroll when $\max(S_t^+, S_t^-) > h$ for $S_t^\pm = \max(0, S_{t-1}^\pm \pm \varepsilon_t - \nu)$.

**Def 4.3 (Temporal Refraction, Ergodic Basins, and Waste-as-Substrate).**  
1. **Multi-Observer Wiener Deconvolution:** For observers $X_i(\omega) = K_i(\omega) X(\omega) + \eta_i(\omega)$ with refraction ratio $R_{ij}(\omega) = K_i(\omega)/K_j(\omega)$:
   $$\hat{X}_i(\omega) = \frac{O_i(\omega) K_i^*(\omega)}{|K_i(\omega)|^2 + \epsilon},\qquad \hat{X}(\omega) = \frac{\sum_i w_i(\omega)\hat{X}_i(\omega)}{\sum_i w_i(\omega)},\qquad w_i(\omega) = \frac{|K_i(\omega)|^2}{|K_i(\omega)|^2 + \epsilon}.$$
2. **Coordination Topology:** Minimum Spanning Tree over observer graph weighted by $C_{ij} = \log_2(\max(d_i, d_j)/\min(d_i, d_j))$.
3. **Telephone Chain Basin & Symmetric Spectral Divergence:** $T(\Phi) := \mathrm{fit}(\mathrm{gen}(\Phi))$, attractor $\Phi^* = T(\Phi^*)$, basin $B(\Phi^*) = \{\Phi : T^n(\Phi) \to \Phi^*\}$, and:
   $$D(\Phi_1, \Phi_2) := \frac{1}{2}\mathbb{E}_\omega\!\left[\frac{S_1(\omega)}{S_2(\omega)} + \frac{S_2(\omega)}{S_1(\omega)} - 2\right],\qquad \mu_F := \arg\min_z \sum_i d(z, z_i)^2.$$
4. **Waste-as-Navigable-State:** For coarse map $y = f(x)$ with lost fiber entropy $H(X \mid Y) = \sum_y P(y)\log_2 |f^{-1}(y)|$, environmental residual $e = g(\rho, x, t)$ enables recovery $x = D(y, e)$ iff $H(X \mid Y, E) = 0$.

**Def 4.4 (Observed Orbit Pipeline — `OBSERVED_ORBIT_PIPELINE.md`).**  
$$X_{\text{obs}} = (X_{\text{train}}, X_{\text{holdout}}) \xrightarrow{\ \text{quorum} + \text{withheld verify}\ } G_{\text{admitted}} \xrightarrow{\ \text{Hypervisor}(\text{mem}, \text{rev}, h_{\text{ctx}}) + \text{nav}\ } (o_t, \Lambda(p)).$$
Prediction gain vs. iteration: $G(t) := \mathrm{IC}(f, t) / (\mathrm{PC}(f) + C_{\text{query}})$ satisfies $G(t) \to \infty$ for compressible LTI/affine orbits ($x_t = F^t x_0$) and $G(t) \approx 1$ for incompressible dynamics.

**Conj C4 (Multi-Observer Wiener Refraction Dominance & Basin-Shift Lead Time).**  
Let $s(t) = \mathrm{AR}(2) + A\sin(2\pi f t) + \xi(t)$ be observed through $m \ge 2$ heterogeneous LTI kernels $\{K_i\}$ with complementary spectral nulls ($\inf_\omega \sum_{i=1}^m |K_i(\omega)|^2 \ge c_0 > 0$) and additive noise $\eta_i(t)$. Then:
1. Multi-observer Wiener recovery strictly satisfies $\mathrm{RMSE}(\hat{s}_{\text{multi}}, s) < \min_{1 \le i \le m} \mathrm{RMSE}(\hat{s}_i, s)$ across all SNR regimes above the Szegő floor $\sigma_{\min}^2$.
2. Under a sudden pole-basin shift $\Phi_0 \to \Phi_1$ with $D(\Phi_1, \Phi_0) \ge \delta_0 > 0$, the geodesic anomaly detector $A_t = \sqrt{D(\Phi_t, \Phi_0)}$ achieves strictly shorter expected detection delay $\mathbb{E}[\tau_{\text{geod}}] < \mathbb{E}[\tau_{\text{thresh}}]$ than amplitude-threshold alarms at matched false-alarm rate.  
**Fals C4:** Exhibition of a complementary-kernel regime where cross-observer phase/clock skew degrades $\mathrm{RMSE}(\hat{s}_{\text{multi}}, s) \ge \min_i \mathrm{RMSE}(\hat{s}_i, s)$ or where finite-window AR estimation variance delays $A_t$ past scalar CUSUM.

---

## §5. Coupled Sensors, Action Sufficiency, and Observation-Formed Processors

**Def 5.1 (Minimal Future-Observation Processor — `INTENT-001`).**  
Given finite deterministic source $M = (X, A, \delta, O)$ and requested projection $F$, form the coarsest congruence:
$$x \sim_F y \iff \forall w \in A^*,\quad O_F(\delta^*(x, w)) = O_F(\delta^*(y, w)),$$
yielding minimal state count $K_F = |X/{\sim_F}|$ and register width $\lceil \log_2 K_F \rceil$ bits (verified: 8-state fixture $\to$ 2-state/1-bit parity processor vs. 8-state/3-bit identity processor).

**Def 5.2 (Observation-Formed Processor — `ONP-001`).**  
Given unknown law $f_{a,c}(x) = (ax + c) \bmod m$ in hypothesis family $\mathcal{C}$ ($|\mathcal{C}| = m^2 \le 256$), authorized probe set $Q$ excluding target $q$, and primitive offer palette $\mathcal{P}_{\text{op}}$:
1. **Sufficiency Planning (`IOS-001`):** Select minimum-cost $S \subseteq Q$ such that:
   $$\forall g, h \in \mathcal{C},\quad \big[\forall x \in S,\ g(x) = h(x)\big] \implies (g.a, g.c) = (h.a, h.c).$$
   For $|S| = 2$ with $S = \{x_0, x_1\}$, identifiability holds iff $\gcd(x_1 - x_0, m) = 1$; otherwise `IOS-001` returns $\mathsf{REFUSE}$ with zero source queries.
2. **Held-Out Falsification & Monoid Synthesis (`IPS-003`):** Acquire HMAC-SHA256-signed probes on $S$ plus challenge $x_{\text{chk}} \in Q \setminus (S \cup \{q\})$; synthesize minimal-cost word $w \in \mathcal{P}_{\text{op}}^*$ realizing $f_{a,c}$ (e.g., $8(3x+2)+5 \equiv 11x+8 \pmod{13}$), evaluate $f(q)$ via `SAB-008`, and rebind across host disappearance with $0$ new source probes.

**Def 5.3 (Coupled Sensor Semiconjugacy & Action Sufficiency — `CLT-009` / `CLT-010`).**  
1. **Transported Action Semiconjugacy (`CLT-009`):** Given source $A$ (8-bit nonlinear algebra) and physical system $B$ (10-bit state: 8 signed-permuted visible bits across two 4-bit sensors + 2 hidden bits), chart $q$ is qualified iff $\forall z \in \mathrm{Dom}(B),\ \forall a \in A_{\text{op}},\ q(F_B(z, a)) = F_A(q(z), a)$. A derived terminal sensor (e.g., parity $b_0 \oplus b_4$) may be action-sufficient without closing under $F_B$.
2. **Deterministic Policy Existence Theorem (`CLT-010`):** For perception map $S: X \to Y$ and per-state valid action sets $A_{\text{ok}}(x) \subseteq \mathcal{A}$:
   $$\big(\exists \pi: Y \to \mathcal{A},\ \forall x \in X,\ \pi(S(x)) \in A_{\text{ok}}(x)\big) \iff \forall y \in S(X),\ \bigcap_{x \in S^{-1}(y)} A_{\text{ok}}(x) \neq \emptyset.$$
   **Obs C5.1 (Pairwise Overlap Insufficiency):** Fiber action sets $\{\{0,1\}, \{1,2\}, \{0,2\}\}$ overlap pairwise yet have empty total intersection; refinement requires an inclusion-minimal conflict core $K \subseteq S^{-1}(y)$ with $\bigcap_{x \in K} A_{\text{ok}}(x) = \emptyset$.

**Conj C5 (Conflict-Core-Directed Optimal Sensor Grammar Synthesis — `CLT-010`).**  
Let $\mathcal{G}_w$ be a bounded Boolean sensor grammar of output width $w$ augmented by a compositional bank $\mathcal{B}$ of previously certified sensors. Searching $\mathcal{G}_w(\mathcal{B})$ guided strictly by inclusion-minimal conflict cores $K_t$ (pruning every candidate feature failing to split at least one $K_t$) achieves a super-linear reduction in candidate-policy evaluations relative to deterministic width-ordered enumeration (extending `CLT-010`'s $7684 \to 264$ warm reduction) while preserving exact full-domain soundness and refusal completeness.  
**Fals C5:** Construction of an adversarial action-mask family where conflict-core splitting eliminates $o(1)$ fraction of $\mathcal{G}_w(\mathcal{B})$ per iteration, matching exhaustive enumeration up to constant factors.

**Conj C6 (Symbolic Observation-Formed Processor Scaling — `ONP-001`).**  
Replacing `ONP-001`'s explicit $m^2 \le 256$ candidate enumeration with algebraic-basis identification (rank-deficit `TDL-002` over $\mathbb{F}_p^n$ or `PBG-005` exact-$\mathbb{Q}$ Hankel learning) scales observation-formed processor synthesis to hypothesis spaces of cardinality $|\mathcal{C}| = p^{\Theta(n^2)}$ in $O(\mathrm{poly}(n, \log p))$ signed active probes and $O(\mathrm{poly}(n))$ monoid/DAG compilation work for all affine and bounded-rank rational families, while preserving $\mathsf{REFUSE}$ on rank-deficient or non-family sources.  
**Fals C6:** Existence of a prime-field affine or rank-$r$ rational family where minimal sufficient active probe selection under heterogeneous probe costs is $\mathsf{NP}$-hard to approximate within $o(\ln n)$ (reducing from Minimum Set Cover).

---

## §6. Path-Native Tensor Computation and Hosted External Model Surfaces

**Def 6.1 (Dual Tensor Realizations — `TENSOR-PATH-001`).**  
1. **Bounded SIMT Tile (`tensor.matmul.tile`):** Tile shape $[r, c, k]$ maps to $r \cdot c$ lanes, $r \cdot c \cdot (2k+1)$ inputs, $3k + 3$ instructions (`MAC dst, acc, a, b`), with fsynced atomic `TensorCheckpointFile` prefix recovery ($\le 64\text{ MiB}$).
2. **Path-Native Toeplitz FIR (`tensor.path.fir`):** For calibrated path impulse response $h$ (length $K$) and frame length $N \ge K$, overlap-save frames carry $K - 1$ prior input samples + $\le N - K + 1$ new samples, realizing lower-triangular Toeplitz operator $y = T_h x$ via receiver-bound `transmit(frame, obs_id)` with zero SIMT invocation and independent per-frame discrepancy verification.

**Def 6.2 (Immutable Causal Model Pages & Zero-Payload External Surfaces — `SOI-003..011`, `HSS-002`).**  
1. **M1/M3 Causal State Continuity (`SOI-010/011`):** Serialize recurrent/convolution layers ($6$ GDN) and attention KV histories ($2$ GQA) into immutable 4-KiB M1 pages pinned by quorum-fenced M3 session heads; stale workers fail CAS even on mathematically valid outputs.
2. **Source-Local Metadata Grounding (`HSS-002`):** Lift external multi-shard model repositories ($510.31\text{ GB}$, 48 shards) into typed structural Grounds and virtual layer coordinates with **zero** weight-payload bytes transferred; numerical evaluation remains separately qualified.

**Conj C7 (Physical-Medium Toeplitz/Tensor Dominance under Inclusive Verification Cost).**  
For an instrumented physical linear-time-invariant medium (optical dispersion/MZI mesh or RF/acoustic FIR channel) realizing $y = T_h x$ of length $N \gg K$ at certified tolerance $\varepsilon$, inclusive physical-path realization strictly dominates software SIMT/CPU execution in total energy $E_{\text{total}}$ and latency only if independent verification is amortized via randomized Freivalds / NTT-watermark spot-checking ($O(N)$ or $O(K \log K)$ verifier work) rather than full $O(NK)$ deterministic FIR oracle replay on every frame.  
**Fals C7:** Proof that any randomized/watermark verifier meeting the `TENSOR-PATH-001` adversary model (detecting arbitrary single-frame live drift $> \varepsilon$) requires $\Omega(NK)$ verifier arithmetic, eliminating net path-native advantage.

---

## §7. Master Conjecture Index and Falsification Matrix (Tandem Supplement)

| ID | Domain | Formal Claim Summary | Known Baseline / Verified Scope | Exact Falsifier |
|---|---|---|---|---|
| **Conj C1** | In-Transit Memory | RNS $k$-of-$m$ coprime delay lines persist over $H \to \infty$ iff $\sum(1-p_i) > k + \sqrt{2m\ln(H/(\delta\tau_{\min}))}$ | $C_{\text{DWDM}} \approx 15.9\text{ GB}$; $t_{1/2} = (\tau\ln 2)/(Mp_e)$ | Correlated-loss regime causing $O(1)$-horizon collapse under bound |
| **Conj C2** | Latent Capacity | Under $\mathsf{AC}^0$/$O(1)$ codecs, $\operatorname{Cap}_{\mathcal{L}}(R_{e_k} \circ \dots \circ R_{e_1}) \supsetneq \bigcup_j \operatorname{Cap}_{\mathcal{L}}(R_{e_j})$ | `CAPACITY-001` ($21x+46 \bmod 101$); `PATH-GROUND-002..004` | Proof all non-programmable protocol chains collapse to bounded counters |
| **Conj C3** | Kernel Fabrics | In-kernel eBPF/XDP chaining of observation-formed tables cuts $T_{\text{host}}$ by $\Omega(d)$ for $d \ge d_0$ | `FAB-008`: $T = \mathtt{0xe994}$, $9\times$ fewer packets ($65{,}536$ exact) | Recirculation/sk_buff overhead dominates userspace wiring $\forall d \le d_{\max}$ |
| **Conj C4** | Sensor Refraction | Multi-observer Wiener recovery beats $\min_i \mathrm{RMSE}_i$ and $A_t = \sqrt{D(\Phi_t, \Phi_0)}$ beats scalar alarm | `VL_Sensor_Coprocessing_Math_Ledger.md` §§30–38, §54 | Clock/phase skew breaks RMSE gain or AR variance delays $A_t$ past CUSUM |
| **Conj C5** | Sensor Formation | Conflict-core-guided search over $\mathcal{G}_w(\mathcal{B})$ achieves super-linear test reduction with exactness | `CLT-010`: $7684 \to 264$ warm tests; $\{0,1\},\{1,2\},\{0,2\}$ core | Adversarial action masks where core splitting prunes $o(1)$ per step |
| **Conj C6** | Formed Processors | Algebraic/Hankel identification scales `ONP-001` to $|\mathcal{C}| = p^{\Theta(n^2)}$ in $\mathrm{poly}(n, \log p)$ probes | `ONP-001`: $m^2 \le 256$, $2$ probes + $1$ challenge on $\mathbb{Z}_{13}$ | Proof cost-weighted sufficient probe selection is $\mathsf{NP}$-hard to $o(\ln n)$ |
| **Conj C7** | Tensor Paths | Physical LTI Toeplitz path beats SIMT under $T_{\text{total}}$ iff verification amortizes to $o(NK)$ | `TENSOR-PATH-001` software FIR + SIMT `MAC` checkpoints | Proof adversarial live-drift detection $> \varepsilon$ requires $\Omega(NK)$ verifier work |
