#pragma once

#include <memory>
#include "ast/Ast.h"
#include "runtime/Value.h"
#include "runtime/Environment.h"

namespace gds {

// Control-flow signals – thrown as exceptions to unwind the call stack
// without threading a return value through every function.
struct BreakSignal    {};
struct ContinueSignal {};

// ============================================================================
// Interpreter – walks the AST and executes it.
// ============================================================================

class Interpreter {
public:
    Interpreter();

    // Execute a whole program (list of top-level statements).
    void run(const Program& program);

    // Access the global environment (for REPL variable display, etc.).
    std::shared_ptr<Environment> globalEnv() const { return global_; }

private:
    Value eval(const ExprPtr& expr);
    void execute(const StmtPtr& stmt);
    void executeBlock(const std::vector<StmtPtr>& stmts,
                      std::shared_ptr<Environment> env);
    Value callFunction(const GdFunction& func, const std::vector<Value>& args);
    Value callBuiltin(BuiltinPtr fn, const std::vector<Value>& args);
    Value callArrayMethod(Value& array, const std::string& method, const std::vector<ExprPtr>& args);
    static const std::vector<StmtPtr>& blockStmts(const StmtPtr& s);
    static bool valuesEqual(const Value& a, const Value& b);
    static bool valueIn(const Value& needle, const Value& haystack);

    std::shared_ptr<Environment> global_;
    std::shared_ptr<Environment> current_;
};

} // namespace gds
