@echo off
setlocal
cd /d "%~dp0.."
if exist env.bat call env.bat || exit /b 1
set "APP=build\release\DeployDemo.exe"
set "DIST=dist\windows"
if not exist "%APP%" exit /b 1

if exist "%DIST%" cmake -E rm -rf "%DIST%" || exit /b 1
mkdir "%DIST%" || exit /b 1
copy /y "%APP%" "%DIST%\" >nul || exit /b 1
windeployqt --release --compiler-runtime --no-translations --dir "%DIST%" "%DIST%\DeployDemo.exe" || exit /b 1

rem Keep the MSVC runtime next to the executable for portable use.
if defined VCToolsRedistDir (
    for /d %%D in ("%VCToolsRedistDir%x64\Microsoft.VC*.CRT") do (
        copy /y "%%D\*.dll" "%DIST%\" >nul || exit /b 1
    )
)
echo Run: %DIST%\DeployDemo.exe
