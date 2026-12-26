import json


def traverse_dictionary(dictionary, indent=""):
    for key, value in dictionary.items():
        if isinstance(value, dict):
            print(f"{indent}{key}:")
            traverse_dictionary(value, indent + "  ")
        else:
            print(f"{indent}{key}: {value}")


with open("config.json", "r", encoding="utf-8") as file:
    config = json.load(file)

traverse_dictionary(config)
