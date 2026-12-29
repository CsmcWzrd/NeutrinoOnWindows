# Neutrino RC6 — 28 December 2026

Linux CMotive now exposes 35 managed operations and 15 constructor kinds. Added state/value/checked/count/scroll queries, bounded slider/spinner ranges, slider orientation and list selection-mode control. Signed numeric values are preserved; wrong kinds and invalid ranges produce diagnostics.

Fixed three input semantics issues: lists now honor their existing single-select setting; wheel releases do not select list rows or close/select combo popups; actual combo offset changes emit scroll callbacks, without duplicate callbacks at clamps. The pinned RC4 library fails the six direct behavioral checks; the RC6 library passes all six. This represents three underlying issues, not six independent bugs.

Actual Linux x86_64/Xvfb evidence:
- 14 release and 14 ASan/UBSan native cases passed across core/Xft.
- Six native CMotive regression cases passed, compiled through C.
- A running EXZ test validates signed state/range methods, injected Ctrl-click single/multi-selection, complete combo wheel press/release sequences and popup selection with both backends.
- Existing EXZ button/list/scroll regressions passed; four expected-error cases reject oversized indices and out-of-contract ranges.
- 32 GUI launch/idle/graceful-close checks passed: 29 demos, rebuilt native/interpreted demos and a legacy RC4 EXZ demo on the new runtime.
- CMake build/install, both GNU make libraries and Autoconf/Automake build/distribution generation passed.

ASan leak detection was disabled. No strict leak/race/long-duration or physical input/IME/clipboard/DPI/accessibility/manual visual qualification is claimed. Managed coverage is still partial; other widgets and per-widget semantics remain open.

Public C++ header bytes, theme assets and license notices are preserved. Windows stays the exact RC5 cross-built candidate, with native GDI/MSVC/Win32/ARM64 execution still open. macOS/XQuartz and other Unix native qualification are also open.

Only a fresh exact P2-129 Neutrino-private GUI/core source copy was patched/rebuilt. The standalone interpreter project and continuation were not touched. Network/database providers remain disabled; neither full provider parity nor direct PCC generation is claimed. Native object files and interpreted EXZ packages remain separate.

Next: expand remaining typed controls/methods and per-widget callbacks, and continue resource/input qualification on suitable genuine hosts.
