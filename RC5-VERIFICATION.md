# Neutrino RC5 — 28 December 2026

Implemented bounded Windows font reuse in seven drawing/measurement paths. A thread-local cache holds at most 64 resident font entries. Shared leases keep fonts alive during selection, including eviction and cache clearing. Scoped selection restoration runs before the final font lease can release the GDI object, including exception unwinding. Application shutdown clears cache residency. The existing fallback UI-font ownership and normal/H1-H7 font requests are preserved.

Actual native Linux x86_64 testing of the production portable cache policy passed release and ASan/UBSan checks: 10,000 reuse hits, 10,000 churn keys, LRU/failure/clear/pinned lifetimes and 256 style keys. All 10,005 fake resources were destroyed. These are policy tests, not Windows GDI tests or a leak-check pass; leak detection was disabled.

Cross-built only: 30 Windows x64 demos, both libraries, four QA executables, a rebuilt CMotive native demo and an installed consumer. All 32 existing VS2022 project XML/source references validate. NMake dependencies now include the private cache headers and offer test-build. No native MSVC/NMake build or Windows execution occurred.

New Windows QA covers pinned GDI font lifetimes through eviction/clear/exception and selection restoration. The renderer QA exercises eight font styles across repeated warmed paints. These executables are unexecuted; actual GDI object counts, rendering, performance and native leak behavior remain open. Run binary/Windows-x64-cross/run-native-qa.cmd only on a matching Windows host, or configure CMake natively and run ctest.

Public C++ headers, themes, assets and existing license notices remain byte-identical. The independent Linux RC4 package, RC4 private GUI/core interpreter and RC1 native compiler kit remain unchanged, with their original IDs/digests and historical qualification. The native compiler still lowers through C; no complete CMotive port or full interpreter provider parity is claimed.

Production readiness remains incomplete: native Windows/MSVC/Win32/ARM64, macOS/XQuartz/other Unix; actual GDI/resource/input/IME/clipboard/DPI/accessibility acceptance; strict leak/race/long-duration qualification; reproducibility and signing. Further brush/pen resource reuse and per-widget CMotive coverage also remain open.
