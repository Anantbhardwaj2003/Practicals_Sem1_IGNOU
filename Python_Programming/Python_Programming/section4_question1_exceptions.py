class InvalidAgeException(Exception):
    pass


def validate_age(age):
    if age < 0 or age > 120:
        raise InvalidAgeException("Age must be between 0 and 120.")
    return "Valid age"


# try-except demonstrations.
try:
    values = [10, 20, 30]
    print(values[5])
except IndexError:
    print("List Index Out of Range:", "Index does not exist.")

try:
    open("missing_file.txt", "r", encoding="utf-8")
except FileNotFoundError:
    print("File not found exception:", "The requested file does not exist.")

try:
    print(10 / 0)
except ZeroDivisionError:
    print("Divide by zero:", "Cannot divide by zero.")

try:
    text = "Python"
    print(text[20])
except IndexError:
    print("Index out of bounds:", "String index is out of bounds.")

try:
    validate_age(150)
except InvalidAgeException as error:
    print("InvalidAgeException:", error)

try:
    print("10" + 5)
except TypeError as error:
    print("TypeError:", error)

try:
    number = 10
    number.append(20)
except AttributeError as error:
    print("AttributeError:", error)

try:
    int("not-a-number")
except ValueError as error:
    print("ValueError:", error)

# try-except-else-finally demonstration.
try:
    age = int(input("Enter age for try-except-else-finally: "))
    validate_age(age)
except (ValueError, InvalidAgeException) as error:
    print("Custom age validation error:", error)
else:
    print("Age validation succeeded.")
finally:
    print("Age validation block completed.")
