# Building and Running the Pico Compiler

## Quick Start

### Using Make (Linux/macOS/Git Bash on Windows)

```bash
# Build the compiler
make

# Run on a test file
make run FILE=examples/test1.pico

# Or directly
./bin/pico_compiler examples/test1.pico
```

### Using CMake (Cross-platform)

```bash
mkdir build
cd build
cmake ..
make
./pico_compiler ../examples/test1.pico
```

### Manual Compilation (Windows with MinGW/MSVC)

**MinGW:**
```bash
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src/*.cpp -o pico_compiler.exe
pico_compiler.exe examples/test1.pico
```

**MSVC:**
```bash
cl /EHsc /std:c++17 /Iinclude src\*.cpp /Fe:pico_compiler.exe
pico_compiler.exe examples\test1.pico
```

## Testing

The `examples/` directory contains several test programs:

- `test1.pico` - Basic program with IF statement
- `test2.pico` - Program with WHILE loop
- `test3.pico` - Arithmetic operations
- `test4.pico` - Logical operations
- `test5.pico` - Compound statements
- `procedure_test.pico` - Procedure definitions and calls

## Expected Output

On successful compilation, you should see:

```
=== Pico Compiler ===
Compiling: examples/test1.pico

Phase 1: Lexical Analysis...
Phase 2: Syntax Analysis...
Syntax analysis completed successfully.

Phase 3: Semantic Analysis...
Semantic analysis completed successfully.

=== Compilation Successful ===
Program: test1
Variables declared: 2
Procedures defined: 0
Statements: 3
```

## Troubleshooting

### Compilation Errors

- **"Cannot find include files"**: Make sure you're in the project root directory
- **"Undefined reference"**: Ensure all `.cpp` files in `src/` are being compiled
- **C++17 not supported**: Update your compiler (GCC 7+, Clang 5+, MSVC 2017+)

### Runtime Errors

- **"Cannot open file"**: Check that the file path is correct
- **Syntax errors**: Verify your Pico program follows the grammar
- **Semantic errors**: Check for undeclared variables or type mismatches

