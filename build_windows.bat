@echo off
cd /d "%~dp0"
cmake -S . -B build || goto :error
cmake --build build --config Release --parallel || goto :error
cmake --install build --config Release --prefix dist || goto :error
start "" "dist\NeonArkanoid.exe"
exit /b 0
:error
echo.
echo Build failed. See the messages above.
pause
exit /b 1
