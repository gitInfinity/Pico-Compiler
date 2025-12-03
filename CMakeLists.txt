cmake_minimum_required(VERSION 3.10)
project(PicoCompiler)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/scanner.cpp
    src/parser.cpp
    src/ast.cpp
    src/token.cpp
    src/semantic_analyzer.cpp
)

# Create executable
add_executable(pico_compiler ${SOURCES})

# Compiler flags
target_compile_options(pico_compiler PRIVATE -Wall -Wextra -O2)

# Installation
install(TARGETS pico_compiler DESTINATION bin)

