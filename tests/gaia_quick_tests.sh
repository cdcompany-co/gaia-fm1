#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-only
# Fast functional smoke tests for development; tests/run_tests.sh is the full suite.
set -euo pipefail
cd "$(dirname "$0")/.."
OUT=build/host-quick
mkdir -p "$OUT"
[ -f build/felucca.fwsc ] || { echo "Build the firmware first"; exit 1; }
CC_BIN="${CC:-cc}"
failed=0
test_case() {
    local name="$1"; shift
    echo "== $name"
    if "$CC_BIN" -O2 -w -Ibuild/gen -Ifirmware/src -Ifirmware/hal -o "$OUT/$name" "tests/$name.c" -lm; then
        "$OUT/$name" "$@" || failed=1
    else
        failed=1
    fi
}
test_case storage_test
test_case recovery_test
test_case arranger_test
test_case song_audio_test "$OUT/song-demo.wav"
test_case song_ui_test "$OUT/song-screen.ppm"
test_case song_arm_test
test_case studio_drums_test "$OUT/drum-styles.wav"
test_case hold_rec_test
test_case len_test
test_case drum_steal_test
test_case chop_attack_test
test_case knob_walk_test "$OUT"
test_case gaia_vis_test "$OUT"
test_case gaia_chord_test "$OUT"
test_case font_test
test_case project_test
test_case midi_uart_test
test_case encoder_test
test_case sample_pitch_test
test_case grain_release_test
if [[ "$failed" == 0 ]]; then
    echo "GAIA QUICK CHECKS PASSED (full validation not run)"
else
    echo "GAIA QUICK CHECKS FAILED"
    exit 1
fi
