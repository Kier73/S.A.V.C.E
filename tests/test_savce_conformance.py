#!/usr/bin/env python3
"""Zero-dependency conformance & dual-auditor test suite for S.A.V.C.E."""
import pathlib
import re
import shutil
import subprocess
import sys
import unittest

ROOT = pathlib.Path(__file__).resolve().parent.parent


class TestSAVCEConformance(unittest.TestCase):
    def test_python_standalone_auditor(self):
        auditor = ROOT / "verifiers" / "audit_savce_receipts.py"
        res = subprocess.run([sys.executable, str(auditor)], capture_output=True, text=True, check=False)
        self.assertEqual(res.returncode, 0, msg=f"Python auditor failed: {res.stdout} {res.stderr}")
        self.assertIn("[AUDIT PASS]", res.stdout)

    def test_node_standalone_auditor(self):
        if shutil.which("node") is None:
            self.skipTest("node not on PATH")
        auditor = ROOT / "verifiers" / "audit_savce_receipts.mjs"
        res = subprocess.run(["node", str(auditor)], capture_output=True, text=True, check=False)
        self.assertEqual(res.returncode, 0, msg=f"Node auditor failed: {res.stdout} {res.stderr}")
        self.assertIn("[NODE AUDIT PASS]", res.stdout)

    def test_core_docs_and_math_ledger_present(self):
        required = [
            "00_SAVCE_Master_Index_and_Continuity_Log.md",
            "01_Theorem_Docs_and_Maps/SAVCE_Theorem_Compendium_v1.0.md",
            "01_Theorem_Docs_and_Maps/SAVCE_Cross_Substrate_Architecture_Map_v1.0.md",
            "EG2_Workspace_Swarm_SAVCE/SAVCE_Mathematics_Ledger/00_SAVCE_PIX_Pure_Mathematics_Formalization_v1.0.md",
            "libsavce_core/src/dual_auditor_v5.c",
            "libsavce_core/src/savce_wal_v2.c",
            "libsavce_core/include/savce_v2_bridge.h",
            "libsavce_core/src/savce_v2_bridge.c",
            "libsavce_core/ABI_BRIDGE_CONTRACT.md",
            "libsavce_core/src/eg2_runtime.c",
            "libsavce_core/src/vipc_transport.c",
            "libsavce_core/src/vlk_compactor.c",
            "libsavce_core/src/istar_holonomy.c",
            "libsavce_core/rtl/istar_holonomy.v",
            "libsavce_core/tests/test_v2_bridge.c",
        ]
        for rel in required:
            self.assertTrue((ROOT / rel).is_file(), msg=f"Missing required artifact: {rel}")

    def test_libsavce_core_c11_zero_float_source_purity(self):
        src_dir = ROOT / "libsavce_core"
        c_files = sorted(list(src_dir.rglob("*.c")) + list(src_dir.rglob("*.h")))
        self.assertGreaterEqual(len(c_files), 8)
        for cf in c_files:
            txt = cf.read_text(encoding="utf-8")
            code = re.sub(r"/\*.*?\*/", "", txt, flags=re.DOTALL)
            code = re.sub(r"//[^\n]*", "", code)
            self.assertNotRegex(code, r"\b(float|double)\b", msg=f"FP type in {cf.name}")
            self.assertNotIn("<math.h>", code, msg=f"math.h included in {cf.name}")

    def test_github_file_size_safety_under_50mb(self):
        limit = 50 * 1024 * 1024
        for p in ROOT.rglob("*"):
            if p.is_file() and ".git" not in p.parts:
                self.assertLess(p.stat().st_size, limit, msg=f"File >= 50 MiB: {p}")


if __name__ == "__main__":
    unittest.main()
