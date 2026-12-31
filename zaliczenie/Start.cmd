@echo off
setlocal
set "IIS=%ProgramFiles(x86)%\IIS Express\iisexpress.exe"
if exist "%IIS%" (
    "%IIS%" /path:"%~dp0Miasta" /port:51761
) else (
    echo Uruchom start.sh w Ubuntu WSL albo zainstaluj IIS Express x86.
    pause
)
