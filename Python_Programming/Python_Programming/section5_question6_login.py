import tkinter as tk
from tkinter import messagebox


VALID_USERNAME = "admin"
VALID_PASSWORD = "password"


def login():
    username = username_entry.get()
    password = password_entry.get()

    if username == VALID_USERNAME and password == VALID_PASSWORD:
        messagebox.showinfo("Login Successful", f"Welcome, {username}!")
    else:
        messagebox.showerror("Login Failed", "Invalid username or password.")


window = tk.Tk()
window.title("Login")
window.geometry("320x180")

tk.Label(window, text="Username").pack(pady=(20, 5))
username_entry = tk.Entry(window)
username_entry.pack()

tk.Label(window, text="Password").pack(pady=(10, 5))
password_entry = tk.Entry(window, show="*")
password_entry.pack()

tk.Button(window, text="Submit", command=login).pack(pady=15)

window.mainloop()
