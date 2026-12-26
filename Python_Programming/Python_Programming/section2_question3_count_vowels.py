def count_vowels(text):
    vowels = "aeiouAEIOU"
    return sum(1 for character in text if character in vowels)


text = "Hello, Welcome to Python Lab Section"
print("Text:", text)
print("Number of vowels:", count_vowels(text))
