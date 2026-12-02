@echo off
cd /d "%~dp0"
start "" "http://localhost:8088/twin.html"
python -m http.server 8088
