@echo off
rem The release files, in dist\: the installer and a zip for installing by hand (build.bat and helper\build.bat first). Never NVIDIA DLLs.
setlocal
cd /d "%~dp0"
call setup\build.bat || exit /b 1
cd /d "%~dp0"
if not exist dist\zip\licenses mkdir dist\zip\licenses || exit /b 1
for %%f in (build\ddraw.dll helper\bin\h3rt.exe helper\bin\h3rt_nvngx.dll_forwarder.dll INSTALL.txt) do copy /y %%f dist\zip\ >nul || exit /b 1
copy /y LICENSE dist\zip\licenses\heroes3-hd2d.txt >nul || exit /b 1
copy /y helper\LICENSE dist\zip\licenses\h3rt.txt >nul || exit /b 1
copy /y vendor\include\imgui\LICENSE.txt dist\zip\licenses\imgui.txt >nul || exit /b 1
copy /y vendor\include\GL\LICENSE.txt dist\zip\licenses\glew.txt >nul || exit /b 1
copy /y vendor\include\stb\LICENSE.txt dist\zip\licenses\stb.txt >nul || exit /b 1
powershell -NoProfile -Command "Compress-Archive -Force -Path dist\zip\* -DestinationPath dist\heroes3-hd2d-manual.zip" || exit /b 1
echo packaged dist\heroes3-hd2d-setup.exe and dist\heroes3-hd2d-manual.zip
