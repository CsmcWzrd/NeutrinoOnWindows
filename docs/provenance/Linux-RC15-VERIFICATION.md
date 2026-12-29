# RC15 stable scroll extents

Paint grows virtual content to fit visible children and retains its current minimum
extent. Repaint and hiding children no longer shrink explicit content sizes or
reset offsets. Call setContentSize/setVirtualSize to request compaction; visible
children may expand it again. Public C++ headers/API/layout and themes are unchanged.
This is a deliberate stable-extent policy, not automatic shrink-on-hide. Native
levels1..3 and running EXZ regressions exercise retention and explicit compaction.

The matching Linux/private runtime is rebuilt. Linux CMotive remains partial35/16;
Windows7/6 stays independent/cross-only. Native compilation lowers via C, not PCC.
Exact optional private935-file extension and provider limitations remain unchanged;
standalone interpreter project/continuation untouched. Strict leaks/races/long-duration
and unavailable native hosts remain open. ASan detect_leaks=0 is not a leak pass.
