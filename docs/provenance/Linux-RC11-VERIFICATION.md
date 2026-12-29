# RC11 source-distribution verifier correction

The archive verifier now rejects file/directory namespace conflicts in either
member order, including implied directories from earlier descendants. Explicit
parent directories after children remain valid. Manifest JSON duplicate keys
are rejected at every object level, consistently for tree and archive checks.
Malformed non-object manifests produce a controlled validation error.

New tests reproduce six incorrectly accepted inputs and one diagnostic error
on RC10. The original 14 regression cases are retained; the expanded suite has 22
cases. Runtime C++ code, public headers, bindings, themes, notices and installed
binary bytes are unchanged. Linux CMotive remains partial 35 operations/15 kinds;
Windows remains the exact cross-built RC5 candidate at 7/6. The optional private
P2-129 GUI/core runtime stays the exact RC10 artifact; standalone interpreter
source/continuation is untouched. No full provider parity or direct PCC claim.

Actual host, command outputs and fingerprint scopes are recorded separately in
RC11 evidence. Source verification does not establish release signing or binary
reproducibility. Strict leak/race/long-duration, remaining GUI bindings/input and
native Windows/MSVC/Win32/ARM64/macOS/Unix qualification remain open.
