# === Test: Advanced Features ===

# --- Ternary ---
print("--- Ternary ---")
var x = 10
print("x > 5: " + ("big" if x > 5 else "small"))
print("x < 5: " + ("big" if x < 5 else "small"))

# Nested ternary
var grade = 85
var letter = "A" if grade >= 90 else ("B" if grade >= 80 else ("C" if grade >= 70 else "F"))
print("Grade " + str(grade) + " = " + letter)

# --- Logical operators ---
print("--- Logical ---")
print("true and true = " + str(true and true))
print("true and false = " + str(true and false))
print("false and true = " + str(false and true))
print("false and false = " + str(false and false))
print("true or true = " + str(true or true))
print("true or false = " + str(true or false))
print("false or true = " + str(false or true))
print("false or false = " + str(false or false))
print("not true = " + str(not true))
print("not false = " + str(not false))

# Truthiness
print("--- Truthiness ---")
print("bool(0) = " + str(bool(0)))
print("bool(1) = " + str(bool(1)))
print("bool(\"\") = " + str(bool("")))
print("bool(\"hi\") = " + str(bool("hi")))
print("bool([]) = " + str(bool([])))
print("bool([1]) = " + str(bool([1])))
print("bool(null) = " + str(bool(null)))

# --- Bitwise operators ---
print("--- Bitwise ---")
print("5 & 3 = " + str(5 & 3))
print("5 | 3 = " + str(5 | 3))
print("5 ^ 3 = " + str(5 ^ 3))
print("~0 = " + str(~0))
print("1 << 4 = " + str(1 << 4))
print("16 >> 2 = " + str(16 >> 2))

# --- Comparison ---
print("--- Comparison ---")
print("1 < 2 = " + str(1 < 2))
print("1 > 2 = " + str(1 > 2))
print("1 <= 1 = " + str(1 <= 1))
print("1 >= 2 = " + str(1 >= 2))
print("1 == 1 = " + str(1 == 1))
print("1 != 1 = " + str(1 != 1))

# --- Complex expressions ---
print("--- Complex ---")
var a = 2
var b = 3
var c = 4
print("a + b * c = " + str(a + b * c))
print("(a + b) * c = " + str((a + b) * c))
print("a * b + c * 2 = " + str(a * b + c * 2))

# --- In operator ---
print("--- In ---")
print("1 in [1,2,3] = " + str(1 in [1, 2, 3]))
print("4 in [1,2,3] = " + str(4 in [1, 2, 3]))
print("'a' in 'abc' = " + str("a" in "abc"))
print("'d' in 'abc' = " + str("d" in "abc"))
print("'key' in {key: 1} = " + str("key" in {"key": 1}))
