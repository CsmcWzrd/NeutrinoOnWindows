# RC13 nested scroll input and additive container binding

Window-routed input now resolves the actual control in nested scroll viewports.
Motion, presses and releases use content-relative coordinates at each level.
The existing window capture/focus fields hold the leaf, so child/ancestor hide or
disable cancels its gesture and emits leaf blur. Clipped content cannot receive
an activating release. Captured drags continue outside their bounds and return.
Wheel releases preserve an existing primary capture, while the established
outer-scroll wheel routing is retained. Ordinary LeaveNotify uses an explicit
crossing mode, and release callbacks can start a new gesture without old capture
cleanup erasing it. No public C++ header/layout/API or theme changes are made.

The Linux native/managed bridge adds kind16 (scroll window). The existing Control
parent parameter accepts a live window or same-session scroll-window ID.
Nested coordinates are explicitly content-relative, independent of the C++
ScrollWindow::add legacy absolute-position heuristic. Invalid/non-container/stale
parents, closed windows, layout guards and session/thread ownership remain
validated. The GUI-thread contract and window-only Show behavior are preserved.

The existing35 managed operations remain; Linux constructor coverage is now16,
Windows remains7 operations/6 constructors and cross-built only. This is partial
CMotive integration, not a complete port. Native lowering remains via C rather
than direct PCC. The optional exact Neutrino-private P2-129 GUI/core runtime is
rebuilt against these sources without modifying its935-file snapshot or the
standalone interpreter project/continuation. Private network/database provider
parity remains incomplete. Native objects and interpreted EXZ remain separate.

Raw before/after native, bridge and live-EXZ evidence and exact final fingerprints
are saved separately. Tests cover nested depths1..3, nonzero scroll offsets,
hover/key/focus/blur, child/ancestor eligibility, ungrab, clipping, slider capture,
wheel interleaving, a release callback starting another gesture, opaque parents,
actual painted/injected bridge input and nested-session teardown. This does not
qualify every control, popup/IME, arbitrary reentrancy/multi-button chord, system
focus or tab-navigation behavior. Direct ScrollWindow::handleXEvent invocation
outside Window routing is not changed or qualified by this implementation.

Strict leaks/races/long-duration and unavailable native-host gates remain open.
ASan/UBSan uses detect_leaks=0 because of the recorded host ptrace/LSan failure;
this is not a strict leak pass. No historical pass transfers to changed sources.
