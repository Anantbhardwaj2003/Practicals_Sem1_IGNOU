from functools import wraps

authenticated = True


def require_authentication(function):
    @wraps(function)
    def wrapper(*args, **kwargs):
        if not authenticated:
            raise PermissionError("User is not authenticated.")
        return function(*args, **kwargs)

    return wrapper


@require_authentication
def protected_action():
    print("Authenticated action executed.")


protected_action()
