@echo off
rem Builds ddraw.dll (32-bit) with Visual Studio 2022.
setlocal
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul || exit /b 1
cd /d "%~dp0"
if not exist build mkdir build
if not exist build\imgui.obj cl /nologo /c /MP /std:c++17 /EHsc /MT /O2 /DNDEBUG /Ivendor\include /Ivendor\include\imgui /Fobuild\ vendor\include\imgui\imgui.cpp vendor\include\imgui\imgui_draw.cpp vendor\include\imgui\imgui_tables.cpp vendor\include\imgui\imgui_widgets.cpp vendor\include\imgui\imgui_impl_opengl3.cpp || exit /b 1
rc /nologo /fo build\h3hd.res src\h3hd.rc || exit /b 1
cl /nologo /MP /std:c++17 /EHsc /MT /W3 /wd4244 /wd4267 /wd4305 /wd4996 /O2 /DNDEBUG /Zi /Ivendor\include /Ivendor\include\imgui /Fobuild\ /Fdbuild\ src\*.cpp build\imgui.obj build\imgui_draw.obj build\imgui_tables.obj build\imgui_widgets.obj build\imgui_impl_opengl3.obj ^
  /LD /Fe:build\ddraw.dll /link /DEF:src\ddraw.def build\h3hd.res /DEBUG /OPT:REF /OPT:ICF vendor\lib\glew32s.lib opengl32.lib user32.lib gdi32.lib winmm.lib ole32.lib dxguid.lib cabinet.lib || exit /b 1
echo built build\ddraw.dll
