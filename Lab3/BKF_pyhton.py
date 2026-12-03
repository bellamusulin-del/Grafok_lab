import time

NUMBER_OF_NODES = 10     # ezt kell atirni, ha mas meretu grafot akarsz (max. 20)
MAX_NODES = 21           # a csucsokat 1-tol szamozzuk
MAX_PATHS = 20000
MEASUREMENT_REPEATS = 1000   # Pythonban sokkal lassabb, ezert kevesebb ismetles (C-ben 100000)

# az elek tablazata: (elso csucs, masodik csucs, suly)
edge_table = [
    (1, 2, 10), (1, 5, 20), (2, 3, 15), (3, 7, 5),
    (4, 7, 20), (5, 6, 10), (6, 7, 25), (2, 5, 12),
    (3, 8, 8), (7, 8, 14), (8, 9, 6), (9, 10, 9),
    (4, 10, 11), (6, 9, 18),
]

# a megtalalt utvonalak (minden utvonal egy lista)
found_paths = []


def new_graph():
    return [[0] * MAX_NODES for _ in range(MAX_NODES)]


undirected_graph = new_graph()
directed_graph = new_graph()
weighted_undirected_graph = new_graph()
weighted_directed_graph = new_graph()


def add_undirected_edge(graph, first_node, second_node, weight):
    graph[first_node][second_node] = weight
    graph[second_node][first_node] = weight


def add_directed_edge(graph, from_node, to_node, weight):
    graph[from_node][to_node] = weight


# Az el-tablazatbol felepiti mind a negy grafot
def build_graphs():
    for a, b, w in edge_table:
        add_undirected_edge(undirected_graph, a, b, 1)
        add_directed_edge(directed_graph, a, b, 1)
        add_undirected_edge(weighted_undirected_graph, a, b, w)
        add_directed_edge(weighted_directed_graph, a, b, w)


# a) es b) pont - szelessegi bejaras; visszaadja a latogatasi sorrendet
def bfs_traversal(number_of_nodes, graph, start_node):
    visited = [False] * MAX_NODES
    queue = [start_node]
    visited[start_node] = True
    queue_front = 0
    visit_order = []

    while queue_front < len(queue):
        current_node = queue[queue_front]
        queue_front += 1
        visit_order.append(current_node)

        for neighbour in range(1, number_of_nodes + 1):
            if graph[current_node][neighbour] != 0 and not visited[neighbour]:
                queue.append(neighbour)
                visited[neighbour] = True

    return visit_order


# c) pont - ket csucs kozotti osszes utvonal BFS-sel
def find_all_paths_bfs(number_of_nodes, graph, start_node, target_node):
    global found_paths
    found_paths = []
    queue = [[start_node]]      # a sor eleme egy reszleges utvonal
    queue_front = 0

    while queue_front < len(queue):
        current_path = queue[queue_front]
        queue_front += 1
        last_node = current_path[-1]

        if last_node == target_node:
            found_paths.append(current_path)
            continue

        for neighbour in range(1, number_of_nodes + 1):
            has_edge = graph[last_node][neighbour] != 0
            if has_edge and neighbour not in current_path and len(queue) < MAX_PATHS:
                queue.append(current_path + [neighbour])


# d) pont - egy utvonal koltsege
def calculate_path_cost(graph, path):
    total_cost = 0
    for position in range(len(path) - 1):
        total_cost += graph[path[position]][path[position + 1]]
    return total_cost


# d) pont - legolcsobb es legdragabb utvonal kivalasztasa (indexek)
def find_cheapest_and_most_expensive(graph):
    if len(found_paths) == 0:
        return -1, -1

    cheapest_index = 0
    most_expensive_index = 0
    cheapest_cost = calculate_path_cost(graph, found_paths[0])
    most_expensive_cost = cheapest_cost

    for path_index in range(1, len(found_paths)):
        cost = calculate_path_cost(graph, found_paths[path_index])
        if cost < cheapest_cost:
            cheapest_cost = cost
            cheapest_index = path_index
        if cost > most_expensive_cost:
            most_expensive_cost = cost
            most_expensive_index = path_index

    return cheapest_index, most_expensive_index


def print_path_with_cost(graph, path):
    text = " -> ".join(str(node) for node in path)
    print("  " + text + " = " + str(calculate_path_cost(graph, path)))


# f) pont - a graf elei a konzolon
def visualize_graph(number_of_nodes, graph, is_directed):
    print("Elek:")
    for a in range(1, number_of_nodes + 1):
        for b in range(1, number_of_nodes + 1):
            if graph[a][b] == 0:
                continue
            if is_directed:
                print("  " + str(a) + " --" + str(graph[a][b]) + "--> " + str(b))
            elif a < b:
                print("  " + str(a) + " --" + str(graph[a][b]) + "-- " + str(b))


# f) pont - egy utvonal elenkenti koltsegekkel
def visualize_path(graph, path, is_directed):
    text = "  "
    for position in range(len(path)):
        text += str(path[position])
        if position < len(path) - 1:
            weight = graph[path[position]][path[position + 1]]
            if is_directed:
                text += " --" + str(weight) + "--> "
            else:
                text += " --" + str(weight) + "-- "
    text += "  (osszesen: " + str(calculate_path_cost(graph, path)) + ")"
    print(text)


# c), d), e) pont - egy teljes utvonal-keresesi szakasz kiirasa
def run_path_section(title, number_of_nodes, graph, is_directed, start_node, target_node):
    print("\n" + title)
    visualize_graph(number_of_nodes, graph, is_directed)

    find_all_paths_bfs(number_of_nodes, graph, start_node, target_node)

    print("\nOsszes utvonal (" + str(start_node) + " -> " + str(target_node) + "):")
    if len(found_paths) == 0:
        print("  Nincs utvonal!")
        return
    for path in found_paths:
        print_path_with_cost(graph, path)

    cheapest_index, most_expensive_index = find_cheapest_and_most_expensive(graph)

    print("\nLegolcsobb utvonal:")
    visualize_path(graph, found_paths[cheapest_index], is_directed)
    print("Legdragabb utvonal:")
    visualize_path(graph, found_paths[most_expensive_index], is_directed)


# meres: tobb futas atlaga, kiiras nelkul (az eredmeny mikroszekundum)
def measure_traversal(number_of_nodes, graph, start_node):
    start_time = time.perf_counter()
    for _ in range(MEASUREMENT_REPEATS):
        bfs_traversal(number_of_nodes, graph, start_node)
    end_time = time.perf_counter()
    return (end_time - start_time) * 1000000.0 / MEASUREMENT_REPEATS


def measure_path_search(number_of_nodes, graph, start_node, target_node):
    start_time = time.perf_counter()
    for _ in range(MEASUREMENT_REPEATS):
        find_all_paths_bfs(number_of_nodes, graph, start_node, target_node)
    end_time = time.perf_counter()
    return (end_time - start_time) * 1000000.0 / MEASUREMENT_REPEATS


def main():
    number_of_nodes = NUMBER_OF_NODES

    start_node = int(input("Kezdo csucs (1-" + str(number_of_nodes) + "): "))
    target_node = int(input("Cel csucs (1-" + str(number_of_nodes) + "): "))

    if start_node < 1 or start_node > number_of_nodes or target_node < 1 or target_node > number_of_nodes:
        print("Hibas adatok!")
        return

    build_graphs()

    print("\na) BFS bejaras (iranyitatlan): ", end="")
    order = bfs_traversal(number_of_nodes, undirected_graph, start_node)
    print(" ".join(str(n) for n in order) + " ")

    print("\nb) BFS bejaras (iranyitott): ", end="")
    order = bfs_traversal(number_of_nodes, directed_graph, start_node)
    print(" ".join(str(n) for n in order) + " ")

    run_path_section("c) + e) Iranyitott, sulyozott graf", number_of_nodes,
                     weighted_directed_graph, True, start_node, target_node)

    run_path_section("d) Iranyitatlan, sulyozott graf", number_of_nodes,
                     weighted_undirected_graph, False, start_node, target_node)

    # bemelegites
    measure_traversal(number_of_nodes, undirected_graph, start_node)
    measure_traversal(number_of_nodes, directed_graph, start_node)
    measure_path_search(number_of_nodes, weighted_undirected_graph, start_node, target_node)
    measure_path_search(number_of_nodes, weighted_directed_graph, start_node, target_node)

    # valodi meresek
    t1 = measure_traversal(number_of_nodes, undirected_graph, start_node)
    t2 = measure_traversal(number_of_nodes, directed_graph, start_node)
    t3 = measure_path_search(number_of_nodes, weighted_undirected_graph, start_node, target_node)
    t4 = measure_path_search(number_of_nodes, weighted_directed_graph, start_node, target_node)

    print("\nMERESEK (" + str(MEASUREMENT_REPEATS) + " futas atlaga)")
    print("BFS bejaras, iranyitatlan:       %.4f us" % t1)
    print("BFS bejaras, iranyitott:         %.4f us" % t2)
    print("Osszes utvonal, iranyitatlan:    %.4f us" % t3)
    print("Osszes utvonal, iranyitott:      %.4f us" % t4)


main()