#pragma once

#include <memory>
#include <string>
#include <map>
#include <stdexcept>
#include "runtime/Value.h"
#include "common/Error.h"

namespace gds {

// A lexical scope. Each block/function call gets a fresh Environment whose
// parent is the enclosing scope. Variable lookup walks the chain, which is what
// makes closures work.
class Environment : public std::enable_shared_from_this<Environment> {
public:
    explicit Environment(std::shared_ptr<Environment> enclosing = nullptr)
        : enclosing_(std::move(enclosing)) {}

    // Introduces a new binding in the *current* scope.
    void define(const std::string& name, Value value) {
        values_[name] = std::move(value);
    }

    // Assigns to an existing binding, searching up the chain. Throws if the
    // variable was never declared.
    void assign(const std::string& name, Value value) {
        if (auto* e = find(name)) {
            e->values_[name] = std::move(value);
            return;
        }
        throw RuntimeError("assignment to undeclared variable '" + name + "'");
    }

    // Reads a binding, searching up the chain.
    Value get(const std::string& name) const {
        if (const auto* e = find(name)) return e->values_.at(name);
        throw RuntimeError("undeclared identifier '" + name + "'");
    }

    bool exists(const std::string& name) const { return find(name) != nullptr; }

    std::shared_ptr<Environment> enclosing() const { return enclosing_; }

private:
    // Non-const version for assign()
    Environment* find(const std::string& name) {
        for (auto* e = this; e != nullptr; e = e->enclosing_.get()) {
            if (e->values_.count(name)) return e;
        }
        return nullptr;
    }

    // Const version for get() / exists()
    const Environment* find(const std::string& name) const {
        for (const auto* e = this; e != nullptr; e = e->enclosing_.get()) {
            if (e->values_.count(name)) return e;
        }
        return nullptr;
    }

    std::shared_ptr<Environment> enclosing_;
    std::map<std::string, Value> values_;
};

} // namespace gds
