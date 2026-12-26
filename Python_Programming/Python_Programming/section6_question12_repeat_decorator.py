from functools import wraps


def repeat(n):
    def decorator(function):
        @wraps(function)
        def wrapper(*args, **kwargs):
            results = []
            for _ in range(n):
                results.append(function(*args, **kwargs))
            return results

        return wrapper

    return decorator


@repeat(3)
def greet(name):
    print(f"Hello, {name}")


greet("Student")
