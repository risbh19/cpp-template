:: stress.bat (Windows cmd). Run: stress.bat
@echo off
g++ -std=c++17 -O2 -o sol.exe sol.cpp || exit /b 1
g++ -std=c++17 -O2 -o brute.exe brute.cpp || exit /b 1
g++ -std=c++17 -O2 -o gen.exe gen.cpp || exit /b 1
set i=0
:loop
set /a i+=1
gen.exe %i% > in.txt || exit /b 1
sol.exe < in.txt > out_sol.txt || exit /b 1
brute.exe < in.txt > out_brute.txt || exit /b 1
fc /w out_sol.txt out_brute.txt > nul
if errorlevel 1 (
    echo DIFF on seed %i%
    type in.txt
    exit /b 1
)
if %i% geq 100000 exit /b 0
goto loop
