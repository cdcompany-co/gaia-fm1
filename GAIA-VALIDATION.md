# GAIA validation

Every push to dev or experimental compiles, packages, uploads a uniquely named candidate and runs the quick functional checks. Quick checks do not constitute a release approval. The full inherited regression suite remains intact in tests/run_tests.sh. Manually select **full** under Actions > Build GAIA Firmware > Run workflow, or run it on a pull request into main; pushes to main use full validation once this workflow is merged. Require a passing full run and real FM-1 testing before promoting a stable build. No branch protection changes have been made.

## Outstanding full-suite findings

Both runs [44](https://github.com/cdcompany-co/gaia-fm1/actions/runs/51236894648) and [45](https://github.com/cdcompany-co/gaia-fm1/actions/runs/51236903630) compiled and uploaded successfully but failed full validation. Song screen input and drawing checks passed after the host harness fix.

- Sequencer LEGATO recording flag assertion (investigate independently of visual changes).
- UI checks expect the inherited SONG section geometry, custom palette menu behavior and 13 visualizer styles. GAIA's intentional redesign requires review and updated behavior tests, not blanket skips.
- Four golden render hashes changed (GM kit, SAMPLE GM kit, four-track mix, slicer song); likely related to deliberate sample/cymbal edits. Audition before accepting new references. Audio health and voice/routing checks passed.
- Target instruction-cost checks exceeded the inherited budgets for SAMPLE, GRAIN, drums and the audio interrupt. Host threaded/chaos CPU budget checks also failed. Investigate and benchmark on hardware; do not raise budgets just to pass.
- Web tests: built-in palettes and backup object IDs disagree with firmware.
- Editor fuzz harness could not link due to missing FL_JEDEC_OK; the harness now includes the real flash-ID definitions; rerun full validation to confirm.
- The full test suite can take 20–25 minutes or longer. No test baseline has been changed.

Quick validation covers storage, recovery, arrangement, song UI, recording/hold and note lengths, drum behavior, encoder/knob behavior, project formats, MIDI parsing, fonts and sample/grain pitch/release. It does not cover all sequencer cases, full UI, reference audio hashes, CPU budgets, web protocol or sanitizer/soak tests. Outstanding failures remain release blockers until investigated.
