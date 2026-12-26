from datetime import datetime


def log_event(message, level):
    valid_levels = ("INFO", "ERROR", "DEBUG")
    level = level.upper()
    if level not in valid_levels:
        raise ValueError(f"Level must be one of: {', '.join(valid_levels)}")

    timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    with open("log.txt", "a", encoding="utf-8") as file:
        file.write(f"[{timestamp}] [{level}] {message}\n")


log_event("Application started", "INFO")
log_event("Sample error occurred", "ERROR")
log_event("Debugging configuration", "DEBUG")
print("Events written to log.txt.")
