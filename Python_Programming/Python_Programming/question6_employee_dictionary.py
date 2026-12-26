employees = {
    "EMP101": 45000,
    "EMP102": 52000,
    "EMP103": 61000,
    "EMP104": 48000,
    "EMP105": 70000,
}

employees["EMP106"] = 58000
employees["EMP103"] = 65000
del employees["EMP104"]

distinct_salaries = sorted(set(employees.values()), reverse=True)
second_highest = distinct_salaries[1] if len(distinct_salaries) > 1 else None
employees_with_second_highest = [
    emp_id for emp_id, salary in employees.items() if salary == second_highest
]

print("Employees:", employees)
print("Second highest salary:", second_highest)
print("Employee(s) with second highest salary:", employees_with_second_highest)
