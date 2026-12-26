import sqlite3


DATABASE = "section6_students.db"


def create_table(connection):
    connection.execute(
        """
        CREATE TABLE IF NOT EXISTS student_results (
            roll INTEGER PRIMARY KEY,
            name TEXT NOT NULL,
            course TEXT NOT NULL,
            marks REAL NOT NULL
        )
        """
    )
    connection.commit()


def create(connection, roll, name, course, marks):
    connection.execute(
        "INSERT INTO student_results (roll, name, course, marks) VALUES (?, ?, ?, ?)",
        (roll, name, course, marks),
    )
    connection.commit()


def read(connection):
    return connection.execute(
        "SELECT roll, name, course, marks FROM student_results"
    ).fetchall()


def update(connection, roll, marks):
    connection.execute(
        "UPDATE student_results SET marks = ? WHERE roll = ?",
        (marks, roll),
    )
    connection.commit()


def delete(connection, roll):
    connection.execute("DELETE FROM student_results WHERE roll = ?", (roll,))
    connection.commit()


with sqlite3.connect(DATABASE) as connection:
    create_table(connection)
    connection.execute("DELETE FROM student_results")
    create(connection, 101, "Aarav", "Python", 85)
    create(connection, 102, "Meera", "Python", 92)
    print("Read:", read(connection))
    update(connection, 101, 88)
    print("After update:", read(connection))
    delete(connection, 102)
    print("After delete:", read(connection))
