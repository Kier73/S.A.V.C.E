# SAVCE Mathematics Ledger \#28: Gate 4 — Kernel `seccomp-bpf` Isolation, Multiplier-Free Verilog RTL Synthesis & Formal Equivalence, and Portable Physical-Host Verification Kit

**Date:** 2026-12-12  
**Verdict:** `GATE4_KIT_CERTIFIED_PASS` (Independent Zero-Trust Architecture Audit)  
**Certification Canonical SHA-256:** `9872d0955935e074067b6cbaab29a95826f544fd23d88c9c0fc1d350b5fc5e3f`  
**Scope:** Gate 4A (live kernel `seccomp-bpf` `.so` plugin sandbox), Gate 4B (live Verilog-2005 RTL simulation \+ Yosys 0.23 synthesis & formal equivalence), Gate 4C (portable 3-ISA native hardware benchmark & parity kit), and Gate 4D (multi-host `tc netem` / asymmetric `iptables` fault-injection harness & external-host runbook). `64` pinned files, `13` ELF binaries/`.so`, `12` native `.o` objects, `3` `SAV7` WALs verified `OK` by `dual_auditor_v5`, `4` zero-float receipts.

---

## 1\. Gate 4A: Live Kernel `seccomp-bpf` `.so` Plugin Isolation (Closed Live)

### 1.1 Capability Boundary & Enforcement Predicate

Untrusted `.so` compute plugins are loaded into a `fork()`\-isolated child process via `dlopen`/`dlsym` **before** installing an architecture-validated raw Linux BPF filter (`PR_SET_NO_NEW_PRIVS` \+ `PR_SET_SECCOMP`, `SECCOMP_MODE_FILTER`, default `SECCOMP_RET_KILL_PROCESS`, zero `libseccomp` dependency). Once installed, the kernel enforces the pure-compute syscall allowlist: \$\$\\mathcal{S}*{\\text{allow}} \= {\\texttt{read},\\ \\texttt{write},\\ \\texttt{exit},\\ \\texttt{exit\_group},\\ \\texttt{rt\_sigreturn}}\$\$ Any syscall \$s \\notin \\mathcal{S}*{\\text{allow}}\$ or audit-architecture mismatch terminates the process immediately via kernel `SIGSYS` (`signal 31`).

### 1.2 Live Kernel Verification (Linux `6.12.105+`, `x86_64`) & Cross-ISA Build

- **Benign Compute Plugin (`libplugin_benign_ternary.so`)**: Executed zero-float packed 2-bit ternary MAC \+ `libsavce_core` SHA-256 inside the sandboxed child (`WIFEXITED=1`, `exit_code=0`), matching the parent reference digest bit-for-bit: \$\$\\texttt{1d80bca6c5fe40f777e04feab85cf219fc64aa18e88ad81ff757a7488177b157}\$\$  
- **Hostile Escape Plugin (`libplugin_hostile_escape.so`)**: **4/4 live kernel `SIGSYS` (`termsig=31`) kills** across `openat("/etc/passwd")`, `socket(AF_INET, SOCK_STREAM, 0)`, `execve("/bin/sh", ...)`, and `mmap(..., PROT_READ|PROT_WRITE|PROT_EXEC, ...)`.  
- **Cross-ISA Portability & Purity**: Cross-compiled for `aarch64` and `riscv64` with `0` FP ops across all `9` `.o` files, `0` `libm`, `0` `libseccomp`, and `mmap` strictly isolated to the hostile test plugin. `gate4a_seccomp.wal` (`5` `SAV7` records) verified `OK` by `dual_auditor_v5`.

---

## 2\. Gate 4B: Synthesizable Verilog-2005 RTL, `iverilog` Simulation & `Yosys 0.23` Formal Equivalence (Closed Live)

### 2.1 Multiplier-Free Ternary MAC (`savce_ternary_mac.v`)

Implements an 8-lane packed 2-bit ternary Multiply-Accumulate datapath over signed 16-bit Q16 activations \$x\_k \\in \[-32768, 32767\]\$ and 2-bit weights \$w\_k \\in {0, \+1, \-1}\$: \$\$y\_t \= y\_{t-1} \+ \\sum\_{k=0}^{7} \\phi(w\_{t,k}), x\_{t,k}, \\qquad \\phi(2\\text{'b01}) \= \+1,\\ \\phi(2\\text{'b10}) \= \-1,\\ \\phi(2\\text{'b00}) \= \\phi(2\\text{'b11}) \= 0\$\$ using pure add/subtract/mux hardware with **zero hardware multipliers** (`0` `$mul` cells).

### 2.2 Hardware PIX-005 Effect-Commitment Gate (`savce_effect_gate_fsm.v`)

Implements the 6-value action lifecycle (`PREPARED`, `DISPATCHED`, `OBSERVED`, `COMMITTED`, `FAILED`, `ROLLED_BACK`) with hardware-enforced write gating and at-most-once execution tracking: \$\$\\texttt{allow\_weight\_update} \= \\mathbf{1}\!\\left\[\\texttt{state}=\\texttt{COMMITTED} ;\\land; \\texttt{residual\_ppm} \\le \\texttt{threshold\_ppm} ;\\land; \\texttt{witness\_match}=1\\right\]\$\$

### 2.3 Live Simulation, Gate-Level Synthesis & Formal Equivalence Results

| Module | Yosys 0.23 Total Cells | `$mul` Cells | Flip-Flops | RTL & Gate-Level Sim Parity (`256` vectors) | Yosys Formal Equivalence (`equiv_status -assert`) |
| :---- | ----: | ----: | ----: | :---: | :---: |
| `savce_ternary_mac` | `1,464` | `0` | `33` | `256/256` (`0` mismatches) | **`33/33` `$equiv` cells proven** |
| `savce_effect_gate_fsm` | `351` | `0` | `37` | `256/256` (`0` mismatches) | **`70/70` `$equiv` cells proven** |

- Both RTL simulation (`iverilog 11.0` \+ `vvp`) and post-synthesis gate-level simulation (`/usr/share/yosys/simcells.v`) matched the C11 reference oracle (`rtl_c_oracle`, linked to `libsavce_core.a`, `0` FP ops, `0` `libm`, `0` `mmap`) bit-for-bit on canonical SHA-256: \$\$\\texttt{1fec63a3bc929a6a85fd153ccd6830ad07816e7d1bc421c89af27b46f43bdaaf}\$\$  
- `check -assert -noinit` passed with `0` latches and `0` combinational loops. `gate4b_rtl.wal` (`4` `SAV7` records) verified `OK` by `dual_auditor_v5`.

---

## 3\. Gate 4C & 4D: Portable Physical-Host ARM64/RISC-V Kit & Multi-Host `tc netem` / `iptables` Harness

- **Gate 4C (`savce_native_hw_verify_{x86_64,aarch64,riscv64}`)**: Static cross-ISA hardware verifier linking `libsavce_core.a` directly, auto-detecting `native_silicon` vs. `qemu_user_emulation`, verifying the canonical Gate 1 5-way parity digest (`06625dc29addbcb6c3d41b4352012c578971a1e836b7c810b7cda5827e9c7e60`) and packed ternary MAC checksum (`1867648`) bit-for-bit across all 3 ISAs (`3/3`), and logging hardware-attested `SAV7` records (`gate4c_native_parity.wal`, `6` records, `OK`).  
  - Measured on native `x86_64` (`shani`): SHA-256 `1,225,135,123 B/s` (p50 `3,130 ns`), `SAV7` WAL append `657,860 rec/s` (p50 `1,318 ns`), 2-bit ternary MAC `2,224,854,180 MACs/s` (p50 `1,689 ns`).  
- **Gate 4D (`run_gate4d_netem_chaos.sh` \+ `GATE4_EXTERNAL_HOST_RUNBOOK.md`)**: Verified `bash -n` and `--dry-run` (`rc=0`, `"contains_float": false`) across 4 deterministic kernel fault-injection phases (`netem_wan_impairment`, `asymmetric_partition_obs3`, `asymmetric_partition_heal`, `cleanup_teardown`) with `trap cleanup EXIT` teardown, ready for `--execute` on privileged multi-node physical ARM64/RISC-V Linux hosts.