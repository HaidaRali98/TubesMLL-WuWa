@echo off
REM Windows: klik dua kali atau jalankan build.bat di Command Prompt
g++ -Wall -Wextra -std=c++11 -g -o tubes.exe src\main.cpp src\parent_anggotaA.cpp src\child_anggotaB.cpp
if %errorlevel%==0 (echo Compile BERHASIL. Jalankan: tubes.exe) else (echo Compile GAGAL, baca pesan error di atas.)
pause
