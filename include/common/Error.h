#pragma once

#include <string>
#include <stdexcept>

namespace gds {

// A position in the source code (1-based line and column).
struct SourceLocation {
    int line = 1;
    int column = 1;

    SourceLocation() = default;
    SourceLocation(int l, int c) : line(l), column(c) {}
};

// Base class for all interpreter errors. Carries a source location so the
// REPL and runner can report where things went wrong.
class GdError : public std::runtime_error {
public:
    SourceLocation location;

    GdError(const std::string& message, SourceLocation loc = SourceLocation())
        : std::runtime_error(message), location(loc) {}
};

// Thrown by the lexer when it encounters an invalid character/sequence.
class LexError : public GdError {
public:
    LexError(const std::string& message, SourceLocation loc)
        : GdError("[lexer] " + message, loc) {}
};

// Thrown by the parser on a syntax error.
class ParseError : public GdError {
public:
    ParseError(const std::string& message, SourceLocation loc)
        : GdError("[parser] " + message, loc) {}
};

// Thrown by the interpreter during evaluation (runtime errors).
class RuntimeError : public GdError {
public:
    RuntimeError(const std::string& message, SourceLocation loc = SourceLocation())
        : GdError("[runtime] " + message, loc) {}
};

} // namespace gds
