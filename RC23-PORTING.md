# RC23 Windows port applicability

Baseline: exact retained Windows RC5 archive SHA-256
3521fd16bfcbb4d8062249419349ee5c170b4ef3c928dd84091b33f21ee8c88f.
Reference: NeutrinoOnLinux RC23 source tree. Windows and Linux stay independent.

| Reference | Windows handling |
| --- | --- |
| RC2 Xft clip propagation | Xft is not used on Windows. Preserve GDI SaveDC/IntersectClipRect/RestoreDC clipping. |
| RC3 binding/event expansion | Port session ownership, synchronization, bounded FIFO, visibility/enabled/layout, snapshots, state setters, and seven callback families. Win32 pump drains at most 128 messages per call. |
| RC4 lists and scrollbar arithmetic | Port list/combobox constructors/data operations and first-input scroll extents. Use wide scrollbar products and clamped stored coordinates. Windows wheel messages have no X11 wheel-button release counterpart. |
| RC5 Windows font reuse | Retain the existing bounded, pinned GDI font cache and scoped selection restoration. |
| RC6 state/value and list semantics | Port all queries, bounded ranges, orientation, list mode/selected counts; preserve single-select lists and enforce single-select combos. Emit combo scroll callbacks only on actual offset changes. |
| RC7 / RC11 source distribution | Port exact source-manifest generation and archive verification, duplicate/path/namespace rejection and reproducibility tests; Windows profile label. No Automake build is added to the Win32 backend. |
| RC8 stress | Preserve warmed GDI/font tests; include new Windows regression sources and QA executables. X11/Xft stress harnesses do not execute GDI. |
| RC9 focus callbacks | Focus/blur describe window-routed control focus, not hover; publish state before callbacks and respect reentrant changes. |
| RC10 focus eligibility/lifetime | Evict focus for hide/disable on a leaf or ancestor; close/OS destroy clears focus before callback data is released. Re-enabling does not restore focus. |
| RC12 capture cancellation/lifetime | Handle WM_CANCELMODE, WM_CAPTURECHANGED, focus loss, hide/minimize and destruction. Reset editor/slider/scrollbar/splitter gestures. Ignore the cancelled primary release; new press clears its fence. Preserve out-and-back drags. Defer backbuffer disposal until a paint stack unwinds. |
| RC13 nested scroll input | Route to the actual leaf in its content coordinate space, preserve outer wheel routing, suppress clipped releases and retire old capture before reentrant release callbacks. Add constructor 16 and same-session scroll parents. |
| RC14 notices | CMake install includes the unchanged proprietary notice. Both binary packages retain compiler/runtime notices. |
| RC15 stable extents | Retain explicit content extents through paints/hiding and allow explicit compaction. |
| RC16 bounded scrolling arithmetic | Saturating int64 intermediates for child extents, shifted coordinates, intersections and hit/coordinate routing. This does not qualify huge viewports or invalid scales. |
| RC17 RichTextCode binding | Add constructor 17, generic operations and existing callbacks. No new formatting-specific binding API. |
| RC18 / RC19 navigation callbacks | Notify consumed textbox/multiline navigation keys once before editing. Win32 WM_KEYDOWN precedes its translated WM_CHAR text input. Recheck eligibility after callbacks. |
| RC20 Backspace ordering | Preserve key-before-text ordering on the Win32 KEYDOWN/CHAR sequence and block character mutation after eligibility/read-only changes. |
| RC21 callback-time read-only | Recheck RichTextCode read-only state in inherited editing/navigation paths. Native Windows tests cover text, selection and insert-mode retention. |
| RC22 ScrollWindow::add | Port bounded legacy absolute-to-content coordinate conversion. Include the 2401-case control matrix and directly exercised production coordinate policy. |
| RC23 links/separators | Add constructors 18/19 and separator orientation. Link uses existing focus/click/key callbacks once per gesture; no URL launcher is added. |

The native C bridge and matching managed host-adapter source expose the RC23
35-operation / 19-constructor subset. This is still a partial CMotive binding,
not every specialized widget method. The Windows key event uses virtual-key
codes, with Shift=1, Control=4 and Alt=8 modifier bits, rather than X11 keysyms.
The upstream public C++ API/layout/header, themes and notices remain unchanged.

The standalone CMotive compiler/interpreter is not part of the framework source
or binary ZIPs. Matching optional private P2-129 host-integration sources are
included; no Windows Parrot/EXZ runtime binary or execution qualification is
claimed. The separately maintained interpreter project is not modified.

Historical Linux and RC5 evidence under docs/provenance describes those original
builds only. A port entry above records implementation scope, not a Windows
runtime test pass. See VERIFICATION.md for the new evidence.
