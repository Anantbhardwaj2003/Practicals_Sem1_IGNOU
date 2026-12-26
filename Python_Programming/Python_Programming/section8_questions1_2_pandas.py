import pandas as pd
import numpy as np


# Question 1: load an existing CSV and inspect it.
students = pd.read_csv("students.csv")

print("First 5 rows:")
print(students.head())
print("\nDataset shape:", students.shape)
print("Column names:", students.columns.tolist())
print("\nData types:")
print(students.dtypes)
print("\nBasic statistics:")
print(students.describe(include="all"))


# Question 2: data cleaning and missing-value handling.
cleaning_data = pd.DataFrame({
    "Name": ["Aarav", "Meera", "Rohan", "Sneha", "Kabir"],
    "Roll": [101, 102, 103, 104, 105],
    "Marks": [78, np.nan, 65, 88, np.nan],
    "Age": [18, 19, np.nan, 18, 20],
})

print("\nStudent cleaning dataset:")
print(cleaning_data)
print("\nNull counts:")
print(cleaning_data.isna().sum())

dropped = cleaning_data.dropna()
print("\nRows after dropping nulls:")
print(dropped)

mean_filled = cleaning_data.copy()
mean_filled["Marks"] = mean_filled["Marks"].fillna(mean_filled["Marks"].mean())

median_filled = cleaning_data.copy()
median_filled["Age"] = median_filled["Age"].fillna(median_filled["Age"].median())

mode_filled = cleaning_data.copy()
mode_value = mode_filled["Age"].mode(dropna=True)
if not mode_value.empty:
    mode_filled["Age"] = mode_filled["Age"].fillna(mode_value.iloc[0])

print("\nMarks filled with mean:")
print(mean_filled)
print("\nAge filled with median:")
print(median_filled)
print("\nAge filled with mode:")
print(mode_filled)
