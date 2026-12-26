import heapq


def manhattan_distance(state, goal_positions):
    distance = 0
    for index, tile in enumerate(state):
        if tile == 0:
            continue
        goal_row, goal_column = goal_positions[tile]
        row, column = divmod(index, 3)
        distance += abs(row - goal_row) + abs(column - goal_column)
    return distance


def reconstruct_path(came_from, state):
    path = [state]
    moves = []
    while state in came_from:
        state, move = came_from[state]
        path.append(state)
        moves.append(move)
    path.reverse()
    moves.reverse()
    return path, moves


def solve_eight_puzzle(start, goal):
    if start == goal:
        return [start], []

    goal_positions = {
        tile: divmod(index, 3)
        for index, tile in enumerate(goal)
        if tile != 0
    }

    frontier = [(manhattan_distance(start, goal_positions), 0, 0, start)]
    came_from = {}
    cost_so_far = {start: 0}
    sequence = 0

    while frontier:
        _, current_cost, _, state = heapq.heappop(frontier)

        if current_cost != cost_so_far.get(state):
            continue
        if state == goal:
            return reconstruct_path(came_from, state)

        empty_index = state.index(0)
        empty_row, empty_column = divmod(empty_index, 3)

        for row_offset, column_offset, move in (
            (-1, 0, "UP"),
            (1, 0, "DOWN"),
            (0, -1, "LEFT"),
            (0, 1, "RIGHT"),
        ):
            next_row = empty_row + row_offset
            next_column = empty_column + column_offset
            if not (0 <= next_row < 3 and 0 <= next_column < 3):
                continue

            next_empty_index = next_row * 3 + next_column
            next_state_list = list(state)
            next_state_list[empty_index], next_state_list[next_empty_index] = (
                next_state_list[next_empty_index],
                next_state_list[empty_index],
            )
            next_state = tuple(next_state_list)

            new_cost = current_cost + 1
            if new_cost >= cost_so_far.get(next_state, float("inf")):
                continue

            cost_so_far[next_state] = new_cost
            came_from[next_state] = (state, move)
            sequence += 1
            priority = new_cost + manhattan_distance(next_state, goal_positions)
            heapq.heappush(frontier, (priority, new_cost, sequence, next_state))

    return None, None


def print_state(state):
    for row in range(3):
        print(state[row * 3:(row + 1) * 3])
    print()


start = (1, 2, 3, 4, 0, 6, 7, 5, 8)
goal = (1, 2, 3, 4, 5, 6, 7, 8, 0)

path, moves = solve_eight_puzzle(start, goal)
print("Start:")
print_state(start)

if path is None:
    print("No solution found.")
else:
    print("Moves:", " ".join(moves))
    print("Number of moves:", len(moves))
    print("Solution states:")
    for state in path:
        print_state(state)
