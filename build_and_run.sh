#!/bin/sh
# Build and run the GDScript interpreter on Linux / macOS
set -e

mkdir -p build
${CXX:-g++} -std=c++17 -O2 -Iinclude \
    src/main.cpp \
    src/lexer/Lexer.cpp \
    src/lexer/Token.cpp \
    src/parser/Parser.cpp \
    src/interpreter/Interpreter.cpp \
    src/runtime/Value.cpp \
    src/runtime/Builtins.cpp \
    -o build/gdscript_interpreter

echo "--- Running ---"
./build/gdscript_interpreter "$@"
