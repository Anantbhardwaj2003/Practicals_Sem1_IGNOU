class FibonacciIterator:
    def __init__(self, count):
        self.count = count
        self.index = 0
        self.first = 0
        self.second = 1

    def __iter__(self):
        return self

    def __next__(self):
        if self.index >= self.count:
            raise StopIteration

        if self.index == 0:
            value = 0
        elif self.index == 1:
            value = 1
        else:
            value = self.first + self.second
            self.first, self.second = self.second, value

        if self.index > 1:
            pass
        elif self.index == 1:
            self.first, self.second = 0, 1

        self.index += 1
        return value


# A simple separate implementation avoids state ambiguity.
class Fibonacci:
    def __init__(self, count):
        self.count = count

    def __iter__(self):
        a, b = 0, 1
        for _ in range(self.count):
            yield a
            a, b = b, a + b


print(list(Fibonacci(10)))
