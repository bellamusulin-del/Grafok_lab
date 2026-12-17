
import time
from collections import deque


N = 10000
RUNS = 100
MAX = 64


class Node:
    def __init__(self, value):
        self.value = value
        self.left = None
        self.right = None


graph = [[0 for _ in range(MAX)] for _ in range(MAX)]
graph_size = 0
directed = False


# A) Binary tree

def create_tree(n):
    nodes = [Node(i + 1) for i in range(n)]

    for i in range(n):
        left = 2 * i + 1
        right = 2 * i + 2

        if left < n:
            nodes[i].left = nodes[left]

        if right < n:
            nodes[i].right = nodes[right]

    return nodes[0]


def inorder(node):
    if node is None:
        return 0

    total = inorder(node.left)
    total += node.value
    total += inorder(node.right)

    return total


def preorder(node):
    if node is None:
        return 0

    total = node.value
    total += preorder(node.left)
    total += preorder(node.right)

    return total


def postorder(node):
    if node is None:
        return 0

    total = postorder(node.left)
    total += postorder(node.right)
    total += node.value

    return total


def measure_traversal(name, traversal, root):
    checksum = 0

    # Warm-up
    for _ in range(10):
        checksum += traversal(root)

    start = time.perf_counter()

    for _ in range(RUNS):
        checksum += traversal(root)

    end = time.perf_counter()

    average = (end - start) * 1000 / RUNS

    print(f"{name}: {average:.4f} ms")
    print("Checksum:", checksum)


# B) Cycle detection

def clear_graph(size, is_directed):
    global graph_size, directed, graph

    graph_size = size
    directed = is_directed
    graph = [[0 for _ in range(MAX)] for _ in range(MAX)]


def add_edge(u, v):
    graph[u][v] = 1

    if not directed:
        graph[v][u] = 1


def create_undirected_graph():
    clear_graph(4, False)

    add_edge(0, 1)
    add_edge(1, 2)
    add_edge(2, 0)
    add_edge(2, 3)


def create_directed_graph():
    clear_graph(4, True)

    add_edge(0, 1)
    add_edge(1, 2)
    add_edge(2, 0)
    add_edge(2, 3)


def undirected_dfs(node, parent, visited):
    visited[node] = True

    for i in range(graph_size):
        if graph[node][i] == 1:
            if not visited[i]:
                if undirected_dfs(i, node, visited):
                    return True
            elif i != parent:
                return True

    return False


def has_undirected_cycle():
    visited = [False] * graph_size

    for i in range(graph_size):
        if not visited[i]:
            if undirected_dfs(i, -1, visited):
                return True

    return False


def directed_dfs(node, state):
    state[node] = 1

    for i in range(graph_size):
        if graph[node][i] == 1:
            if state[i] == 1:
                return True

            if state[i] == 0:
                if directed_dfs(i, state):
                    return True

    state[node] = 2
    return False


def has_directed_cycle():
    state = [0] * graph_size

    for i in range(graph_size):
        if state[i] == 0:
            if directed_dfs(i, state):
                return True

    return False


# C) Topological sorting

def create_dag():
    clear_graph(6, True)

    add_edge(0, 1)
    add_edge(0, 2)
    add_edge(1, 3)
    add_edge(2, 3)
    add_edge(3, 4)
    add_edge(4, 5)


def topological_sort():
    indegree = [0] * graph_size

    for i in range(graph_size):
        for j in range(graph_size):
            if graph[i][j] == 1:
                indegree[j] += 1

    queue = deque()

    for i in range(graph_size):
        if indegree[i] == 0:
            queue.append(i)

    result = []

    while queue:
        node = queue.popleft()
        result.append(node)

        for i in range(graph_size):
            if graph[node][i] == 1:
                indegree[i] -= 1

                if indegree[i] == 0:
                    queue.append(i)

    if len(result) != graph_size:
        print("The graph contains a cycle.")
        return

    print("Topological order:")
    print(*result)


# D) All paths between two nodes

def create_path_graph():
    clear_graph(5, False)

    add_edge(0, 1)
    add_edge(0, 2)
    add_edge(1, 3)
    add_edge(2, 3)
    add_edge(1, 2)
    add_edge(3, 4)


def find_paths_dfs(node, end, visited, path):
    visited[node] = True
    path.append(node)

    if node == end:
        print(" -> ".join(map(str, path)))
    else:
        for i in range(graph_size):
            if graph[node][i] == 1 and not visited[i]:
                find_paths_dfs(i, end, visited, path)

    path.pop()
    visited[node] = False


def find_all_paths(start, end):
    visited = [False] * graph_size
    path = []

    print(f"Paths from {start} to {end}:")
    find_paths_dfs(start, end, visited, path)


# E) Flood Fill

def flood_fill(grid, row, col, old_color, new_color):
    rows = len(grid)
    cols = len(grid[0])

    if row < 0 or row >= rows or col < 0 or col >= cols:
        return

    if grid[row][col] != old_color:
        return

    grid[row][col] = new_color

    print_grid(grid)

    flood_fill(grid, row - 1, col, old_color, new_color)
    flood_fill(grid, row + 1, col, old_color, new_color)
    flood_fill(grid, row, col - 1, old_color, new_color)
    flood_fill(grid, row, col + 1, old_color, new_color)


def print_grid(grid):
    for row in grid:
        print(" ".join(row))

    print()


# F) Graph display

def display_graph():
    print("Adjacency matrix:")

    for i in range(graph_size):
        print(*graph[i][:graph_size])

    print("\nGraph connections:")

    for i in range(graph_size):
        print(str(i) + ":", end=" ")

        for j in range(graph_size):
            if graph[i][j] == 1:
                print(j, end=" ")

        print()


# MAIN

def main():
    print("===== A) Binary tree DFS =====")

    root = create_tree(N)

    measure_traversal("Inorder", inorder, root)
    measure_traversal("Preorder", preorder, root)
    measure_traversal("Postorder", postorder, root)

    print("\n===== B) Cycle detection =====")

    create_undirected_graph()
    print("Undirected graph has cycle:", has_undirected_cycle())

    create_directed_graph()
    print("Directed graph has cycle:", has_directed_cycle())

    print("\n===== C) Topological sorting =====")

    create_dag()
    topological_sort()

    print("\n===== D) All paths between two nodes =====")

    create_path_graph()
    find_all_paths(0, 4)

    print("\n===== E) Flood Fill =====")

    grid = [
        ['R', 'R', 'G', 'G', 'B'],
        ['R', 'R', 'G', 'B', 'B'],
        ['G', 'G', 'G', 'B', 'B'],
        ['Y', 'Y', 'G', 'G', 'B'],
        ['Y', 'Y', 'Y', 'G', 'G']
    ]

    print("Original grid:")
    print_grid(grid)

    print("Flood Fill:")
    flood_fill(grid, 0, 0, 'R', 'P')

    print("\n===== F) Graph display =====")

    create_path_graph()
    display_graph()


if __name__ == "__main__":
    main()

