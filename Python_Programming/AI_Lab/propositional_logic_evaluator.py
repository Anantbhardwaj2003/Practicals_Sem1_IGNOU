import itertools
import re


def parse_variables(formula):
    words = re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", formula)
    keywords = {"and", "or", "not", "true", "false"}
    variables = sorted(set(word for word in words if word.lower() not in keywords))
    return variables


def evaluate_formula(formula, assignment):
    expression = formula

    for variable, value in assignment.items():
        expression = re.sub(
            rf"\b{re.escape(variable)}\b",
            "True" if value else "False",
            expression,
        )

    return bool(eval(expression, {"__builtins__": {}}, {}))


def analyze_formula(formula):
    variables = parse_variables(formula)
    if not variables:
        raise ValueError("The formula must contain at least one variable.")

    truth_table = []
    for values in itertools.product((False, True), repeat=len(variables)):
        assignment = dict(zip(variables, values))
        result = evaluate_formula(formula, assignment)
        truth_table.append((assignment, result))

    true_count = sum(result for _, result in truth_table)
    total = len(truth_table)

    if true_count == total:
        classification = "Valid (always true)"
    elif true_count == 0:
        classification = "Unsatisfiable (never true)"
    else:
        classification = "Satisfiable (true for some assignments)"

    return variables, truth_table, classification


formula = "(P or Q) and (not P or not Q)"
print("Formula:", formula)
variables, truth_table, classification = analyze_formula(formula)

print("Variables:", ", ".join(variables))
print("Truth table:")
for assignment, result in truth_table:
    values = " ".join(f"{name}={int(value)}" for name, value in assignment.items())
    print(f"{values} -> {result}")

print("Classification:", classification)


if __name__ == "__main__":
    user_formula = input(
        "\nEnter formula (use variables, and, or, not, parentheses): "
    ).strip()
    if user_formula:
        try:
            variables, truth_table, classification = analyze_formula(user_formula)
            print("Variables:", ", ".join(variables))
            print("Truth table:")
            for assignment, result in truth_table:
                values = " ".join(
                    f"{name}={int(value)}" for name, value in assignment.items()
                )
                print(f"{values} -> {result}")
            print("Classification:", classification)
        except (SyntaxError, NameError, ValueError) as error:
            print("Invalid formula:", error)
