# === Test: Dictionaries ===

# Creation
var dict = {"name": "Godot", "version": 4, "lang": "GDScript"}
print("Dict: " + str(dict))

# Access
print("name: " + dict["name"])
print("version: " + str(dict["version"]))

# Length
print("Length: " + str(len(dict)))

# Iteration over keys
print("--- Keys ---")
for key in dict:
    print(key + ": " + str(dict[key]))

# Nested dictionaries (built separately)
var player = {"name": "Hero", "hp": 100}
var enemy = {"name": "Goblin", "hp": 50}
var nested = {"player": player, "enemy": enemy}
print("Nested: " + str(nested))
print("Player HP: " + str(nested["player"]["hp"]))

# In operator
print("--- In operator ---")
print("'name' in dict: " + str("name" in dict))
print("'health' in dict: " + str("health" in dict))

# Empty dictionary
var empty = {}
print("Empty dict: " + str(empty))
print("Empty length: " + str(len(empty)))

# Dictionary comparison
print("--- Comparison ---")
print("{a: 1} == {a: 1}: " + str({"a": 1} == {"a": 1}))
print("{a: 1} == {a: 2}: " + str({"a": 1} == {"a": 2}))

# Mixed value types
var config = {
    "debug": true,
    "port": 8080,
    "host": "localhost",
    "timeout": 30.5
}
print("Config: " + str(config))
