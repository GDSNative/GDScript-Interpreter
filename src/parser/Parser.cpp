#include "parser/Parser.h"
#include "common/Error.h"

namespace gds {

// ============================================================================
// Construction / entry point
// ============================================================================

Parser::Parser(std::vector<Token> tokens) : tokens_(std::move(tokens)) {}

Program Parser::parseProgram() {
    Program program;
    while (!isAtEnd()) {
        while (match(TokenType::Newline)) {}
        if (isAtEnd()) break;
        program.push_back(declaration());
    }
    return program;
}

// ============================================================================
// Statement parsing
// ============================================================================

StmtPtr Parser::declaration() {
    if (check(TokenType::Var))   return varDeclaration(false);
    if (check(TokenType::Const)) return varDeclaration(true);
    if (check(TokenType::Func))  return funcDeclaration();
    return statement();
}

StmtPtr Parser::statement() {
    if (check(TokenType::If))       return ifStatement();
    if (check(TokenType::While))    return whileStatement();
    if (check(TokenType::For))      return forStatement();
    if (check(TokenType::Return))   return returnStatement();
    if (check(TokenType::Assert))   return assertStatement();
    if (check(TokenType::Match))    return matchStatement();
    if (check(TokenType::Break))    { Token t = advance(); return std::make_shared<Stmt>(BreakStmt{}, t.location); }
    if (check(TokenType::Continue)) { Token t = advance(); return std::make_shared<Stmt>(ContinueStmt{}, t.location); }
    if (check(TokenType::Pass))     { Token t = advance(); return std::make_shared<Stmt>(PassStmt{}, t.location); }    return expressionStatement();
}

// ---- var / const ----------------------------------------------------------

StmtPtr Parser::varDeclaration(bool isConst) {
    Token keyword = isConst
        ? consume(TokenType::Const, "expected 'const'")
        : consume(TokenType::Var,   "expected 'var'");
    Token nameTok = consume(TokenType::Identifier, "expected variable name");
    std::string typeHint;
    if (match(TokenType::Colon)) {
        if (check(TokenType::Identifier) || isKeyword(peek().type))
            typeHint = advance().lexeme;
    }
    ExprPtr initializer = nullptr;
    if (match(TokenType::Equal)) initializer = expression();
    return std::make_shared<Stmt>(
        VarDeclStmt{nameTok, typeHint, initializer, isConst}, keyword.location);
}

// ---- func ----------------------------------------------------------------

StmtPtr Parser::funcDeclaration() {
    Token funcTok = consume(TokenType::Func, "expected 'func'");
    Token name    = consume(TokenType::Identifier, "expected function name");
    consume(TokenType::LParen, "expected '('");
    std::vector<Param> params = parseParams();
    consume(TokenType::RParen, "expected ')'");
    if (match(TokenType::Arrow)) {
        if (check(TokenType::Identifier) || isKeyword(peek().type)) advance();
    }
    consume(TokenType::Colon, "expected ':' after function signature");
    StmtPtr body = parseBlock();
    return std::make_shared<Stmt>(FuncDeclStmt{name, std::move(params), body, false}, funcTok.location);
}

std::vector<Param> Parser::parseParams() {
    std::vector<Param> params;
    if (check(TokenType::RParen)) return params;
    do {
        Param p;
        p.name = consume(TokenType::Identifier, "expected parameter name").lexeme;
        if (match(TokenType::Colon)) {
            if (check(TokenType::Identifier) || isKeyword(peek().type))
                p.typeHint = advance().lexeme;
        }
        if (match(TokenType::Equal)) p.defaultValue = expression();
        params.push_back(std::move(p));
    } while (match(TokenType::Comma));
    return params;
}

// ---- if / elif / else ----------------------------------------------------

StmtPtr Parser::ifStatement() {
    Token kw = consume(TokenType::If, "expected 'if'");
    ExprPtr condition = expression();
    consume(TokenType::Colon, "expected ':'");
    StmtPtr thenBranch = parseBlock();
    StmtPtr elseBranch = nullptr;
    while (match(TokenType::Elif)) {
        ExprPtr elifCond = expression();
        consume(TokenType::Colon, "expected ':'");
        StmtPtr elifThen = parseBlock();
        elseBranch = std::make_shared<Stmt>(IfStmt{elifCond, elifThen, elseBranch}, peek().location);
    }
    if (match(TokenType::Else)) {
        consume(TokenType::Colon, "expected ':'");
        elseBranch = parseBlock();
    }
    return std::make_shared<Stmt>(IfStmt{condition, thenBranch, elseBranch}, kw.location);
}

// ---- while ---------------------------------------------------------------

StmtPtr Parser::whileStatement() {
    Token kw = consume(TokenType::While, "expected 'while'");
    ExprPtr condition = expression();
    consume(TokenType::Colon, "expected ':'");
    StmtPtr body = parseBlock();
    return std::make_shared<Stmt>(WhileStmt{condition, body}, kw.location);
}

// ---- for -----------------------------------------------------------------

StmtPtr Parser::forStatement() {
    Token kw = consume(TokenType::For, "expected 'for'");
    Token varTok = consume(TokenType::Identifier, "expected variable name");
    consume(TokenType::In, "expected 'in'");
    ExprPtr iterable = expression();
    consume(TokenType::Colon, "expected ':'");
    StmtPtr body = parseBlock();
    return std::make_shared<Stmt>(ForStmt{varTok.lexeme, iterable, body}, kw.location);
}

// ---- return --------------------------------------------------------------

StmtPtr Parser::returnStatement() {
    Token kw = consume(TokenType::Return, "expected 'return'");
    ExprPtr value = nullptr;
    if (!check(TokenType::Newline) && !isAtEnd()) value = expression();
    return std::make_shared<Stmt>(ReturnStmt{value}, kw.location);
}

// ---- assert --------------------------------------------------------------

StmtPtr Parser::assertStatement() {
    Token kw = consume(TokenType::Assert, "expected 'assert'");
    consume(TokenType::LParen, "expected '('");
    ExprPtr cond = expression();
    ExprPtr msg  = nullptr;
    if (match(TokenType::Comma)) msg = expression();
    consume(TokenType::RParen, "expected ')'");
    return std::make_shared<Stmt>(AssertStmt{cond, msg}, kw.location);
}

// ---- match ---------------------------------------------------------------

StmtPtr Parser::matchStatement() {
    Token kw = consume(TokenType::Match, "expected 'match'");
    ExprPtr value = expression();
    consume(TokenType::Colon, "expected ':'");
    while (match(TokenType::Newline)) {}
    if (isAtEnd()) return std::make_shared<Stmt>(MatchStmt{value, {}}, kw.location);
    int caseIndent = peek().location.column;
    std::vector<MatchCase> cases;
    while (!isAtEnd()) {
        while (check(TokenType::Newline)) advance();
        if (isAtEnd()) break;
        if (peek().location.column < caseIndent) break;
        std::vector<ExprPtr> patterns;
        if (check(TokenType::Identifier) && peek().lexeme == "_") {
            advance();
        } else {
            patterns.push_back(expression());
            while (match(TokenType::Comma)) patterns.push_back(expression());
        }
        consume(TokenType::Colon, "expected ':'");
        while (match(TokenType::Newline)) {}
        if (isAtEnd() || peek().location.column <= caseIndent) {
            cases.push_back(MatchCase{std::move(patterns), makeBlock({})});
            continue;
        }
        int bodyIndent = peek().location.column;
        std::vector<StmtPtr> bodyStmts;
        while (!isAtEnd()) {
            while (check(TokenType::Newline)) advance();
            if (isAtEnd()) break;
            if (peek().location.column < bodyIndent) break;
            bodyStmts.push_back(declaration());
        }
        cases.push_back(MatchCase{std::move(patterns), makeBlock(std::move(bodyStmts))});
    }
    return std::make_shared<Stmt>(MatchStmt{value, std::move(cases)}, kw.location);
}

// ---- expression statement ------------------------------------------------

StmtPtr Parser::expressionStatement() {
    ExprPtr expr = expression();
    // Handle arr[i] = val  or  arr[i] += val
    if (auto* idx = std::get_if<IndexExpr>(&expr->data)) {
        if (check(TokenType::Equal) || check(TokenType::PlusEqual) ||
            check(TokenType::MinusEqual) || check(TokenType::StarEqual) ||
            check(TokenType::SlashEqual) || check(TokenType::PercentEqual)) {
            Token op = advance();
            ExprPtr val = expression();
            return std::make_shared<Stmt>(
                IndexAssignStmt{idx->object, idx->index, val}, expr->location);
        }
    }
    return std::make_shared<Stmt>(ExpressionStmt{expr}, expr->location);
}

// ---- bare block { ... } --------------------------------------------------

StmtPtr Parser::block() {
    consume(TokenType::LBrace, "expected '{'");
    std::vector<StmtPtr> stmts;
    while (!check(TokenType::RBrace) && !isAtEnd()) {
        stmts.push_back(declaration());
        while (match(TokenType::Newline)) {}
    }
    consume(TokenType::RBrace, "expected '}'");
    return makeBlock(std::move(stmts));
}

// ============================================================================
// Indentation-aware block parsing
// ============================================================================

StmtPtr Parser::parseBlock() {
    while (match(TokenType::Newline)) {}
    if (isAtEnd()) return makeBlock({});
    int blockIndent = peek().location.column;
    std::vector<StmtPtr> stmts;
    while (!isAtEnd()) {
        while (check(TokenType::Newline)) advance();
        if (isAtEnd()) break;
        if (peek().location.column < blockIndent) break;
        stmts.push_back(declaration());
    }
    return makeBlock(std::move(stmts));
}

// ============================================================================
// Expression parsing – precedence climbing
//
// Precedence (low -> high):
//   ternary  ->  or  ->  and  ->  not  ->  in
//   comparison  ->  bitor  ->  bitxor  ->  bitand  ->  shift
//   additive  ->  multiplicative  ->  unary  ->  call  ->  primary
// ============================================================================

ExprPtr Parser::expression() { return ternary(); }

// GDScript ternary:  value_if_true if condition else value_if_false
// We parse a logical-or expression first; if 'if' follows, we rewrite it.
ExprPtr Parser::ternary() {
    ExprPtr thenExpr = logicOr();
    if (check(TokenType::If)) {
        Token ifTok = advance();       // consume 'if'
        ExprPtr condition = logicOr(); // condition
        consume(TokenType::Else, "expected 'else' in ternary expression");
        ExprPtr elseExpr = ternary();  // else branch (right-assoc)
        return std::make_shared<Expr>(TernaryExpr{condition, thenExpr, elseExpr}, thenExpr->location);
    }
    return thenExpr;
}

ExprPtr Parser::logicOr() {
    ExprPtr left = logicAnd();
    while (check(TokenType::Or)) {
        Token op = advance();
        ExprPtr right = logicAnd();
        left = std::make_shared<Expr>(LogicalExpr{left, op, right}, left->location);
    }
    return left;
}

ExprPtr Parser::logicAnd() {
    ExprPtr left = logicNot();
    while (check(TokenType::And)) {
        Token op = advance();
        ExprPtr right = logicNot();
        left = std::make_shared<Expr>(LogicalExpr{left, op, right}, left->location);
    }
    return left;
}

ExprPtr Parser::logicNot() {
    if (check(TokenType::Not)) {
        Token op = advance();
        ExprPtr operand = logicNot();
        return std::make_shared<Expr>(UnaryExpr{op, operand}, op.location);
    }
    return inExpr();
}

ExprPtr Parser::inExpr() {
    ExprPtr left = comparison();
    if (check(TokenType::In)) {
        Token op = advance();
        ExprPtr right = comparison();
        left = std::make_shared<Expr>(BinaryExpr{left, op, right}, left->location);
    }
    return left;
}

ExprPtr Parser::comparison() {
    ExprPtr left = bitOr();
    while (check(TokenType::EqualEqual)  || check(TokenType::BangEqual) ||
           check(TokenType::Less)        || check(TokenType::LessEqual) ||
           check(TokenType::Greater)     || check(TokenType::GreaterEqual) ||
           check(TokenType::Is)          || check(TokenType::As)) {
        Token op = advance();
        ExprPtr right = bitOr();
        left = std::make_shared<Expr>(BinaryExpr{left, op, right}, left->location);
    }
    return left;
}

ExprPtr Parser::bitOr() {
    ExprPtr left = bitXor();
    while (check(TokenType::Pipe)) { Token op = advance(); ExprPtr right = bitXor(); left = std::make_shared<Expr>(BinaryExpr{left, op, right}, left->location); }
    return left;
}

ExprPtr Parser::bitXor() {
    ExprPtr left = bitAnd();
    while (check(TokenType::Caret)) { Token op = advance(); ExprPtr right = bitAnd(); left = std::make_shared<Expr>(BinaryExpr{left, op, right}, left->location); }
    return left;
}

ExprPtr Parser::bitAnd() {
    ExprPtr left = bitShift();
    while (check(TokenType::Amp)) { Token op = advance(); ExprPtr right = bitShift(); left = std::make_shared<Expr>(BinaryExpr{left, op, right}, left->location); }
    return left;
}

ExprPtr Parser::bitShift() {
    ExprPtr left = additive();
    while (check(TokenType::LessLess) || check(TokenType::GreaterGreater)) { Token op = advance(); ExprPtr right = additive(); left = std::make_shared<Expr>(BinaryExpr{left, op, right}, left->location); }
    return left;
}

ExprPtr Parser::additive() {
    ExprPtr left = multiplicative();
    while (check(TokenType::Plus) || check(TokenType::Minus)) { Token op = advance(); ExprPtr right = multiplicative(); left = std::make_shared<Expr>(BinaryExpr{left, op, right}, left->location); }
    return left;
}

ExprPtr Parser::multiplicative() {
    ExprPtr left = unary();
    while (check(TokenType::Star) || check(TokenType::Slash) || check(TokenType::Percent) || check(TokenType::StarStar)) { Token op = advance(); ExprPtr right = unary(); left = std::make_shared<Expr>(BinaryExpr{left, op, right}, left->location); }
    return left;
}

ExprPtr Parser::unary() {
    if (check(TokenType::Minus) || check(TokenType::Plus) || check(TokenType::Not) || check(TokenType::Tilde)) {
        Token op = advance();
        ExprPtr operand = unary();
        return std::make_shared<Expr>(UnaryExpr{op, operand}, op.location);
    }
    return call();
}

ExprPtr Parser::call() {
    ExprPtr expr = primary();
    while (true) {
        if (match(TokenType::LParen)) {
            std::vector<ExprPtr> args;
            if (!check(TokenType::RParen)) {
                do { args.push_back(expression()); } while (match(TokenType::Comma));
            }
            consume(TokenType::RParen, "expected ')'");
            expr = std::make_shared<Expr>(CallExpr{expr, std::move(args)}, expr->location);
        } else if (match(TokenType::LBracket)) {
            ExprPtr index = expression();
            consume(TokenType::RBracket, "expected ']'");
            expr = std::make_shared<Expr>(IndexExpr{expr, index}, expr->location);
        } else if (match(TokenType::Dot)) {
            Token prop = consume(TokenType::Identifier, "expected property name");
            auto propExpr = std::make_shared<Expr>(LiteralExpr{LiteralExpr::Kind::String, 0, 0.0, prop.lexeme, false}, prop.location);
            expr = std::make_shared<Expr>(IndexExpr{expr, propExpr}, expr->location);
        } else break;
    }
    return expr;
}

ExprPtr Parser::primary() {
    if (check(TokenType::Int)) {
        Token tok = advance();
        return std::make_shared<Expr>(LiteralExpr{LiteralExpr::Kind::Int, tok.intValue, 0.0, "", false}, tok.location);
    }
    if (check(TokenType::Float)) {
        Token tok = advance();
        return std::make_shared<Expr>(LiteralExpr{LiteralExpr::Kind::Float, 0, tok.floatValue, "", false}, tok.location);
    }
    if (check(TokenType::String)) {
        Token tok = advance();
        return std::make_shared<Expr>(LiteralExpr{LiteralExpr::Kind::String, 0, 0.0, tok.stringValue, false}, tok.location);
    }
    if (check(TokenType::True)) {
        Token tok = advance();
        return std::make_shared<Expr>(LiteralExpr{LiteralExpr::Kind::Bool, 0, 0.0, "", true}, tok.location);
    }
    if (check(TokenType::False)) {
        Token tok = advance();
        return std::make_shared<Expr>(LiteralExpr{LiteralExpr::Kind::Bool, 0, 0.0, "", false}, tok.location);
    }
    if (check(TokenType::Null)) {
        Token tok = advance();
        return std::make_shared<Expr>(LiteralExpr{LiteralExpr::Kind::Null, 0, 0.0, "", false}, tok.location);
    }
    if (check(TokenType::Identifier) && current_ + 1 < tokens_.size()) {
        Token nameTok = peek();
        TokenType next = tokens_[current_ + 1].type;
        bool isAssign = (next == TokenType::Equal || next == TokenType::PlusEqual || next == TokenType::MinusEqual ||
            next == TokenType::StarEqual || next == TokenType::SlashEqual || next == TokenType::PercentEqual ||
            next == TokenType::AmpEqual || next == TokenType::PipeEqual || next == TokenType::CaretEqual ||
            next == TokenType::LessLessEqual || next == TokenType::GreaterGreaterEqual);
        if (isAssign) {
            advance();
            Token op = advance();
            ExprPtr val = expression();
            return std::make_shared<Expr>(AssignExpr{nameTok.lexeme, op, val}, nameTok.location);
        }
    }
    // Keywords used as function names: bool(), int(), float(), etc.
    if (isKeyword(peek().type) && current_ + 1 < tokens_.size() &&
        tokens_[current_ + 1].type == TokenType::LParen) {
        Token tok = advance();
        return std::make_shared<Expr>(IdentifierExpr{tok.lexeme}, tok.location);
    }
    if (check(TokenType::Identifier)) {
        Token tok = advance();
        return std::make_shared<Expr>(IdentifierExpr{tok.lexeme}, tok.location);
    }
    if (match(TokenType::LParen)) {
        ExprPtr expr = expression();
        consume(TokenType::RParen, "expected ')'");
        return std::make_shared<Expr>(GroupingExpr{expr}, expr->location);
    }
    if (match(TokenType::LBracket)) {
        std::vector<ExprPtr> elems;
        while (match(TokenType::Newline)) {} // skip newlines inside array
        if (!check(TokenType::RBracket)) {
            do {
                while (match(TokenType::Newline)) {} // skip newlines before element
                elems.push_back(expression());
                while (match(TokenType::Newline)) {} // skip newlines after element
            } while (match(TokenType::Comma));
        }
        while (match(TokenType::Newline)) {} // skip newlines before closing bracket
        consume(TokenType::RBracket, "expected ']'");
        return std::make_shared<Expr>(ArrayExpr{std::move(elems)}, peek().location);
    }
    if (match(TokenType::LBrace)) {
        std::vector<std::pair<ExprPtr, ExprPtr>> entries;
        while (match(TokenType::Newline)) {} // skip newlines inside dict
        if (!check(TokenType::RBrace)) {
            do {
                while (match(TokenType::Newline)) {} // skip newlines before key
                ExprPtr key = expression();
                consume(TokenType::Colon, "expected ':' in dictionary");
                ExprPtr val = expression();
                entries.emplace_back(std::move(key), std::move(val));
                while (match(TokenType::Newline)) {} // skip newlines after value
            } while (match(TokenType::Comma));
        }
        while (match(TokenType::Newline)) {} // skip newlines before closing brace
        consume(TokenType::RBrace, "expected '}'");
        return std::make_shared<Expr>(DictExpr{std::move(entries)}, peek().location);
    }    error("unexpected token '" + peek().lexeme + "'");
}

// ============================================================================
// Helpers
// ============================================================================

bool Parser::match(TokenType type) { if (check(type)) { advance(); return true; } return false; }
bool Parser::check(TokenType type) const { return !isAtEnd() && peek().type == type; }
const Token& Parser::advance() { if (!isAtEnd()) current_++; return previous(); }
const Token& Parser::peek() const {
    static const Token eofToken(TokenType::Eof, "", SourceLocation());
    return (current_ < tokens_.size()) ? tokens_[current_] : eofToken;
}
const Token& Parser::previous() const { return tokens_[current_ > 0 ? current_ - 1 : 0]; }
bool Parser::isAtEnd() const { return current_ >= tokens_.size() || peek().type == TokenType::Eof; }
Token Parser::consume(TokenType type, const std::string& message) { if (check(type)) return advance(); error(message); }
void Parser::error(const std::string& message) { throw ParseError(message, peek().location); }
void Parser::synchronize() {
    while (!isAtEnd()) {
        if (previous().type == TokenType::Newline) return;
        switch (peek().type) {
            case TokenType::Class: case TokenType::Func: case TokenType::Var: case TokenType::Const:
            case TokenType::If: case TokenType::While: case TokenType::For: case TokenType::Return:
            case TokenType::Match: case TokenType::Assert: return;
            default: advance();
        }
    }
}

} // namespace gds
