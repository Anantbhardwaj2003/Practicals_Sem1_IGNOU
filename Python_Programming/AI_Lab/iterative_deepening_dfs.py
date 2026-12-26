def depth_limited_search(graph, node, goal, limit, path, visited):
    if node == goal:
        return path

    if limit <= 0:
        return None

    visited.add(node)
    for neighbor in graph.get(node, []):
        if neighbor not in visited:
            result = depth_limited_search(
                graph,
                neighbor,
                goal,
                limit - 1,
                path + [neighbor],
                visited.copy(),
            )
            if result is not None:
                return result

    return None


def iterative_deepening_dfs(graph, start, goal, maximum_depth):
    for depth_limit in range(maximum_depth + 1):
        result = depth_limited_search(
            graph,
            start,
            goal,
            depth_limit,
            [start],
            set(),
        )
        print(f"Depth limit {depth_limit}: {'found' if result else 'not found'}")
        if result is not None:
            return result

    return None


graph = {
    "A": ["B", "C"],
    "B": ["D", "E"],
    "C": ["F", "G"],
    "D": [],
    "E": ["H"],
    "F": [],
    "G": [],
    "H": [],
}

start = "A"
goal = "H"
path = iterative_deepening_dfs(graph, start, goal, maximum_depth=10)

print(f"\nIDDFS path from {start} to {goal}:")
print(path if path else "No path found.")
