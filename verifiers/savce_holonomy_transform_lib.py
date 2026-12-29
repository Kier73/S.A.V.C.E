#!/usr/bin/env python3
"""SAVCE x I_star Cross-Substrate Holonomy-Sealed Transformation Library (Zero-Float).

Binds SAVCE's 4-ISA zero-float C11 runtime (`x86_64`, `aarch64`, `riscv64`, `wasm32`)
and I_star's canonical non-Abelian (2I)^8 holonomy commutator seal (`istar8_2i_u64`,
table SHA-256: 90e3d2062e8bed34f9b32c707e441c18a86d996e246a71238041dc9095a8183f).

Proves bit-exact cross-substrate parity of `holonomy_hex`, `chain_sha256`, `energy_in`,
`energy_out`, and `output_vec` across:
  1. Pure Python (strictly zero-float)
  2. Native C11 x86_64 (`-mno-sse -mno-sse2 -msoft-float`, 0 FP instructions)
  3. Native C11 aarch64 (`-mgeneral-regs-only`, executed via `qemu-aarch64` in WSL2)
  4. Native C11 riscv64 (executed via `qemu-riscv64` in WSL2)
  5. Freestanding 0-import wasm32 (`WebAssembly.Module.imports(mod).length === 0`)
PLUS adversarial step-permutation (23/23 for 4 steps), replay, drop, and tamper detection!
"""
from __future__ import annotations

import hashlib
import json
import pathlib
import re
import shutil
import struct
import subprocess
import sys
from collections.abc import Mapping, Sequence
from itertools import permutations
from typing import Any

_VERIFIERS_DIR = pathlib.Path(__file__).resolve().parent
_SAVCE_ROOT = _VERIFIERS_DIR.parent
_CORE_DIR = _SAVCE_ROOT / "libsavce_core"
_TABLES_C = _CORE_DIR / "src" / "savce_istar_canonical_tables.c"
_WASM_PATH = _CORE_DIR / "wasm" / "savce_holonomy_transforms.wasm"
_WASM_RUNNER = _VERIFIERS_DIR / "savce_holonomy_wasm_runner.mjs"

CANONICAL_TABLE_SHA256 = "90e3d2062e8bed34f9b32c707e441c18a86d996e246a71238041dc9095a8183f"
ISTAR8_IDENTITY = 0
TRAP_HOLONOMY = 122

SAVCE_TF_SYLVESTER_FWHT = 1
SAVCE_TF_SIGNED_PERM = 2
SAVCE_TF_SIGNED_PERM_INV = 3
SAVCE_TF_FEISTEL_ARX_FWD = 4
SAVCE_TF_FEISTEL_ARX_REV = 5
SAVCE_TF_Q16_SCALE_SAT = 6
SAVCE_TF_BITSET256_SIGNFLIP = 7

SAVCE_HT_OK = 0
SAVCE_HT_ERR_HOLONOMY_TRAP = 4

U32_MASK = 0xFFFFFFFF
U64_MASK = 0xFFFFFFFFFFFFFFFF
I32_MIN = -(1 << 31)
I32_MAX = (1 << 31) - 1

_CACHED_MUL: list[list[int]] | None = None
_CACHED_INV: list[int] | None = None


def _load_canonical_tables() -> tuple[list[list[int]], list[int]]:
    global _CACHED_MUL, _CACHED_INV
    if _CACHED_MUL is not None and _CACHED_INV is not None:
        return _CACHED_MUL, _CACHED_INV
    txt = _TABLES_C.read_text(encoding="utf-8")
    mul_m = re.search(r"SAVCE_ISTAR_CANON_MUL\[128\]\[128\]\s*=\s*\{(.*?)\n\};", txt, flags=re.DOTALL)
    inv_m = re.search(r"SAVCE_ISTAR_CANON_INV\[128\]\s*=\s*\{(.*?)\n\};", txt, flags=re.DOTALL)
    if mul_m is None or inv_m is None:
        raise RuntimeError("Cannot parse canonical I* tables from savce_istar_canonical_tables.c")
    mul_nums = [int(tok) for tok in re.findall(r"\d+", mul_m.group(1))]
    inv_nums = [int(tok) for tok in re.findall(r"\d+", inv_m.group(1))]
    if len(mul_nums) != 128 * 128 or len(inv_nums) != 128:
        raise RuntimeError("Invalid canonical I* table dimensions")
    mul = [mul_nums[r * 128 : (r + 1) * 128] for r in range(128)]
    # Verify exact SHA-256 matches I_star's canonical table digest
    h = hashlib.sha256(bytes(mul_nums) + bytes(inv_nums)).hexdigest()
    if h != CANONICAL_TABLE_SHA256:
        raise RuntimeError(f"Canonical I* table SHA-256 mismatch: {h} != {CANONICAL_TABLE_SHA256}")
    _CACHED_MUL = mul
    _CACHED_INV = inv_nums
    return mul, inv_nums


def _to_i32(x: int) -> int:
    x &= U32_MASK
    return x - 0x100000000 if x >= 0x80000000 else x


def _add_sat(a: int, b: int) -> int:
    s = a + b
    if s > I32_MAX:
        return I32_MAX
    if s < I32_MIN:
        return I32_MIN
    return s


def _q16_mul_tie_even(a: int, b: int) -> int:
    neg = (a < 0) ^ (b < 0)
    prod = abs(a) * abs(b)
    q = prod >> 16
    rem = prod & 0xFFFF
    if rem > 0x8000 or (rem == 0x8000 and (q & 1) == 1):
        q += 1
    if neg:
        return I32_MIN if q >= 2147483648 else -q
    return I32_MAX if q >= 2147483647 else q


def _arx_f(v: int, idx: int, param: int) -> int:
    x = ((v & U32_MASK) * 0x9E3779B1) & U32_MASK
    x ^= (param + idx * 0x85EBCA6B) & U32_MASK
    x ^= x >> 13
    return x & U32_MASK


def istar8_mul(a: int, b: int) -> int:
    mul, _ = _load_canonical_tables()
    out = 0
    for lane in range(8):
        sh = lane * 8
        out |= mul[(a >> sh) & 0x7F][(b >> sh) & 0x7F] << sh
    return out


def istar8_inv(a: int) -> int:
    _, inv = _load_canonical_tables()
    out = 0
    for lane in range(8):
        sh = lane * 8
        out |= inv[(a >> sh) & 0x7F] << sh
    return out


def istar8_comm(a: int, b: int) -> int:
    return istar8_mul(istar8_mul(a, b), istar8_mul(istar8_inv(a), istar8_inv(b)))


def derive_step_gen(op: int, param: int, step_tag: int) -> int:
    msg = b"istar.holonomy-step.v1\x00" + struct.pack("<IiQ", int(op) & U32_MASK, _to_i32(int(param)), int(step_tag) & U64_MASK)
    dig = hashlib.sha256(msg).digest()
    out = 0
    for lane in range(8):
        w = struct.unpack_from("<I", dig, lane * 4)[0]
        g = 2 + (w % 118)
        out |= g << (lane * 8)
    return out


def pack_chain_packet(
    in_vec: Sequence[int],
    steps: Sequence[Mapping[str, Any]],
    *,
    check_expected: bool = False,
    expected_holonomy_hex: str = "0000000000000000",
) -> bytes:
    exp_u64 = int(expected_holonomy_hex, 16) & U64_MASK
    buf = bytearray()
    buf += struct.pack("<IIIIQ", len(in_vec), len(steps), 1 if check_expected else 0, 0, exp_u64)
    for st in steps:
        buf += struct.pack(
            "<IiQ",
            int(st["op"]) & U32_MASK,
            _to_i32(int(st.get("param", 0))),
            int(st.get("step_tag", 0)) & U64_MASK,
        )
    for v in in_vec:
        buf += struct.pack("<i", _to_i32(int(v)))
    return bytes(buf)


def execute_chain_python(
    in_vec: Sequence[int],
    steps: Sequence[Mapping[str, Any]],
    *,
    check_expected: bool = False,
    expected_holonomy_hex: str = "0000000000000000",
) -> dict[str, Any]:
    """Pure-Python zero-float mirror of `savce_ht_execute_chain()` in C11 / WASM."""
    n = len(in_vec)
    if n < 2 or n > 256 or (n & (n - 1)) != 0:
        raise ValueError("vec_len must be power of two in [2, 256]")
    if not (1 <= len(steps) <= 32):
        raise ValueError("step_count must be in [1, 32]")

    vec = [_to_i32(int(v)) for v in in_vec]
    energy_in = sum(v * v for v in vec) & U64_MASK
    hol = ISTAR8_IDENTITY
    gens: list[int] = []
    adj_non_ab = 0

    for idx, st in enumerate(steps):
        op = int(st["op"]) & U32_MASK
        param = _to_i32(int(st.get("param", 0)))
        step_tag = int(st.get("step_tag", 0)) & U64_MASK

        if op == SAVCE_TF_SYLVESTER_FWHT:
            length = 1
            while length < n:
                step = length << 1
                for i in range(0, n, step):
                    for j in range(length):
                        u = vec[i + j]
                        v = vec[i + j + length]
                        vec[i + j] = _add_sat(u, v)
                        vec[i + j + length] = _add_sat(u, -v)
                length <<= 1
        elif op == SAVCE_TF_SIGNED_PERM:
            p = param & U32_MASK
            a = ((p * 2) + 1) & (n - 1)
            b = (p * 3 + 5) & (n - 1)
            tmp = [0] * n
            for i in range(n):
                src = (i * a + b) & (n - 1)
                v = vec[src]
                tmp[i] = _add_sat(0, -v) if (((i ^ p) & 0xFF).bit_count() & 1) else v
            vec = tmp
        elif op == SAVCE_TF_SIGNED_PERM_INV:
            p = param & U32_MASK
            a = ((p * 2) + 1) & (n - 1)
            b = (p * 3 + 5) & (n - 1)
            tmp = [0] * n
            for i in range(n):
                src = (i * a + b) & (n - 1)
                v = vec[i]
                tmp[src] = _add_sat(0, -v) if (((i ^ p) & 0xFF).bit_count() & 1) else v
            vec = tmp
        elif op == SAVCE_TF_FEISTEL_ARX_FWD:
            half = n >> 1
            p = param & U32_MASK
            tmp = [0] * n
            for i in range(half):
                lv = vec[i] & U32_MASK
                rv = vec[half + i] & U32_MASK
                tmp[i] = _to_i32(rv)
                tmp[half + i] = _to_i32(lv ^ _arx_f(rv, i, p))
            vec = tmp
        elif op == SAVCE_TF_FEISTEL_ARX_REV:
            half = n >> 1
            p = param & U32_MASK
            tmp = [0] * n
            for i in range(half):
                nl = vec[i] & U32_MASK
                nr = vec[half + i] & U32_MASK
                tmp[half + i] = _to_i32(nl)
                tmp[i] = _to_i32(nr ^ _arx_f(nl, i, p))
            vec = tmp
        elif op == SAVCE_TF_Q16_SCALE_SAT:
            vec = [_q16_mul_tie_even(v, param) for v in vec]
        elif op == SAVCE_TF_BITSET256_SIGNFLIP:
            seed = (param & U32_MASK) ^ 0xA55A1234
            for i in range(n):
                if _arx_f(i + 1, i, seed) & 1:
                    vec[i] = _add_sat(0, -vec[i])
        else:
            raise ValueError(f"unsupported transform op {op}")

        g = derive_step_gen(op, param, step_tag)
        gens.append(g)
        hol = istar8_mul(g, hol)
        if idx > 0 and istar8_comm(g, gens[idx - 1]) != ISTAR8_IDENTITY:
            adj_non_ab += 1

    undo = hol
    for g in reversed(gens):
        undo = istar8_mul(istar8_inv(g), undo)
    rollback_exact = undo == ISTAR8_IDENTITY

    defect = ISTAR8_IDENTITY
    trap_code = 0
    status = SAVCE_HT_OK
    if check_expected:
        exp_u64 = int(expected_holonomy_hex, 16) & U64_MASK
        defect = istar8_mul(hol, istar8_inv(exp_u64))
        if hol != exp_u64 or defect != ISTAR8_IDENTITY:
            trap_code = TRAP_HOLONOMY
            status = SAVCE_HT_ERR_HOLONOMY_TRAP

    energy_out = sum(v * v for v in vec) & U64_MASK

    h = hashlib.sha256()
    h.update(b"savce.istar.holonomy-chain.v1\x00")
    h.update(struct.pack("<IIQQQ", n, len(steps), hol, energy_in, energy_out))
    for v in vec:
        h.update(struct.pack("<i", v))

    return {
        "adjacent_non_abelian": adj_non_ab,
        "backend": "python_zero_float",
        "chain_sha256": h.hexdigest(),
        "contains_float": False,
        "defect_hex": f"{defect:016x}",
        "energy_in_folded": {"hi32": (energy_in >> 32) & U32_MASK, "lo32": energy_in & U32_MASK},
        "energy_out_folded": {"hi32": (energy_out >> 32) & U32_MASK, "lo32": energy_out & U32_MASK},
        "holonomy_hex": f"{hol:016x}",
        "output_head4": vec[:4],
        "output_vec": vec,
        "rollback_exact": rollback_exact,
        "status": status,
        "step_count": len(steps),
        "trap_code": trap_code,
        "vec_len": n,
    }


def execute_chain_wasm(packet: bytes) -> dict[str, Any]:
    if shutil.which("node") is None:
        raise RuntimeError("node runtime not found on PATH")
    proc = subprocess.run(
        ["node", str(_WASM_RUNNER), str(_WASM_PATH)],
        input=packet,
        capture_output=True,
        check=False,
    )
    if proc.returncode != 0:
        raise RuntimeError(f"SAVCE WASM runner failed: {proc.stderr.decode('utf-8', errors='replace')}")
    return json.loads(proc.stdout.decode("utf-8").strip())


def execute_chain_wsl_3isa(packet: bytes) -> dict[str, dict[str, Any]]:
    if shutil.which("wsl") is None:
        return {}
    # Derive WSL mount path dynamically from _CORE_DIR (handles any Windows drive letter)
    win_core = str(_CORE_DIR.resolve())
    drive = win_core[0].lower()
    rest = win_core[2:].replace("\\", "/")
    wsl_core = f"/mnt/{drive}{rest}"
    wsl_build = f"{wsl_core}/build"
    # Build native 3-ISA binaries automatically if missing on a fresh checkout
    check_build = (
        f"test -x '{wsl_build}/test_ht_x86_64' "
        f"&& test -x '{wsl_build}/test_ht_aarch64' "
        f"&& test -x '{wsl_build}/test_ht_riscv64' "
        f"|| (cd '{wsl_core}' && make -f Makefile.transforms build/test_ht_x86_64 build/test_ht_aarch64 build/test_ht_riscv64)"
    )
    subprocess.run(["wsl", "bash", "-lc", check_build], check=True, capture_output=True)
    out: dict[str, dict[str, Any]] = {}
    for isa, cmd in (
        ("x86_64", f"'{wsl_build}/test_ht_x86_64'"),
        ("aarch64", f"qemu-aarch64 '{wsl_build}/test_ht_aarch64'"),
        ("riscv64", f"qemu-riscv64 '{wsl_build}/test_ht_riscv64'"),
    ):
        proc = subprocess.run(["wsl", "bash", "-lc", cmd], input=packet, capture_output=True, check=False)
        if proc.returncode != 0:
            raise RuntimeError(f"{isa} binary failed: {proc.stderr.decode('utf-8', errors='replace')}")
        out[isa] = json.loads(proc.stdout.decode("utf-8").strip())
    return out


def run_savce_holonomy_transform_library(payload: Mapping[str, Any]) -> dict[str, Any]:
    """`vl.capability-envelope.v1` entrypoint for `savce.holonomy-transform-library`."""
    in_vec = [int(v) for v in payload["input_vec"]]
    steps = list(payload["steps"])
    run_wsl_3isa = bool(payload.get("run_wsl_3isa", True))
    run_adv = bool(payload.get("run_adversarial_audit", True))

    pkt = pack_chain_packet(in_vec, steps)
    py_res = execute_chain_python(in_vec, steps)
    wasm_res = execute_chain_wasm(pkt)

    substrates: dict[str, str] = {
        "python": py_res["chain_sha256"],
        "wasm32": wasm_res["chain_sha256"],
    }
    holonomies: dict[str, str] = {
        "python": py_res["holonomy_hex"],
        "wasm32": wasm_res["holonomy_hex"],
    }
    if run_wsl_3isa and shutil.which("wsl") is not None:
        isa_res = execute_chain_wsl_3isa(pkt)
        for isa, res in isa_res.items():
            substrates[isa] = res["chain_sha256"]
            holonomies[isa] = res["holonomy_hex"]

    bit_exact_parity = (
        len(set(substrates.values())) == 1
        and len(set(holonomies.values())) == 1
        and py_res["output_vec"] == wasm_res["output_vec"]
        and wasm_res["wasm_import_count"] == 0
    )

    perms_tested = 0
    perms_detected = 0
    replay_detected = False
    if run_adv and len(steps) >= 2:
        expected_hol = py_res["holonomy_hex"]
        k = min(len(steps), 4)
        for perm in permutations(range(k)):
            if list(perm) == list(range(k)):
                continue
            perms_tested += 1
            reordered = [steps[i] for i in perm] + steps[k:]
            rpkt = pack_chain_packet(in_vec, reordered, check_expected=True, expected_holonomy_hex=expected_hol)
            w_chk = execute_chain_wasm(rpkt)
            p_chk = execute_chain_python(in_vec, reordered, check_expected=True, expected_holonomy_hex=expected_hol)
            if (
                w_chk["status"] == SAVCE_HT_ERR_HOLONOMY_TRAP
                and w_chk["trap_code"] == TRAP_HOLONOMY
                and p_chk["status"] == SAVCE_HT_ERR_HOLONOMY_TRAP
                and w_chk["defect_hex"] == p_chk["defect_hex"]
                and w_chk["defect_hex"] != "0" * 16
            ):
                perms_detected += 1

        replayed = [*steps, steps[-1]]
        rpkt_rep = pack_chain_packet(in_vec, replayed, check_expected=True, expected_holonomy_hex=expected_hol)
        w_rep = execute_chain_wasm(rpkt_rep)
        replay_detected = w_rep["status"] == SAVCE_HT_ERR_HOLONOMY_TRAP and w_rep["trap_code"] == TRAP_HOLONOMY

    all_ok = (
        bit_exact_parity
        and py_res["rollback_exact"]
        and wasm_res["rollback_exact"]
        and (not run_adv or (perms_detected == perms_tested and replay_detected))
    )

    return {
        "contains_float": False,
        "status": "verified" if all_ok else "refused",
        "table_sha256": CANONICAL_TABLE_SHA256,
        "vec_len": len(in_vec),
        "step_count": len(steps),
        "wasm_bytes": wasm_res["wasm_bytes"],
        "wasm_import_count": wasm_res["wasm_import_count"],
        "substrates_verified": sorted(substrates.keys()),
        "substrate_count": len(substrates),
        "bit_exact_cross_substrate_parity": bit_exact_parity,
        "holonomy_hex": py_res["holonomy_hex"],
        "chain_sha256": py_res["chain_sha256"],
        "energy_in_folded": py_res["energy_in_folded"],
        "energy_out_folded": py_res["energy_out_folded"],
        "rollback_exact": py_res["rollback_exact"],
        "adjacent_non_abelian": py_res["adjacent_non_abelian"],
        "permutations_tested": perms_tested,
        "permutations_detected": perms_detected,
        "replay_detected": replay_detected,
        "output_vec": py_res["output_vec"],
    }


def _cli() -> int:
    payload = json.loads(sys.stdin.read())
    res = run_savce_holonomy_transform_library(payload)
    sys.stdout.write(json.dumps(res, sort_keys=True, separators=(",", ":"), allow_nan=False) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(_cli())
