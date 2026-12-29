# RC23 C / CMotive bindings for Windows

The bridge exposes the same RC23 subset as Linux: 35 managed operations and
19 constructor kinds. The C ABI also exposes last-error diagnostics. It is a
partial bridge to the original C++ framework, not a complete language port.
The native declarations are in neutrino_c.h and the managed facade is
NeutrinoInterpreter.CMOT. See RC23-PORTING.md for the supported surface.

All GUI calls are owned by the session's creating thread. One session is live
at a time. Handles are validated by session and type, with bounded window/control,
text/list budgets, bounded event FIFO and explicit stale/foreign-thread errors.
Parent IDs may be windows or scroll-window controls in the same session; scroll
child coordinates are content-relative. Native callbacks enqueue data only.

Events: 1 click, 2 focus, 3 blur, 4 text, 5 selection, 6 key, 7 scroll; 0 empty.
Key arguments on Windows are virtual-key codes and modifier bits Shift=1,
Control=4, Alt=8. Polling snapshots a session event; the FIFO holds 1024 entries,
drops newest on overflow and records a cumulative drop counter.

C++/C consumers build NeutrinoCMotive and link Neutrino::NeutrinoCMotive.
Use the same C++ toolchain/runtime as the precompiled static libraries, or build
both libraries with MSVC from the supplied solution. RC23 showcase and native
bridge QA are separate VS2022 projects and CMake targets.

Native CMotive sources use the separately maintained native compiler, which
lowers through C. cmotive-integration/build-native.py can emit/compile against
the built framework with --windows and matching --cc/--cxx plus the compiler's
lib/Sys runtime headers. No compiler binary is included in these framework ZIPs.

The managed .CMOT facade needs a private runtime built with the reviewed host
extension. Matching host adapter and exact-P2-129 patch/application source are
under cmotive-integration/. No Windows interpreter/Parrot/EXZ runtime binary is
included or qualified. Native objects must not be embedded into EXZ packages.
The standalone interpreter project is unchanged.
