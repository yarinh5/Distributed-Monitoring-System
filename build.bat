@echo off
echo Building Distributed Monitoring System...

REM Create build directory
if not exist build mkdir build
cd build

REM Configure with CMake
echo Configuring with CMake...
cmake .. -G "Visual Studio 16 2019" -A x64

REM Build
echo Building...
cmake --build . --config Release

if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo.
    echo Executables:
    echo   - collector.exe (Release\collector.exe)
    echo   - agent.exe (Release\agent.exe)
    echo   - monitoring_tests.exe (Release\monitoring_tests.exe)
    echo.
    echo To run tests:
    echo   Release\monitoring_tests.exe
) else (
    echo Build failed!
    exit /b 1
)

cd ..

