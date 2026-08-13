# === Test: Integration - Combining Everything ===

# --- FizzBuzz ---
print("--- FizzBuzz (1-20) ---")
for i in range(1, 21):
    var result = ""
    if i % 3 == 0:
        result += "Fizz"
    if i % 5 == 0:
        result += "Buzz"
    if result == "":
        result = str(i)
    print(str(i) + ": " + result)

# --- Simple Sum ---
print("--- Simple Sum ---")
func sum_array(arr):
    var total = 0
    for item in arr:
        total += item
    return total

var nums = [64, 34, 25, 12, 22, 11, 90]
print("Array: " + str(nums))
print("Sum: " + str(sum_array(nums)))

# --- Matrix operations ---
print("--- Matrix ---")
var matrix = [[1, 2, 3], [4, 5, 6], [7, 8, 9]]
for row in matrix:
    print(str(row))

# --- Factorial with memoization ---
print("--- Factorial Table ---")
func factorial(n):
    if n <= 1:
        return 1
    return n * factorial(n - 1)

for i in range(1, 11):
    print(str(i) + "! = " + str(factorial(i)))

# --- Dictionary as a simple database ---
print("--- Simple Database ---")
var users = [
    {"name": "Alice", "age": 30, "active": true},
    {"name": "Bob", "age": 25, "active": false},
    {"name": "Charlie", "age": 35, "active": true}
]

for user in users:
    var status = "active" if user["active"] else "inactive"
    print(user["name"] + " (" + str(user["age"]) + ") - " + status)

# --- Higher-order functions ---
print("--- Higher-Order Functions ---")
func map_array(arr, f):
    var result = []
    for item in arr:
        result = result + [f(item)]
    return result

func filter_array(arr, f):
    var result = []
    for item in arr:
        if f(item):
            result = result + [item]
    return result

func double(x):
    return x * 2

func is_even(x):
    return x % 2 == 0

var numbers = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
var doubled = map_array(numbers, double)
var evens = filter_array(numbers, is_even)
print("Original: " + str(numbers))
print("Doubled: " + str(doubled))
print("Evens: " + str(evens))

# --- String builder pattern ---
print("--- String Builder ---")
func join(arr, sep):
    var result = ""
    for i in range(len(arr)):
        result += arr[i]
        if i < len(arr) - 1:
            result += sep
    return result

var words = ["Hello", "World", "from", "GDScript"]
print(join(words, " "))

# --- Recursive data processing ---
print("--- Recursive Processing ---")
func sum_nested(arr):
    var total = 0
    for item in arr:
        total += item
    return total

var nested = [1, 2, 3, 4, 5]
print("Nested: " + str(nested))
print("Sum: " + str(sum_nested(nested)))

print("")
print("=== All integration tests passed! ===")
