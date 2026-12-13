# SAVCE x PIX Gate 4A–4D External Physical-Host & Multi-Node Execution Runbook

This runbook defines the exact commands, expected cryptographic digests, pass/fail thresholds, and `dual_auditor_v5` verification procedures for running Gates 4A through 4D on external bare-metal x86\_64, ARM64 (`aarch64`), and RISC-V (`riscv64`) Linux hosts and multi-node Linux clusters.

All binaries link directly against the frozen zero-float `libsavce_core` archive (`/tmp/savce_consolidation_v1/libsavce_core/lib/`). All receipts are strictly integer-only (`"contains_float": false`).

---

## 1\. Frozen Reference Digests & Kit Inventory

| Artifact / Vector | Canonical SHA-256 / Expected Value |
| :---- | :---- |
| Gate 1 5-way ISA parity digest | `06625dc29addbcb6c3d41b4352012c578971a1e836b7c810b7cda5827e9c7e60` |
| Packed 2-bit ternary MAC checksum (`checksum_i64`) | `1867648` |
| `savce_native_hw_verify_x86_64` | `34fa2c38b23128da7b2f1c59aea2069cc54d6fac55edf86b5877fc3246bcf717` |
| `savce_native_hw_verify_aarch64` (`-static`) | `e36f3a66b9c2034fca71b8d7714b4b526a3c8f59efd881c9fd2894c413bcdecf` |
| `savce_native_hw_verify_riscv64` (`-static`) | `d997eb3d5350c007db25eb46b3559cb09136b90bf8ba432095e95e80b1e8b1d4` |
| `dual_auditor_v5` (x86\_64) | `24235705156e06ca59188fde1ca35ac0d17544ad359003194610407b92101fd8` |
| `run_gate4d_netem_chaos.sh` | `4d8ddc406e6b17c8dd133f9fcaa8d166e30fba6ab73b024de874633b25c69050` |

Verify artifact integrity on the target host before execution:

```sh
sha256sum \
  native_isa_bench/bin/savce_native_hw_verify_x86_64 \
  native_isa_bench/bin/savce_native_hw_verify_aarch64 \
  native_isa_bench/bin/savce_native_hw_verify_riscv64 \
  multihost_netem_chaos/run_gate4d_netem_chaos.sh
```

---

## 2\. Gate 4A: Seccomp-BPF Sandbox & Syscall Confinement

Run on a Linux host with kernel seccomp-BPF support (`CONFIG_SECCOMP_FILTER=y`):

1. Deploy the Gate 4A sandbox binary from `/tmp/savce_gate4_hw_kit/gate4a_seccomp_sandbox/`.  
2. Execute the confinement test suite verifying:  
   - Forbidden syscalls (`execve`, `ptrace`, `socket` outside allowlisted observer transport, `mmap` with `PROT_EXEC`) terminate with `SIGSYS` / `EPERM` per policy.  
   - Allowlisted observer/WAL path (`read`, `write`, `fsync`, `ftruncate`, `clock_gettime`) completes with exit code `0`.  
3. **Pass criteria**: 0 unblocked forbidden syscalls; 100% allowlisted WAL append+verify success; receipt `"contains_float": false`.

---

## 3\. Gate 4B: Hardware Counter & Determinism Audit (x86\_64 / ARM64 / RISC-V)

On physical hosts with `perf_event_open` access (`kernel.perf_event_paranoid <= 2`):

1. Confirm `CLOCK_MONOTONIC_RAW` resolution is `<= 1000` ns (typically `1` ns on modern Linux kernels).  
2. Execute repeated runs of `savce_native_hw_verify_<arch>` and verify:  
   - `gate1_parity.computed_digest` is invariant across all runs (`06625dc29addbcb6c3d41b4352012c578971a1e836b7c810b7cda5827e9c7e60`).  
   - `benchmarks_integer_only.packed_2bit_ternary_mac.checksum_i64` is invariant (`1867648`).  
   - Zero floating-point instructions in user object files (`objdump -d` check: 0 FP/XMM/F-extension ops).

---

## 4\. Gate 4C: Bare-Metal ARM64 & RISC-V Native Parity \+ Integer Benchmarks

Copy `native_isa_bench/bin/savce_native_hw_verify_aarch64` to the physical ARM64 Linux host and `native_isa_bench/bin/savce_native_hw_verify_riscv64` to the physical RISC-V Linux host (both are statically linked and require no shared libraries).

### 4.1 Native x86\_64 Host

```sh
./native_isa_bench/bin/savce_native_hw_verify_x86_64 \
  --wal gate4c_native_parity.wal --truncate > gate4c_run_x86_64_native.json
```

### 4.2 Native Physical ARM64 (`aarch64`) Host

```sh
./savce_native_hw_verify_aarch64 \
  --wal gate4c_native_parity_aarch64.wal --truncate > gate4c_run_aarch64_native.json
```

### 4.3 Native Physical RISC-V (`riscv64`) Host

```sh
./savce_native_hw_verify_riscv64 \
  --wal gate4c_native_parity_riscv64.wal --truncate > gate4c_run_riscv64_native.json
```

### 4.4 Gate 4C Pass / Fail Thresholds

| Check | Pass Condition |
| :---- | :---- |
| `substrate.mode` (physical host) | `"native_silicon"` (`"qemu_detected": false`) |
| `gate1_parity.bit_exact_match` | `true` (`06625dc29addbcb6c3d41b4352012c578971a1e836b7c810b7cda5827e9c7e60`) |
| `packed_2bit_ternary_mac.checksum_i64` | Exact integer `1867648` across all 3 ISAs |
| `sav7_wal.verify_ok` | `true` (128/128 records verified) |
| `contains_float` | `false` (no IEEE-754 float values in JSON) |
| Native SHA-256 throughput floor | `>= 50,000,000` bytes/sec on native x86\_64/ARM64; `>= 15,000,000` bytes/sec on native RISC-V |
| Native `dual_auditor_v5 --verify` | `status == "OK"`, `status_code == 0`, `valid == true` |

### 4.5 WAL Verification with `dual_auditor_v5`

Copy each host's `.wal` file back to the audit node (or chain all three into a single `gate4c_native_parity.wal` without `--truncate`) and verify:

```sh
/tmp/savce_consolidation_v1/libsavce_core/bin/dual_auditor_v5 \
  --verify native_isa_bench/gate4c_native_parity.wal
```

Expected output fields:

- `"status": "OK"`  
- `"status_code": 0`  
- `"valid": true`  
- `"format": "SAV7"`  
- `"truncated_tail_bytes": 0`  
- `"first_bad_seq": -1`

To test crash-tail recovery on a copy of the WAL:

```sh
/tmp/savce_consolidation_v1/libsavce_core/bin/dual_auditor_v5 \
  --recover /path/to/corrupt_tail_copy.wal
```

---

## 5\. Gate 4D: Multi-Host `tc netem` & Asymmetric `iptables` Fault Injection

Deploy `filevisor_pngd` (port `18443`), `obs_bytesd` (port `18444`), `obs_rasterd` (port `18445`), `obs_a11yd` (port `18446`), and `effect_ownerd` (port `18447`) on the observer node (`PEER_IP`), and run the coordinator on the control node over interface `IFACE`.

### 5.1 Pre-Flight Dry Run (Unprivileged)

```sh
bash -n multihost_netem_chaos/run_gate4d_netem_chaos.sh
multihost_netem_chaos/run_gate4d_netem_chaos.sh \
  --dry-run \
  --iface eth0 \
  --peer-ip 10.42.0.20 \
  --bytes-port 18444 \
  --raster-port 18445 \
  --a11y-port 18446
```

Emits `multihost_netem_chaos/gate4d_netem_plan_dryrun.json` (`"contains_float": false`).

### 5.2 Live Privileged Execution (`CAP_NET_ADMIN` / root)

```sh
sudo multihost_netem_chaos/run_gate4d_netem_chaos.sh \
  --execute \
  --iface eth0 \
  --peer-ip 10.42.0.20 \
  --bytes-port 18444 \
  --raster-port 18445 \
  --a11y-port 18446 \
  --phase-dwell-sec 10
```

The harness enforces `trap cleanup EXIT` across all 4 deterministic phases:

1. **`netem_wan_impairment`**: `tc qdisc replace dev <IFACE> root netem delay 25ms 8ms distribution normal loss 5% duplicate 2% reorder 5%`  
2. **`asymmetric_partition_obs3`**: `iptables` chain `SAVCE_GATE4D_CHAOS` drops inbound/outbound TCP packets to `<PEER_IP>:18446` (`obs_a11yd`) while `obs_bytesd` (`18444`) and `obs_rasterd` (`18445`) remain live.  
3. **`asymmetric_partition_heal`**: Flushes `SAVCE_GATE4D_CHAOS`, restoring `obs_a11yd` connectivity and validating `HTTP 412` / ETag revision-pin reconciliation.  
4. **`cleanup_teardown`**: Removes `SAVCE_GATE4D_CHAOS` jumps/chain and runs `tc qdisc del dev <IFACE> root`.

### 5.3 Gate 4D Pass / Fail Thresholds

| Check | Pass Condition |
| :---- | :---- |
| Phase 1 (WAN impairment) | Coordinator completes mTLS observer fetches without silent corruption; WAL chain remains valid |
| Phase 2 (Asymmetric partition of `obs_a11yd`) | Sheaf \$H^1\$ obstruction / `UNKNOWN` predicate triggers fail-closed join; zero unauthorized effect commits |
| Phase 3 (Partition heal) | Stale revision pins rejected with `HTTP 412`; ETag reconciliation restores full 3-observer quorum |
| Phase 4 (Teardown) | `tc qdisc show dev <IFACE>` shows no `netem` qdisc; `iptables -L SAVCE_GATE4D_CHAOS` returns non-existent chain |
| Post-chaos WAL audit | `dual_auditor_v5 --verify <coordinator_wal>` returns `"status": "OK"`, `"valid": true` |

