#include "runtime/Value.h"
#include "runtime/Environment.h"
#include <sstream>
#include <iomanip>

namespace gds {

namespace {

std::string formatFloat(double v) {
    std::ostringstream os;
    os << std::setprecision(15) << v;
    std::string s = os.str();
    // Trim trailing zeros after the decimal point.
    if (s.find('.') != std::string::npos) {
        s.erase(s.find_last_not_of('0') + 1, std::string::npos);
        if (s.back() == '.') s.push_back('0');
    }
    return s;
}

} // namespace

bool Value::isTrue() const {
    if (isNull()) return false;
    if (isBool()) return std::get<bool>(data);
    if (isInt()) return std::get<long long>(data) != 0;
    if (isFloat()) return std::get<double>(data) != 0.0;
    if (isString()) return !std::get<std::string>(data).empty();
    if (isArray()) return !std::get<ArrayPtr>(data)->empty();
    if (isDictionary()) return !std::get<DictionaryPtr>(data)->empty();
    return true; // func / builtin are always truthy
}

double Value::asNumber() const {
    if (isInt()) return static_cast<double>(std::get<long long>(data));
    if (isFloat()) return std::get<double>(data);
    if (isBool()) return std::get<bool>(data) ? 1.0 : 0.0;
    throw RuntimeError("cannot use value of type " + typeName() + " as a number");
}

long long Value::asInt() const {
    if (isInt()) return std::get<long long>(data);
    if (isFloat()) return static_cast<long long>(std::get<double>(data));
    if (isBool()) return std::get<bool>(data) ? 1 : 0;
    throw RuntimeError("cannot use value of type " + typeName() + " as an integer");
}

std::string Value::asString() const {
    if (isNull()) return "Null";
    if (isBool()) return std::get<bool>(data) ? "True" : "False";
    if (isInt()) return std::to_string(std::get<long long>(data));
    if (isFloat()) return formatFloat(std::get<double>(data));
    if (isString()) return std::get<std::string>(data);
    if (isArray()) {
        std::string s = "[";
        const auto& a = *std::get<ArrayPtr>(data);
        for (std::size_t i = 0; i < a.size(); ++i) {
            s += a[i].asString();
            if (i + 1 < a.size()) s += ", ";
        }
        s += "]";
        return s;
    }
    if (isDictionary()) {
        std::string s = "{";
        const auto& d = *std::get<DictionaryPtr>(data);
        for (std::size_t i = 0; i < d.size(); ++i) {
            s += d[i].first.asString() + ": " + d[i].second.asString();
            if (i + 1 < d.size()) s += ", ";
        }
        s += "}";
        return s;
    }
    return typeName();
}

std::string Value::typeName() const {
    if (isNull()) return "Nil";
    if (isBool()) return "bool";
    if (isInt()) return "int";
    if (isFloat()) return "float";
    if (isString()) return "String";
    if (isArray()) return "Array";
    if (isDictionary()) return "Dictionary";
    if (isFunc()) return "FuncRef";
    if (isBuiltin()) return "BuiltInMethod";
    return "Variant";
}

std::ostream& operator<<(std::ostream& os, const Value& v) {
    if (v.isNull()) { os << "Null"; return os; }
    if (v.isBool()) { os << (std::get<bool>(v.data) ? "True" : "False"); return os; }
    if (v.isInt()) { os << std::get<long long>(v.data); return os; }
    if (v.isFloat()) { os << formatFloat(std::get<double>(v.data)); return os; }
    if (v.isString()) { os << std::get<std::string>(v.data); return os; }
    if (v.isArray()) {
        os << "[";
        const auto& a = *std::get<ArrayPtr>(v.data);
        for (std::size_t i = 0; i < a.size(); ++i) {
            os << a[i];
            if (i + 1 < a.size()) os << ", ";
        }
        os << "]";
        return os;
    }
    if (v.isDictionary()) {
        os << "{";
        const auto& d = *std::get<DictionaryPtr>(v.data);
        for (std::size_t i = 0; i < d.size(); ++i) {
            os << d[i].first << ": " << d[i].second;
            if (i + 1 < d.size()) os << ", ";
        }
        os << "}";
        return os;
    }
    os << v.typeName();
    return os;
}

} // namespace gds
