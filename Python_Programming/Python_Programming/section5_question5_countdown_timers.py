import threading
import time


def countdown_timer(name, seconds):
    remaining = seconds
    while remaining > 0:
        print(f"{name}: {remaining}")
        time.sleep(1)
        remaining -= 1
    print(f"{name}: Countdown complete!")


timers = [
    ("Timer 1", 5),
    ("Timer 2", 3),
    ("Timer 3", 7),
]

threads = [
    threading.Thread(target=countdown_timer, args=(name, seconds))
    for name, seconds in timers
]

for thread in threads:
    thread.start()
for thread in threads:
    thread.join()
