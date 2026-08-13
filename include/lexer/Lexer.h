#pragma once

#include <string>
#include <vector>
#include "lexer/Token.h"
#include "common/Error.h"

namespace gds {

// Converts raw source text into a stream of tokens.
//
// GDScript is indentation sensitive, but the official tokenizer does NOT emit
// INDENT/DEDENT tokens (the parser handles indentation via a peekable stream).
// Our lexer likewise emits NEWLINE tokens and leaves indentation handling to
// the parser, which keeps tokenizer and parser simpler and more robust.
class Lexer {
public:
    explicit Lexer(std::string source);

    // Tokenizes the whole source. Throws LexError on invalid input.
    std::vector<Token> tokenize();

private:
    void scanToken();
    void scanNumber();
    void scanIdentifier();
    void scanString();

    char advance();
    bool match(char expected);
    char peek() const;
    char peekNext() const;
    bool isAtEnd() const;
    void addToken(TokenType type);
    void addToken(TokenType type, long long iv, double fv, std::string sv);

    std::string source_;
    std::vector<Token> tokens_;
    std::size_t start_ = 0;
    std::size_t current_ = 0;
    int line_ = 1;
    int column_ = 1;
};

} // namespace gds
