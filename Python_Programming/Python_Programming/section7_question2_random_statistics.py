import numpy as np

rng = np.random.default_rng(42)
array = rng.integers(10, 201, size=15)

print("Random array:", array)
print("Maximum:", np.max(array))
print("Minimum:", np.min(array))
print("Sum:", np.sum(array))
print("Mean:", np.mean(array))
print("Standard deviation:", np.std(array))
print("Variance:", np.var(array))
