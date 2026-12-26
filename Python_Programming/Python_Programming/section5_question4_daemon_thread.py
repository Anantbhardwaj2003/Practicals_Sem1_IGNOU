import threading
import time


def background_task():
    while True:
        print("Daemon thread is running...")
        time.sleep(1)


daemon = threading.Thread(target=background_task, daemon=True)
daemon.start()

print("Main application is running.")
time.sleep(3)
print("Main application finished.")
