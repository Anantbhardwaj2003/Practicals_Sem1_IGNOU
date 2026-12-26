def depth_first_search(graph, start, goal):
    stack = [(start, [start])]
    visited = set()

    while stack:
        node, path = stack.pop()

        if node in visited:
            continue
        visited.add(node)

        if node == goal:
            return path

        for neighbor in reversed(graph.get(node, [])):
            if neighbor not in visited:
                stack.append((neighbor, path + [neighbor]))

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
path = depth_first_search(graph, start, goal)

print("Graph:", graph)
print(f"DFS path from {start} to {goal}:")
print(path if path else "No path found.")
