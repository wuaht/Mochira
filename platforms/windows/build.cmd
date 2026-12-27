@echo off
setlocal
set "PYTHONUTF8=1"
cd /d "%~dp0..\.."
if not defined MOCHIRA_VERSION set "MOCHIRA_VERSION=0.0.0-dev"
if exist "%ProgramFiles%\Inkscape\bin\inkscape.exe" set "PATH=%ProgramFiles%\Inkscape\bin;%PATH%"
python platforms\windows\build.py || exit /b 1
pushd build
windres app.rc -O coff -o app.o || exit /b 1
popd
gcc -Ibuild -Wall -Wextra -Werror -O2 -s -mwindows platforms\windows\src\pulse.c build\app.o -o dist\Windows\Mochira.exe -lgdi32 -ldwmapi -lwinmm -lmsacm32 -lopengl32 -lshell32 -ladvapi32 -lm || exit /b 1
python tests\windows.py || exit /b 1
gcc -Wall -Wextra -Werror -O2 tests\pulse.c -lm -o dist\pulse-test.exe || exit /b 1
python tests\pulse.py dist\pulse-test.exe || exit /b 1
python scripts\bundle.py windows || exit /b 1
if not defined ISCC set "ISCC=ISCC.exe"
"%ISCC%" "/DAppVer=%MOCHIRA_VERSION%" platforms\windows\installer\Mochira.iss || exit /b 1
