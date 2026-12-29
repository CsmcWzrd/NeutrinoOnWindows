# RC5 qualification commands

Native Windows: configure the existing CMake project with NEUTRINO_BUILD_TESTS=ON,
build it, then run ctest --test-dir <build> --output-on-failure.
Alternatively nmake /f Makefile.msvc test-build builds the new native QA pair.
The existing VS2022 solution retains Win32/x64/ARM64 configurations and includes
the private headers; no native MSVC execution is claimed.

For the supplied MinGW x64 binaries, run binary/Windows-x64-cross/run-native-qa.cmd
on actual Windows x64. Its PATH includes the supplied runtime DLLs.
These commands are pending qualification, not an already passed native result.

Linux portable policy test (no Windows/GDI runtime involved):
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/qa_resource_cache.cpp -o resource-policy
./resource-policy

The policy class is production code. The test resource is fake. ASan/UBSan with
detect_leaks=0 validates only memory/undefined behavior for that policy test.
