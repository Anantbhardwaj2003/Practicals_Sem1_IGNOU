import pandas as pd
import matplotlib.pyplot as plt

election = pd.read_csv("election_data.csv")

fig, axes = plt.subplots(2, 2, figsize=(12, 9))

axes[0, 0].scatter(election["Age"], election["Votes"], color="tab:purple")
axes[0, 0].set_title("Age vs Votes (Scatter)")
axes[0, 0].set_xlabel("Age")
axes[0, 0].set_ylabel("Votes")

axes[0, 1].hist(election["Votes"], bins=5, edgecolor="black", color="tab:green")
axes[0, 1].set_title("Distribution of Votes (Histogram)")
axes[0, 1].set_xlabel("Votes")
axes[0, 1].set_ylabel("Frequency")

axes[1, 0].boxplot(election["Votes"], orientation="vertical")
axes[1, 0].set_title("Votes Distribution (Box Plot)")
axes[1, 0].set_ylabel("Votes")

axes[1, 1].plot(election["Candidate"], election["Votes"], marker="o")
axes[1, 1].set_title("Candidate Votes (Line Chart)")
axes[1, 1].tick_params(axis="x", rotation=60)

plt.tight_layout()
plt.show()
