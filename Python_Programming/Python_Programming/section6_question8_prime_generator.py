def infinite_primes():
    number = 2
    while True:
        if all(number % divisor != 0 for divisor in range(2, int(number ** 0.5) + 1)):
            yield number
        number += 1


prime_sequence = infinite_primes()
print([next(prime_sequence) for _ in range(15)])
