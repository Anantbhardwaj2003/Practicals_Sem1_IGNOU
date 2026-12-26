class StopAverage(Exception):
    pass


def average_coroutine():
    total = 0
    count = 0
    average = None
    try:
        while True:
            try:
                number = yield average
                if number is None:
                    continue
                total += number
                count += 1
                average = total / count
            except StopAverage:
                print(f"Final average: {average}")
                return
    finally:
        print("Average coroutine closed.")


coroutine = average_coroutine()
print("Started:", next(coroutine))
print("Average:", coroutine.send(10))
print("Average:", coroutine.send(20))
try:
    coroutine.throw(StopAverage)
except StopIteration:
    pass
