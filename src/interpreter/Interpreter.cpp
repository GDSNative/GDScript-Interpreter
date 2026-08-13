#include "interpreter/Interpreter.h"
#include "runtime/Builtins.h"
#include "common/Error.h"
#include <cmath>
#include <sstream>
#include <algorithm>
#include <iostream>

namespace gds {

// ============================================================================
// Construction
// ============================================================================

Interpreter::Interpreter()
    : global_(std::make_shared<Environment>(nullptr)),
      current_(global_)
{
    registerBuiltins(global_);
}

void Interpreter::run(const Program& program) {
    try {
        for (const auto& stmt : program) execute(stmt);
    } catch (const BreakSignal&) {
        throw RuntimeError("break outside loop");
    } catch (const ContinueSignal&) {
        throw RuntimeError("continue outside loop");
    }
}

void Interpreter::executeBlock(const std::vector<StmtPtr>& stmts,
                               std::shared_ptr<Environment> env) {
    auto previous = current_;
    current_ = env;
    try {
        for (const auto& s : stmts) execute(s);
    } catch (...) { current_ = previous; throw; }
    current_ = previous;
}

const std::vector<StmtPtr>& Interpreter::blockStmts(const StmtPtr& s) {
    static const std::vector<StmtPtr> empty;
    if (!s) return empty;
    if (auto* p = std::get_if<BlockStmt>(&s->data)) return p->statements;
    return empty;
}

// ============================================================================
// Statement execution
// ============================================================================

void Interpreter::execute(const StmtPtr& stmt) {
    if (!stmt) return;
    auto& d = stmt->data;

    if (auto* s = std::get_if<ExpressionStmt>(&d)) {
        eval(s->expr);
    } else if (auto* s = std::get_if<IndexAssignStmt>(&d)) {
        Value object = eval(s->object);
        Value idx = eval(s->index);
        Value val = eval(s->value);
        if (object.isArray()) {
            auto& arr = *std::get<ArrayPtr>(object.data);
            long long i = idx.asInt();
            if (i < 0) i += static_cast<long long>(arr.size());
            if (i < 0 || static_cast<std::size_t>(i) >= arr.size())
                throw RuntimeError("array index out of range");
            arr[static_cast<std::size_t>(i)] = val;
        } else if (object.isDictionary()) {
            auto dict = std::get<DictionaryPtr>(object.data);
            for (auto& [k, v] : *dict) {
                if (valuesEqual(k, idx)) { v = val; return; }
            }
            dict->emplace_back(idx, val);
        } else {
            throw RuntimeError("cannot assign to index of " + object.typeName());
        }
    } else if (auto* s = std::get_if<VarDeclStmt>(&d)) {
        Value val = s->initializer ? eval(s->initializer) : Value(nullptr);
        current_->define(s->name.lexeme, std::move(val));
    } else if (auto* s = std::get_if<BlockStmt>(&d)) {
        auto blockEnv = std::make_shared<Environment>(current_);
        executeBlock(s->statements, blockEnv);
    } else if (auto* s = std::get_if<IfStmt>(&d)) {
        if (eval(s->condition).isTrue()) execute(s->thenBranch);
        else if (s->elseBranch) execute(s->elseBranch);
    } else if (auto* s = std::get_if<WhileStmt>(&d)) {
        while (eval(s->condition).isTrue()) {
            try {
                auto loopEnv = std::make_shared<Environment>(current_);
                executeBlock(blockStmts(s->body), loopEnv);
            } catch (const BreakSignal&) { break; }
              catch (const ContinueSignal&) {}
        }
    } else if (auto* s = std::get_if<ForStmt>(&d)) {
        Value iterable = eval(s->iterable);
        std::vector<Value> elements;
        if (iterable.isInt()) {
            long long n = iterable.asInt();
            if (n < 0) n = 0;
            elements.reserve(static_cast<std::size_t>(n));
            for (long long i = 0; i < n; ++i) elements.emplace_back(i);
        } else if (iterable.isArray()) {
            elements = *std::get<ArrayPtr>(iterable.data);
        } else if (iterable.isDictionary()) {
            for (const auto& [k, _] : *std::get<DictionaryPtr>(iterable.data))
                elements.push_back(k);
        } else if (iterable.isString()) {
            const auto& str = std::get<std::string>(iterable.data);
            for (char c : str) elements.emplace_back(std::string(1, c));
        } else {
            throw RuntimeError("cannot iterate over " + iterable.typeName());
        }
        for (const auto& elem : elements) {
            auto loopEnv = std::make_shared<Environment>(current_);
            loopEnv->define(s->varName, elem);
            try { executeBlock(blockStmts(s->body), loopEnv); }
            catch (const BreakSignal&) { break; }
              catch (const ContinueSignal&) {}
        }
    } else if (auto* s = std::get_if<FuncDeclStmt>(&d)) {
        auto closure = current_;
        auto fn = std::make_shared<GdFunction>(
            GdFunction{std::make_shared<FuncDeclStmt>(*s), closure});
        current_->define(s->name.lexeme, Value(fn));
    } else if (auto* s = std::get_if<ReturnStmt>(&d)) {
        Value val = s->value ? eval(s->value) : Value(nullptr);
        throw ReturnSignal{val};
    } else if (std::get_if<BreakStmt>(&d)) {
        throw BreakSignal{};
    } else if (std::get_if<ContinueStmt>(&d)) {
        throw ContinueSignal{};
    } else if (std::get_if<PassStmt>(&d)) {
        // no-op
    } else if (auto* s = std::get_if<AssertStmt>(&d)) {
        Value cond = eval(s->condition);
        if (!cond.isTrue()) {
            std::string msg = "assertion failed";
            if (s->message) msg = eval(s->message).asString();
            throw RuntimeError(msg);
        }
    } else if (auto* s = std::get_if<MatchStmt>(&d)) {
        Value scrutinee = eval(s->value);
        for (const auto& mc : s->cases) {
            if (mc.patterns.empty()) {
                auto caseEnv = std::make_shared<Environment>(current_);
                executeBlock(blockStmts(mc.body), caseEnv);
                return;
            }
            bool matched = false;
            auto caseEnv = std::make_shared<Environment>(current_);
            for (const auto& pat : mc.patterns) {
                if (auto* id = std::get_if<IdentifierExpr>(&pat->data)) {
                    caseEnv->define(id->name, scrutinee);
                    matched = true;
                    break;
                }
                Value patVal = eval(pat);
                if (valuesEqual(scrutinee, patVal)) { matched = true; break; }
            }
            if (matched) { executeBlock(blockStmts(mc.body), caseEnv); return; }
        }
    }
}

// ============================================================================
// Expression evaluation
// ============================================================================

Value Interpreter::eval(const ExprPtr& expr) {
    if (!expr) return Value(nullptr);
    auto& d = expr->data;

    if (auto* e = std::get_if<LiteralExpr>(&d)) {
        switch (e->kind) {
            case LiteralExpr::Kind::Int:    return Value(e->intVal);
            case LiteralExpr::Kind::Float:  return Value(e->floatVal);
            case LiteralExpr::Kind::String: return Value(e->strVal);
            case LiteralExpr::Kind::Bool:   return Value(e->boolVal);
            case LiteralExpr::Kind::Null:   return Value(nullptr);
        }
        return Value(nullptr);
    }

    if (auto* e = std::get_if<IdentifierExpr>(&d)) {
        try { return current_->get(e->name); }
        catch (const RuntimeError&) {
            throw RuntimeError("undefined variable '" + e->name + "'",
                               expr->location);
        }
    }

    if (auto* e = std::get_if<UnaryExpr>(&d)) {
        Value operand = eval(e->operand);
        switch (e->op.type) {
            case TokenType::Minus: return Value(-operand.asNumber());
            case TokenType::Plus:  return operand;
            case TokenType::Not:   return Value(!operand.isTrue());
            case TokenType::Tilde: return Value(~operand.asInt());
            default:
                throw RuntimeError("unknown unary operator '" + e->op.lexeme + "'",
                                   e->op.location);
        }
    }

    if (auto* e = std::get_if<BinaryExpr>(&d)) {
        Value left  = eval(e->left);
        Value right = eval(e->right);
        switch (e->op.type) {
            case TokenType::Plus:
                if (left.isString() || right.isString())
                    return Value(left.asString() + right.asString());
                if (left.isArray() && right.isArray()) {
                    auto result = std::make_shared<Array>(*std::get<ArrayPtr>(left.data));
                    auto& rhs = *std::get<ArrayPtr>(right.data);
                    result->insert(result->end(), rhs.begin(), rhs.end());
                    return Value(result);
                }
                return Value(left.asNumber() + right.asNumber());
            case TokenType::Minus:      return Value(left.asNumber() - right.asNumber());
            case TokenType::Star:       return Value(left.asNumber() * right.asNumber());
            case TokenType::Slash:
                if (right.asNumber() == 0.0) throw RuntimeError("division by zero");
                return Value(left.asNumber() / right.asNumber());
            case TokenType::Percent:
                if (right.asNumber() == 0.0) throw RuntimeError("division by zero");
                return Value(std::fmod(left.asNumber(), right.asNumber()));
            case TokenType::StarStar:   return Value(std::pow(left.asNumber(), right.asNumber()));
            case TokenType::EqualEqual:  return Value(valuesEqual(left, right));
            case TokenType::BangEqual:   return Value(!valuesEqual(left, right));
            case TokenType::Less:        return Value(left.asNumber() <  right.asNumber());
            case TokenType::LessEqual:   return Value(left.asNumber() <= right.asNumber());
            case TokenType::Greater:     return Value(left.asNumber() >  right.asNumber());
            case TokenType::GreaterEqual:return Value(left.asNumber() >= right.asNumber());
            case TokenType::In:    return Value(valueIn(left, right));
            case TokenType::Is:    return Value(left.typeName() == right.asString());
            case TokenType::Amp:   return Value(left.asInt() &  right.asInt());
            case TokenType::Pipe:  return Value(left.asInt() |  right.asInt());
            case TokenType::Caret: return Value(left.asInt() ^  right.asInt());
            case TokenType::LessLess:      return Value(left.asInt() << right.asInt());
            case TokenType::GreaterGreater: return Value(left.asInt() >> right.asInt());
            default:
                throw RuntimeError("unknown binary operator '" + e->op.lexeme + "'",
                                   e->op.location);
        }
    }

    if (auto* e = std::get_if<LogicalExpr>(&d)) {
        Value left = eval(e->left);
        if (e->op.type == TokenType::Or) { if (left.isTrue()) return left; return eval(e->right); }
        if (!left.isTrue()) return left;
        return eval(e->right);
    }

    if (auto* e = std::get_if<GroupingExpr>(&d)) return eval(e->expr);

    if (auto* e = std::get_if<CallExpr>(&d)) {
        // Check for array methods: arr.method(args)
        if (auto* idx = std::get_if<IndexExpr>(&e->callee->data)) {
            Value object = eval(idx->object);
            Value methodName = eval(idx->index);
            if (object.isArray() && methodName.isString()) {
                return callArrayMethod(object, std::get<std::string>(methodName.data), e->arguments);
            }
            if (object.isDictionary() && methodName.isString()) {
                // dict methods could go here
            }
        }
        Value callee = eval(e->callee);
        std::vector<Value> args;
        args.reserve(e->arguments.size());
        for (const auto& arg : e->arguments) args.push_back(eval(arg));
        if (callee.isFunc()) {
            const auto& fn = *std::get<FuncPtr>(callee.data);
            return callFunction(fn, args);
        }
        if (callee.isBuiltin()) {
            auto fn = std::get<BuiltinPtr>(callee.data);
            return callBuiltin(fn, args);
        }
        throw RuntimeError("cannot call value of type " + callee.typeName(),
                           e->callee ? e->callee->location : SourceLocation());
    }

    if (auto* e = std::get_if<IndexExpr>(&d)) {
        Value object = eval(e->object);
        Value idx    = eval(e->index);
        if (object.isArray()) {
            auto& arr = *std::get<ArrayPtr>(object.data);
            long long i = idx.asInt();
            if (i < 0) i += static_cast<long long>(arr.size());
            if (i < 0 || static_cast<std::size_t>(i) >= arr.size())
                throw RuntimeError("array index out of range");
            return arr[static_cast<std::size_t>(i)];
        }
        if (object.isDictionary()) {
            auto& dict = *std::get<DictionaryPtr>(object.data);
            for (const auto& [k, v] : dict)
                if (valuesEqual(k, idx)) return v;
            throw RuntimeError("key not found in dictionary");
        }
        if (object.isString()) {
            const auto& str = std::get<std::string>(object.data);
            long long i = idx.asInt();
            if (i < 0) i += static_cast<long long>(str.size());
            if (i < 0 || static_cast<std::size_t>(i) >= str.size())
                throw RuntimeError("string index out of range");
            return Value(std::string(1, str[static_cast<std::size_t>(i)]));
        }
        throw RuntimeError("cannot index into " + object.typeName());
    }

    if (auto* e = std::get_if<ArrayExpr>(&d)) {
        auto arr = std::make_shared<Array>();
        arr->reserve(e->elements.size());
        for (const auto& el : e->elements) arr->push_back(eval(el));
        return Value(arr);
    }

    if (auto* e = std::get_if<DictExpr>(&d)) {
        auto dict = std::make_shared<Dictionary>();
        for (const auto& [k, v] : e->entries)
            dict->emplace_back(eval(k), eval(v));
        return Value(dict);
    }

    if (auto* e = std::get_if<TernaryExpr>(&d))
        return eval(e->condition).isTrue() ? eval(e->thenExpr) : eval(e->elseExpr);

    if (auto* e = std::get_if<AssignExpr>(&d)) {
        Value val = eval(e->value);
        if (e->op.type == TokenType::Equal) {
            if (current_->exists(e->name)) current_->assign(e->name, val);
            else current_->define(e->name, val);
            return val;
        }
        Value cur = current_->get(e->name);
        if (cur.isString() && e->op.type == TokenType::PlusEqual) {
            val = Value(cur.asString() + val.asString());
        } else if (cur.isNumber() && val.isNumber()) {
            double l = cur.asNumber(), r = val.asNumber();
            switch (e->op.type) {
                case TokenType::PlusEqual:  l += r; break;
                case TokenType::MinusEqual: l -= r; break;
                case TokenType::StarEqual:  l *= r; break;
                case TokenType::SlashEqual:
                    if (r == 0.0) throw RuntimeError("division by zero"); l /= r; break;
                case TokenType::PercentEqual:
                    if (r == 0.0) throw RuntimeError("division by zero"); l = std::fmod(l, r); break;
                case TokenType::AmpEqual:   l = static_cast<double>(static_cast<long long>(l) &  static_cast<long long>(r)); break;
                case TokenType::PipeEqual:  l = static_cast<double>(static_cast<long long>(l) |  static_cast<long long>(r)); break;
                case TokenType::CaretEqual: l = static_cast<double>(static_cast<long long>(l) ^  static_cast<long long>(r)); break;
                case TokenType::LessLessEqual:       l = static_cast<double>(static_cast<long long>(l) << static_cast<long long>(r)); break;
                case TokenType::GreaterGreaterEqual:  l = static_cast<double>(static_cast<long long>(l) >> static_cast<long long>(r)); break;
                default: throw RuntimeError("unsupported compound assignment '" + e->op.lexeme + "'");
            }
            val = (cur.isInt() && val.isInt()) ? Value(static_cast<long long>(l)) : Value(l);
        } else {
            throw RuntimeError("unsupported operand types for '" + e->op.lexeme + "'");
        }
        current_->assign(e->name, val);
        return val;
    }

    return Value(nullptr);
}

// ============================================================================
// Function calls
// ============================================================================

Value Interpreter::callFunction(const GdFunction& func,
                                const std::vector<Value>& args) {
    auto closure = std::make_shared<Environment>(func.closure);
    const auto& params = func.decl->params;
    for (std::size_t i = 0; i < params.size(); ++i) {
        if (i < args.size()) closure->define(params[i].name, args[i]);
        else if (params[i].defaultValue) {
            Value defVal = eval(params[i].defaultValue);
            closure->define(params[i].name, std::move(defVal));
        } else throw RuntimeError("missing argument: " + params[i].name);
    }
    try { executeBlock(blockStmts(func.decl->body), closure); }
    catch (const ReturnSignal& ret) { return ret.value; }
    catch (const BreakSignal&) { throw RuntimeError("break outside loop"); }
    catch (const ContinueSignal&) { throw RuntimeError("continue outside loop"); }
    return Value(nullptr);
}

Value Interpreter::callBuiltin(BuiltinPtr fn, const std::vector<Value>& args) {
    return (*fn)(args);
}

Value Interpreter::callArrayMethod(Value& array, const std::string& method,
                                   const std::vector<ExprPtr>& args) {
    auto& arr = *std::get<ArrayPtr>(array.data);

    if (method == "append") {
        if (args.size() != 1) throw RuntimeError("append() expects 1 argument");
        arr.push_back(eval(args[0]));
        return Value(nullptr);
    }
    if (method == "pop") {
        if (arr.empty()) throw RuntimeError("pop() called on empty array");
        long long idx = static_cast<long long>(arr.size()) - 1;
        if (args.size() == 1) idx = eval(args[0]).asInt();
        if (idx < 0) idx += static_cast<long long>(arr.size());
        if (idx < 0 || static_cast<std::size_t>(idx) >= arr.size())
            throw RuntimeError("pop() index out of range");
        Value result = arr[static_cast<std::size_t>(idx)];
        arr.erase(arr.begin() + static_cast<std::size_t>(idx));
        return result;
    }
    if (method == "insert") {
        if (args.size() != 2) throw RuntimeError("insert() expects 2 arguments");
        long long idx = eval(args[0]).asInt();
        Value val = eval(args[1]);
        if (idx < 0) idx += static_cast<long long>(arr.size()) + 1;
        if (idx < 0 || static_cast<std::size_t>(idx) > arr.size())
            throw RuntimeError("insert() index out of range");
        arr.insert(arr.begin() + static_cast<std::size_t>(idx), val);
        return Value(nullptr);
    }
    if (method == "remove") {
        if (args.size() != 1) throw RuntimeError("remove() expects 1 argument");
        long long idx = eval(args[0]).asInt();
        if (idx < 0) idx += static_cast<long long>(arr.size());
        if (idx < 0 || static_cast<std::size_t>(idx) >= arr.size())
            throw RuntimeError("remove() index out of range");
        arr.erase(arr.begin() + static_cast<std::size_t>(idx));
        return Value(nullptr);
    }
    if (method == "has") {
        if (args.size() != 1) throw RuntimeError("has() expects 1 argument");
        Value val = eval(args[0]);
        for (const auto& el : arr)
            if (valuesEqual(el, val)) return Value(true);
        return Value(false);
    }
    if (method == "find") {
        if (args.size() != 1) throw RuntimeError("find() expects 1 argument");
        Value val = eval(args[0]);
        for (std::size_t i = 0; i < arr.size(); ++i)
            if (valuesEqual(arr[i], val)) return Value(static_cast<long long>(i));
        return Value(static_cast<long long>(-1));
    }
    if (method == "size") {
        return Value(static_cast<long long>(arr.size()));
    }
    throw RuntimeError("unknown array method '" + method + "'");
}

// ============================================================================
// Value helpers
// ============================================================================

static bool valuesEqualImpl(const Value& a, const Value& b) {
    if (a.isNull()   && b.isNull())   return true;
    if (a.isBool()   && b.isBool())   return std::get<bool>(a.data) == std::get<bool>(b.data);
    if (a.isInt()    && b.isInt())    return std::get<long long>(a.data) == std::get<long long>(b.data);
    if (a.isFloat()  && b.isFloat())  return std::get<double>(a.data) == std::get<double>(b.data);
    if (a.isString() && b.isString()) return std::get<std::string>(a.data) == std::get<std::string>(b.data);
    if (a.isNumber() && b.isNumber()) return a.asNumber() == b.asNumber();
    if (a.isArray() && b.isArray()) {
        auto& aa = *std::get<ArrayPtr>(a.data);
        auto& bb = *std::get<ArrayPtr>(b.data);
        if (aa.size() != bb.size()) return false;
        for (std::size_t i = 0; i < aa.size(); ++i)
            if (!valuesEqualImpl(aa[i], bb[i])) return false;
        return true;
    }
    if (a.isDictionary() && b.isDictionary()) {
        auto& da = *std::get<DictionaryPtr>(a.data);
        auto& db = *std::get<DictionaryPtr>(b.data);
        if (da.size() != db.size()) return false;
        for (std::size_t i = 0; i < da.size(); ++i) {
            bool found = false;
            for (std::size_t j = 0; j < db.size(); ++j) {
                if (valuesEqualImpl(da[i].first, db[j].first) &&
                    valuesEqualImpl(da[i].second, db[j].second)) { found = true; break; }
            }
            if (!found) return false;
        }
        return true;
    }
    return false;
}

bool Interpreter::valuesEqual(const Value& a, const Value& b) {
    return valuesEqualImpl(a, b);
}

bool Interpreter::valueIn(const Value& needle, const Value& haystack) {
    if (haystack.isArray()) {
        auto& arr = *std::get<ArrayPtr>(haystack.data);
        for (const auto& el : arr) if (valuesEqualImpl(needle, el)) return true;
        return false;
    }
    if (haystack.isDictionary()) {
        auto& dict = *std::get<DictionaryPtr>(haystack.data);
        for (const auto& [k, _] : dict) if (valuesEqualImpl(needle, k)) return true;
        return false;
    }
    if (haystack.isString() && needle.isString()) {
        return std::get<std::string>(haystack.data).find(
               std::get<std::string>(needle.data)) != std::string::npos;
    }
    throw RuntimeError("'in' not supported for " + needle.typeName() +
                       " in " + haystack.typeName());
}

} // namespace gds
