# Pico Compiler Test Files Guide

This directory contains various test files demonstrating different features and complexity levels of the Pico language.

## Basic Tests (Simple Programs)

- **test1.pico** - Basic program with IF statement and boolean variables
- **test2.pico** - Program with WHILE loop and mixed types
- **test3.pico** - Arithmetic operations with IF-ELSE
- **test4.pico** - Logical operations (AND, OR)
- **test5.pico** - Compound statements in WHILE loop
- **procedure_test.pico** - Basic procedure definition and call

## Complex Tests (Advanced Features)

### Complex Control Flow

- **complex1.pico** - Nested compound statements, complex expressions
- **complex2.pico** - REAL number operations with nested IF-ELSE
- **nested_control.pico** - Deeply nested WHILE and IF statements
- **deep_nesting.pico** - Triple-nested WHILE loops with multiple conditions

### Procedure Testing

- **nested_procedures.pico** - Multiple procedures with procedure calls
- **multi_procedure.pico** - Multiple procedures working together
- **procedure_chain.pico** - Procedures calling other procedures (chaining)

### Expression Complexity

- **arithmetic_complex.pico** - Complex arithmetic with INTEGER and REAL
- **logical_complex.pico** - Complex boolean logic with multiple operators
- **expression_complex.pico** - Mixed arithmetic and logical expressions

### Mixed Features

- **mixed_types.pico** - Operations with INTEGER, REAL, and BOOLEAN types
- **comprehensive.pico** - Complete program with multiple procedures and complex control flow

## Test File Features

### Control Structures Tested:
- ✅ Simple IF statements
- ✅ IF-THEN-ELSE statements
- ✅ Nested IF statements
- ✅ Simple WHILE loops
- ✅ Nested WHILE loops
- ✅ WHILE loops with compound statements
- ✅ Mixed nested control structures

### Procedures Tested:
- ✅ Single procedure definition
- ✅ Multiple procedure definitions
- ✅ Procedure calls
- ✅ Procedures calling other procedures
- ✅ Procedures with variable modifications

### Expression Types Tested:
- ✅ Simple arithmetic (+, -, *, /)
- ✅ Complex arithmetic expressions
- ✅ Comparison operators (=, <>, <, >, <=, >=)
- ✅ Logical operators (AND, OR, NOT)
- ✅ Mixed type expressions
- ✅ Parenthesized expressions
- ✅ Unary operators (NOT, unary minus)

### Data Types Tested:
- ✅ INTEGER variables and literals
- ✅ REAL variables and literals
- ✅ BOOLEAN variables and literals (TRUE/FALSE)
- ✅ Type conversions (INTEGER to REAL in assignments)

## Running Tests

To test a specific file:

```bash
# Windows
bin\pico_compiler.exe examples\complex1.pico

# Linux/macOS
./bin/pico_compiler examples/complex1.pico
```

## Expected Behavior

All test files should:
1. ✅ Pass lexical analysis (no scanner errors)
2. ✅ Pass syntax analysis (no parser errors)
3. ✅ Pass semantic analysis (no type errors, all variables declared)

The compiler will report any errors with line and column numbers for easy debugging.

