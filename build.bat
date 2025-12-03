@echo off
echo Building Pico Compiler...

if not exist obj mkdir obj
if not exist bin mkdir bin

echo Compiling source files...
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/main.cpp -o obj/main.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/scanner.cpp -o obj/scanner.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/parser.cpp -o obj/parser.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/ast.cpp -o obj/ast.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/token.cpp -o obj/token.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/semantic_analyzer.cpp -o obj/semantic_analyzer.o

echo Linking...
g++ obj/main.o obj/scanner.o obj/parser.o obj/ast.o obj/token.o obj/semantic_analyzer.o -o bin/pico_compiler.exe

if %ERRORLEVEL% EQU 0 (
    echo Build successful! Executable: bin\pico_compiler.exe
) else (
    echo Build failed!
    exit /b 1
)

