# === Test: Functions ===

# Basic function
func add(a, b):
    return a + b

print("add(3, 4) = " + str(add(3, 4)))

# Function with default parameters
func greet(name, greeting = "Hello"):
    return greeting + ", " + name + "!"

print(greet("World"))
print(greet("Alice", "Hi"))

# Void function (no return)
func print_line(text):
    print("--- " + text + " ---")

print_line("separator")

# Recursive function
func factorial(n):
    if n <= 1:
        return 1
    return n * factorial(n - 1)

print("factorial(5) = " + str(factorial(5)))
print("factorial(10) = " + str(factorial(10)))

# Fibonacci
func fib(n):
    if n <= 1:
        return n
    return fib(n - 1) + fib(n - 2)

print("fib(10) = " + str(fib(10)))

# --- Closures ---
print("--- Closures ---")

# Counter closure
func make_counter():
    var count = 0
    func increment():
        count += 1
        return count
    return increment

var counter = make_counter()
print("counter: " + str(counter()))
print("counter: " + str(counter()))
print("counter: " + str(counter()))

# Adder closure
func make_adder(x):
    func adder(y):
        return x + y
    return adder

var add5 = make_adder(5)
var add10 = make_adder(10)
print("add5(3) = " + str(add5(3)))
print("add10(3) = " + str(add10(3)))

# Multiple closures from same factory
var counter2 = make_counter()
print("counter1: " + str(counter()))
print("counter2: " + str(counter2()))

# Closure capturing loop variable
func make_multipliers():
    var multipliers = []
    for i in range(1, 4):
        func make_mult(n):
            func mult(x):
                return x * n
            return mult
        multipliers.append(make_mult(i))
    return multipliers

# Function as argument (higher-order)
func apply(f, x):
    return f(x)

print("apply(add5, 10) = " + str(apply(add5, 10)))
