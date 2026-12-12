@echo off
setlocal
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -File "%~dp0tools\install-bd253-test-umd.ps1" -Rollback
set "rc=%errorlevel%"
if not "%rc%"=="0" echo Operation failed. Check errors above.
if "%rc%"=="0" echo OK
pause
exit /b %rc%
