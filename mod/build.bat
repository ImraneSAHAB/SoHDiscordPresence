@echo off
rem Needs CMake and either Visual Studio (C++ workload) or MinGW-w64.
cmake -S "%~dp0." -B "%~dp0build" || exit /b 1
cmake --build "%~dp0build" --config Release || exit /b 1
ctest --test-dir "%~dp0build" -C Release --output-on-failure || exit /b 1
echo version.dll is ready in "%~dp0build".
