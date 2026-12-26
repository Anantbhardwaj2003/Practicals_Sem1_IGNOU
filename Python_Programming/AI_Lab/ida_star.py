import math


def heuristic(node, goal):
    # Manhattan distance for a 2D grid.
    return abs(node[0] - goal[0]) + abs(node[1] - goal[1])


def ida_star(start, goal, grid):
    rows = len(grid)
    columns = len(grid[0])
    directions = ((-1, 0), (1, 0), (0, -1), (0, 1))

    def search(node, goal_cost, bound, path):
        estimate = goal_cost + heuristic(node, goal)
        if estimate > bound:
            return estimate, None
        if node == goal:
            return "FOUND", path

        minimum = math.inf
        row, column = node
        for row_delta, column_delta in directions:
            next_row = row + row_delta
            next_column = column + column_delta
            neighbor = (next_row, next_column)

            if not (0 <= next_row < rows and 0 <= next_column < columns):
                continue
            if grid[next_row][next_column] == 1 or neighbor in path:
                continue

            result, found_path = search(
                neighbor, goal_cost + 1, bound, path + [neighbor]
            )
            if result == "FOUND":
                return "FOUND", found_path
            if isinstance(result, (int, float)):
                minimum = min(minimum, result)

        return minimum, None

    bound = heuristic(start, goal)

    while True:
        result, found_path = search(start, 0, bound, [start])
        if result == "FOUND":
            return found_path, bound
        if result == math.inf:
            return None, bound
        bound = result


grid = [
    [0, 0, 0, 0, 0],
    [0, 1, 1, 0, 0],
    [0, 0, 0, 0, 1],
    [0, 1, 0, 0, 0],
    [0, 0, 0, 1, 0],
]
start = (0, 0)
goal = (4, 4)

path, final_bound = ida_star(start, goal, grid)
print("Start:", start)
print("Goal:", goal)
print("Final bound:", final_bound)
print("Path:", path if path else "No path found.")
