#pragma once

#include <memory>
#include <string>
#include <vector>
#include <variant>
#include <utility>
#include "lexer/Token.h"

namespace gds {

// ---- forward declarations -------------------------------------------------
struct Expr;
struct Stmt;
using ExprPtr = std::shared_ptr<Expr>;
using StmtPtr = std::shared_ptr<Stmt>;

// ---- expression nodes -----------------------------------------------------

struct LiteralExpr {
    enum class Kind { Int, Float, String, Bool, Null };
    Kind kind = Kind::Null;
    long long intVal = 0;
    double floatVal = 0.0;
    std::string strVal;
    bool boolVal = false;
};

struct IdentifierExpr {
    std::string name;
};

struct UnaryExpr {
    Token op;
    ExprPtr operand;
};

struct BinaryExpr {
    ExprPtr left;
    Token op;
    ExprPtr right;
};

struct LogicalExpr {
    ExprPtr left;
    Token op;
    ExprPtr right;
};

struct GroupingExpr {
    ExprPtr expr;
};

struct CallExpr {
    ExprPtr callee;
    std::vector<ExprPtr> arguments;
};

struct IndexExpr {
    ExprPtr object;
    ExprPtr index;
};

struct ArrayExpr {
    std::vector<ExprPtr> elements;
};

struct DictExpr {
    std::vector<std::pair<ExprPtr, ExprPtr>> entries;
};

struct TernaryExpr {
    ExprPtr condition;
    ExprPtr thenExpr;
    ExprPtr elseExpr;
};

struct AssignExpr {
    std::string name;
    Token op;            // '=', '+=', '-=', etc.
    ExprPtr value;
};

// arr[i] = val  or  dict[key] = val
struct IndexAssignExpr {
    ExprPtr object;
    ExprPtr index;
    ExprPtr value;
};

// ---- expression wrapper with source location -----------------------------

struct Expr {
    using Data = std::variant<
        LiteralExpr, IdentifierExpr, UnaryExpr, BinaryExpr, LogicalExpr,
        GroupingExpr, CallExpr, IndexExpr, ArrayExpr, DictExpr, TernaryExpr,
        AssignExpr, IndexAssignExpr>;
    Data data;
    SourceLocation location;

    Expr() = default;
    template <typename T>
    Expr(T d, SourceLocation loc = {}) : data(std::move(d)), location(loc) {}
};

// ---- statement nodes ------------------------------------------------------

struct Param {
    std::string name;
    std::string typeHint;
    ExprPtr defaultValue;   // may be null
};

struct ExpressionStmt {
    ExprPtr expr;
};

struct VarDeclStmt {
    Token name;
    std::string typeHint;
    ExprPtr initializer;    // may be null
    bool isConst = false;
};

struct BlockStmt {
    std::vector<StmtPtr> statements;
};

struct IfStmt {
    ExprPtr condition;
    StmtPtr thenBranch;
    StmtPtr elseBranch;     // may be null
};

struct WhileStmt {
    ExprPtr condition;
    StmtPtr body;
};

struct ForStmt {
    std::string varName;
    ExprPtr iterable;
    StmtPtr body;
};

struct FuncDeclStmt {
    Token name;
    std::vector<Param> params;
    StmtPtr body;           // BlockStmt
    bool isStatic = false;
};

struct ReturnStmt {
    ExprPtr value;          // may be null
};

struct BreakStmt {};
struct ContinueStmt {};
struct PassStmt {};

struct AssertStmt {
    ExprPtr condition;
    ExprPtr message;        // may be null
};

struct MatchCase {
    std::vector<ExprPtr> patterns;  // empty for default (_)
    StmtPtr body;
};

struct MatchStmt {
    ExprPtr value;
    std::vector<MatchCase> cases;
};

// Statement wrapper for index assignment (arr[i] = val)
struct IndexAssignStmt {
    ExprPtr object;
    ExprPtr index;
    ExprPtr value;
};

// ---- statement wrapper with source location ------------------------------

struct Stmt {
    using Data = std::variant<
        ExpressionStmt, VarDeclStmt, BlockStmt, IfStmt, WhileStmt, ForStmt,
        FuncDeclStmt, ReturnStmt, BreakStmt, ContinueStmt, PassStmt,
        AssertStmt, MatchStmt, IndexAssignStmt>;
    Data data;
    SourceLocation location;

    Stmt() = default;
    template <typename T>
    Stmt(T d, SourceLocation loc = {}) : data(std::move(d)), location(loc) {}
};

// A parsed program is a list of top-level statements.
using Program = std::vector<StmtPtr>;

// ---- helper to build a BlockStmt -----------------------------------------

inline StmtPtr makeBlock(std::vector<StmtPtr> stmts, SourceLocation loc = {}) {
    return std::make_shared<Stmt>(BlockStmt{std::move(stmts)}, loc);
}

} // namespace gds
