@echo off
rem Builds dist\heroes3-hd2d-setup.exe: the installer with the game's three files in it (build.bat and helper\build.bat first).
setlocal
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cd /d "%~dp0"
if not exist ..\dist mkdir ..\dist
makecab /F files.ddf >nul || exit /b 1
rc /nologo /fo ..\build\setup.res setup.rc || exit /b 1
cl /nologo /std:c++17 /EHsc /MT /W3 /O1 /DUNICODE /D_UNICODE /D_CRT_SECURE_NO_WARNINGS /Fo..\build\setup.obj setup.cpp ..\build\setup.res /Fe:..\dist\heroes3-hd2d-setup.exe /link /RELEASE /MANIFEST:NO user32.lib shell32.lib ole32.lib advapi32.lib comctl32.lib winhttp.lib bcrypt.lib shlwapi.lib uuid.lib setupapi.lib || exit /b 1
echo built dist\heroes3-hd2d-setup.exe
