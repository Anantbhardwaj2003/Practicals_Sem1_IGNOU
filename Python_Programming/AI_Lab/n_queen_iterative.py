def solve_n_queens_iterative(n):
    solutions = []

    # Each state is (row, columns_for_previous_rows).
    states = [(0, [])]

    while states:
        row, columns = states.pop()

        if row == n:
            solutions.append(columns.copy())
            continue

        for column in range(n - 1, -1, -1):
            if column in columns:
                continue

            valid = True
            for previous_row, previous_column in enumerate(columns):
                if abs(previous_row - row) == abs(previous_column - column):
                    valid = False
                    break

            if valid:
                states.append((row + 1, columns + [column]))

    return solutions


def print_board(columns):
    n = len(columns)
    for row in range(n):
        print(" ".join("Q" if column == columns[row] else "." for column in range(n)))
    print()


if __name__ == "__main__":
    n = int(input("Enter the board size (N): "))

    if n < 1:
        print("N must be at least 1.")
    else:
        solutions = solve_n_queens_iterative(n)
        print(f"Number of solutions: {len(solutions)}")

        if solutions:
            print("One solution:")
            print_board(solutions[0])
