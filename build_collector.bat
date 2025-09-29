@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
cl simple_collector.cpp /Fe:simple_collector.exe /EHsc /std:c++20
pause
