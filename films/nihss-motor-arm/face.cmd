@echo off
python prepare.py || exit /b 1
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 >nul
cl /nologo /std:c++20 /EHsc /O2 /fp:fast /utf-8 /D_CRT_SECURE_NO_WARNINGS /Ibuild face.cpp /link /stack:33554432 || exit /b 1
face.exe 85
