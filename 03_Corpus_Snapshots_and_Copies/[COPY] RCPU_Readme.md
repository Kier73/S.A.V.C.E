# R-CPU — Real-Substrate Localhost Virtual Machine

**Status:** Conceptual Architecture & Signal Taxonomy (v0.1)

**Lineage:** Physical-substrate sibling to **E-CPU** (*Ethereal CPU*)

## 1. Core Premise

Where **E-CPU** (*Ethereal CPU*) treats asynchronous communication paths, latency, and quorum gating as first-class computational primitives, **R-CPU** (*Real CPU*) extends that model into the physical world immediately surrounding a conventional computer.

Every modern machine continuously emits controllable physical signals—electromagnetic radiation, magnetic fields, acoustic vibrations, power-rail ripples, thermal waves, and optical modulation. Conventional engineering classifies these emissions as waste, noise, or security leaks to be suppressed. R-CPU flips that premise: **any measurable physical signal outside the conventional CPU's digital instruction pipeline is treated as an addressable, external physical compute substrate directly coupled to the interpreting host.**

This is **not** a security, exfiltration, or long-range radio-transmission project. R-CPU is an exploration in building a functional **localhost virtual-machine address space** inside the naturally occurring and wasted physical signals of ordinary, unmodified machines—where physical wave superposition, interference, and diffusion perform local operations directly, and E-CPU's digital authority layer governs admission, refusal, and state commits.

## 2. Architectural Model: The Physical Localhost Address Space

Rather than treating physical emissions as a noisy pipe for sending serialized bits across a room, R-CPU maps distinct physical emission domains to **virtual address ranges** on `localhost`:

* **Write Path (Excitation / Modulation):** Ordinary software workloads (memory-bus loops, pixel patterns, CPU core utilization, audio DAC output, PWM fan or backlight control) intentionally shape a physical field using IQ modulation, QAM constellations, frequency-shift keying, or pulse-width envelopes.

* **Physical Execution Medium (The "Real" ALU):** Independent processes or hardware subsystems couple physically in the shared medium—motherboard traces, power delivery rails, silicon die, chassis air gap, or local RF field—without OS IPC calls or shared RAM. Linear superposition computes sums and inner products; phase alignment produces constructive or destructive interference; thermal and RC networks perform analog low-pass integration.

* **Read Path (Self-Observation):** Built-in host sensors (microphones, digital thermal sensors, RAPL/ACPI power telemetry, webcams, ambient light sensors, IMUs, Wi-Fi CSI) or a zero-radiation local bench receiver (audio loopback cable, near-field magnetic probe, or cabled/desktop USB SDR) sample the resulting physical state.

* **Digital Authority Plane (E-CPU Gating):** Physical substrates are noisy, volatile, and non-cryptographic. R-CPU preserves E-CPU's strict boundary between **observation** and **state mutation**:

  * Sampling a physical wave produces a raw `returned` observation, never an applied state transition.

  * Multi-source or multi-domain agreement is evaluated by `GatedObservationCoordinator` with explicit **refusal guard bands** between valid QAM/signal regions—ambiguous or destructively cancelled energy resolves to `evidence_refused`, never forced nearest-neighbor bit snapping.

  * Durable checkpoints, SHA-256 digests, and high-water lineage (`RecoveryLineageCoordinator`) remain in the host's digital store.

## 3. Mapping E-CPU Primitives to R-CPU

| E-CPU Primitive | Core Invariant | R-CPU Physical-Substrate Translation | 
| ----- | ----- | ----- | 
| `ReliableChannel` (`RDATA`/`RACK`) | Emission never proves admission or application | Framed physical excitation burst with a known sync preamble; sensor capture reaches `returned`, while a verified reverse-band or digital confirmation closes transport | 
| `GatedObservationCoordinator` | Strict quorum; `CONFLICT` is never collapsed into a negative reading | Coherent IQ/QAM superposition or cross-domain witness agreement (e.g., RF + acoustic + power); destructive interference or off-lattice energy maps explicitly to `evidence_refused` | 
| `TemporalContext` & `ClockDomain` | Never conflate wall time with causal order | Adds physical `PHASE` and `SYMBOL_TICK` clock domains so propagation delay, thermal lag, and phase drift are tracked as explicit coordinates rather than hidden jitter | 
| `RecoveryLineageCoordinator` | Freshness and rollback resistance require durable proofs | Host-side digital journal pins generation high-water marks; physical waves generate candidate computations and witnesses, while digital lineage gates every commit | 

## 4. Comprehensive Signal & Emission Taxonomy

The catalog below maps controllable "waste" and naturally occurring physical signals on conventional modern machines into candidate R-CPU address spaces. Each entry documents the physical source, how ordinary software modulates it, how a localhost host can observe it, and its natural computational role.

### A. Electromagnetic & RF Emissions (High Bandwidth, Coherent Superposition)

| Address Domain | Physical Source | Software Excitation Mechanism | Localhost Observer / Sensor | Encoding & Compute Potential | Prior Proof / Reference | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| `rf.bus.mem` | CPU–RAM memory bus traces acting as unintended microstrip antennas | Tight loops of cache-bypassing memory reads/writes (`movnt`, streaming stores) paced to target carrier and baseband frequencies | Desktop AM receiver or near-field USB SDR placed beside keyboard/chassis | AM, OOK, FSK, and multi-thread carrier superposition in kHz–MHz bands; parallel core loops physically sum currents on shared bus lines | [System Bus Radio](https://github.com/fulldecent/system-bus-radio) (\~1580 kHz AM); [GSMem](https://cyber.bgu.ac.il/researchers-hack-air-gapped-computer-simple-cell-phone/) (cellular bands) | 
| `rf.display.cable` | HDMI, DisplayPort, VGA, or internal eDP video cables radiating pixel-clock harmonics | Rendering calculated alternating stripe/checkerboard pixel patterns to shape cable current spectra | Near-field FM receiver or USB SDR (88–108 MHz and harmonic bands) | FM, AM, and multi-tone OFDM-like spectra synthesized directly from a 2D framebuffer—treating the GPU scanout engine as a direct digital synthesizer (DDS) | [AirHopper](https://i.blackhat.com/us-18/Wed-August-8/us-18-Guri-AirGap.pdf) | 
| `rf.usb3.ism` | USB 3.0+ SuperSpeed (5+ Gbit/s) connectors and cables radiating broadband 2.4–2.5 GHz noise | Burst-scheduling USB 3.0 bulk/isochronous transfers on an attached drive or loopback hub | Adjacent 2.4 GHz Wi-Fi/BLE RSSI/CSI receiver or SDR | Envelope modulation (OOK/ASK) over a \~20–25 dB controllable noise-floor shift in the 2.4 GHz band | [Intel USB 3.0 RFI White Paper](https://www.usb.org/sites/default/files/327216.pdf) | 
| `rf.nic.cable` | Unshielded twisted-pair Ethernet cables radiating switching harmonics | Controlled packet/frame pacing and link-layer traffic patterns on a local loopback Ethernet port | Near-field SDR placed near the patch cable | Low-power FSK/OOK carrier modulation over short patch-cable runs | [LANTENNA (cited via Sophos)](https://www.sophos.com/en-us/blog/covid-bit-the-wireless-spyware-trick-with-an-unfortunate-name) | 
| `mag.cpu.core` | Low-frequency magnetic fields generated by high-current CPU core switching | Modulating per-core execution duty cycles across isolated CPU threads | Laptop/phone magnetometer (compass chip) or near-field magnetic loop probe | Penetrates aluminum chassis and Faraday shielding; low-frequency BPSK/FSK and direct physical summation of multi-core magnetic flux | [ODINI](https://ar5iv.labs.arxiv.org/html/1802.02700) | 

### B. Acoustic & Mechanical Emissions (Built-In Self-Observation on Any Laptop)

| Address Domain | Physical Source | Software Excitation Mechanism | Localhost Observer / Sensor | Encoding & Compute Potential | Prior Proof / Reference | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| `acoust.vrm.coil` | Piezoelectric vibration in ceramic capacitors and magnetostriction in motherboard VRM inductors ("coil whine") | Switching CPU instruction mixes (e.g., idle `HLT` vs. AVX/SIMD bursts) at precise audio/ultrasonic cadences | Built-in laptop microphone or contact piezo mic (48–192 kHz ADC) | Direct frequency/amplitude modulation in audible and near-ultrasonic bands; natural hardware witness of instruction-class execution | [Acoustic Cryptanalysis (ITU Online)](https://www.ituonline.com/tech-definitions/what-is-acoustic-cryptanalysis/) | 
| `acoust.fan.pwm` | CPU/GPU cooling fan blades and motor commutation harmonics | Direct PWM fan-speed control (where exposed) or thermal-load pacing | Built-in microphone or tachometer RPM counter | Slow FSK / continuous-phase modulation via rotational harmonics; high mechanical inertia acts as a physical smoothing filter | [Fansmitter](https://cyber.bgu.ac.il/exfiltrating-data-from-air-gapped-computers-using-screen-brightness/) | 
| `acoust.air.iq` | Built-in speaker DAC to microphone ADC (or 3.5mm loopback cable) | Software DSP synthesizing complex baseband IQ/QAM waveforms on a 16–20 kHz near-ultrasonic carrier | Built-in microphone (shared hardware clock eliminates carrier frequency offset) | Full IQ/QAM constellation arithmetic, multi-process wave superposition, phase-quadrant quorum gating, and multipath echo delay lines | Standard commodity audio DSP | 
| `mech.chassis.vib` | Haptic actuators, speakers, fans, or spinning HDD voice coils vibrating the chassis | Scheduled actuator pulses, seek patterns, or low-frequency acoustic tones | Built-in laptop accelerometer / IMU or microphone | Structural resonance filtering and low-bandwidth mechanical pulse coupling | [Acoustic / Vibration Channels](https://www.ituonline.com/tech-definitions/what-is-acoustic-cryptanalysis/) | 

### C. Electrical & Power Delivery Network (PDN) Signals (Zero External Hardware)

| Address Domain | Physical Source | Software Excitation Mechanism | Localhost Observer / Sensor | Encoding & Compute Potential | Prior Proof / Reference | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| `pwr.line.ac` | Switching-mode power supply (SMPS) current draw ripples coupled onto power wiring | Modulating CPU/GPU utilization waveforms to shape instantaneous current consumption | Current clamp / power-line probe or smart-plug high-rate telemetry | Low-frequency ASK/FSK/BPSK encoded directly onto electrical load | [Ben-Gurion Power Modulation](https://i.blackhat.com/us-18/Wed-August-8/us-18-Guri-AirGap.pdf) | 
| `pwr.pdn.rapl` | Shared voltage regulator rails and on-die power-delivery droop across cores | Independent processes modulating compute intensity on separate cores sharing one VRM domain | On-chip power/energy counters (Intel RAPL / AMD energy MSRs / ACPI battery current) | Pure-localhost analog summation of multi-process load vectors without any OS IPC; immediate cross-process witness channel | Standard OS/CPU power telemetry | 

### D. Thermal & Thermodynamic Signals (Analog Integration & Diffusion)

| Address Domain | Physical Source | Software Excitation Mechanism | Localhost Observer / Sensor | Encoding & Compute Potential | Prior Proof / Reference | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| `therm.die.core` | Heat diffusion across adjacent CPU/GPU cores and shared heatpipes | Controlled bursts of ALU/SIMD/GPU compute heating specific silicon regions | Built-in Digital Thermal Sensors (DTS) and ACPI thermal zones | Physical low-pass filtering, temporal integration, and slow cross-core coupling (bidirectional thermal signaling without shared memory) | [BitWhisper](https://cyber.bgu.ac.il/bitwhisper-heat-air-gap/) | 

### E. Optical & Photonic Emissions (Built-In Camera & Light Sensors)

| Address Domain | Physical Source | Software Excitation Mechanism | Localhost Observer / Sensor | Encoding & Compute Potential | Prior Proof / Reference | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| `opt.screen.lum` | Display panel backlight PWM and imperceptible pixel luminance shifts | Subtle frame-by-frame brightness or sub-pixel modulation on screen regions | Built-in webcam (via screen reflection) or laptop ambient light sensor (ALS) | Parallel 2D spatial optical modulation; spatial averaging over reflected ambient light | [Ben-Gurion Screen Brightness Research](https://cyber.bgu.ac.il/exfiltrating-data-from-air-gapped-computers-using-screen-brightness/) | 
| `opt.led.status` | Keyboard indicator LEDs, NIC/drive activity LEDs, or IR camera emitters | Direct OS LED sysfs/HID toggling or packet/disk activity pacing | Webcam, photodiode, or ambient light sensor | Clean digital OOK / Manchester-coded local optical clock or framing beacon | [aIR-Jumper (IR LEDs)](https://i.blackhat.com/us-18/Wed-August-8/us-18-Guri-AirGap.pdf) | 

### F. Ambient & Passive Coupled Wave Fields (External Real-World Substrates)

| Address Domain | Physical Source | Software Excitation Mechanism | Localhost Observer / Sensor | Encoding & Compute Potential | Prior Proof / Reference | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| `amb.wifi.csi` | Existing room Wi-Fi OFDM subcarriers perturbed by local geometry and device state | Passive observation or coordinated frame timing alongside local RF perturbations | Wi-Fi NIC exposing Channel State Information (CSI), standardized in IEEE 802.11bf-2025 | Rich complex amplitude/phase vectors across dozens of subcarriers; natural physical entropy and environmental state registers | [IEEE 802.11bf-2025 & Wi-Fi Sensing](https://safeguard.sh/resources/blog/wi-fi-sensing-explained-ieee-802-11bf-channel-state-information-motion-detection-and-privacy); [Tsinghua CSI Tutorial](https://tns.thss.tsinghua.edu.cn/wst/docs/pre/) | 
| `amb.rf.backscatter` | Existing ambient TV, cellular, and Wi-Fi RF fields filling the local space | Impedance or load switching on passive/minimal RF front-ends to reflect existing waves | Local SDR or compatible wireless receiver | Zero-carrier-generation wave modulation; computes product of ambient carrier and local switching state | [Ambient Backscatter (IEEE / UAlberta)](http://www.ece.ualberta.ca/~chintha/resources/papers/2016/07551180.pdf) | 
| `amb.mains.hum` | Ambient 50 Hz / 60 Hz AC mains electromagnetic hum | Passive reference (unmodulated) | Microphone ADC noise floor or unshielded audio line-in | Free, phase-continuous regional clock reference for synchronizing physical-substrate windows | Standard power-grid physics | 

## 5. Phased Implementation Roadmap

1. **Tier 0 — Software Complex-Baseband Localhost (`sim.iq`):** Implement a deterministic multi-process complex IQ ring buffer with tunable additive noise, phase offset, and multipath delay. Validate E-CPU's `GatedObservationCoordinator` with explicit QAM refusal guard bands before touching hardware.

2. **Tier 1 — Zero-Hardware Physical Localhost (`acoust.air.iq`, `pwr.pdn.rapl`, `therm.die.core`):** Run real physical wave computation on any unmodified laptop using near-ultrasonic speaker-to-mic IQ/QAM superposition, plus cross-core power and thermal coupling as secondary physical witnesses.

3. **Tier 2 — Unintended Emission Harnesses (`acoust.vrm.coil`, `opt.screen.lum`, `mag.cpu.core`):** Build repeatable calibration benchmarks measuring signal-to-noise ratio (SNR), phase stability, and symbol refusal rates on naturally occurring "waste" emissions using built-in microphones, light sensors, and magnetometers.

4. **Tier 3 — Closed-Loop RF Bench (`rf.bus.mem`, `rf.display.cable`, cabled SDR):** Couple near-field RF probes or a cabled, attenuated USB SDR (zero over-the-air radiation) into the same R-CPU address abstraction to test multi-MHz IQ/QAM superposition and cross-domain quorum gating.

## 6. Operational Boundary

* **No over-the-air transmit ambitions:** R-CPU operates strictly at localhost / desktop proximity (millimeters to centimeters, or closed loopback cables) and avoids intentional RF radiation that would conflict with spectrum regulations.

* **Analog physics vs. digital authority:** Physical signals drift with temperature, room acoustics, and hardware revision. R-CPU never treats a raw analog measurement as self-authenticating; every physical observation is typed, bounded by explicit refusal zones, and committed only through E-CPU's digital lineage and quorum rules.

* **Hardware variance:** Emission amplitudes and resonant frequencies vary sharply across motherboard layouts, aluminum vs. plastic enclosures, and SoC packaging (e.g., tightly integrated ARM laptops emit far less bus RF than discrete-DIMM desktops). Every R-CPU substrate driver must begin with a local calibration and noise-floor characterization pass.