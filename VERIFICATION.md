# Windows RC23 verification scope — 29 December 2026

Both supplied architectures are freshly cross-compiled from the same updated
Windows source. The binaries are not copied from RC5. All original demos,
new RC23 showcase, both libraries and native regression executables are rebuilt.

Performed here:

- Release compile/link with GCC-MinGW for Windows x64 and LLVM-MinGW for Windows
  ARM64. Inspect the per-architecture build receipt for versions and PE identities.
- CMake install plus separately compiled relocated imported-target consumers.
- Validate all VS2022 project XML, local source/header/project references and
  Debug/Release x Win32/x64/ARM64 solution configuration mappings.
- 22 source-distribution regression cases pass.
- Native Linux ASan/UBSan execution of the exact Windows production coordinate
  policy passes 2401 boundary combinations plus int64 saturation checks.
- Native Linux ASan/UBSan execution of the retained portable font-resource cache
  policy passes 10000 hits, 10000 churn keys, pinned/eviction/failure/clear paths
  and 256 style keys; all 10005 fake resources are destroyed.
- Inspect every packaged executable/DLL for the requested PE machine type and
  ensure non-system runtime imports are bundled with the correct architecture.
- Exact source/binary manifests and archive CRC/content verification.

The policy tests do not call Win32 or GDI. ASan uses detect_leaks=0; there is no
strict leak-check pass. Native GUI, font/GDI, bridge, nested input, editor,
separator-pixel and control-boundary suites are compiled for both architectures
and shipped in qa/, but have NOT been executed on Windows here. Wine 10 aborts
during runtime initialization with an invalid-pointer diagnostic, before any
Neutrino executable runs. No compatibility-execution pass is claimed.

MSVC/NMake execution, native Snapdragon X Plus/Windows ARM64 and x64 acceptance,
physical input/IME, external clipboard, DPI/accessibility, visual acceptance,
strict leak/race/long-duration testing, signing, compiled binary reproducibility,
and installer/distribution acceptance remain open. This is a release candidate,
not a production-readiness certification. The source-only Win32 configuration
also remains unexecuted and has no supplied binary ZIP.

Historical notes in docs/provenance are retained for traceability and do not
transfer their earlier Linux or Windows policy results to this build.
