#pragma once

#include <string>
#include <vector>
#include <iosfwd>
#include "common/Error.h"

namespace gds {

// Every lexical token produced by the Lexer.
enum class TokenType {
    // Literals
    Int,
    Float,
    String,
    Identifier,

    // Keywords
    Var, Const, Func, Return, If, Elif, Else, For, While, Break, Continue,
    Pass, Match, When, Class, Extends, Signal, Enum, Static, Self, Super,
    Await, Yield, Assert, Preload, ClassName, Void, In, Is, As, Not, And, Or,
    True, False, Null,

    // Builtin-type hints (also reserved)
    IntType, FloatType, StringType, BoolType, ArrayType, DictionaryType,
    Vector2Type,

    // Symbols / operators
    Plus, Minus, Star, Slash, Percent, StarStar,
    Equal, EqualEqual, BangEqual, Less, LessEqual, Greater, GreaterEqual,
    AndAnd, OrOr, NotNot,
    PlusEqual, MinusEqual, StarEqual, SlashEqual, PercentEqual,
    Amp, Pipe, Caret, Tilde, LessLess, GreaterGreater,
    AmpEqual, PipeEqual, CaretEqual, LessLessEqual, GreaterGreaterEqual,
    LParen, RParen, LBracket, RBracket, LBrace, RBrace,
    Dot, Comma, Colon, Semicolon, Arrow,

    // Special
    Newline,
    Eof
};

struct Token {
    TokenType type = TokenType::Eof;
    std::string lexeme;
    SourceLocation location;

    // For literals we keep the decoded value handy.
    long long intValue = 0;
    double floatValue = 0.0;
    std::string stringValue;

    Token() = default;
    Token(TokenType t, std::string lex, SourceLocation loc)
        : type(t), lexeme(std::move(lex)), location(loc) {}
};

std::ostream& operator<<(std::ostream& os, const Token& tok);

// Returns true if `t` is a reserved keyword / builtin-type token.
bool isKeyword(TokenType t);

// Maps a keyword string to its token type, or Identifier if not a keyword.
TokenType keywordOrIdent(const std::string& word);

} // namespace gds
