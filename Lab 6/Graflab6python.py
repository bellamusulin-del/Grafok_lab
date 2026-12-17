
import random
import time

REPETITIONS = 10


def generate_graph(n, target_edges):
    edges = []
    used = set()

    # Connected random tree
    for i in range(1, n):
        parent = random.randint(0, i - 1)
        weight = random.randint(1, 100)

        edges.append((weight, i, parent))
        used.add((min(i, parent), max(i, parent)))

    # Additional random edges
    while len(edges) < target_edges:
        u = random.randint(0, n - 1)
        v = random.randint(0, n - 1)

        if u != v:
            edge = (min(u, v), max(u, v))

            if edge not in used:
                weight = random.randint(1, 100)
                edges.append((weight, u, v))
                used.add(edge)

    return edges


def prim(n, edges):
    visited = [False] * n
    best = [float('inf')] * n

    best[0] = 0

    total_weight = 0
    edge_count = 0

    for _ in range(n):
        current = -1

        for j in range(n):
            if not visited[j]:
                if current == -1 or best[j] < best[current]:
                    current = j

        if current == -1 or best[current] == float('inf'):
            break

        visited[current] = True
        total_weight += best[current]

        if best[current] != 0:
            edge_count += 1

        for weight, u, v in edges:
            if u == current:
                neighbor = v
            elif v == current:
                neighbor = u
            else:
                continue

            if not visited[neighbor] and weight < best[neighbor]:
                best[neighbor] = weight

    return total_weight, edge_count


def find_parent(parent, vertex):
    while parent[vertex] != vertex:
        parent[vertex] = parent[parent[vertex]]
        vertex = parent[vertex]

    return vertex


def union_sets(parent, rank, a, b):
    root_a = find_parent(parent, a)
    root_b = find_parent(parent, b)

    if root_a == root_b:
        return

    if rank[root_a] < rank[root_b]:
        parent[root_a] = root_b
    elif rank[root_a] > rank[root_b]:
        parent[root_b] = root_a
    else:
        parent[root_b] = root_a
        rank[root_a] += 1


def kruskal(n, edges):
    sorted_edges = sorted(edges)

    parent = list(range(n))
    rank = [0] * n

    total_weight = 0
    edge_count = 0

    for weight, u, v in sorted_edges:
        if find_parent(parent, u) != find_parent(parent, v):
            total_weight += weight
            edge_count += 1

            union_sets(parent, rank, u, v)

            if edge_count == n - 1:
                break

    return total_weight, edge_count


def measure_prim(n, edges):
    start = time.perf_counter()

    total = 0

    for _ in range(REPETITIONS):
        result = prim(n, edges)
        total += result[0]

    end = time.perf_counter()

    return (end - start) * 1000 / REPETITIONS


def measure_kruskal(n, edges):
    start = time.perf_counter()

    total = 0

    for _ in range(REPETITIONS):
        result = kruskal(n, edges)
        total += result[0]

    end = time.perf_counter()

    return (end - start) * 1000 / REPETITIONS


def main():
    random.seed()

    sizes = [100, 300, 600, 1000]
    densities = [2, 5, 10]

    print("-" * 85)
    print(
        f"{'Vertices':<12}"
        f"{'Edges':<12}"
        f"{'Prim (ms)':<18}"
        f"{'Kruskal (ms)':<18}"
        f"{'MST Weight':<12}"
    )
    print("-" * 85)

    for n in sizes:
        for density in densities:
            target_edges = density * n
            max_edges = n * (n - 1) // 2

            target_edges = min(target_edges, max_edges)

            edges = generate_graph(n, target_edges)

            prim_result = prim(n, edges)
            kruskal_result = kruskal(n, edges)

            prim_time = measure_prim(n, edges)
            kruskal_time = measure_kruskal(n, edges)

            print(
                f"{n:<12}"
                f"{len(edges):<12}"
                f"{prim_time:<18.6f}"
                f"{kruskal_time:<18.6f}"
                f"{prim_result[0]:<12}"
            )

            if prim_result != kruskal_result:
                print("Error: The algorithms produced different results!")

    print("-" * 85)


if __name__ == "__main__":
    main()
