source_file = "source.txt"
destination_file = "destination.txt"

with open(source_file, "r", encoding="utf-8") as source:
    content = source.read()

with open(destination_file, "w", encoding="utf-8") as destination:
    destination.write(content)

print(f"Contents copied from {source_file} to {destination_file}.")
