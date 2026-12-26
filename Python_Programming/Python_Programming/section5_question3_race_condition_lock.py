import threading
import time

counter = 0
counter_lock = threading.Lock()
iterations = 100000


def increment_without_lock():
    global counter
    for _ in range(iterations):
        current = counter
        time.sleep(0)
        counter = current + 1


counter = 0
threads = [threading.Thread(target=increment_without_lock) for _ in range(5)]
for thread in threads:
    thread.start()
for thread in threads:
    thread.join()

print("Counter without lock (may be less than expected):", counter)


counter = 0


def increment_with_lock():
    global counter
    for _ in range(iterations):
        with counter_lock:
            current = counter
            time.sleep(0)
            counter = current + 1


threads = [threading.Thread(target=increment_with_lock) for _ in range(5)]
for thread in threads:
    thread.start()
for thread in threads:
    thread.join()

print("Counter with lock:", counter)
print("Expected:", 5 * iterations)
