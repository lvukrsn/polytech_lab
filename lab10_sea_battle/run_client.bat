@echo off
cd /d "%~dp0"
if not exist "bin\x64\Debug\SeaBattleClient.exe" (
  echo Сначала соберите решение SeaBattle.sln в конфигурации Debug x64.
  pause
  exit /b 1
)
"bin\x64\Debug\SeaBattleClient.exe" %*
pause
