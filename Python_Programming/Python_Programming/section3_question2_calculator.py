class Calculator:
    def add(self, x, y):
        return x + y

    def subtract(self, x, y):
        return x - y

    def multiply(self, x, y):
        return x * y

    def divide(self, x, y):
        if y == 0:
            raise ZeroDivisionError("Cannot divide by zero.")
        return x / y


calculator = Calculator()

while True:
    print("\nCalculator Menu")
    print("1. Add")
    print("2. Subtract")
    print("3. Multiply")
    print("4. Divide")
    print("5. Exit")

    choice = input("Enter your choice (1-5): ").strip()

    if choice == "5":
        print("Exiting calculator.")
        break

    if choice not in ("1", "2", "3", "4"):
        print("Invalid choice.")
        continue

    try:
        x = float(input("Enter first number: "))
        y = float(input("Enter second number: "))

        if choice == "1":
            print("Result:", calculator.add(x, y))
        elif choice == "2":
            print("Result:", calculator.subtract(x, y))
        elif choice == "3":
            print("Result:", calculator.multiply(x, y))
        elif choice == "4":
            print("Result:", calculator.divide(x, y))
    except ZeroDivisionError as error:
        print(error)
    except ValueError:
        print("Please enter valid numbers.")
