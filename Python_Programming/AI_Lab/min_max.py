import math


def minimax(position, depth, maximizing, scores):
    if depth == 0 or position >= len(scores):
        return scores[position] if position < len(scores) else 0

    left = position * 2 + 1
    right = position * 2 + 2

    if maximizing:
        best = -math.inf
        for child in (left, right):
            if child < len(scores):
                best = max(best, minimax(child, depth - 1, False, scores))
        return best

    best = math.inf
    for child in (left, right):
        if child < len(scores):
            best = min(best, minimax(child, depth - 1, True, scores))
    return best


# Leaf values arranged as a 3-level binary game tree.
leaf_values = [3, 5, 2, 9, 12, 5, 23]
if len(leaf_values) % 2 == 1:
    leaf_values += [leaf_values[-1]]

print("Leaf values:", leaf_values)
print("Minimax result:", int(minimax(0, 2, True, leaf_values)))

# Small terminal-state helper for Tic-Tac-Toe-style demonstrations.
def best_move_terminal_scores(scores):
    return max(range(len(scores)), key=scores.__getitem__)


print("Index of best terminal score:", best_move_terminal_scores([3, 5, 2, 9]))
