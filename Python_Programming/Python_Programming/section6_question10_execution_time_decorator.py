import time
from functools import wraps


def execution_time(function):
    @wraps(function)
    def wrapper(*args, **kwargs):
        start = time.perf_counter()
        result = function(*args, **kwargs)
        elapsed = time.perf_counter() - start
        print(f"{function.__name__} executed in {elapsed:.6f} seconds")
        return result

    return wrapper


@execution_time
def sample():
    time.sleep(0.1)
    return "Done"


print(sample())
