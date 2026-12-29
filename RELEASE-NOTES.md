# Neutrino Windows 0.3.1-RC23

Ports the applicable independent Linux RC23 bindings and behavior to Win32:
35 binding operations, 19 constructors, queued callbacks, state/value/list APIs,
nested scroll parents and input coordinates, eligibility-aware focus, cancelled
capture, wide/saturating scroll arithmetic, stable extents, editor key ordering
and callback-time read-only transitions, LinkLabel and Separator orientation.
Retains the original Windows font/GDI cache and C++ API/header/assets/notices.

Ships fresh Windows x64 and native Windows ARM64 cross-builds, a full VS2022
solution with 41 projects and ARM64/x64/Win32 configurations, CMake/NMake/MinGW
build files, 31 GUI showcase/original demo targets and 8 native QA targets.
Exact target counts and compiler identities are recorded with the binaries.

ARM64 is the native target for Windows on Snapdragon X Plus. Compiled libraries
use LLVM-MinGW/libc++ on ARM64, GCC-MinGW/libstdc++ on x64; build the VS2022 solution
for native MSVC .lib files. No precompiled MSVC library is supplied.

Native Windows and Snapdragon runtime validation remains pending. Read
VERIFICATION.md and RC23-PORTING.md for implementation and validation boundaries.
