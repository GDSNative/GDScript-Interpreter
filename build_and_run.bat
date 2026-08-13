@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo --- Compiling ---
cl /EHsc /std:c++17 /Iinclude ^
    src\main.cpp ^
    src\lexer\Lexer.cpp ^
    src\lexer\Token.cpp ^
    src\parser\Parser.cpp ^
    src\interpreter\Interpreter.cpp ^
    src\runtime\Value.cpp ^
    src\runtime\Builtins.cpp ^
    /Fe:gdscript_interpreter.exe

echo --- Running ---
gdscript_interpreter.exe %*
