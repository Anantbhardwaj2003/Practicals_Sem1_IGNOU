import pandas as pd
import matplotlib.pyplot as plt

election = pd.read_csv("election_data.csv")
party_votes = election.groupby("Party")["Votes"].sum().sort_values(ascending=False)

plt.figure(figsize=(9, 5))
bars = plt.bar(party_votes.index, party_votes.values, color=["#4C72B0", "#55A868", "#C44E52", "#8172B2", "#CCB974", "#64B5CD"])
plt.xlabel("Party")
plt.ylabel("Votes")
plt.title("Votes Received by Party")
plt.xticks(rotation=30)
plt.bar_label(bars)
plt.tight_layout()
plt.show()
