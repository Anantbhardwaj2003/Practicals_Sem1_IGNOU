import threading


def add(a, b):
    print(f"Addition: {a} + {b} = {a + b}")


def subtract(a, b):
    print(f"Subtraction: {a} - {b} = {a - b}")


def multiply(a, b):
    print(f"Multiplication: {a} * {b} = {a * b}")


def divide(a, b):
    if b == 0:
        print("Division: Cannot divide by zero.")
    else:
        print(f"Division: {a} / {b} = {a / b}")


threads = [
    threading.Thread(target=add, args=(20, 10)),
    threading.Thread(target=subtract, args=(20, 10)),
    threading.Thread(target=multiply, args=(20, 10)),
    threading.Thread(target=divide, args=(20, 10)),
]

for thread in threads:
    thread.start()

for thread in threads:
    thread.join()
