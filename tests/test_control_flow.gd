# === Test: Control Flow ===

# --- If/Elif/Else ---
print("--- If/Elif/Else ---")
var x = 15
if x > 20:
    print("big")
elif x > 10:
    print("medium")
elif x > 5:
    print("small")
else:
    print("tiny")

# Nested if
var y = 5
if y > 0:
    if y > 10:
        print("big positive")
    else:
        print("small positive")
else:
    print("not positive")

# --- While ---
print("--- While ---")
var i = 0
while i < 5:
    print("i = " + str(i))
    i += 1

# While with break
print("--- While + break ---")
var n = 0
while true:
    if n >= 3:
        break
    print("n = " + str(n))
    n += 1

# --- For ---
print("--- For (range) ---")
for j in range(4):
    print("j = " + str(j))

# For with step
print("--- For (range with step) ---")
for k in range(0, 10, 2):
    print("k = " + str(k))

# For with integer (shorthand range)
print("--- For (integer) ---")
for m in 3:
    print("m = " + str(m))

# For over array
print("--- For (array) ---")
var fruits = ["apple", "banana", "cherry"]
for f in fruits:
    print("fruit: " + f)

# For over dictionary keys
print("--- For (dict keys) ---")
var ages = {"Alice": 25, "Bob": 30}
for name in ages:
    print(name)

# --- Break ---
print("--- Break ---")
for i in range(10):
    if i == 5:
        break
    print("break test: " + str(i))

# --- Continue ---
print("--- Continue ---")
for i in range(10):
    if i % 2 == 0:
        continue
    print("odd: " + str(i))

# --- Pass ---
print("--- Pass ---")
if true:
    pass
print("pass works")

# --- Assert ---
print("--- Assert ---")
assert(1 + 1 == 2)
assert("hello" == "hello")
print("assertions passed")
