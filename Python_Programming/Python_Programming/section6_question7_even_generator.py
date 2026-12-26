def even_numbers(n):
    for number in range(0, n + 1, 2):
        yield number


print(list(even_numbers(20)))
