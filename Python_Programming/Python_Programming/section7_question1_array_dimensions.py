import numpy as np

array_1d = np.array([1, 2, 3, 4])
array_2d = np.array([[1, 2, 3], [4, 5, 6]])
array_3d = np.array([
    [[1, 2], [3, 4]],
    [[5, 6], [7, 8]],
])

for name, array in (
    ("1D array", array_1d),
    ("2D array", array_2d),
    ("3D array", array_3d),
):
    print(name)
    print(array)
    print("Shape:", array.shape)
    print("Dimensions:", array.ndim)
    print()
