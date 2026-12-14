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
