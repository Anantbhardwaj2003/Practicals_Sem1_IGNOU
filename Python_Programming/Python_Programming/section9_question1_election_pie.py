import pandas as pd
import matplotlib.pyplot as plt

election = pd.read_csv("election_data.csv")

fig, axes = plt.subplots(1, 2, figsize=(12, 5))

gender_counts = election["Gender"].value_counts()
axes[0].pie(
    gender_counts,
    labels=gender_counts.index,
    autopct="%1.1f%%",
    startangle=90,
)
axes[0].set_title("Election Analysis by Gender")

category_counts = election["Category"].value_counts()
axes[1].pie(
    category_counts,
    labels=category_counts.index,
    autopct="%1.1f%%",
    startangle=90,
)
axes[1].set_title("Election Analysis by Category")

plt.tight_layout()
plt.show()
