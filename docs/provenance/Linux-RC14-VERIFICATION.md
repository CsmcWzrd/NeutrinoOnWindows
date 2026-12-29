# RC14 installed proprietary notice

CMake, GNU make (full and install-cmotive) and Automake now install the original
PROPRIETARY_NOTICE.txt alongside framework data under share/NeutrinoOnLinux.
GNU make also honors DATADIR, matching CMake/Automake configurable data roots.
The notice bytes are unchanged. Prefix/DESTDIR staging and paths with spaces
are tested. Automake generated uninstall removes its installed notice while
preserving an unrelated sentinel. CMake manifest inclusion is checked; no new
CMake/GNU make uninstall target or full license/distribution acceptance is claimed.

Runtime source/header/API, themes/assets and all prior shipped binary bytes
remain exact RC13. This packaging/install correction has its own evidence and
does not transfer historical qualification to changed source fingerprints.
CMotive remains partial at Linux35 operations/16 constructors and Windows7/6.
Windows RC5 and private runtime RC13 remain independent and unchanged. Native
compiler lowering is via C, not direct PCC; private GUI/core provider parity is
incomplete. Strict leaks/races/long-duration, physical input/IME and unavailable
native-host gates remain open. No standalone interpreter files are modified.
