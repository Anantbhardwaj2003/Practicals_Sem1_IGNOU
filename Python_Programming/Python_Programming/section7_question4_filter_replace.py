import numpy as np

rng = np.random.default_rng(123)
array = rng.integers(1, 101, size=20)

print("Original array:", array)
print("Elements greater than 50:", array[array > 50])

modified = array.copy()
modified[modified % 2 == 0] = -1
print("Array with even numbers replaced by -1:", modified)
