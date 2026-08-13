# === Test: String Operations ===

var greeting = "Hello"
var target = "World"

# Concatenation
print(greeting + ", " + target + "!")
print("Multiple: " + "a" + "b" + "c" + "d")

# Length
print("Length of 'GDScript': " + str(len("GDScript")))

# String in string
print("'Script' in 'GDScript': " + str("Script" in "GDScript"))
print("'Python' in 'GDScript': " + str("Python" in "GDScript"))

# String indexing
var s = "Hello"
print("s[0] = " + s[0])
print("s[1] = " + s[1])
print("s[4] = " + s[4])

# String with numbers
print("Answer: " + str(42))
print("Pi is " + str(3.14))

# Empty string
var empty = ""
print("Empty string length: " + str(len(empty)))
print("Empty is truthy: " + str(bool(empty)))

# String comparison
print("'abc' == 'abc': " + str("abc" == "abc"))
print("'abc' == 'def': " + str("abc" == "def"))
print("'abc' != 'def': " + str("abc" != "def"))
