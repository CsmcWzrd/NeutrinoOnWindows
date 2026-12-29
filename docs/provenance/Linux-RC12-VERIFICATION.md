# RC12 capture cancellation and primary-button correction

Eligibility loss of a captured target or registered placement ancestor now
cancels its gesture. Unmap, pointer-ungrab notification, close and destroy paths
cancel too. NotifyUngrab cancellation clears library button/scroll/slider/
splitter/list-header/text gesture state without committing a release. A bounded
per-window release fence suppresses stale core-button releases; wheel input does
not remove it, while a fresh press starts a new gesture. Ordinary captured drag
out-and-back remains supported. Button activation now uses Button1; wheel/middle/
right events do not activate a normal button. Focus callback invalidation is
rechecked before dispatching a press. Idempotent create preserves a live fence.

Public C++ headers/API, themes and notices are unchanged. Native tests reproduce
26 failed checks on RC11 and pass30 checks on the corrected build, across Xft/core.
A marked EXZ regression exercises a pending press, disable/restore, wheel events,
stale release and fresh click using the exact Neutrino-private P2-129 extension.
The private Parrot SDK is recovered from its pinned source ZIP and reviewed
patches; no separately maintained interpreter project or continuation is touched.

Coverage remains bounded: nested scroll-window forwarding, application-defined
controls, complex multi-button/reentrant input and OS-window focus/tab behavior
still need qualification. Native library controls use LeaveNotify/NotifyUngrab as
a cancellation signal; custom controls must cancel their own private gestures.
This is not a complete CMotive port: Linux remains35 operations/15 constructors,
Windows remains7/6 and cross-only. Native compilation still lowers through C;
private GUI/core network/database provider parity is incomplete. Native objects
and interpreted EXZ remain separate. Strict leaks/races/long-duration and other
native host gates remain open; actual evidence/fingerprints are supplied separately.

A deterministic external-window-destroy during paint now follows the client
DestroyNotify cleanup path. A scoped X error handler consumes only BadWindow/
BadDrawable for the exact destination window; unrelated resource errors are
forwarded to the previous application handler. The regression checks both paths.
This handler follows the existing single GUI-thread model; it does not qualify
arbitrary multi-thread Xlib callers. Fonts are released before their cache is
destroyed at process exit, and late Session/TLS teardown avoids destroyed maps.
A live-session std::exit regression covers fonts and a pending release fence.
The prior binaries fail both deterministic lifecycle tests with both backends.
Raw sanitizer discovery, baseline failures, corrected results and build manifests
are retained. ASan/UBSan disables leak detection because of the independently
recorded ptrace/LSan host failure; this is no leak or race-detector pass.
