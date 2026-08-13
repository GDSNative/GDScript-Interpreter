#include "lexer/Token.h"
#include <iostream>
#include <map>

namespace gds {

// Forward declaration
const char* tokenTypeName(TokenType t);

std::ostream& operator<<(std::ostream& os, const Token& tok) {
    os << "Token(";
    switch (tok.type) {
        case TokenType::Int: os << "Int " << tok.intValue; break;
        case TokenType::Float: os << "Float " << tok.floatValue; break;
        case TokenType::String: os << "String \"" << tok.stringValue << "\""; break;
        case TokenType::Identifier: os << "Identifier " << tok.lexeme; break;
        default: os << tokenTypeName(tok.type); break;
    }
    os << " @ " << tok.location.line << ":" << tok.location.column << ")";
    return os;
}

bool isKeyword(TokenType t) {
    switch (t) {
        case TokenType::Var: case TokenType::Const: case TokenType::Func:
        case TokenType::Return: case TokenType::If: case TokenType::Elif:
        case TokenType::Else: case TokenType::For: case TokenType::While:
        case TokenType::Break: case TokenType::Continue: case TokenType::Pass:
        case TokenType::Match: case TokenType::When: case TokenType::Class:
        case TokenType::Extends: case TokenType::Signal: case TokenType::Enum:
        case TokenType::Static: case TokenType::Self: case TokenType::Super:
        case TokenType::Await: case TokenType::Yield: case TokenType::Assert:
        case TokenType::Preload: case TokenType::ClassName: case TokenType::Void:
        case TokenType::In: case TokenType::Is: case TokenType::As:
        case TokenType::Not: case TokenType::And: case TokenType::Or:
        case TokenType::True: case TokenType::False: case TokenType::Null:
        case TokenType::IntType: case TokenType::FloatType:
        case TokenType::StringType: case TokenType::BoolType:
        case TokenType::ArrayType: case TokenType::DictionaryType:
        case TokenType::Vector2Type:
            return true;
        default:
            return false;
    }
}

const char* tokenTypeName(TokenType t) {
    switch (t) {
        case TokenType::Int: return "Int";
        case TokenType::Float: return "Float";
        case TokenType::String: return "String";
        case TokenType::Identifier: return "Identifier";
        case TokenType::Var: return "var";
        case TokenType::Const: return "const";
        case TokenType::Func: return "func";
        case TokenType::Return: return "return";
        case TokenType::If: return "if";
        case TokenType::Elif: return "elif";
        case TokenType::Else: return "else";
        case TokenType::For: return "for";
        case TokenType::While: return "while";
        case TokenType::Break: return "break";
        case TokenType::Continue: return "continue";
        case TokenType::Pass: return "pass";
        case TokenType::Match: return "match";
        case TokenType::When: return "when";
        case TokenType::Class: return "class";
        case TokenType::Extends: return "extends";
        case TokenType::Signal: return "signal";
        case TokenType::Enum: return "enum";
        case TokenType::Static: return "static";
        case TokenType::Self: return "self";
        case TokenType::Super: return "super";
        case TokenType::Await: return "await";
        case TokenType::Yield: return "yield";
        case TokenType::Assert: return "assert";
        case TokenType::Preload: return "preload";
        case TokenType::ClassName: return "class_name";
        case TokenType::Void: return "void";
        case TokenType::In: return "in";
        case TokenType::Is: return "is";
        case TokenType::As: return "as";
        case TokenType::Not: return "not";
        case TokenType::And: return "and";
        case TokenType::Or: return "or";
        case TokenType::True: return "true";
        case TokenType::False: return "false";
        case TokenType::Null: return "null";
        case TokenType::IntType: return "int";
        case TokenType::FloatType: return "float";
        case TokenType::StringType: return "String";
        case TokenType::BoolType: return "bool";
        case TokenType::ArrayType: return "Array";
        case TokenType::DictionaryType: return "Dictionary";
        case TokenType::Vector2Type: return "Vector2";
        case TokenType::Plus: return "+";
        case TokenType::Minus: return "-";
        case TokenType::Star: return "*";
        case TokenType::Slash: return "/";
        case TokenType::Percent: return "%";
        case TokenType::StarStar: return "**";
        case TokenType::Equal: return "=";
        case TokenType::EqualEqual: return "==";
        case TokenType::BangEqual: return "!=";
        case TokenType::Less: return "<";
        case TokenType::LessEqual: return "<=";
        case TokenType::Greater: return ">";
        case TokenType::GreaterEqual: return ">=";
        case TokenType::AndAnd: return "and";
        case TokenType::OrOr: return "or";
        case TokenType::NotNot: return "not";
        case TokenType::PlusEqual: return "+=";
        case TokenType::MinusEqual: return "-=";
        case TokenType::StarEqual: return "*=";
        case TokenType::SlashEqual: return "/=";
        case TokenType::PercentEqual: return "%=";
        case TokenType::Amp: return "&";
        case TokenType::Pipe: return "|";
        case TokenType::Caret: return "^";
        case TokenType::Tilde: return "~";
        case TokenType::LessLess: return "<<";
        case TokenType::GreaterGreater: return ">>";
        case TokenType::AmpEqual: return "&=";
        case TokenType::PipeEqual: return "|=";
        case TokenType::CaretEqual: return "^=";
        case TokenType::LessLessEqual: return "<<=";
        case TokenType::GreaterGreaterEqual: return ">>=";
        case TokenType::LParen: return "(";
        case TokenType::RParen: return ")";
        case TokenType::LBracket: return "[";
        case TokenType::RBracket: return "]";
        case TokenType::LBrace: return "{";
        case TokenType::RBrace: return "}";
        case TokenType::Dot: return ".";
        case TokenType::Comma: return ",";
        case TokenType::Colon: return ":";
        case TokenType::Semicolon: return ";";
        case TokenType::Arrow: return "->";
        case TokenType::Newline: return "NEWLINE";
        case TokenType::Eof: return "EOF";
        default: return "?";
    }
}

TokenType keywordOrIdent(const std::string& word) {
    static const std::map<std::string, TokenType> kw = {
        {"var", TokenType::Var}, {"const", TokenType::Const},
        {"func", TokenType::Func}, {"return", TokenType::Return},
        {"if", TokenType::If}, {"elif", TokenType::Elif}, {"else", TokenType::Else},
        {"for", TokenType::For}, {"while", TokenType::While},
        {"break", TokenType::Break}, {"continue", TokenType::Continue},
        {"pass", TokenType::Pass}, {"match", TokenType::Match},
        {"when", TokenType::When}, {"class", TokenType::Class},
        {"extends", TokenType::Extends}, {"signal", TokenType::Signal},
        {"enum", TokenType::Enum}, {"static", TokenType::Static},
        {"self", TokenType::Self}, {"super", TokenType::Super},
        {"await", TokenType::Await}, {"yield", TokenType::Yield},
        {"assert", TokenType::Assert}, {"preload", TokenType::Preload},
        {"class_name", TokenType::ClassName}, {"void", TokenType::Void},
        {"in", TokenType::In}, {"is", TokenType::Is}, {"as", TokenType::As},
        {"not", TokenType::Not}, {"and", TokenType::And}, {"or", TokenType::Or},
        {"true", TokenType::True}, {"false", TokenType::False},
        {"null", TokenType::Null},
        {"int", TokenType::IntType}, {"float", TokenType::FloatType},
        {"String", TokenType::StringType}, {"bool", TokenType::BoolType},
        {"Array", TokenType::ArrayType}, {"Dictionary", TokenType::DictionaryType},
        {"Vector2", TokenType::Vector2Type},
    };
    auto it = kw.find(word);
    if (it != kw.end()) return it->second;
    return TokenType::Identifier;
}

} // namespace gds
