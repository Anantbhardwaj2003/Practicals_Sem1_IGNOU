def solve_n_queens_backtracking(n):
    solutions = []
    columns = set()
    positive_diagonals = set()
    negative_diagonals = set()
    board = [-1] * n

    def backtrack(row):
        if row == n:
            solutions.append(board.copy())
            return

        for column in range(n):
            positive_diagonal = row - column
            negative_diagonal = row + column

            if (
                column in columns
                or positive_diagonal in positive_diagonals
                or negative_diagonal in negative_diagonals
            ):
                continue

            columns.add(column)
            positive_diagonals.add(positive_diagonal)
            negative_diagonals.add(negative_diagonal)
            board[row] = column

            backtrack(row + 1)

            board[row] = -1
            columns.remove(column)
            positive_diagonals.remove(positive_diagonal)
            negative_diagonals.remove(negative_diagonal)

    backtrack(0)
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
        solutions = solve_n_queens_backtracking(n)
        print(f"Number of solutions: {len(solutions)}")

        if solutions:
            print("One solution:")
            print_board(solutions[0])
