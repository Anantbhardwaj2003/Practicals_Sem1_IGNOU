def traverse_dictionary(dictionary, indent=""):
    for key, value in dictionary.items():
        if isinstance(value, dict):
            print(f"{indent}{key}:")
            traverse_dictionary(value, indent + "  ")
        else:
            print(f"{indent}{key}: {value}")


nested = {
    "name": "Python Lab",
    "details": {
        "section": "A",
        "students": {
            "count": 30,
            "active": True,
        },
    },
}

traverse_dictionary(nested)
