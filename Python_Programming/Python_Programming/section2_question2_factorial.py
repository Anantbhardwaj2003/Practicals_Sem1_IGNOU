def factorial(number):
    if number < 0:
        raise ValueError("Factorial is not defined for negative numbers.")
    if number in (0, 1):
        return 1
    return number * factorial(number - 1)


for number in (5, 7, 10):
    print(f"{number}! = {factorial(number)}")
