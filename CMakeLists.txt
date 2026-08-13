cmake_minimum_required(VERSION 3.16)
project(GDScriptInterpreter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(gdscript_interpreter
    src/main.cpp
    src/lexer/Lexer.cpp
    src/lexer/Token.cpp
    src/parser/Parser.cpp
    src/interpreter/Interpreter.cpp
    src/runtime/Value.cpp
    src/runtime/Builtins.cpp
)

target_include_directories(gdscript_interpreter PRIVATE ${CMAKE_SOURCE_DIR}/include)

if(NOT MSVC)
    target_compile_options(gdscript_interpreter PRIVATE -Wall -Wextra -O2)
endif()
