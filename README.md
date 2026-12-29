# Neutrino GUI for Windows 0.3.1-RC23

Windows desktop GUI framework with the applicable NeutrinoOnLinux RC23 behavior
ported to Win32. Includes the original controls, Material Dark default, themes,
icons, C++17 API, C-compatible CMotive bridge, demos and regression sources.

The independent Windows RC5 backend is the starting point. This is an actual
source port and fresh cross-build, not a relabelled RC5 archive. The Windows
public C++ header, theme/icon bytes and proprietary notice are unchanged.
See RC23-PORTING.md for the per-release applicability map and VERIFICATION.md
for the exact checks performed and remaining qualification limits.

## Windows ARM64 on Snapdragon X Plus

The ARM64 binary ZIP contains native AArch64 Windows PE executables and ARM64
runtime DLLs. Extract the complete ZIP, then run Launch-Neutrino.cmd. The launcher
opens the new RC23 control showcase with its asset working directory set.
Launch-Original-Demo.cmd opens the original demonstration. Windows 11 ARM64 is
the device target; the ARM64 package does not need x64 application emulation.
The build uses baseline ARM64 instructions, without a vendor-specific GPU/NPU
requirement. It has not been executed on Snapdragon hardware in this environment.

## Build full sources with Visual Studio 2022

Open msvc/Neutrino.sln and select Release | ARM64 for Snapdragon, or Release | x64
for an x64 Windows machine. Install Desktop development with C++, the v143
ARM64/ARM64EC C++ build tools for the ARM64 target, and a Windows 10/11 SDK.
Select ARM64, not ARM64EC, as the solution platform. Outputs are under
msvc/bin/<platform>/<configuration>/. Debug and Win32 configurations also exist;
Win32 is source-only in this release.

CMake users can run build-ARM64.cmd or build-x64.cmd from a command prompt with
CMake and Visual Studio 2022 installed. They build Release with regression
executables and install into install/<architecture>. See BUILDING.md.

The supplied precompiled .a libraries use LLVM-MinGW/libc++ for ARM64 and
GCC-MinGW/libstdc++ for x64. Build the VS solution to obtain MSVC .lib libraries;
these C++ library ABIs are not interchangeable.

The framework remains a release candidate. Actual Windows/MSVC builds,
Snapdragon execution, GUI/IME/clipboard/DPI/accessibility, strict leak/race and
long-duration acceptance, signing and installer qualification remain open.
Original proprietary and third-party license notices are retained.
