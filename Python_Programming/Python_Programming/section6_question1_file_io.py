import csv
import json


text_file = "section6_sample.txt"
csv_file = "section6_sample.csv"
json_file = "section6_sample.json"

with open(text_file, "w", encoding="utf-8") as file:
    file.write("Python file handling\nCSV, JSON and TXT")

with open(text_file, "r", encoding="utf-8") as file:
    print("TXT contents:")
    print(file.read())

rows = [
    {"Name": "Aarav", "Roll": "101", "Marks": 85},
    {"Name": "Meera", "Roll": "102", "Marks": 92},
]
with open(csv_file, "w", newline="", encoding="utf-8") as file:
    writer = csv.DictWriter(file, fieldnames=["Name", "Roll", "Marks"])
    writer.writeheader()
    writer.writerows(rows)

with open(csv_file, "r", newline="", encoding="utf-8") as file:
    print("CSV contents:")
    print(file.read())

with open(json_file, "w", encoding="utf-8") as file:
    json.dump({"course": "Python", "students": 30}, file, indent=2)

with open(json_file, "r", encoding="utf-8") as file:
    print("JSON contents:")
    print(json.dumps(json.load(file), indent=2))
