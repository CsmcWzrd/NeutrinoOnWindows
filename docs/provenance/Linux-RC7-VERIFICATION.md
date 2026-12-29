# NeutrinoOnLinux 0.3.1 RC7 distribution correction

RC7 fixes stale manifests in generated Automake source distributions. The RC6
generated tarball carried an RC4 manifest with five absent paths and fifteen
digest mismatches. `dist-hook` now regenerates an exact source-only manifest;
a verifier checks both trees and archives. `reproducible-dist` emits normalized
source archives with an explicit SOURCE_DATE_EPOCH. Regression cases cover
changed/missing/extra files, unsafe paths, duplicate entries, symlinks, binary
payload rejection, timestamp bounds and byte reproducibility.

The standalone GNU rules live in Makefile.gnu so Automake-generated Makefile
files do not shadow them; the Linux, Unix and macOS entry points include those
rules directly. The full package retains its root make convenience entry.
CMake and Autoconf/Automake interfaces remain intact. Public C++ headers,
runtime implementation, themes and license notices are unchanged from RC6.

Raw RC7 evidence is supplied separately with the exact tested source and binary
fingerprints. RC7 does not certify native Windows/MSVC, Win32/ARM64, macOS/XQuartz
or other Unix hosts, strict leak/race testing, full input/IME qualification,
long-duration production behavior, signing, or compiled binary reproducibility.
Linux CMotive remains a partial 35-operation/15-constructor binding; Windows
remains 7/6. The native compiler lowers via C, not direct PCC. The optional
private P2-129 GUI/core interpreter package remains the exact RC6 artifact;
network/database provider parity is not claimed. Native objects and managed
EXZ code remain separate. The standalone CMotive project is untouched.
