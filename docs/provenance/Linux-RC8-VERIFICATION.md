# RC8 bounded native painting stress

Adds a native pixel-oracle stress target (NEUTRINO_BUILD_TESTS) exercising one
through six nested scroll controls, resized viewport geometries, nonzero scroll
offsets, alternating themes, long unclipped text and reused GCs. It checks all
changed text pixels against the intersection of label and ancestor viewports,
requires visible text, detects asynchronous X errors and stale library-owned
clip mirrors, and repeatedly opens/closes displays to exercise font teardown.

Run neutrino_paint_stress [display-cycles], 1..1000, default 24, with a real X11
connection. Select NEUTRINO_X11_TEXT_BACKEND=xft or core. Raw RC8 evidence carries
actual cycle counts, durations and tested source/binary fingerprints. This is
bounded painting/resource stress, not strict heap leak, race, long-duration,
physical input/IME/clipboard or cross-platform qualification. No runtime/public
API/theme/notice bytes change; CMotive remains partial (Linux 35/15, Windows7/6).
The exact private interpreter RC6, native compiler RC1 and Windows RC5 remain
separate unchanged artifacts with their historical qualification only.
