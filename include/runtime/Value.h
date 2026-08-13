#pragma once

#include <memory>
#include <string>
#include <vector>
#include <variant>
#include <functional>
#include <iostream>
#include "common/Error.h"

namespace gds {

// Forward declarations
struct Environment;
struct FuncDeclStmt;

// A user-defined function captures the AST node plus the environment in which
// it was declared (its closure).
struct GdFunction {
    std::shared_ptr<FuncDeclStmt> decl;
    std::shared_ptr<Environment> closure;
};
using FuncPtr = std::shared_ptr<GdFunction>;

// A dynamically typed runtime value (inspired by Godot's Variant).
//
// Arrays and dictionaries are held by shared_ptr so they behave as reference
// types: copying a variable copies the *reference*, and mutations through one
// binding are visible through the other (matching GDScript semantics).
//
// We use std::shared_ptr<std::vector<Value>> etc. in the variant instead of
// named aliases so that Value can be defined before the aliases.
struct Value {
    // Internal variant – uses raw shared_ptr types to avoid needing Value
    // to be complete before the aliases below.
    using Data = std::variant<
        std::nullptr_t, bool, long long, double, std::string,
        std::shared_ptr<std::vector<Value>>,                  // ArrayPtr
        std::shared_ptr<std::vector<std::pair<Value, Value>>>,// DictionaryPtr
        FuncPtr,                                              // GdFunction
        std::shared_ptr<std::function<Value(const std::vector<Value>&)>> // BuiltinFn
    >;

    Data data{ nullptr };

    Value() = default;
    Value(std::nullptr_t) : data(nullptr) {}
    Value(bool v) : data(v) {}
    Value(long long v) : data(v) {}
    Value(int v) : data(static_cast<long long>(v)) {}
    Value(double v) : data(v) {}
    Value(const char* v) : data(std::string(v)) {}
    Value(const std::string& v) : data(v) {}
    Value(std::shared_ptr<std::vector<Value>> v) : data(std::move(v)) {}
    Value(std::shared_ptr<std::vector<std::pair<Value, Value>>> v) : data(std::move(v)) {}
    Value(FuncPtr v) : data(std::move(v)) {}
    Value(std::shared_ptr<std::function<Value(const std::vector<Value>&)>> v) : data(std::move(v)) {}

    bool isNull() const { return std::holds_alternative<std::nullptr_t>(data); }
    bool isBool() const { return std::holds_alternative<bool>(data); }
    bool isInt() const { return std::holds_alternative<long long>(data); }
    bool isFloat() const { return std::holds_alternative<double>(data); }
    bool isNumber() const { return isInt() || isFloat(); }
    bool isString() const { return std::holds_alternative<std::string>(data); }
    bool isArray() const { return std::holds_alternative<std::shared_ptr<std::vector<Value>>>(data); }
    bool isDictionary() const { return std::holds_alternative<std::shared_ptr<std::vector<std::pair<Value, Value>>>>(data); }
    bool isFunc() const { return std::holds_alternative<FuncPtr>(data); }
    bool isBuiltin() const { return std::holds_alternative<std::shared_ptr<std::function<Value(const std::vector<Value>&)>>>(data); }

    // Truthiness per GDScript rules.
    bool isTrue() const;
    // Numeric coercion (used by arithmetic); integers stay integers when possible.
    double asNumber() const;
    long long asInt() const;
    std::string asString() const;

    // Type name, used by typeof() and error messages.
    std::string typeName() const;
};

std::ostream& operator<<(std::ostream& os, const Value& v);

// ---- Named aliases (defined after Value is complete) ----------------------

using Array    = std::vector<Value>;
using ArrayPtr = std::shared_ptr<Array>;

using Dictionary    = std::vector<std::pair<Value, Value>>;
using DictionaryPtr = std::shared_ptr<Dictionary>;

using BuiltinFn  = std::function<Value(const std::vector<Value>&)>;
using BuiltinPtr = std::shared_ptr<BuiltinFn>;

// Thrown to implement `return` without threading a return value through the
// whole call stack.
struct ReturnSignal {
    Value value;
};

} // namespace gds
