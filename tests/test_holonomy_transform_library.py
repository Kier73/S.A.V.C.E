#!/usr/bin/env python3
"""5-Substrate Parity (Python, x86_64, aarch64, riscv64, 0-import wasm32) & Commutator Tests for SAVCE."""
from __future__ import annotations

import hashlib
import json
import pathlib
import shutil
import sys
import unittest

ROOT = pathlib.Path(__file__).resolve().parent.parent
VERIFIERS = ROOT / "verifiers"
if str(VERIFIERS) not in sys.path:
    sys.path.insert(0, str(VERIFIERS))

import audit_savce_receipts
import savce_holonomy_transform_lib as htl


class TestSAVCEHolonomyTransformLibrary(unittest.TestCase):
    def test_five_substrate_bit_exact_parity_and_23_of_23_permutation_detection(self):
        if shutil.which("node") is None:
            self.skipTest("node not on PATH")
        vec = [((i * 17 - 256) * 3) for i in range(64)]
        steps = [
            {"op": htl.SAVCE_TF_SIGNED_PERM, "param": 7, "step_tag": 1001},
            {"op": htl.SAVCE_TF_SYLVESTER_FWHT, "param": 0, "step_tag": 1002},
            {"op": htl.SAVCE_TF_FEISTEL_ARX_FWD, "param": 19, "step_tag": 1003},
            {"op": htl.SAVCE_TF_BITSET256_SIGNFLIP, "param": 42, "step_tag": 1004},
        ]
        res = htl.run_savce_holonomy_transform_library(
            {
                "input_vec": vec,
                "steps": steps,
                "run_wsl_3isa": True,
                "run_adversarial_audit": True,
            }
        )
        raw = json.dumps(res, sort_keys=True, separators=(",", ":"))
        self.assertFalse(audit_savce_receipts.raw_json_has_float_token(raw))
        self.assertEqual(res["status"], "verified")
        self.assertIs(res["contains_float"], False)
        self.assertEqual(res["table_sha256"], htl.CANONICAL_TABLE_SHA256)
        self.assertEqual(res["wasm_import_count"], 0)
        self.assertTrue(res["bit_exact_cross_substrate_parity"])
        self.assertTrue(res["rollback_exact"])
        self.assertEqual(res["adjacent_non_abelian"], 3)
        self.assertEqual(res["permutations_tested"], 23)
        self.assertEqual(res["permutations_detected"], 23)
        self.assertTrue(res["replay_detected"])
        if shutil.which("wsl") is not None:
            self.assertEqual(res["substrate_count"], 5)
            self.assertEqual(
                res["substrates_verified"],
                ["aarch64", "python", "riscv64", "wasm32", "x86_64"],
            )

    def test_sylvester_fwht_exact_parseval_and_scaled_involution(self):
        if shutil.which("node") is None:
            self.skipTest("node not on PATH")
        n = 64
        vec = [((i * 13 - 400) // 2) for i in range(n)]
        # Single FWHT -> exact Parseval ||H_n x||^2 == n * ||x||^2
        r1 = htl.execute_chain_wasm(
            htl.pack_chain_packet(vec, [{"op": htl.SAVCE_TF_SYLVESTER_FWHT, "param": 0, "step_tag": 1}])
        )
        e_in = (r1["energy_in_folded"]["hi32"] << 32) | r1["energy_in_folded"]["lo32"]
        e_out = (r1["energy_out_folded"]["hi32"] << 32) | r1["energy_out_folded"]["lo32"]
        self.assertEqual(e_out, n * e_in)

        # Double FWHT -> exact scaled involution H_n(H_n x) == n * x
        r2 = htl.execute_chain_wasm(
            htl.pack_chain_packet(
                vec,
                [
                    {"op": htl.SAVCE_TF_SYLVESTER_FWHT, "param": 0, "step_tag": 1},
                    {"op": htl.SAVCE_TF_SYLVESTER_FWHT, "param": 0, "step_tag": 2},
                ],
            )
        )
        self.assertEqual(r2["output_vec"], [v * n for v in vec])

    def test_exact_reversible_isometry_and_feistel_inversion_in_wasm(self):
        if shutil.which("node") is None:
            self.skipTest("node not on PATH")
        vec = [(i * 29 - 900) for i in range(64)]
        fwd_then_inv = [
            {"op": htl.SAVCE_TF_SIGNED_PERM, "param": 11, "step_tag": 10},
            {"op": htl.SAVCE_TF_BITSET256_SIGNFLIP, "param": 55, "step_tag": 20},
            {"op": htl.SAVCE_TF_FEISTEL_ARX_FWD, "param": 77, "step_tag": 30},
            {"op": htl.SAVCE_TF_FEISTEL_ARX_REV, "param": 77, "step_tag": 40},
            {"op": htl.SAVCE_TF_BITSET256_SIGNFLIP, "param": 55, "step_tag": 50},
            {"op": htl.SAVCE_TF_SIGNED_PERM_INV, "param": 11, "step_tag": 60},
        ]
        res = htl.execute_chain_wasm(htl.pack_chain_packet(vec, fwd_then_inv))
        self.assertEqual(res["status"], htl.SAVCE_HT_OK)
        self.assertEqual(res["output_vec"], vec)
        self.assertEqual(res["energy_in_folded"], res["energy_out_folded"])

    def test_capability_manifest_valid_15_keys(self):
        cap_path = ROOT / "capabilities" / "savce.holonomy-transform-library.capability.json"
        self.assertTrue(cap_path.is_file())
        raw = cap_path.read_text(encoding="utf-8")
        self.assertFalse(audit_savce_receipts.raw_json_has_float_token(raw))
        env = json.loads(raw)
        self.assertEqual(len(env.keys()), 15)
        self.assertEqual(env["schema"], "vl.capability-envelope.v1")
        for art in env["executable_artifacts"]:
            fp = ROOT / art["path"]
            self.assertTrue(fp.is_file(), msg=f"missing artifact {art['path']}")
            self.assertEqual(hashlib.sha256(fp.read_bytes()).hexdigest(), art["sha256"])


if __name__ == "__main__":
    unittest.main()
