import requests


response = requests.get("https://dummyjson.com/users", timeout=20)
response.raise_for_status()
users = response.json()["users"]

print("Users:")
for user in users:
    print(user["id"], user["firstName"], user["lastName"], user["age"], user["address"]["country"])

print("\nSorted by country:")
for user in sorted(users, key=lambda item: item["address"]["country"]):
    print(user["address"]["country"], user["firstName"], user["lastName"])

print("\nUsers with age > 28:")
for user in users:
    if user["age"] > 28:
        print(user["firstName"], user["lastName"], user["age"])
