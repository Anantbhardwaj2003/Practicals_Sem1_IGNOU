import numpy as np

array_a = np.array([[1, 2], [3, 4]])
array_b = np.array([[5, 6], [7, 8]])

horizontal = np.concatenate((array_a, array_b), axis=1)
vertical = np.concatenate((array_a, array_b), axis=0)

print("Array A:\n", array_a)
print("Array B:\n", array_b)
print("Horizontal concatenation:\n", horizontal)
print("Vertical concatenation:\n", vertical)

print("Horizontal split back:")
horizontal_parts = np.split(horizontal, 2, axis=1)
for part in horizontal_parts:
    print(part)

print("Vertical split back:")
vertical_parts = np.split(vertical, 2, axis=0)
for part in vertical_parts:
    print(part)
