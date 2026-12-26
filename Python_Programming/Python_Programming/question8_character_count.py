text = input("Enter a string: ")

digits = sum(character.isdigit() for character in text)
uppercase = sum(character.isupper() for character in text)
lowercase = sum(character.islower() for character in text)

print("Digits:", digits)
print("Uppercase letters:", uppercase)
print("Lowercase letters:", lowercase)
