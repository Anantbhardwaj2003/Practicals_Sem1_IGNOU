import pandas as pd


students = pd.DataFrame({
    "Student_ID": [1, 2, 3, 4],
    "Name": ["Aarav", "Meera", "Rohan", "Sneha"],
})

courses = pd.DataFrame({
    "Course_ID": ["C1", "C2", "C3"],
    "Course": ["Python", "Data Structures", "Database"],
})

results = pd.DataFrame({
    "Student_ID": [1, 2, 3, 5],
    "Course_ID": ["C1", "C2", "C1", "C3"],
    "Marks": [85, 92, 65, 78],
})

print("Inner join:")
print(students.merge(results, on="Student_ID", how="inner"))

print("\nLeft join:")
print(students.merge(results, on="Student_ID", how="left"))

print("\nRight join:")
print(students.merge(results, on="Student_ID", how="right"))

print("\nOuter join:")
print(students.merge(results, on="Student_ID", how="outer"))

# Student-course-result join (course and result share Course_ID).
student_course_results = (
    students
    .merge(results, on="Student_ID", how="inner")
    .merge(courses, on="Course_ID", how="left")
)
print("\nStudent/Course/Result dataset:")
print(student_course_results)
