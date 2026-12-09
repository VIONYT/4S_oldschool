@echo off
rem Starts every server in its own console window (Release build in .\Services).
rem -Name selects the section in Services\TServer.ini.
rem Stop a server with Ctrl+C in its window: closing the window gives it only about 5 seconds to shut down.
cd /d "%~dp0Services"

start "4SLogSvr"   4SLogSvr.exe
timeout /t 2 /nobreak >nul
start "TCTRL_GSP"  TControlSvr.exe -Name TCTRL_GSP
timeout /t 2 /nobreak >nul
start "TLOGIN_GSP" TLoginSvr.exe   -Name TLOGIN_GSP
timeout /t 2 /nobreak >nul
start "TWORLD_GSP" TWorldSvr.exe   -Name TWORLD_GSP
timeout /t 5 /nobreak >nul
start "TMAP_GSP"   TMapSvr.exe     -Name TMAP_GSP
timeout /t 2 /nobreak >nul
start "TRELAY_GSP" TRelaySvr.exe   -Name TRELAY_GSP
start "TPATCH_GSP" TPatchSvr.exe   -Name TPATCH_GSP
