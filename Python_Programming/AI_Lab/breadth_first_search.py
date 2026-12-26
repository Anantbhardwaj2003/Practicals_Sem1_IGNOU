from collections import deque


def breadth_first_search(graph, start, goal):
    queue = deque([[start]])
    visited = {start}

    while queue:
        path = queue.popleft()
        node = path[-1]

        if node == goal:
            return path

        for neighbor in graph.get(node, []):
            if neighbor not in visited:
                visited.add(neighbor)
                queue.append(path + [neighbor])

    return None


graph = {
    "A": ["B", "C"],
    "B": ["A", "D", "E"],
    "C": ["A", "F"],
    "D": ["B"],
    "E": ["B", "F"],
    "F": ["C", "E"],
}

start = "A"
goal = "F"
path = breadth_first_search(graph, start, goal)
print("Graph:", graph)
print(f"BFS path from {start} to {goal}:")
print(path if path else "No path found.")
