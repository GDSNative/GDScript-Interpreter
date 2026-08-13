// GDScript Standalone Interpreter
// Runs .gd scripts without the Godot Engine.
//
// Usage:
//   gdscript_interpreter [file.gd]       – execute a file
//   gdscript_interpreter                 – start REPL

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "lexer/Lexer.h"
#include "parser/Parser.h"
#include "interpreter/Interpreter.h"
#include "common/Error.h"

// ============================================================================
// Helpers
// ============================================================================

static std::string readFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) return "";
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

static void printError(const std::string& file, const gds::GdError& err) {
    std::cerr << "Error";
    if (!file.empty()) std::cerr << " in " << file;
    std::cerr << " [" << err.location.line << ":" << err.location.column << "]: "
              << err.what() << std::endl;
}

// ============================================================================
// Execute a source string
// ============================================================================

static bool executeSource(const std::string& source,
                           const std::string& filename,
                           gds::Interpreter& interp)
{
    try {
        // 1. Lex
        gds::Lexer lexer(source);
        auto tokens = lexer.tokenize();

        // 2. Parse
        gds::Parser parser(std::move(tokens));
        auto program = parser.parseProgram();

        // 3. Interpret
        interp.run(program);
        return true;
    } catch (const gds::GdError& err) {
        printError(filename, err);
        return false;
    } catch (const std::exception& err) {
        std::cerr << "Internal error: " << err.what() << std::endl;
        return false;
    }
}

// ============================================================================
// REPL
// ============================================================================

static void repl() {
    std::cout << "GDScript Standalone Interpreter (C++17)" << std::endl;
    std::cout << "Type GDScript code.  Type 'exit' or Ctrl-D to quit." << std::endl;
    std::cout << std::endl;

    gds::Interpreter interp;

    while (true) {
        std::cout << ">>> " << std::flush;
        std::string line;
        if (!std::getline(std::cin, line)) break;          // EOF
        if (line == "exit" || line == "quit") break;

        if (line.empty()) continue;

        // Quick single-statement try: first try as expression, then as statement
        executeSource(line + "\n", "<repl>", interp);
    }

    std::cout << std::endl;
}

// ============================================================================
// main
// ============================================================================

int main(int argc, char* argv[]) {
    std::string file;
    if (argc > 1) file = argv[1];

    if (file.empty()) {
        repl();
        return 0;
    }

    std::string source = readFile(file);
    if (source.empty()) {
        std::cerr << "File not found or empty: " << file << std::endl;
        return 1;
    }

    gds::Interpreter interp;
    return executeSource(source, file, interp) ? 0 : 1;
}
