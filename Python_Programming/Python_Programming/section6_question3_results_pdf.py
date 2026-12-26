import sqlite3

try:
    from reportlab.lib.pagesizes import letter
    from reportlab.pdfgen import canvas
except ImportError:
    raise SystemExit(
        "ReportLab is not installed. Install it with: pip install reportlab"
    )


DATABASE = "section6_students.db"
PDF_FILE = "student_results.pdf"

with sqlite3.connect(DATABASE) as connection:
    rows = connection.execute(
        "SELECT roll, name, course, marks FROM student_results"
    ).fetchall()

pdf = canvas.Canvas(PDF_FILE, pagesize=letter)
pdf.setFont("Helvetica-Bold", 16)
pdf.drawString(180, 750, "Student Results")
pdf.setFont("Helvetica", 12)

y = 710
pdf.drawString(50, y, "Roll\tName\tCourse\tMarks")
y -= 30
for roll, name, course, marks in rows:
    pdf.drawString(50, y, f"{roll}\t{name}\t{course}\t{marks}")
    y -= 22

pdf.save()
print(f"PDF created: {PDF_FILE}")
