@echo off
setlocal
cmake -S "%~dp0." -B "%~dp0build\ARM64" -G "Visual Studio 17 2022" -A ARM64 -DNEUTRINO_BUILD_TESTS=ON
if errorlevel 1 exit /b %errorlevel%
cmake --build "%~dp0build\ARM64" --config Release --parallel
if errorlevel 1 exit /b %errorlevel%
cmake --install "%~dp0build\ARM64" --config Release --prefix "%~dp0install\ARM64"
exit /b %errorlevel%
