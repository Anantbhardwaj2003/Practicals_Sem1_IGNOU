import tkinter as tk
from tkinter import messagebox


tasks = []


def refresh_list():
    task_list.delete(0, tk.END)
    for task in tasks:
        status = "Completed" if task["completed"] else "Pending"
        task_list.insert(tk.END, f"[{status}] {task['text']}")


def add_task():
    text = task_entry.get().strip()
    if not text:
        messagebox.showwarning("Empty Task", "Please enter a task.")
        return
    tasks.append({"text": text, "completed": False})
    task_entry.delete(0, tk.END)
    refresh_list()


def toggle_status():
    selection = task_list.curselection()
    if not selection:
        messagebox.showwarning("No Task Selected", "Select a task from the list.")
        return
    index = selection[0]
    tasks[index]["completed"] = not tasks[index]["completed"]
    refresh_list()


window = tk.Tk()
window.title("To-Do List")
window.geometry("420x360")

tk.Label(window, text="Task").pack(pady=(15, 5))
task_entry = tk.Entry(window, width=45)
task_entry.pack()

tk.Button(window, text="Add Task", command=add_task).pack(pady=10)
task_list = tk.Listbox(window, width=55, height=12)
task_list.pack(padx=20)

tk.Button(
    window,
    text="Mark Completed/Pending",
    command=toggle_status,
).pack(pady=10)

window.mainloop()
