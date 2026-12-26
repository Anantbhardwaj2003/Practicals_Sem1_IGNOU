import numpy as np


def fit_linear_regression(x, y):
    x = np.asarray(x, dtype=float)
    y = np.asarray(y, dtype=float)

    mean_x = np.mean(x)
    mean_y = np.mean(y)
    slope = np.sum((x - mean_x) * (y - mean_y)) / np.sum((x - mean_x) ** 2)
    intercept = mean_y - slope * mean_x
    return slope, intercept


study_hours = [1, 2, 3, 4, 5, 6]
exam_scores = [52, 56, 62, 68, 71, 78]

slope, intercept = fit_linear_regression(study_hours, exam_scores)
print("Training input (study hours):", study_hours)
print("Training output (exam scores):", exam_scores)
print(f"Model: score = {intercept:.2f} + {slope:.2f} * hours")

new_hours = np.array([7, 8])
predictions = intercept + slope * new_hours
for hours, prediction in zip(new_hours, predictions):
    print(f"Predicted score for {hours} study hours: {prediction:.2f}")
