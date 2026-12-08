@echo off
setlocal
chcp 65001 >nul
set "source=%~1"
if not defined source set "source=%~dp0tests\syntax\S01.txt"
"%~dp0Compiler31.exe" syntax "%source%"
set "result=%ERRORLEVEL%"
echo(
pause
exit /b %result%
