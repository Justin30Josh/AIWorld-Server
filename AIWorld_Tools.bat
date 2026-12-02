@echo off
setlocal
cd /d "%~dp0"
where git.exe >nul 2>&1
if errorlevel 1 (
    echo Git for Windows is required. Install Git and try again.
    pause
    exit /b 1
)
for /f "delims=" %%G in ('git --exec-path') do set "GIT_EXEC=%%G"
if not defined GIT_EXEC goto missing
for %%I in ("%GIT_EXEC%/../../../bin/bash.exe") do set "BASH_EXE=%%~fI"
if not exist "%BASH_EXE%" set "BASH_EXE=%ProgramFiles%\Git\bin\bash.exe"
if not exist "%BASH_EXE%" goto missing
"%BASH_EXE%" --noprofile --norc tools/project-tools.sh "%~1"
set "RESULT=%ERRORLEVEL%"
if not "%RESULT%"=="0" echo Operation not completed. Read the message above.
pause
exit /b %RESULT%
:missing
echo Could not find Git Bash. Reinstall Git for Windows with default options.
pause
exit /b 1
