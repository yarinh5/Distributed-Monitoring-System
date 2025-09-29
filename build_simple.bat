@echo off
echo Building Simple Monitoring System...

REM Try to find Visual Studio
set "VS_PATH="
if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
)

if "%VS_PATH%"=="" (
    echo Visual Studio not found! Please install Visual Studio Community.
    pause
    exit /b 1
)

echo Using Visual Studio at: %VS_PATH%

REM Build agent
echo Building agent...
call "%VS_PATH%" >nul 2>&1
cl simple_agent.cpp /Fe:simple_agent.exe /EHsc /std:c++20 >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo Failed to build agent!
    pause
    exit /b 1
)

REM Build collector
echo Building collector...
cl simple_collector.cpp /Fe:simple_collector.exe /EHsc /std:c++20 >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo Failed to build collector!
    pause
    exit /b 1
)

echo Build successful!
echo.
echo To run:
echo   1. Open two command prompts
echo   2. Run: simple_collector.exe
echo   3. Run: simple_agent.exe agent-001 "Test Server"
echo.
pause
