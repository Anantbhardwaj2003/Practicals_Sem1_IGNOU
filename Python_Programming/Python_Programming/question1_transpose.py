# The supplied matrix is malformed. It is interpreted here as a ragged matrix:
# [[80, 70], [36, 26], [34], [52, 92]]
from itertools import zip_longest

A = [[80, 70], [36, 26], [34], [52, 92]]

# Pad shorter rows with None to form a ragged-safe transpose.
transpose = [list(row) for row in zip_longest(*A, fillvalue=None)]

print("Original matrix:")
for row in A:
    print(row)

print("\nTranspose:")
for row in transpose:
    print(row)
