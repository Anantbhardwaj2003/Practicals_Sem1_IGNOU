import numpy as np

rng = np.random.default_rng(7)
matrix_a = rng.integers(1, 10, size=(4, 4))
matrix_b = rng.integers(1, 10, size=(4, 4))

print("Matrix A:\n", matrix_a)
print("Matrix B:\n", matrix_b)

print("Matrix multiplication using np.dot:\n", np.dot(matrix_a, matrix_b))

print("Transpose of A:\n", matrix_a.T)

determinant = np.linalg.det(matrix_a)
print("Determinant of A:", determinant)
if abs(determinant) > 1e-10:
    print("Inverse of A:\n", np.linalg.inv(matrix_a))
else:
    print("A is singular; inverse does not exist.")
