# Building Neutrino Windows RC23

Use Visual Studio 2022 Desktop development with C++, v143, a Windows 10/11 SDK,
and the ARM64/ARM64EC C++ build-tools component for Snapdragon targets.
The native solution is msvc/Neutrino.sln. All 41 projects have Debug and Release
configurations for Win32, x64 and ARM64, including the RC23 showcase and QA.
Select ARM64 for native Snapdragon X Plus binaries. No ARM32 build is provided.
Native MSVC builds remain unexecuted in this Linux build environment.

## Visual Studio / MSBuild

Open the solution and build Release | ARM64. In an appropriate VS developer shell:

```bat
msbuild msvc\Neutrino.sln /m /p:Configuration=Release /p:Platform=ARM64
```

Outputs: msvc/bin/ARM64/Release/. Use x64 or Win32 as the platform for those targets.
Object paths are isolated by platform, project and configuration.

## CMake

Run build-ARM64.cmd or build-x64.cmd. Equivalent ARM64 commands:

```bat
cmake -S . -B build/ARM64 -G "Visual Studio 17 2022" -A ARM64 -DNEUTRINO_BUILD_TESTS=ON
cmake --build build/ARM64 --config Release --parallel
cmake --install build/ARM64 --config Release --prefix install/ARM64
ctest --test-dir build/ARM64 -C Release --output-on-failure
```

Use a separate build directory for each architecture/generator. Library-only:
-DNEUTRINO_BUILD_EXAMPLES=OFF. Disable the additive bridge with
-DNEUTRINO_BUILD_CMOTIVE=OFF. QA requires an interactive Windows desktop.

CMake installs headers, both static libraries, examples, QA executables, assets,
proprietary notice and imported targets. Consumers use find_package(Neutrino
CONFIG REQUIRED), then Neutrino::Neutrino or Neutrino::NeutrinoCMotive.

## NMake / MinGW

From a VS developer prompt configured for the target architecture:

```bat
nmake /f Makefile.msvc CONFIG=Release BUILD_DIR=build-msvc-ARM64
nmake /f Makefile.msvc CONFIG=Release BUILD_DIR=build-msvc-ARM64 test-build
```

The MinGW makefile is intended for mingw32-make under Windows cmd.exe. For
cross-building on Linux, use CMake and cmake/toolchains/llvm-mingw.cmake (set
NEUTRINO_LLVM_MINGW_ROOT and NEUTRINO_TARGET_ARCH=aarch64 or x86_64).
Supplied ARM64 binaries use LLVM-MinGW; supplied x64 binaries use GCC-MinGW.
C++ static-library ABIs differ from MSVC. Rebuild with MSVC for .lib libraries.

Run original demos with the source root as working directory, or installed demos
with share/Neutrino as working directory, so relative asset paths resolve.
Binary ZIPs include launchers that set the working directory automatically.

## Portable source checks

```bat
python tests/test_source_dist.py
python tools/source_dist.py verify .
```

The source manifest must be regenerated after editing. The distribution tool also
supports deterministic tar.gz creation with explicit SOURCE_DATE_EPOCH. The ZIP
packaging used for delivery is fingerprinted separately in PACKAGE-MANIFEST.json.
