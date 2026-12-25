@echo off
rem Deploy MiniTrello for Windows.
rem Run from project root: scripts\deploy_windows.bat
setlocal
chcp 65001 >nul

rem Separate Release build directory so the Debug build in build\ is not touched.
set BUILD_DIR=build-release
set DIST_DIR=dist\windows

if not exist "%BUILD_DIR%\MiniTrello.exe" (
    cmake -S . -B "%BUILD_DIR%" -DCMAKE_BUILD_TYPE=Release || goto :error
)
cmake --build "%BUILD_DIR%" --parallel || goto :error

rmdir /s /q "%DIST_DIR%" 2>nul
mkdir "%DIST_DIR%"

copy /y "%BUILD_DIR%\MiniTrello.exe" "%DIST_DIR%\" >nul || goto :error

rem Collect Qt DLLs, plugins and translations next to the exe.
rem If windeployqt is not found in PATH, add the path to your Qt bin directory.
windeployqt --release --compiler-runtime --dir "%DIST_DIR%" "%DIST_DIR%\MiniTrello.exe" || goto :error

echo Dist is ready: %DIST_DIR%
echo Check: run %DIST_DIR%\MiniTrello.exe
endlocal
exit /b 0

:error
echo Deploy failed
endlocal
exit /b 1
