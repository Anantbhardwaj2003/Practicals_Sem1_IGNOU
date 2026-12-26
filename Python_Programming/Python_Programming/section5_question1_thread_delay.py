import threading
import time


def print_numbers():
    for number in range(1, 101):
        print(number)
        if number < 100:
            time.sleep(10)


thread = threading.Thread(target=print_numbers)
thread.start()
thread.join()
