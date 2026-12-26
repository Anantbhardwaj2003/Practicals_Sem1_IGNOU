values = (12, 7, 25, 7, 42, 18, 33, 7, 21, 5)

print("Tuple:", values)
print("Maximum:", max(values))
print("Minimum:", min(values))
print("Sum:", sum(values))
print("First element (positive index 0):", values[0])
print("Element at index 4:", values[4])
print("Last element (negative index -1):", values[-1])
print("Third element from end (negative index -3):", values[-3])

specific = int(input("Enter an element to count (or press Enter for 7): ") or "7")
print(f"Occurrences of {specific}: {values.count(specific)}")
