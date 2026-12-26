import re


VARIABLE_NAMES = {"x", "y", "z", "u", "v", "w", "n", "m", "k"}


def is_variable(term):
    base = term.split("_", 1)[0].lower()
    return term[:1].isupper() or base in VARIABLE_NAMES


def parse_clause(text):
    text = text.strip()
    text = text.replace("¬", "~").replace("∨", "|").replace(" or ", "|")
    text = text.replace("~", "~")

    literals = re.split(r"\s*\|\s*", text)
    clause = []

    for literal in literals:
        literal = literal.strip()
        if not literal:
            continue

        negative = literal.startswith("-") or literal.startswith("~")
        if negative:
            literal = literal[1:].strip()

        match = re.fullmatch(r"([A-Za-z][A-Za-z0-9_]*)\((.*)\)", literal)
        if not match:
            raise ValueError(f"Invalid literal: {literal}")

        predicate = match.group(1)
        arguments = [argument.strip() for argument in match.group(2).split(",")]
        if not arguments or any(not argument for argument in arguments):
            raise ValueError(f"Invalid predicate arguments: {literal}")

        clause.append((predicate, tuple(arguments), negative))

    return frozenset(clause)


def apply_substitution(term, substitution):
    seen = set()
    while term in substitution and term not in seen:
        seen.add(term)
        term = substitution[term]
    return term


def apply_clause_substitution(clause, substitution):
    resolved = []
    for predicate, arguments, negative in clause:
        resolved_arguments = tuple(
            apply_substitution(argument, substitution) for argument in arguments
        )
        resolved.append((predicate, resolved_arguments, negative))
    return canonical_clause(resolved)


def unify(left, right, substitution=None):
    if substitution is None:
        substitution = {}

    left = apply_substitution(left, substitution)
    right = apply_substitution(right, substitution)

    if left == right:
        return substitution

    if is_variable(left):
        if left == right or (is_variable(right) and left == right):
            return None
        if occurs(left, right, substitution):
            return None
        substitution[left] = right
        return substitution

    if is_variable(right):
        if occurs(right, left, substitution):
            return None
        substitution[right] = left
        return substitution

    return None


def occurs(variable, term, substitution):
    term = apply_substitution(term, substitution)
    return variable == term


def unify_arguments(left_arguments, right_arguments, substitution=None):
    if len(left_arguments) != len(right_arguments):
        return None
    if substitution is None:
        substitution = {}

    for left, right in zip(left_arguments, right_arguments):
        left = apply_substitution(left, substitution)
        right = apply_substitution(right, substitution)
        substitution = unify(left, right, substitution)
        if substitution is None:
            return None
    return substitution


def canonical_clause(literals):
    return frozenset(literals)


def standardize_apart(clause, suffix):
    standardized = []
    for predicate, arguments, negative in clause:
        changed_arguments = []
        for argument in arguments:
            if is_variable(argument):
                changed_arguments.append(f"{argument}_{suffix}")
            else:
                changed_arguments.append(argument)
        standardized.append((predicate, tuple(changed_arguments), negative))
    return frozenset(standardized)


def complementary(left, right):
    return (
        left[0] == right[0]
        and left[1] == right[1]
        and left[2] != right[2]
    )


def resolvents(clause_one, clause_two):
    results = set()

    for left in clause_one:
        for right in clause_two:
            if left[0] != right[0] or left[2] == right[2]:
                continue

            substitution = unify_arguments(left[1], right[1])
            if substitution is None:
                continue

            resolved = (set(clause_one) | set(clause_two)) - {left, right}
            resolved = apply_clause_substitution(canonical_clause(resolved), substitution)
            results.add(resolved)

    return results


def resolution(initial_clauses, limit=1000):
    clauses = set()
    for index, clause in enumerate(initial_clauses):
        clauses.add(standardize_apart(clause, index))

    processed_pairs = set()
    rounds = 0

    while rounds < limit:
        previous_size = len(clauses)
        clauses_list = sorted(clauses, key=str)
        for index, clause_one in enumerate(clauses_list):
            for clause_two in clauses_list[index + 1:]:
                pair = tuple(sorted((str(clause_one), str(clause_two))))
                if pair in processed_pairs:
                    continue
                processed_pairs.add(pair)

                for resolvent in resolvents(clause_one, clause_two):
                    if not resolvent:
                        return False, clauses
                    if resolvent not in clauses:
                        clauses.add(resolvent)

        rounds += 1
        if len(clauses) == previous_size:
            break

    return True, clauses


def parse_example(text):
    normalized = text.replace("and ", ",").replace(" AND ", ",")
    clauses = re.split(r"\s*,\s*", normalized)
    return [parse_clause(clause) for clause in clauses if clause.strip()]


example = (
    "~P(x)|Q(x), ~Q(y)|R(y), P(a), ~R(b)"
)
print("Example clauses:", example)

try:
    initial_clauses = parse_example(example)
    satisfiable, final_clauses = resolution(initial_clauses)
    print("Result:", "Satisfiable" if satisfiable else "Unsatisfiable")
except ValueError as error:
    print("Parse error:", error)


if __name__ == "__main__":
    try:
        custom = input(
            "\nEnter clauses separated by commas "
            "(use ~ for negation and | for OR, or press Enter to skip): "
        ).strip()
    except EOFError:
        custom = ""
    if custom:
        try:
            custom_clauses = parse_example(custom)
            satisfiable, final_clauses = resolution(custom_clauses)
            print("Result:", "Satisfiable" if satisfiable else "Unsatisfiable")
        except ValueError as error:
            print("Parse error:", error)
