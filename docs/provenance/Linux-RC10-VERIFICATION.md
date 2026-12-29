# RC10 focus eviction and teardown lifetime correction

Focused controls now lose window-routed focus when disabled/hidden or when a
registered placement ancestor is disabled/hidden. Existing setter invalidation
reconciles eligibility without changing the public C++ API/header. Restoring
eligibility does not automatically restore focus. Window close and server
DestroyNotify clear focus and emit blur once, with state cleared before callbacks.
Bridge sessions close windows while callback targets/queues are still alive.

Native tests cover direct/ancestor state transitions, close, repeated close,
server destroy, repeated destroy, and focused bridge session teardown. A marked
managed EXZ test covers disabled/hidden state, reacquisition and WM close using
only the Neutrino-private exact P2-129 extension. Current source/binary manifests
and actual raw evidence are supplied separately. Prior fingerprints retain their
own tests. The standalone interpreter project/continuation is untouched.

Linux CMotive remains partial at35 managed operations/15 constructors; Windows
remains the independent cross-built RC5 package at7/6. Native compilation lowers
through C. The private GUI/core profile does not claim network/database provider
parity. Native objects and managed EXZ remain separate. Public headers, themes
and proprietary/third-party notices are preserved.

This does not qualify pointer-capture cancellation during a pending press,
keyboard/tab navigation, OS-window-manager focus, strict leaks/races/long-duration,
physical input/IME/clipboard/DPI/accessibility or native Windows/macOS/Unix gates.
