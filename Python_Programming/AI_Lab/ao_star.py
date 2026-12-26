import math


class AOStar:
    def __init__(self, graph, costs, start, solved_nodes):
        self.graph = graph
        self.costs = costs
        self.start = start
        self.solved_nodes = set(solved_nodes)
        self.values = {}
        self.parents = {}

    def build_parents(self):
        for node, alternatives in self.graph.items():
            for alternative in alternatives:
                for child in alternative:
                    self.parents.setdefault(child, set()).add(node)

    def is_solved(self, node):
        if node in self.solved_nodes:
            return True

        alternatives = self.graph.get(node)
        if alternatives is None:
            return False

        for alternative in alternatives:
            if alternative and all(
                child in self.solved_nodes for child in alternative
            ):
                return True

        return False

    def evaluate(self, node):
        if node in self.solved_nodes and node not in self.graph:
            self.values[node] = self.costs.get(node, 0)
            return self.values[node]

        alternatives = self.graph.get(node)
        if alternatives is None:
            self.values[node] = math.inf
            return math.inf

        alternative_costs = []
        for alternative in alternatives:
            cost = sum(self.evaluate(child) for child in alternative)
            cost += self.costs.get(node, 0)
            alternative_costs.append(cost)

        self.values[node] = min(alternative_costs)
        return self.values[node]

    def solve(self):
        self.build_parents()

        # Iterative updates mark terminal/AND-subgoal nodes as solved and
        # propagate solvability through the AND-OR graph.
        changed = True
        while changed:
            changed = False
            for node in list(self.graph):
                if node not in self.solved_nodes:
                    alternatives = self.graph[node]
                    for alternative in alternatives:
                        if alternative and all(
                            child in self.solved_nodes for child in alternative
                        ):
                            self.solved_nodes.add(node)
                            changed = True
                            break

        self.evaluate(self.start)

        if self.start not in self.solved_nodes:
            return None
        return self.construct_solution(self.start)

    def construct_solution(self, node):
        if node in self.solved_nodes and node not in self.graph:
            return [node]

        alternatives = self.graph.get(node, [])
        for alternative in alternatives:
            if alternative and all(child in self.solved_nodes for child in alternative):
                solution = [node]
                for child in alternative:
                    solution += self.construct_solution(child)
                return solution

        return [node]


# An AND-OR graph:
# A can use OR alternatives [B, C] or [D, E].
# B and C are terminal nodes.
# D has an AND alternative [F, G].
# F and G are terminal nodes.
graph = {
    "A": [["B", "C"], ["D", "E"]],
    "D": [["F", "G"]],
}
costs = {
    "A": 1,
    "D": 1,
    "B": 2,
    "C": 3,
    "E": 4,
    "F": 2,
    "G": 2,
}
solved_nodes = ["B", "C", "E", "F", "G"]

ao_star = AOStar(graph, costs, "A", solved_nodes)
solution = ao_star.solve()

print("AO* solution:", solution)
print("Estimated value:", ao_star.values.get("A"))
