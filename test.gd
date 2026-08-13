# ============================================================
# GDScript Interpreter – Comprehensive Feature Test
# ============================================================

# ---- Variables ------------------------------------------------
var name = "GDScript"
var version = 4
var pi = 3.14159
var is_cool = true
var nothing = null

print("=== Variable Tests ===")
print("Name: " + name)
print("Version: " + str(version))
print("Pi: " + str(pi))
print("Is cool: " + str(is_cool))
print("Nothing: " + str(nothing))
print("")

# ---- Arithmetic -----------------------------------------------
print("=== Arithmetic Tests ===")
var a = 10
var b = 3
print("a + b = " + str(a + b))
print("a - b = " + str(a - b))
print("a * b = " + str(a * b))
print("a / b = " + str(a / b))
print("a % b = " + str(a % b))
print("a ** 2 = " + str(a ** 2))
print("")

# ---- String operations ----------------------------------------
print("=== String Tests ===")
var greeting = "Hello, " + name + "!"
print(greeting)
print("Length: " + str(len(greeting)))
print("Uppercase name: " + str(len(name)))
print("")

# ---- Comparison -----------------------------------------------
print("=== Comparison Tests ===")
print("10 > 3  = " + str(10 > 3))
print("10 < 3  = " + str(10 < 3))
print("10 == 10 = " + str(10 == 10))
print("10 != 3  = " + str(10 != 3))
print("10 >= 10 = " + str(10 >= 10))
print("10 <= 9  = " + str(10 <= 9))
print("")

# ---- Logical --------------------------------------------------
print("=== Logical Tests ===")
print("true and true  = " + str(true and true))
print("true and false = " + str(true and false))
print("true or false  = " + str(true or false))
print("not false      = " + str(not false))
print("")

# ---- If / elif / else -----------------------------------------
print("=== Conditional Tests ===")
var x = 42
if x > 100:
    print("x is greater than 100")
elif x > 10:
    print("x is greater than 10")
else:
    print("x is small")

if x == 42:
    print("x is exactly 42")

var fruit = "apple"
if fruit == "banana":
    print("It's a banana")
elif fruit == "apple":
    print("It's an apple")
else:
    print("Unknown fruit")
print("")

# ---- While loop -----------------------------------------------
print("=== While Loop ===")
var i = 0
while i < 5:
    print("i = " + str(i))
    i += 1
print("")

# ---- For loop -------------------------------------------------
print("=== For Loop (range) ===")
for j in range(5):
    print("j = " + str(j))

print("=== For Loop (integer as range) ===")
for k in 3:
    print("k = " + str(k))

print("=== For Loop (array) ===")
var fruits = ["apple", "banana", "cherry"]
for f in fruits:
    print("fruit: " + f)
print("")

# ---- Break and continue ---------------------------------------
print("=== Break Test ===")
for n in range(10):
    if n == 5:
        break
    print("n = " + str(n))
print("")

print("=== Continue Test ===")
for m in range(6):
    if m % 2 == 0:
        continue
    print("odd: " + str(m))
print("")

# ---- Functions ------------------------------------------------
print("=== Function Tests ===")
func add(a, b):
    return a + b

print("3 + 4 = " + str(add(3, 4)))

func greet(person):
    print("Hello, " + person + "!")

greet("World")

# Default parameters
func power(base, exp = 2):
    var result = 1
    var i = 0
    while i < exp:
        result = result * base
        i += 1
    return result

print("2^3 = " + str(power(2, 3)))
print("5^2 = " + str(power(5)))
print("")

# ---- Closures -------------------------------------------------
print("=== Closure Tests ===")
func make_counter():
    var count = 0
    func increment():
        count += 1
        return count
    return increment

var counter = make_counter()
print("Counter: " + str(counter()))
print("Counter: " + str(counter()))
print("Counter: " + str(counter()))

func make_adder(x):
    func adder(y):
        return x + y
    return adder

var add5 = make_adder(5)
print("add5(10) = " + str(add5(10)))
print("add5(20) = " + str(add5(20)))
print("")

# ---- Arrays ---------------------------------------------------
print("=== Array Tests ===")
var arr = [1, 2, 3, 4, 5]
print("Array: " + str(arr))
print("Length: " + str(len(arr)))
print("Element 0: " + str(arr[0]))
print("Element 2: " + str(arr[2]))

print("Element 1: " + str(arr[1]))

var arr2 = arr + [6, 7]
print("Concatenated: " + str(arr2))
print("")

# ---- Dictionaries ---------------------------------------------
print("=== Dictionary Tests ===")
var dict = {"name": "Godot", "version": 4}
print("Dict: " + str(dict))
print("Name: " + dict["name"])
print("Version: " + str(dict["version"]))

print("Engine: " + dict["name"])
print("")

# ---- Ternary --------------------------------------------------
print("=== Ternary Test ===")
var val = 10
var result = "big" if val > 5 else "small"
print("10 > 5 => " + result)

var val2 = 3
var result2 = "big" if val2 > 5 else "small"
print("3 > 5 => " + result2)
print("")

# ---- Built-in functions ---------------------------------------
print("=== Builtin Tests ===")
print("abs(-5)    = " + str(abs(-5)))
print("sqrt(16)   = " + str(sqrt(16)))
print("floor(3.7) = " + str(floor(3.7)))
print("ceil(3.2)  = " + str(ceil(3.2)))
print("round(3.5) = " + str(round(3.5)))
print("pow(2, 10) = " + str(pow(2, 10)))
print("min(3, 7)  = " + str(min(3, 7)))
print("max(3, 7)  = " + str(max(3, 7)))
print("typeof(42) = " + typeof(42))
print("typeof(\"hi\") = " + typeof("hi"))
print("")

# ---- Pass -----------------------------------------------------
print("=== Pass Test ===")
var dummy = 0
if true:
    pass
print("Pass works! dummy = " + str(dummy))
print("")

# ---- Nested loops ---------------------------------------------
print("=== Nested Loops ===")
for row in range(3):
    for col in range(3):
        print(str(row) + "," + str(col), " ")
print("")

# ---- Assert ---------------------------------------------------
print("=== Assert Test ===")
assert(1 + 1 == 2, "math is broken")
print("Assert passed!")

print("")
print("=== All tests completed! ===")
