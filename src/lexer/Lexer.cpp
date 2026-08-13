#include "lexer/Lexer.h"
#include <cctype>
#include <sstream>

namespace gds {

Lexer::Lexer(std::string source) : source_(std::move(source)) {}

// ---- low level helpers ---------------------------------------------------

char Lexer::advance() {
    char c = source_[current_++];
    if (c == '\n') {
        line_++;
        column_ = 1;
    } else {
        column_++;
    }
    return c;
}

bool Lexer::match(char expected) {
    if (isAtEnd()) return false;
    if (source_[current_] != expected) return false;
    advance();
    return true;
}

char Lexer::peek() const {
    if (isAtEnd()) return '\0';
    return source_[current_];
}

char Lexer::peekNext() const {
    if (current_ + 1 >= source_.size()) return '\0';
    return source_[current_ + 1];
}

bool Lexer::isAtEnd() const { return current_ >= source_.size(); }

void Lexer::addToken(TokenType type) {
    SourceLocation loc(line_, column_ - static_cast<int>(current_ - start_));
    tokens_.emplace_back(type, source_.substr(start_, current_ - start_), loc);
}

void Lexer::addToken(TokenType type, long long iv, double fv, std::string sv) {
    SourceLocation loc(line_, column_ - static_cast<int>(current_ - start_));
    Token tok(type, source_.substr(start_, current_ - start_), loc);
    tok.intValue = iv;
    tok.floatValue = fv;
    tok.stringValue = std::move(sv);
    tokens_.push_back(std::move(tok));
}

// ---- main loop -----------------------------------------------------------

std::vector<Token> Lexer::tokenize() {
    while (!isAtEnd()) {
        start_ = current_;
        scanToken();
    }
    SourceLocation loc(line_, column_);
    tokens_.emplace_back(TokenType::Eof, "", loc);
    return std::move(tokens_);
}

void Lexer::scanToken() {
    char c = advance();
    switch (c) {
        case '(': addToken(TokenType::LParen); break;
        case ')': addToken(TokenType::RParen); break;
        case '[': addToken(TokenType::LBracket); break;
        case ']': addToken(TokenType::RBracket); break;
        case '{': addToken(TokenType::LBrace); break;
        case '}': addToken(TokenType::RBrace); break;
        case ',': addToken(TokenType::Comma); break;
        case '.': addToken(TokenType::Dot); break;
        case ';': addToken(TokenType::Semicolon); break;
        case ':': addToken(TokenType::Colon); break;
        case '~': addToken(TokenType::Tilde); break;
        case '^': addToken(match('=') ? TokenType::CaretEqual : TokenType::Caret); break;
        case '%': addToken(match('=') ? TokenType::PercentEqual : TokenType::Percent); break;
        case '*':
            if (match('*')) addToken(TokenType::StarStar);
            else if (match('=')) addToken(TokenType::StarEqual);
            else addToken(TokenType::Star);
            break;
        case '!':
            if (match('=')) addToken(TokenType::BangEqual);
            else addToken(TokenType::Not);  // ! is the same as "not"
            break;
        case '=':
            if (match('=')) addToken(TokenType::EqualEqual);
            else addToken(TokenType::Equal);
            break;
        case '<':
            if (match('<')) addToken(match('=') ? TokenType::LessLessEqual : TokenType::LessLess);
            else if (match('=')) addToken(TokenType::LessEqual);
            else addToken(TokenType::Less);
            break;
        case '>':
            if (match('>')) addToken(match('=') ? TokenType::GreaterGreaterEqual : TokenType::GreaterGreater);
            else if (match('=')) addToken(TokenType::GreaterEqual);
            else addToken(TokenType::Greater);
            break;
        case '+': addToken(match('=') ? TokenType::PlusEqual : TokenType::Plus); break;
        case '-': addToken(match('=') ? TokenType::MinusEqual : TokenType::Minus); break;
        case '/': addToken(match('=') ? TokenType::SlashEqual : TokenType::Slash); break;
        case '&':
            if (match('=')) addToken(TokenType::AmpEqual);
            else addToken(TokenType::Amp);
            break;
        case '|':
            if (match('=')) addToken(TokenType::PipeEqual);
            else addToken(TokenType::Pipe);
            break;
        case '#': // line comment
            while (peek() != '\n' && !isAtEnd()) advance();
            break;
        case ' ':
        case '\r':
        case '\t':
            break; // whitespace ignored
        case '\n':
            addToken(TokenType::Newline);
            break;
        case '"': scanString(); break;
        default:
            if (std::isdigit(static_cast<unsigned char>(c))) {
                current_--; column_--;
                scanNumber();
            } else if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
                current_--; column_--;
                scanIdentifier();
            } else {
                throw LexError(std::string("unexpected character '") + c + "'",
                               SourceLocation(line_, column_));
            }
    }
}

void Lexer::scanNumber() {
    bool isFloat = false;
    while (std::isdigit(static_cast<unsigned char>(peek()))) advance();

    // Fractional part
    if (peek() == '.' && std::isdigit(static_cast<unsigned char>(peekNext()))) {
        isFloat = true;
        advance(); // '.'
        while (std::isdigit(static_cast<unsigned char>(peek()))) advance();
    }

    // Exponent part (e.g. 1e10, 2.5e-3)
    if (peek() == 'e' || peek() == 'E') {
        isFloat = true;
        advance();
        if (peek() == '+' || peek() == '-') advance();
        while (std::isdigit(static_cast<unsigned char>(peek()))) advance();
    }

    std::string text = source_.substr(start_, current_ - start_);
    if (isFloat) {
        double v = std::stod(text);
        addToken(TokenType::Float, 0, v, text);
    } else {
        long long v = 0;
        try { v = std::stoll(text); } catch (...) { v = 0; }
        addToken(TokenType::Int, v, 0.0, text);
    }
}

void Lexer::scanIdentifier() {
    while (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_') advance();
    std::string text = source_.substr(start_, current_ - start_);
    TokenType type = keywordOrIdent(text);
    addToken(type);
}

void Lexer::scanString() {
    std::string value;
    while (true) {
        if (isAtEnd()) throw LexError("unterminated string", SourceLocation(line_, column_));
        char c = peek();
        if (c == '"') { advance(); break; }
        if (c == '\n') throw LexError("unterminated string (newline inside)", SourceLocation(line_, column_));
        if (c == '\\') {
            advance(); // consume backslash
            char esc = advance();
            switch (esc) {
                case 'n': value += '\n'; break;
                case 't': value += '\t'; break;
                case 'r': value += '\r'; break;
                case '"': value += '"'; break;
                case '\\': value += '\\'; break;
                case '/': value += '/'; break;
                case '0': value += '\0'; break;
                default:
                    value += esc;
                    break;
            }
        } else {
            value += advance();
        }
    }
    addToken(TokenType::String, 0, 0.0, value);
}

} // namespace gds
