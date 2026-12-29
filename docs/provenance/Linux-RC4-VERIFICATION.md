# Neutrino RC4 — 28 December 2026

Linux CMotive coverage now includes 24 managed operations and 15 constructor kinds. Added listbox/combo constructors, append/get item data, selected-index retrieval, virtual content sizing and clamped scroll offsets. Lists enforce 4096-item and 4 MiB text limits. Native/managed errors reject wrong control kinds, invalid indices and oversized native integer arguments.

A new regression exposed wheel input being ignored before the first paint. The list event handler now initializes scroll extents before input handling. A large-range UBSan test also reproduced signed overflow in scrollbar geometry; painting and drag calculations now use wide intermediates with clamped offsets. Both axes are exercised on tall/wide controls. The original failures and passing fixes are retained.

Actual native Linux x86_64/Xvfb validation:
- Ten release and ten ASan/UBSan native cases passed with core and Xft.
- Running EXZ code received injected native list selection, wheel scrolling and combo-popup selection with both backends; the existing button callback test also passed.
- Two managed oversized-index rejection cases failed as expected with explicit bounds diagnostics, without truncating to a native index.
- Four native CMotive cases passed; native compilation still lowers through C.
- 32 GUI launch/idle/graceful-close checks passed: 29 demos, rebuilt native/interpreted demos and a legacy RC3 EXZ demo on the RC4 private runtime.
- CMake build/install, GNU make for both libraries, and Autoconf/Automake build/distribution generation passed.

All seven callback families have an exercised Linux path across the tests. This is not callback completeness for every widget or a complete CMotive port. Combo dropdown scrolling and remaining typed controls/methods need review.

ASan leak detection was disabled. Strict leak/race/long-duration, IME/external clipboard, physical input, DPI/accessibility, manual visual acceptance, reproducibility and signing remain open. Native Windows/MSVC, Win32/ARM64, macOS/XQuartz and other Unix execution remain unavailable/unqualified.

Public C++ method signatures, themes and proprietary/third-party notices are preserved. Windows and the native compiler kit remain unchanged RC1 archives. Only the exact Neutrino-private P2-129 extension was rebuilt; the separately maintained interpreter project/continuation was untouched. Its profile still disables network/database providers. Native objects and interpreted EXZ packages remain separate.

Next: broaden per-widget control/method/event coverage, review Windows font/GDI reuse, and continue strict resource/input qualification on matching hosts.
