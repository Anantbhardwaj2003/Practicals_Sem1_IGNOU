dictionary1 = {"a": 100, "b": 200, "c": 300}
dictionary2 = {"b": 250, "c": 50, "d": 400}

merged = dictionary1.copy()
for key, value in dictionary2.items():
    merged[key] = merged.get(key, 0) + value

print("Dictionary 1:", dictionary1)
print("Dictionary 2:", dictionary2)
print("Merged dictionary:", merged)
