# RC16 scroll coordinate arithmetic

Child extent growth, viewport translation and intersection checks use int64_t
intermediates and saturate stored int coordinates/extents. Tests use small actual
viewports with child positions near INT_MIN/INT_MAX and normal child dimensions.
This does not establish arbitrary huge viewport allocation or float-scale safety.
Public C++ headers/API/themes and notices are unchanged. Matching native/private
runtime binaries are rebuilt; historical qualification stays fingerprint-scoped.
Linux CMotive remains partial35/16 and Windows7/6 remains cross-only. Native
compiler lowers through C, not direct PCC; private GUI/core provider parity is
incomplete. Exact optional private snapshot is used; standalone interpreter is
untouched. Strict leaks/races/long-duration and other native-host gates stay open.
ASan detect_leaks=0 is not a strict leak pass.
