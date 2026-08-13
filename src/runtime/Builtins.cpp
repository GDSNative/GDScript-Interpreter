#include "runtime/Builtins.h"
#include <cmath>
#include <limits>
#include <algorithm>

namespace gds {

namespace {

// Helper to build a builtin callable from a lambda.
template <typename F>
BuiltinPtr makeBuiltin(F&& f) {
    return std::make_shared<BuiltinFn>(std::forward<F>(f));
}

Value builtinPrint(const std::vector<Value>& args) {
    for (std::size_t i = 0; i < args.size(); ++i) {
        if (i > 0) std::cout << " ";
        std::cout << args[i];
    }
    std::cout << std::endl;
    return Value(nullptr);
}

Value builtinStr(const std::vector<Value>& args) {
    if (args.empty()) return Value("");
    return Value(args[0].asString());
}

Value builtinInt(const std::vector<Value>& args) {
    if (args.empty()) throw RuntimeError("int() expects 1 argument");
    const Value& v = args[0];
    if (v.isString()) {
        try { return Value(static_cast<long long>(std::stoll(v.asString()))); }
        catch (...) { throw RuntimeError("int(): cannot parse '" + v.asString() + "'"); }
    }
    return Value(v.asInt());
}

Value builtinFloat(const std::vector<Value>& args) {
    if (args.empty()) throw RuntimeError("float() expects 1 argument");
    const Value& v = args[0];
    if (v.isString()) {
        try { return Value(std::stod(v.asString())); }
        catch (...) { throw RuntimeError("float(): cannot parse '" + v.asString() + "'"); }
    }
    return Value(v.asNumber());
}

Value builtinBool(const std::vector<Value>& args) {
    if (args.empty()) throw RuntimeError("bool() expects 1 argument");
    return Value(args[0].isTrue());
}

Value builtinLen(const std::vector<Value>& args) {
    if (args.size() != 1) throw RuntimeError("len() expects 1 argument");
    const Value& v = args[0];
    if (v.isArray()) return Value(static_cast<long long>(std::get<ArrayPtr>(v.data)->size()));
    if (v.isString()) return Value(static_cast<long long>(std::get<std::string>(v.data).size()));
    if (v.isDictionary()) return Value(static_cast<long long>(std::get<DictionaryPtr>(v.data)->size()));
    throw RuntimeError("len() not supported for type " + v.typeName());
}

Value builtinRange(const std::vector<Value>& args) {
    long long start = 0, stop = 0, step = 1;
    if (args.size() == 1) { stop = args[0].asInt(); }
    else if (args.size() == 2) { start = args[0].asInt(); stop = args[1].asInt(); }
    else if (args.size() == 3) { start = args[0].asInt(); stop = args[1].asInt(); step = args[2].asInt(); }
    else throw RuntimeError("range() expects 1, 2 or 3 arguments");

    auto arr = std::make_shared<Array>();
    if (step == 0) throw RuntimeError("range() step cannot be zero");
    if (step > 0) {
        for (long long i = start; i < stop; i += step) arr->push_back(Value(i));
    } else {
        for (long long i = start; i > stop; i += step) arr->push_back(Value(i));
    }
    return Value(arr);
}

Value builtinAbs(const std::vector<Value>& args) {
    if (args.size() != 1) throw RuntimeError("abs() expects 1 argument");
    const Value& v = args[0];
    if (v.isInt()) return Value(std::abs(v.asInt()));
    return Value(std::fabs(v.asNumber()));
}

Value builtinMin(const std::vector<Value>& args) {
    if (args.empty()) throw RuntimeError("min() expects at least 1 argument");
    Value m = args[0];
    for (std::size_t i = 1; i < args.size(); ++i)
        if (args[i].asNumber() < m.asNumber()) m = args[i];
    return m;
}

Value builtinMax(const std::vector<Value>& args) {
    if (args.empty()) throw RuntimeError("max() expects at least 1 argument");
    Value m = args[0];
    for (std::size_t i = 1; i < args.size(); ++i)
        if (args[i].asNumber() > m.asNumber()) m = args[i];
    return m;
}

Value builtinSqrt(const std::vector<Value>& args) {
    if (args.size() != 1) throw RuntimeError("sqrt() expects 1 argument");
    return Value(std::sqrt(args[0].asNumber()));
}

Value builtinFloor(const std::vector<Value>& args) {
    if (args.size() != 1) throw RuntimeError("floor() expects 1 argument");
    return Value(static_cast<long long>(std::floor(args[0].asNumber())));
}

Value builtinCeil(const std::vector<Value>& args) {
    if (args.size() != 1) throw RuntimeError("ceil() expects 1 argument");
    return Value(static_cast<long long>(std::ceil(args[0].asNumber())));
}

Value builtinRound(const std::vector<Value>& args) {
    if (args.size() != 1) throw RuntimeError("round() expects 1 argument");
    return Value(static_cast<long long>(std::round(args[0].asNumber())));
}

Value builtinPow(const std::vector<Value>& args) {
    if (args.size() != 2) throw RuntimeError("pow() expects 2 arguments");
    return Value(std::pow(args[0].asNumber(), args[1].asNumber()));
}

Value builtinFmod(const std::vector<Value>& args) {
    if (args.size() != 2) throw RuntimeError("fmod() expects 2 arguments");
    return Value(std::fmod(args[0].asNumber(), args[1].asNumber()));
}

Value builtinPosmod(const std::vector<Value>& args) {
    if (args.size() != 2) throw RuntimeError("posmod() expects 2 arguments");
    double a = args[0].asNumber(), b = args[1].asNumber();
    double r = std::fmod(a, b);
    if (r < 0) r += std::fabs(b);
    return Value(r);
}

Value builtinClamp(const std::vector<Value>& args) {
    if (args.size() != 3) throw RuntimeError("clamp() expects 3 arguments");
    double v = args[0].asNumber(), lo = args[1].asNumber(), hi = args[2].asNumber();
    return Value(v < lo ? lo : (v > hi ? hi : v));
}

Value builtinSin(const std::vector<Value>& args) {
    if (args.size() != 1) throw RuntimeError("sin() expects 1 argument");
    return Value(std::sin(args[0].asNumber()));
}
Value builtinCos(const std::vector<Value>& args) {
    if (args.size() != 1) throw RuntimeError("cos() expects 1 argument");
    return Value(std::cos(args[0].asNumber()));
}
Value builtinTan(const std::vector<Value>& args) {
    if (args.size() != 1) throw RuntimeError("tan() expects 1 argument");
    return Value(std::tan(args[0].asNumber()));
}

Value builtinTypeof(const std::vector<Value>& args) {
    if (args.size() != 1) throw RuntimeError("typeof() expects 1 argument");
    return Value(args[0].typeName());
}

} // namespace

void registerBuiltins(std::shared_ptr<Environment> global) {
    global->define("print", Value(std::move(makeBuiltin(builtinPrint))));
    global->define("str", Value(std::move(makeBuiltin(builtinStr))));
    global->define("int", Value(std::move(makeBuiltin(builtinInt))));
    global->define("float", Value(std::move(makeBuiltin(builtinFloat))));
    global->define("bool", Value(std::move(makeBuiltin(builtinBool))));
    global->define("len", Value(std::move(makeBuiltin(builtinLen))));
    global->define("range", Value(std::move(makeBuiltin(builtinRange))));
    global->define("abs", Value(std::move(makeBuiltin(builtinAbs))));
    global->define("min", Value(std::move(makeBuiltin(builtinMin))));
    global->define("max", Value(std::move(makeBuiltin(builtinMax))));
    global->define("sqrt", Value(std::move(makeBuiltin(builtinSqrt))));
    global->define("floor", Value(std::move(makeBuiltin(builtinFloor))));
    global->define("ceil", Value(std::move(makeBuiltin(builtinCeil))));
    global->define("round", Value(std::move(makeBuiltin(builtinRound))));
    global->define("pow", Value(std::move(makeBuiltin(builtinPow))));
    global->define("fmod", Value(std::move(makeBuiltin(builtinFmod))));
    global->define("posmod", Value(std::move(makeBuiltin(builtinPosmod))));
    global->define("clamp", Value(std::move(makeBuiltin(builtinClamp))));
    global->define("sin", Value(std::move(makeBuiltin(builtinSin))));
    global->define("cos", Value(std::move(makeBuiltin(builtinCos))));
    global->define("tan", Value(std::move(makeBuiltin(builtinTan))));
    global->define("typeof", Value(std::move(makeBuiltin(builtinTypeof))));

    global->define("PI", Value(3.141592653589793));
    global->define("TAU", Value(6.283185307179586));
    global->define("INF", Value(std::numeric_limits<double>::infinity()));
    global->define("NAN", Value(std::numeric_limits<double>::quiet_NaN()));
}

} // namespace gds
