@echo off
echo Building Pico Compiler (simple method)...

if not exist bin mkdir bin

g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src/*.cpp -o bin/pico_compiler.exe

if %ERRORLEVEL% EQU 0 (
    echo Build successful! Executable: bin\pico_compiler.exe
    echo.
    echo Usage: bin\pico_compiler.exe examples\test1.pico
) else (
    echo Build failed!
    exit /b 1
)

