@echo off
rem Run make inside the DreamSDK (KallistiOS) environment.
rem Arguments are passed to make as-is. Example: build.bat clean
setlocal
set "D=%~dp0"
set "D=%D:~0,-1%"
set "D=%D:\=/%"
set "_EXTERNAL_COMMAND=make %*"
set "_WORKING_DIRECTORY=%D%"
set "_EXITCODE="
"C:\DreamSDK\usr\bin\bash.exe" --login -i
