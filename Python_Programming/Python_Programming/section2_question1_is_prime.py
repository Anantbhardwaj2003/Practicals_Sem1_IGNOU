def is_prime(n):
    if n < 2:
        return False

    for divisor in range(2, int(n ** 0.5) + 1):
        if n % divisor == 0:
            return False
    return True


for number in (1, 2, 7, 10, 29):
    print(number, "is prime:", is_prime(number))
