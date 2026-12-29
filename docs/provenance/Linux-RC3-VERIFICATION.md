# Neutrino RC3 — 28 December 2026

Expanded the Linux CMotive binding from 7 to 19 managed operations and from 6 to 13 constructor kinds. Added visibility, enabled state, layout, checked state, numeric values, text snapshots, a nonblocking event pump and session-owned event polling. The FIFO holds 1024 events, drops newest on overflow and reports a cumulative counter. Native callback pointers never enter EXZ code. The session registry now synchronizes lookup/creation/removal to reject foreign-thread calls safely through close.

Actual Linux x86_64/Xvfb validation:
- Eight release and eight ASan/UBSan native cases passed across core/Xft, including clipping, lifecycle, the original bridge and extended binding.
- Interpreted regression passed with both backends. A separate live EXZ program received a native button callback, updated its caption and exited, with both backends.
- Native CMotive regression passed with both backends; the compiler still lowers through C.
- 32 launch/idle/graceful-close checks passed: 29 GUI demos, rebuilt native and interpreted demos, and the RC1 EXZ demo on the new private runtime.
- CMake build/install, GNU make for both libraries, and Autoconf/Automake build/distribution generation passed.
- Initial transient Xvfb resets were corrected by holding a harness connection open; final recorded cases all passed.

ASan leak detection was disabled. Strict leak/race/long-duration qualification remains open; targeted concurrent foreign-thread rejection is not a race-detector pass. Selection/scroll callback families are wired but remain unqualified end to end. Other control/method coverage, IME, clipboard, DPI/accessibility, manual visual acceptance and distribution/signing gates remain open.

The public C++ API, themes and license notices are unchanged. Windows stays an independent, unchanged RC1 package at 7 operations/6 constructors, with cross-build evidence only. Native Windows/MSVC, Win32/ARM64, macOS/XQuartz and other Unix execution remain open.

Only a fresh exact P2-129 source copy was patched for the Neutrino-private GUI/core runtime. The separately maintained interpreter project and continuation were not changed. Network/database providers remain disabled; no full provider parity or complete CMotive port is claimed. Native objects and interpreted EXZ packages remain separate.

Next: complete selection/scroll delivery and remaining typed controls/methods; continue Windows font/GDI reuse and input/resource qualification with genuine matching hosts.
