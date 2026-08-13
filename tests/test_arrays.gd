# === Test: Arrays ===

# Creation
var arr = [1, 2, 3, 4, 5]
print("Array: " + str(arr))

# Length
print("Length: " + str(len(arr)))

# Indexing
print("arr[0] = " + str(arr[0]))
print("arr[2] = " + str(arr[2]))
print("arr[4] = " + str(arr[4]))

# Concatenation
var arr2 = [6, 7, 8]
var combined = arr + arr2
print("Combined: " + str(combined))

# Nested arrays
var nested = [[1, 2], [3, 4], [5, 6]]
print("Nested: " + str(nested))
print("nested[1][0] = " + str(nested[1][0]))

# Array of different types
var mixed = [1, "two", 3.0, true, null]
print("Mixed: " + str(mixed))

# Empty array
var empty = []
print("Empty: " + str(empty))
print("Empty length: " + str(len(empty)))

# Array operations
var nums = [3, 1, 4, 1, 5, 9, 2, 6]
print("Original: " + str(nums))

# Iteration with for
print("--- Iteration ---")
var sum = 0
for n in nums:
    sum += n
print("Sum: " + str(sum))

# Finding elements
print("--- Finding ---")
var found = false
for n in nums:
    if n == 4:
        found = true
        break
print("4 found: " + str(found))

# Array comparison
print("--- Comparison ---")
print("[1,2] == [1,2]: " + str([1, 2] == [1, 2]))
print("[1,2] == [1,3]: " + str([1, 2] == [1, 3]))
print("[1,2] == [1,2,3]: " + str([1, 2] == [1, 2, 3]))

# In operator
print("--- In operator ---")
print("3 in [1,2,3]: " + str(3 in [1, 2, 3]))
print("4 in [1,2,3]: " + str(4 in [1, 2, 3]))
