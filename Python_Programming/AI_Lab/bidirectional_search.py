from collections import deque


def bidirectional_search(graph, start, goal):
    if start == goal:
        return [start]

    if start not in graph or goal not in graph:
        return None

    forward_queue = deque([start])
    backward_queue = deque([goal])
    forward_parent = {start: None}
    backward_parent = {goal: None}

    while forward_queue and backward_queue:
        meeting_node = search_level(
            graph,
            forward_queue,
            forward_parent,
            backward_parent,
        )
        if meeting_node is not None:
            return reconstruct_bidirectional_path(
                meeting_node,
                forward_parent,
                backward_parent,
            )

        meeting_node = search_level(
            graph,
            backward_queue,
            backward_parent,
            forward_parent,
        )
        if meeting_node is not None:
            return reconstruct_bidirectional_path(
                meeting_node,
                forward_parent,
                backward_parent,
            )

    return None


def search_level(graph, queue, own_parent, other_parent):
    for _ in range(len(queue)):
        node = queue.popleft()

        for neighbor in graph.get(node, []):
            if neighbor in own_parent:
                continue

            own_parent[neighbor] = node
            queue.append(neighbor)

            if neighbor in other_parent:
                return neighbor

    return None


def reconstruct_bidirectional_path(meeting_node, forward_parent, backward_parent):
    forward_path = []
    node = meeting_node
    while node is not None:
        forward_path.append(node)
        node = forward_parent[node]
    forward_path.reverse()

    node = backward_parent[meeting_node]
    while node is not None:
        forward_path.append(node)
        node = backward_parent[node]

    return forward_path


road_network = {
    "Central": ["North", "East", "West"],
    "North": ["Central", "Market", "Airport"],
    "East": ["Central", "Station", "Hospital"],
    "West": ["Central", "University"],
    "Market": ["North", "University"],
    "Airport": ["North"],
    "Station": ["East", "Hospital"],
    "Hospital": ["East", "Station", "Beach"],
    "University": ["West", "Market", "Beach"],
    "Beach": ["University", "Hospital"],
}

start = "Central"
goal = "Beach"
shortest_path = bidirectional_search(road_network, start, goal)

print("Road network:", road_network)
print(f"Shortest path from {start} to {goal}:")
print(shortest_path if shortest_path else "No path found.")
