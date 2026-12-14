"""Benchmark B3 Tests: SAVCE Gate 2A `.gtnd` 2I-Sheaf Polyploid Overlays (0% Forgetting)."""

from __future__ import annotations

import sys
from pathlib import Path

_SAVCE_VER = Path(__file__).resolve().parents[1] / "verifiers"
if str(_SAVCE_VER) not in sys.path:
    sys.path.insert(0, str(_SAVCE_VER))

from gtnd_polyploid_gate2a import GTNDPolyploidGate2A, Q16_ONE, SAV7_WAL_RECORD_BYTES


def test_b3_zero_forgetting_on_overlapping_tasks_text_vision_audio() -> None:
    """Overlapping tasks with opposite weight signs MUST yield 0.0% forgetting & 100% accuracy."""
    base = [0] * 16
    engine = GTNDPolyploidGate2A(base)
    base_sha_before = engine.base_sha256

    # Overlapping coordinate space: Task A (Text) wants +w, Task B (Vision) wants -w (100% overlap/conflict!),
    # Task C (Audio) wants alternating sign on the EXACT SAME 16 coordinates!
    w_text = [Q16_ONE] * 16
    w_vision = [-Q16_ONE] * 16
    w_audio = [Q16_ONE if (i % 2 == 0) else -Q16_ONE for i in range(16)]

    # 8 probe vectors per task
    x_text = [[Q16_ONE if (j % 2 == 0) else (Q16_ONE >> 1) for j in range(16)] for _ in range(8)]
    y_text = [1] * 8
    x_vision = [[Q16_ONE if (j % 2 == 0) else (Q16_ONE >> 1) for j in range(16)] for _ in range(8)]
    y_vision = [-1] * 8
    x_audio = [[Q16_ONE if (j % 2 == 0) else -Q16_ONE for j in range(16)] for _ in range(8)]
    y_audio = [1] * 8

    # 1. Learn Text (Task A)
    r_text = engine.admit_task_overlay("text_24l", w_text)
    assert r_text["admitted"] is True
    assert r_text["wal_record_bytes"] == SAV7_WAL_RECORD_BYTES
    acc_text_before = engine.predict_sign_accuracy_ppm("text_24l", x_text, y_text)
    assert acc_text_before == 1_000_000

    # 2. Learn overlapping contradictory Vision (Task B) — static Fisher drops this to ~44.1%!
    r_vis = engine.admit_task_overlay("vision_16l", w_vision)
    assert r_vis["admitted"] is True
    assert r_vis["wal_record_bytes"] == SAV7_WAL_RECORD_BYTES

    # 3. Learn overlapping Audio (Task C)
    r_aud = engine.admit_task_overlay("audio_12l", w_audio)
    assert r_aud["admitted"] is True

    # 4. Verify 0.0% forgetting on ALL prior tasks + immutable base!
    acc_text_after = engine.predict_sign_accuracy_ppm("text_24l", x_text, y_text)
    acc_vis_after = engine.predict_sign_accuracy_ppm("vision_16l", x_vision, y_vision)
    acc_aud_after = engine.predict_sign_accuracy_ppm("audio_12l", x_audio, y_audio)
    forgetting_ppm = acc_text_before - acc_text_after

    assert forgetting_ppm == 0, f"Expected 0% forgetting, got {forgetting_ppm} ppm"
    assert acc_text_after == 1_000_000
    assert acc_vis_after == 1_000_000
    assert acc_aud_after == 1_000_000
    assert engine.base_sha256 == base_sha_before
    assert engine.effective_weights(None) == tuple(base)
    assert engine.wal_count == 3


def test_b3_adversarial_sheaf_h1_contradiction_refused() -> None:
    """Adversarial overlay with H^1 coboundary contradiction MUST be refused fail-closed."""
    engine = GTNDPolyploidGate2A([Q16_ONE] * 16)
    res = engine.admit_task_overlay("adversarial_poison", [-Q16_ONE] * 16, contradiction_ppm=250_000)
    assert res["admitted"] is False
    assert res["reason"] == "SHEAF_H1_OBSTRUCTION_REFUSED"
    assert engine.active_slots == 0
    assert engine.wal_count == 0


def test_mt1_skill_cartridge_compose_conflict_refusal_and_clean_revocation() -> None:
    """MT-1: Composable .gtnd Skill Cartridges verify H^1==0 on mount, refuse conflicts, and revoke cleanly."""
    base = [Q16_ONE] * 12
    engine = GTNDPolyploidGate2A(base)
    base_sha = engine.base_sha256
    assert engine.verify_base_binding(base_sha) is True
    assert engine.verify_base_binding("0" * 64) is False

    # Disjoint domain skill cartridges: tax_code [0..3], internal_codebase [4..7], medical [8..11]
    w_tax = [Q16_ONE + (Q16_ONE >> 1) if i < 4 else Q16_ONE for i in range(12)]
    w_code = [Q16_ONE + (Q16_ONE >> 2) if 4 <= i < 8 else Q16_ONE for i in range(12)]
    w_med = [Q16_ONE - (Q16_ONE >> 2) if 8 <= i < 12 else Q16_ONE for i in range(12)]
    # Conflicting cartridge that opposes tax_code on the exact same coordinates [0..3]
    w_tax_conflict = [Q16_ONE - (Q16_ONE >> 1) if i < 4 else Q16_ONE for i in range(12)]

    r1 = engine.admit_task_overlay("tax_code", w_tax)
    r2 = engine.admit_task_overlay("internal_codebase", w_code)
    r3 = engine.admit_task_overlay("medical_specialty", w_med)
    r4 = engine.admit_task_overlay("tax_code_contradiction", w_tax_conflict)
    assert all(r["admitted"] is True for r in (r1, r2, r3, r4))
    assert engine.active_slots == 4

    # Orthogonal cartridges compose cleanly with H^1 == 0
    comp_ok = engine.compose_overlays(["tax_code", "internal_codebase", "medical_specialty"])
    assert comp_ok["composed"] is True
    assert comp_ok["contains_float"] is False
    assert comp_ok["sheaf_h1_ppm"] == 0
    assert comp_ok["base_sha256"] == base_sha
    assert comp_ok["composed_weights_q16"][:4] == tuple(w_tax[:4])
    assert comp_ok["composed_weights_q16"][4:8] == tuple(w_code[4:8])
    assert comp_ok["composed_weights_q16"][8:12] == tuple(w_med[8:12])

    # Conflicting cartridges fail closed at composition time (H^1 != 0)
    comp_bad = engine.compose_overlays(["tax_code", "tax_code_contradiction"], max_h1_ppm=50_000)
    assert comp_bad["composed"] is False
    assert comp_bad["reason"] == "SHEAF_H1_COMPOSITION_CONFLICT"
    assert comp_bad["sheaf_h1_ppm"] > 50_000

    # Clean revocation emits 168-byte SAV7 WAL64 record and leaves base + other cartridges intact
    rev = engine.revoke_task_overlay("tax_code_contradiction")
    assert rev["revoked"] is True
    assert rev["wal_record_bytes"] == SAV7_WAL_RECORD_BYTES
    assert rev["base_intact"] is True
    assert rev["active_slots"] == 3
    assert engine.effective_weights(None) == tuple(base)
    assert engine.effective_weights("tax_code") == tuple(w_tax)

    # Revoking an unmounted cartridge fails closed cleanly
    rev_missing = engine.revoke_task_overlay("nonexistent_cartridge")
    assert rev_missing["revoked"] is False
    assert rev_missing["reason"] == "CARTRIDGE_NOT_MOUNTED"

    # Mounting a new cartridge post-revocation gets a monotonic non-colliding slot_id
    r5 = engine.admit_task_overlay("legal_compliance", w_med)
    assert r5["admitted"] is True
    assert r5["slot_id"] == 4


def test_mt1_regression_int32_min_revoke_and_small_opposing_deltas_conflict() -> None:
    """Regression: INT32_MIN delta revocation must not crash struct.pack, and small opposing
    deltas (< 256 in Q16.16) must NOT underflow cosine_ppm_q16 to 0."""
    # 1. INT32_MIN delta admission + clean revocation without struct.error
    eng_min = GTNDPolyploidGate2A([0, 0, 0, 0])
    r_min = eng_min.admit_task_overlay("min_i32_cartridge", [-(1 << 31), 0, 0, 0])
    assert r_min["admitted"] is True
    rev_min = eng_min.revoke_task_overlay("min_i32_cartridge")
    assert rev_min["revoked"] is True
    assert rev_min["wal_record_bytes"] == SAV7_WAL_RECORD_BYTES
    assert rev_min["base_intact"] is True

    # 2. Small directly opposing deltas (+200 vs -200) MUST trigger H^1 composition conflict
    eng_small = GTNDPolyploidGate2A([0, 0, 0, 0])
    eng_small.admit_task_overlay("pos_small", [200, 0, 0, 0])
    eng_small.admit_task_overlay("neg_small", [-200, 0, 0, 0])
    comp = eng_small.compose_overlays(["pos_small", "neg_small"], max_h1_ppm=50_000)
    assert comp["composed"] is False
    assert comp["reason"] == "SHEAF_H1_COMPOSITION_CONFLICT"
    assert comp["sheaf_h1_ppm"] == 1_000_000
