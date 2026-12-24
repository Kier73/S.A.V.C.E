#!/usr/bin/env python3
"""Zero-import standalone SAVCE receipt & MANIFEST.json auditor (Python stdlib only).

Enforces SAVCE Theorem T-06 raw-token JSON float rejection across all certified
stage/gate receipts and verifies MANIFEST.json domain-separated SHA-256 integrity.
"""
from __future__ import annotations
import hashlib
import json
import pathlib
import sys


def raw_json_has_float_token(raw_text: str) -> bool:
    in_str = esc = False
    i, n = 0, len(raw_text)
    while i < n:
        ch = raw_text[i]
        if in_str:
            if esc:
                esc = False
            elif ch == "\\":
                esc = True
            elif ch == '"':
                in_str = False
            i += 1
            continue
        if ch == '"':
            in_str = True
            i += 1
            continue
        if ch == "-" or ("0" <= ch <= "9"):
            j = i
            while j < n and raw_text[j] in "0123456789eE.+-":
                j += 1
            tok = raw_text[i:j]
            if "." in tok or "e" in tok or "E" in tok:
                return True
            i = j
            continue
        i += 1
    return False


def canonical_json(obj) -> str:
    return json.dumps(obj, sort_keys=True, separators=(",", ":"), ensure_ascii=True, allow_nan=False)


def main() -> int:
    root = pathlib.Path(__file__).resolve().parent.parent
    external_dependency_dirs = {"I_star", "VLD Genomic-Algebra"}

    def is_external_dependency(path: pathlib.Path) -> bool:
        return any(part in external_dependency_dirs for part in path.relative_to(root).parts)

    # External source checkouts are imported as dependencies, not SAVCE-owned
    # certification artifacts. Their receipt policies are audited upstream.
    certs = sorted(p for p in root.rglob("*final_audit_certification.json")
                   if not is_external_dependency(p))
    receipts = sorted(p for p in root.rglob("*_receipt.json")
                      if not is_external_dependency(p))
    targets = sorted(set(certs) | set(receipts))
    if not targets:
        print("FAIL: no SAVCE certification or stage receipts found")
        return 1

    for p in targets:
        raw = p.read_text(encoding="utf-8")
        if raw_json_has_float_token(raw):
            print(f"FAIL: MALFORMED_FLOAT_RECEIPT_EXCEPTION in {p.relative_to(root)}")
            return 1
        obj = json.loads(raw)
        if "contains_float" in obj and obj["contains_float"] is not False:
            print(f"FAIL: contains_float != false in {p.relative_to(root)}")
            return 1

    print(
        f"[AUDIT PASS] {len(targets)}/{len(targets)} SAVCE certification & stage receipts "
        f"({len(certs)} final_audit_certification + {len(receipts)} *_receipt) strictly zero-float (T-06)."
    )

    mf = root / "MANIFEST.json"
    if mf.exists():
        raw_mf = mf.read_text(encoding="utf-8")
        if raw_json_has_float_token(raw_mf):
            print("FAIL: float token in MANIFEST.json")
            return 1
        data = json.loads(raw_mf)
        if data.get("contains_float") is not False:
            print("FAIL: MANIFEST.json contains_float != false")
            return 1
        schema = data["schema"]
        claimed = data["manifest_sha256"]
        core = {k: v for k, v in data.items() if k != "manifest_sha256"}
        actual = hashlib.sha256(
            schema.encode("ascii") + b"\x00" + canonical_json(core).encode("ascii")
        ).hexdigest()
        if actual != claimed:
            print(f"FAIL: MANIFEST.json digest mismatch {actual} != {claimed}")
            return 1
        for entry in data["files"]:
            fp = root / entry["path"]
            if not fp.exists():
                print(f"FAIL: missing manifest file {entry['path']}")
                return 1
            if fp.stat().st_size != entry["bytes"]:
                print(f"FAIL: byte size drift on {entry['path']}")
                return 1
            if hashlib.sha256(fp.read_bytes()).hexdigest() != entry["sha256"]:
                print(f"FAIL: SHA-256 drift on {entry['path']}")
                return 1
        print(f"[AUDIT PASS] MANIFEST.json verified ({data['file_count']} files, SHA-256={actual[:16]}...).")

    return 0


if __name__ == "__main__":
    sys.exit(main())
