def keyword_printer(keyword):
    print("Coroutine started.")
    try:
        while True:
            text = yield
            if text is not None and keyword.lower() in text.lower():
                print(text)
    finally:
        print("Coroutine closed.")


coroutine = keyword_printer("python")
next(coroutine)
coroutine.send("Python is easy")
coroutine.send("Hello world")
coroutine.send("I love Python")
coroutine.close()
