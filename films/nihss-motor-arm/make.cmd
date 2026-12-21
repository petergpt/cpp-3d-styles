@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 >nul
cl /nologo /std:c++17 /EHsc /O2 /fp:fast /utf-8 arm.cpp /link mfplat.lib mfreadwrite.lib mfuuid.lib ole32.lib gdiplus.lib gdi32.lib user32.lib
