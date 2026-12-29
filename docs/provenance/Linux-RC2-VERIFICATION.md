# Neutrino RC2 progress — 28 December 2026

Implemented Xft clip propagation for library-owned X11 graphics contexts. Xft now receives the active clip rectangles and origin; clip resets and GC disposal remove mirrored state. If Xft cannot install its clip, rendering falls back to the clipped core renderer. Public C++ API, themes and license notices are unchanged. Windows remains the independent, unchanged RC1 package.

A pixel regression first reproduced overflow in RC1 at zero, one and two scroll levels. RC2 rendered 486 changed text pixels and zero pixels outside the label in each Xft case; core rendering also passed. This fixes library controls; custom controls installing raw Xlib clips remain outside the private mirroring mechanism.

Validation on native Linux x86_64 with Xvfb:
- Six release regressions passed: clipping, lifecycle/event fairness and CMotive binding, each with Xft and core fonts.
- Six ASan/UBSan cases passed with leak detection disabled. This is not a leak-check pass.
- All 29 GUI demos passed launch, idle CPU and graceful-close smoke checks.
- The native CMotive demo was regenerated through C, linked against RC2 libraries and smoke tested.
- CMake build/install and installed consumer, GNU make library build, Autoconf/Automake build and distribution generation passed.
- Source/binary manifests for all four recovered RC1 packages were verified before editing.

Production readiness remains incomplete. CMotive managed coverage, Windows font/GDI reuse, input/IME/clipboard stress, strict leak/race/long-duration checks, manual acceptance and native Windows/MSVC/Win32/ARM64/macOS/other Unix qualification remain open. RC1 optional native/interpreter kits retain their original IDs and qualification; RC2 evidence does not qualify their old static libraries. The new Linux package includes the rebuilt native demo as an additional binary.

The private interpreter project and its continuation were not changed. Its GUI/core profile still lacks full network/database provider parity. Native objects and EXZ code remain separate.

Next work: expand managed CMotive constructors/methods and event delivery with exact optional-kit changes and tests, then continue platform/resource/input qualification. No production or public deployment occurred.
