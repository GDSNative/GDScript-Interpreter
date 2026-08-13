#pragma once

#include <vector>
#include <memory>
#include "lexer/Token.h"
#include "ast/Ast.h"

namespace gds {

// Recursive-descent parser with precedence-climbing for expressions.
//
// Consumes the token stream produced by the Lexer and builds an AST.
// Indentation-sensitive blocks are handled by comparing token column positions,
// which keeps the Lexer simple (no INDENT/DEDENT tokens needed).
class Parser {
public:
    explicit Parser(std::vector<Token> tokens);

    // Parses the whole program.  Throws ParseError on invalid syntax.
    Program parseProgram();

private:
    // ---- statement parsing ------------------------------------------------
    StmtPtr declaration();
    StmtPtr statement();
    StmtPtr varDeclaration(bool isConst);
    StmtPtr funcDeclaration();
    StmtPtr ifStatement();
    StmtPtr whileStatement();
    StmtPtr forStatement();
    StmtPtr returnStatement();
    StmtPtr assertStatement();
    StmtPtr matchStatement();
    StmtPtr expressionStatement();
    StmtPtr block();  // bare block: { ... }

    // ---- block parsing (indentation-aware) --------------------------------
    // Parses a block of statements indented relative to the current position.
    // Returns a BlockStmt (possibly empty).
    StmtPtr parseBlock();

    // ---- expression parsing (precedence climbing) -------------------------
    ExprPtr expression();
    ExprPtr ternary();
    ExprPtr logicOr();
    ExprPtr logicAnd();
    ExprPtr logicNot();
    ExprPtr inExpr();
    ExprPtr comparison();
    ExprPtr bitOr();
    ExprPtr bitXor();
    ExprPtr bitAnd();
    ExprPtr bitShift();
    ExprPtr additive();
    ExprPtr multiplicative();
    ExprPtr unary();
    ExprPtr call();
    ExprPtr primary();

    // ---- helpers ----------------------------------------------------------
    bool match(TokenType type);
    bool check(TokenType type) const;
    const Token& advance();
    const Token& peek() const;
    const Token& previous() const;
    bool isAtEnd() const;
    Token consume(TokenType type, const std::string& message);
    [[noreturn]] void error(const std::string& message);
    void synchronize();

    // Parse a comma-separated parameter list inside parentheses.
    std::vector<Param> parseParams();

    std::vector<Token> tokens_;
    std::size_t current_ = 0;
};

} // namespace gds
