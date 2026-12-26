from flask import Flask, jsonify, request
from functools import wraps


app = Flask(__name__)
API_KEY = "student-api-key"


students = {
    101: {
        "student_id": 101,
        "name": "Aarav Sharma",
        "courses": [
            {"code": "CS101", "marks": 85},
            {"code": "CS102", "marks": 78},
            {"code": "M101", "marks": 92},
            {"code": "EN101", "marks": 74},
            {"code": "EL101", "marks": 88},
        ],
    },
    102: {
        "student_id": 102,
        "name": "Meera Singh",
        "courses": [
            {"code": "CS101", "marks": 91},
            {"code": "CS102", "marks": 86},
            {"code": "M101", "marks": 89},
            {"code": "EN101", "marks": 82},
            {"code": "EL101", "marks": 94},
        ],
    },
    103: {
        "student_id": 103,
        "name": "Rohan Verma",
        "courses": [
            {"code": "CS101", "marks": 68},
            {"code": "CS102", "marks": 72},
            {"code": "M101", "marks": 65},
            {"code": "EN101", "marks": 70},
            {"code": "EL101", "marks": 69},
        ],
    },
}


def require_api_key(function):
    @wraps(function)
    def wrapped(*args, **kwargs):
        supplied_key = request.headers.get("X-API-Key")
        if supplied_key != API_KEY:
            return jsonify({"error": "Unauthorized. Valid X-API-Key header required."}), 401
        return function(*args, **kwargs)

    return wrapped


def validate_pagination():
    try:
        page = int(request.args.get("page", 1))
        per_page = int(request.args.get("per_page", 10))
    except ValueError:
        return None, (jsonify({"error": "page and per_page must be integers."}), 400)

    if page < 1 or per_page < 1:
        return None, (
            jsonify({"error": "page and per_page must be greater than zero."}),
            400,
        )
    return (page, per_page), None


def calculate_result(student):
    course_marks = [course["marks"] for course in student["courses"]]
    average = sum(course_marks) / len(course_marks) if course_marks else 0

    if average >= 90:
        grade = "O"
    elif average >= 80:
        grade = "A"
    elif average >= 70:
        grade = "B"
    elif average >= 60:
        grade = "C"
    elif average >= 50:
        grade = "D"
    else:
        grade = "F"

    return {
        "student_id": student["student_id"],
        "name": student["name"],
        "courses": student["courses"],
        "average": round(average, 2),
        "grade": grade,
    }


@app.get("/api/students")
@require_api_key
def get_students():
    pagination, error = validate_pagination()
    if error:
        return error

    page, per_page = pagination
    all_students = [calculate_result(student) for student in students.values()]
    start = (page - 1) * per_page
    paginated = all_students[start:start + per_page]
    total = len(all_students)

    return jsonify(
        {
            "page": page,
            "per_page": per_page,
            "total": total,
            "total_pages": (total + per_page - 1) // per_page,
            "data": paginated,
        }
    ), 200


@app.get("/api/students/<int:student_id>")
@require_api_key
def get_student(student_id):
    student = students.get(student_id)
    if student is None:
        return jsonify({"error": "Student not found."}), 404
    return jsonify(calculate_result(student)), 200


@app.post("/api/students")
@require_api_key
def create_student():
    data = request.get_json(silent=True)
    if not isinstance(data, dict):
        return jsonify({"error": "Request body must be a JSON object."}), 400

    required_fields = ("student_id", "name", "courses")
    missing = [field for field in required_fields if field not in data]
    if missing:
        return jsonify({"error": f"Missing fields: {', '.join(missing)}"}), 400

    student_id = data["student_id"]
    if not isinstance(student_id, int):
        return jsonify({"error": "student_id must be an integer."}), 400
    if student_id in students:
        return jsonify({"error": "Student already exists."}), 409
    if not isinstance(data["courses"], list):
        return jsonify({"error": "courses must be a list."}), 400
    if not all(
        isinstance(course, dict)
        and isinstance(course.get("code"), str)
        and isinstance(course.get("marks"), (int, float))
        for course in data["courses"]
    ):
        return jsonify({"error": "Each course requires string code and numeric marks."}), 400

    students[student_id] = {
        "student_id": student_id,
        "name": data["name"],
        "courses": data["courses"],
    }
    return jsonify(calculate_result(students[student_id])), 201


@app.delete("/api/students/<int:student_id>")
@require_api_key
def delete_student(student_id):
    if student_id not in students:
        return jsonify({"error": "Student not found."}), 404
    del students[student_id]
    return "", 204


@app.errorhandler(404)
def route_not_found(error):
    return jsonify({"error": "Route not found."}), 404


@app.errorhandler(405)
def method_not_allowed(error):
    return jsonify({"error": "Method not allowed."}), 405


if __name__ == "__main__":
    app.run(debug=True)
