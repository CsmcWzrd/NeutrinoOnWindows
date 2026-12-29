# RC9 CMotive/native focus callback correction

Focus/blur callbacks previously followed pointer hover rather than actual
window-routed control focus. Window focus transitions now publish control state
before callbacks and emit blur then focus once per change. Repeated clicks,
hover and pointer leave do not generate spurious focus events. Disabled/hidden
controls remain excluded by hit testing. The public C++ header/API, themes and
notices are preserved. This is a callback behavior correction, not a new
constructor or managed method: Linux remains partial at 35 operations/15 kinds;
Windows remains the independent RC5 cross-built candidate at 7/6.

The native regression reproduces four failed checks on RC8. The new marked
managed EXZ regression checks ordered focus/blur in a running private runtime.
The exact P2-129 Neutrino-private source is copied and verified before rebuilding
against these GUI sources; standalone interpreter source/continuation is untouched.
The native compiler still lowers via C; providers remain off and full network/
database parity is not claimed. Native objects and managed EXZ stay separate.

Raw evidence carries actual tests and exact source/binary fingerprints. Earlier
stress/sanitizer/platform results remain bound to their historical artifacts.
This iteration does not establish OS-window-manager focus semantics, tab/focus
navigation, automatic focus eviction on setters, strict leaks/races/long-duration,
physical input/IME/clipboard/DPI/accessibility, or native Windows/macOS/Unix gates.
