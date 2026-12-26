import pandas as pd
import numpy as np


# a. Constructor
df = pd.DataFrame(
    {
        "Name": ["Aarav", "Meera", "Rohan", "Sneha"],
        "Marks": [85, 92, 65, 88],
        "Age": [18, 19, 18, 20],
    },
    index=["S1", "S2", "S3", "S4"],
)
print("Constructor:\n", df)

# b. Attributes and underlying data
print("\nAttributes:", df.shape, df.columns.tolist(), df.index.tolist())
print("Underlying NumPy data:\n", df.to_numpy())

# c. Conversion
print("\nCSV text:\n", df.to_csv())
print("Dictionary:", df.to_dict())

# d. Indexing and iteration
print("\nLoc row S2:", df.loc["S2"].to_dict())
print("Items:")
for column, series in df.items():
    print(column, series.tolist())

# e. Binary operators
print("\nMarks + 5:\n", df["Marks"].add(5))
print("Marks comparison:\n", df["Marks"] > 80)

# f. Function application, groupby, window
print("\nApply name uppercase:")
print(df["Name"].apply(str.upper))
print("\nGroupBy mean:")
print(df.groupby("Age")[["Marks"]].mean())
print("\nRolling mean of marks:")
print(df["Marks"].rolling(window=2, min_periods=1).mean())

# g. Descriptive statistics
print("\nDescriptive statistics:")
print(df.describe())

# h. Reindexing and label manipulation
reindexed = df.reindex(["S4", "S2", "S5", "S1"])
reindexed = reindexed.rename(columns={"Marks": "Score"})
print("\nReindexed/renamed:\n", reindexed)

# i. Missing data handling
missing = df.copy()
missing.loc["S3", "Marks"] = np.nan
print("\nMissing data:\n", missing)
print("Null count:", missing.isna().sum().to_dict())
print("Filled:\n", missing.fillna(missing["Marks"].mean()))

# j. Reshaping, sorting, transposing
print("\nSorted descending:\n", df.sort_values("Marks", ascending=False))
print("Transposed:\n", df.T)
print("Melted:\n", pd.melt(df.reset_index(), id_vars=["index"], var_name="Column", value_name="Value"))

# k. Combining/comparing/joining/merging
other = pd.DataFrame({"Name": ["Aarav", "Meera"], "Course": ["Python", "Python"]})
print("\nMerged:\n", df.merge(other, on="Name", how="inner"))
print("Concatenated:\n", pd.concat([df, df]))
print("Comparison differences:\n", df.compare(df.copy()))

# l. Time-series-related
dates = pd.date_range("2026-01-01", periods=4, freq="D")
time_series = pd.Series([10, 20, 15, 25], index=dates)
print("\nTime series:\n", time_series)
print("Resampled weekly:\n", time_series.resample("2D").sum())

# m. Flags
df.flags.allows_duplicate_labels = True
print("\nFlags allows_duplicate_labels:", df.flags.allows_duplicate_labels)

# n. Metadata and plotting
df.attrs["dataset"] = "student results"
print("\nMetadata:", df.attrs)
plot = df["Marks"].plot(kind="bar", title="Student Marks")
print("Plot object:", type(plot).__name__)

# o. Serialization / IO
df.to_csv("section8_dataframe_output.csv", index=True)
read_back = pd.read_csv("section8_dataframe_output.csv", index_col=0)
print("\nRead back from CSV:\n", read_back)

# p. Sparse accessor
sparse = pd.DataFrame({
    "SparseValues": pd.arrays.SparseArray([0, 0, 5, 0, 7])
})
print("\nSparse frame:\n", sparse)
print("Sparse dtype:", sparse["SparseValues"].dtype)
