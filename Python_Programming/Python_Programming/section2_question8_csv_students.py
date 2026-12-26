import csv


def read_students(file_name):
    with open(file_name, "r", newline="", encoding="utf-8") as file:
        reader = csv.DictReader(file)
        return [
            {"Name": row["Name"], "Roll": row["Roll"], "Marks": float(row["Marks"])}
            for row in reader
        ]


def calculate_average(students):
    if not students:
        return 0
    return sum(student["Marks"] for student in students) / len(students)


def write_top_students(students, average, output_file):
    top_students = [student for student in students if student["Marks"] > average]
    with open(output_file, "w", newline="", encoding="utf-8") as file:
        writer = csv.DictWriter(file, fieldnames=["Name", "Roll", "Marks"])
        writer.writeheader()
        writer.writerows(top_students)
    return top_students


students = read_students("students.csv")
average_marks = calculate_average(students)
top_students = write_top_students(students, average_marks, "top_students.csv")

print("Students:", students)
print("Average marks:", average_marks)
print("Students above average:", top_students)
