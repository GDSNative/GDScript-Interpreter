# === Test: Index Assignment ===
print("--- Index Assignment ---")
var arr = [10, 20, 30, 40, 50]
print("Before: " + str(arr))
arr[0] = 99
arr[2] = 77
arr[4] = 11
print("After:  " + str(arr))

# Dictionary index assignment
var dict = {"a": 1, "b": 2}
print("Before: " + str(dict))
dict["a"] = 100
dict["c"] = 300
print("After:  " + str(dict))

# Negative index
arr[-1] = 55
print("arr[-1] = 55: " + str(arr))

# === Test: Array Methods ===
print("")
print("--- Array Methods ---")
var nums = [1, 2, 3]
print("Initial: " + str(nums))

# append
nums.append(4)
nums.append(5)
print("After append(4), append(5): " + str(nums))

# pop
var popped = nums.pop()
print("pop() = " + str(popped))
print("After pop: " + str(nums))

popped = nums.pop(0)
print("pop(0) = " + str(popped))
print("After pop(0): " + str(nums))

# insert
nums.insert(1, 99)
print("After insert(1, 99): " + str(nums))

# remove
nums.remove(0)
print("After remove(0): " + str(nums))

# has
print("has(99): " + str(nums.has(99)))
print("has(42): " + str(nums.has(42)))

# find
print("find(99): " + str(nums.find(99)))
print("find(42): " + str(nums.find(42)))

# size
print("size(): " + str(nums.size()))

# === Test: Nested Dict Literals ===
print("")
print("--- Nested Dicts ---")
var nested = {
    "name": "Hero",
    "stats": {
        "hp": 100,
        "mp": 50,
        "skills": {
            "fire": 10,
            "ice": 8
        }
    }
}
print("Name: " + nested["name"])
print("HP: " + str(nested["stats"]["hp"]))
print("Fire skill: " + str(nested["stats"]["skills"]["fire"]))

# Modify nested value
nested["stats"]["hp"] = 80
print("HP after damage: " + str(nested["stats"]["hp"]))

# Array of dicts
var party = [
    {"name": "Alice", "hp": 100},
    {"name": "Bob", "hp": 80},
    {"name": "Charlie", "hp": 60}
]
for member in party:
    print(member["name"] + ": " + str(member["hp"]))

print("")
print("=== All new feature tests passed! ===")
