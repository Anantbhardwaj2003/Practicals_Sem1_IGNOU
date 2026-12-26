import numpy as np

array_2d = np.arange(1, 17).reshape(4, 4)
array_1d = np.array([1, 2, 3, 4])

result = array_2d + array_1d

print("4x4 array:\n", array_2d)
print("1D array:", array_1d)
print("Result after broadcasting:\n", result)
print(
    "\nExplanation: The (4,) 1D array is aligned with the last dimension "
    "of the (4, 4) array. NumPy virtually repeats it across all four rows "
    "so it can be added column-wise."
)
