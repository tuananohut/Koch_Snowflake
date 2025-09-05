@echo off

echo Searching for Visual Studio...
for /f "tokens=*" %%i in ('"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath') do set VS_PATH=%%i

if not exist "%VS_PATH%" (
    echo ERROR: Could not find Visual Studio 
    pause
    exit /b 1
)

echo VS found: %VS_PATH%
call "%VS_PATH%\VC\Auxiliary\Build\vcvarsall.bat" x64

set RAYLIB_INCLUDE=..\external\raylib\include
set RAYLIB_LIB=..\external\raylib\lib

if not exist build mkdir build
pushd build

cl ..\main.c /EHsc /O2 /MD ^
   /I%RAYLIB_INCLUDE% ^
   /Fe:koch_snowflake.exe ^
   /link /LIBPATH:%RAYLIB_LIB% ^
   raylib.lib opengl32.lib gdi32.lib winmm.lib kernel32.lib user32.lib shell32.lib

popd
