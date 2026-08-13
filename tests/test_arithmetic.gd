# === Test: Arithmetic Operations ===

var a = 10
var b = 3

print("a + b = " + str(a + b))
print("a - b = " + str(a - b))
print("a * b = " + str(a * b))
print("a / b = " + str(a / b))
print("a % b = " + str(a % b))
print("a ** 2 = " + str(a ** 2))

# Negative numbers
print("-5 = " + str(-5))
print("-(-3) = " + str(-(-3)))

# Mixed int/float
print("3 + 2.5 = " + str(3 + 2.5))
print("2.5 * 4 = " + str(2.5 * 4))

# Compound assignments
var c = 10
c += 5
print("c += 5: " + str(c))
c -= 3
print("c -= 3: " + str(c))
c *= 2
print("c *= 2: " + str(c))
c /= 4
print("c /= 4: " + str(c))
c %= 3
print("c %= 3: " + str(c))

# Power
print("2^10 = " + str(2 ** 10))
print("3^3 = " + str(3 ** 3))

# Builtin math
print("abs(-10) = " + str(abs(-10)))
print("sqrt(144) = " + str(sqrt(144)))
print("floor(3.9) = " + str(floor(3.9)))
print("ceil(3.1) = " + str(ceil(3.1)))
print("round(3.5) = " + str(round(3.5)))
print("pow(2, 8) = " + str(pow(2, 8)))
print("min(10, 5) = " + str(min(10, 5)))
print("max(10, 5) = " + str(max(10, 5)))
