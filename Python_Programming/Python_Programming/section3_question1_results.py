class Student:
    def __init__(self, student_id, roll_number, name, email, mobile_no):
        self.student_id = student_id
        self.roll_number = roll_number
        self.name = name
        self.email = email
        self.mobile_no = mobile_no


class Courses:
    def __init__(self, course_id, code, title):
        self.course_id = course_id
        self.code = code
        self.title = title


class Marks(Student, Courses):
    def __init__(self, student, course, max_marks, min_marks, marks_obtained):
        # Multiple inheritance: Marks combines Student and Courses details.
        Student.__init__(
            self,
            student.student_id,
            student.roll_number,
            student.name,
            student.email,
            student.mobile_no,
        )
        Courses.__init__(self, course.course_id, course.code, course.title)
        self.max_marks = max_marks
        self.min_marks = min_marks
        self.marks_obtained = marks_obtained


class Result(Marks):
    def __init__(self, student, course_marks):
        if len(course_marks) != 5:
            raise ValueError("A student must have exactly 5 course records.")

        first_course, first_marks = course_marks[0]
        Marks.__init__(
            self,
            student,
            first_course,
            first_marks["max_marks"],
            first_marks["min_marks"],
            first_marks["marks_obtained"],
        )
        self.course_marks = course_marks

    def calculate_average(self):
        total = sum(details["marks_obtained"] for _, details in self.course_marks)
        return total / len(self.course_marks)

    def get_grade(self):
        average = self.calculate_average()
        if average >= 90:
            return "O"
        if average >= 80:
            return "A"
        if average >= 70:
            return "B"
        if average >= 60:
            return "C"
        if average >= 50:
            return "D"
        return "F"

    def display_result(self):
        print("\nFirst Semester Result")
        print(f"Student ID: {self.student_id}")
        print(f"Roll Number: {self.roll_number}")
        print(f"Name: {self.name}")
        print(f"Email: {self.email}")
        print(f"Mobile: {self.mobile_no}")
        print("\nCourses:")
        for course, details in self.course_marks:
            print(
                f"{course.code} - {course.title}: "
                f"{details['marks_obtained']}/{details['max_marks']} "
                f"(Minimum: {details['min_marks']})"
            )
        print(f"\nAverage: {self.calculate_average():.2f}")
        print(f"Grade: {self.get_grade()}")


student = Student("S001", "101", "Aarav Sharma", "aarav@example.com", "9876543210")
courses = [
    Courses("C001", "CS101", "Programming Fundamentals"),
    Courses("C002", "CS102", "Data Structures"),
    Courses("C003", "M101", "Discrete Mathematics"),
    Courses("C004", "EN101", "Communication Skills"),
    Courses("C005", "EL101", "Digital Electronics"),
]
course_marks = [
    (courses[0], {"max_marks": 100, "min_marks": 40, "marks_obtained": 85}),
    (courses[1], {"max_marks": 100, "min_marks": 40, "marks_obtained": 78}),
    (courses[2], {"max_marks": 100, "min_marks": 40, "marks_obtained": 92}),
    (courses[3], {"max_marks": 100, "min_marks": 40, "marks_obtained": 74}),
    (courses[4], {"max_marks": 100, "min_marks": 40, "marks_obtained": 88}),
]

result = Result(student, course_marks)
result.display_result()
