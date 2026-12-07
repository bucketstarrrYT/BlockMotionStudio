@echo off
setlocal
set "SOURCE=%~dp0kodari-avatar"
set "DEST=%ProgramData%\obs-studio\plugins\kodari-avatar"

if not exist "%SOURCE%\bin\64bit\kodari-avatar.dll" (
  echo ERROR: kodari-avatar.dll was not found.
  echo Extract the full release ZIP before running this installer.
  pause
  exit /b 1
)

if not exist "%DEST%" mkdir "%DEST%" 2>nul
if not exist "%DEST%" (
  echo ERROR: Cannot create:
  echo %DEST%
  echo Right-click install.bat and choose Run as administrator.
  pause
  exit /b 1
)

robocopy "%SOURCE%" "%DEST%" /E /NFL /NDL /NJH /NJS /NP >nul
if errorlevel 8 (
  echo ERROR: Plugin copy failed. Try Run as administrator.
  pause
  exit /b 1
)

echo.
echo Kodari Avatar has been installed to:
echo %DEST%
echo.
echo Restart OBS Studio, then choose Sources -^> + -^> Kodari Avatar.
pause
endlocal
