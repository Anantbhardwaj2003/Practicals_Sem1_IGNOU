import re


def validate_password(password):
    return (
        len(password) >= 8
        and re.search(r"[A-Z]", password) is not None
        and re.search(r"[a-z]", password) is not None
        and re.search(r"\d", password) is not None
        and re.search(r"[!@#$%^&*(),.?\":{}|<>_\-\[\]\\;/+=`~]", password) is not None
    )


for password in ("Strong1!", "weak", "NoDigitsHere!", "nouppercase1!"):
    print(password, "Strong:" if validate_password(password) else "Weak:")
