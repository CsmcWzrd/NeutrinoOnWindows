# RC17 additive RichTextCode binding

Linux constructor kind17 exposes the existing RichTextCode widget through the
unchanged35-operation generic native/EXZ bridge. Existing set/get text, layout,
eligibility and focus/key/text callbacks are exercised, with wrong-type and
non-container-parent rejection. Formatting/toolbar-specific methods are not
newly bound. Linux remains partial35 operations/17 constructors; Windows remains
7/6 and cross-only. Public C++ headers/API/layout, themes and notices are unchanged.

Matching GUI/private-runtime binaries are rebuilt using only the exact optional
935-file Neutrino-private P2-129 snapshot. Standalone interpreter/continuation
untouched. Native lowering remains via C, not direct PCC. Private GUI/core provider
parity is incomplete. Tests cover native server-injected and live EXZ focus/key/
text events; no physical IME/clipboard/accessibility or complete widget port claim.
Strict leaks/races/long-duration/native-other-host gates remain open. Sanitizer
leak detection is disabled under the recorded host blocker, not a leak pass.

Focused textbox-consumed editing keys now emit the base key callback once
before editing; eligibility is rechecked after callbacks. This also repairs
printable-key notification on inherited rich editors. Other interception paths,
including multiline navigation/toolbar behavior, still need per-path review.
