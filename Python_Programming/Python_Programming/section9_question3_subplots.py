import pandas as pd
import matplotlib.pyplot as plt

election = pd.read_csv("election_data.csv")
party_votes = election.groupby("Party")["Votes"].sum().sort_values(ascending=False)

fig, axes = plt.subplots(1, 2, figsize=(12, 5))

axes[0].plot(party_votes.index, party_votes.values, marker="o", color="tab:blue")
axes[0].set_title("Party Votes (Line Chart)")
axes[0].set_xlabel("Party")
axes[0].set_ylabel("Votes")
axes[0].tick_params(axis="x", rotation=30)

axes[1].bar(party_votes.index, party_votes.values, color="tab:orange")
axes[1].set_title("Party Votes (Bar Chart)")
axes[1].set_xlabel("Party")
axes[1].set_ylabel("Votes")
axes[1].tick_params(axis="x", rotation=30)

plt.tight_layout()
plt.show()
