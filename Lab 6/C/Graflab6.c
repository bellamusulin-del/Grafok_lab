
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define REPETITIONS 10

typedef struct {
    int u;
    int v;
    int weight;
} Edge;

typedef struct {
    int totalWeight;
    int edgeCount;
} Result;

typedef struct {
    Edge* edges;
    int edgeCount;
    int vertices;
} Graph;

int compareEdges(const void* a, const void* b) {
    Edge* e1 = (Edge*)a;
    Edge* e2 = (Edge*)b;

    return e1->weight - e2->weight;
}

int findParent(int parent[], int vertex) {
    while (parent[vertex] != vertex) {
        parent[vertex] = parent[parent[vertex]];
        vertex = parent[vertex];
    }

    return vertex;
}

void unionSets(int parent[], int rank[], int a, int b) {
    int rootA = findParent(parent, a);
    int rootB = findParent(parent, b);

    if (rootA == rootB) {
        return;
    }

    if (rank[rootA] < rank[rootB]) {
        parent[rootA] = rootB;
    }
    else if (rank[rootA] > rank[rootB]) {
        parent[rootB] = rootA;
    }
    else {
        parent[rootB] = rootA;
        rank[rootA]++;
    }
}

Graph generateGraph(int n, int targetEdges) {
    Graph graph;

    graph.vertices = n;
    graph.edgeCount = 0;
    graph.edges = (Edge*)malloc(targetEdges * sizeof(Edge));

    int* used = (int*)calloc(n * n, sizeof(int));

    // Generate a connected graph using a random tree
    for (int i = 1; i < n; i++) {
        int parent = rand() % i;

        graph.edges[graph.edgeCount].u = i;
        graph.edges[graph.edgeCount].v = parent;
        graph.edges[graph.edgeCount].weight = 1 + rand() % 100;

        graph.edgeCount++;

        used[i * n + parent] = 1;
        used[parent * n + i] = 1;
    }

    // Add random edges
    while (graph.edgeCount < targetEdges) {
        int u = rand() % n;
        int v = rand() % n;

        if (u != v && !used[u * n + v]) {
            graph.edges[graph.edgeCount].u = u;
            graph.edges[graph.edgeCount].v = v;
            graph.edges[graph.edgeCount].weight = 1 + rand() % 100;

            graph.edgeCount++;

            used[u * n + v] = 1;
            used[v * n + u] = 1;
        }
    }

    free(used);

    return graph;
}

Result prim(Graph graph) {
    int n = graph.vertices;

    int* visited = (int*)calloc(n, sizeof(int));
    int* best = (int*)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        best[i] = 1000000000;
    }

    best[0] = 0;

    Result result = { 0, 0 };

    for (int i = 0; i < n; i++) {
        int current = -1;

        for (int j = 0; j < n; j++) {
            if (!visited[j] &&
                (current == -1 || best[j] < best[current])) {
                current = j;
            }
        }

        if (current == -1 || best[current] == 1000000000) {
            break;
        }

        visited[current] = 1;
        result.totalWeight += best[current];

        if (i > 0) {
            result.edgeCount++;
        }

        for (int j = 0; j < graph.edgeCount; j++) {
            int neighbor = -1;

            if (graph.edges[j].u == current) {
                neighbor = graph.edges[j].v;
            }
            else if (graph.edges[j].v == current) {
                neighbor = graph.edges[j].u;
            }

            if (neighbor != -1 &&
                !visited[neighbor] &&
                graph.edges[j].weight < best[neighbor]) {
                best[neighbor] = graph.edges[j].weight;
            }
        }
    }

    free(visited);
    free(best);

    return result;
}

Result kruskal(Graph graph) {
    int n = graph.vertices;

    qsort(graph.edges, graph.edgeCount, sizeof(Edge), compareEdges);

    int* parent = (int*)malloc(n * sizeof(int));
    int* rank = (int*)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        parent[i] = i;
    }

    Result result = { 0, 0 };

    for (int i = 0; i < graph.edgeCount; i++) {
        int u = graph.edges[i].u;
        int v = graph.edges[i].v;

        if (findParent(parent, u) != findParent(parent, v)) {
            result.totalWeight += graph.edges[i].weight;
            result.edgeCount++;

            unionSets(parent, rank, u, v);

            if (result.edgeCount == n - 1) {
                break;
            }
        }
    }

    free(parent);
    free(rank);

    return result;
}

double measurePrim(Graph graph) {
    clock_t start = clock();

    for (int i = 0; i < REPETITIONS; i++) {
        prim(graph);
    }

    clock_t end = clock();

    return (double)(end - start) / CLOCKS_PER_SEC
        * 1000.0 / REPETITIONS;
}

double measureKruskal(Graph graph) {
    clock_t start = clock();

    for (int i = 0; i < REPETITIONS; i++) {
        Graph copy = graph;
        copy.edges = (Edge*)malloc(graph.edgeCount * sizeof(Edge));

        for (int j = 0; j < graph.edgeCount; j++) {
            copy.edges[j] = graph.edges[j];
        }

        kruskal(copy);

        free(copy.edges);
    }

    clock_t end = clock();

    return (double)(end - start) / CLOCKS_PER_SEC
        * 1000.0 / REPETITIONS;
}

int main() {
    srand((unsigned int)time(NULL));

    int sizes[] = { 100, 300, 600, 1000 };
    int densities[] = { 2, 5, 10 };

    printf("-------------------------------------------------------------\n");
    printf("%-10s %-10s %-15s %-15s %-15s\n",
        "Vertices", "Edges", "Prim (ms)",
        "Kruskal (ms)", "MST Weight");
    printf("-------------------------------------------------------------\n");

    for (int i = 0; i < 4; i++) {
        int n = sizes[i];

        for (int j = 0; j < 3; j++) {
            int targetEdges = densities[j] * n;
            int maxEdges = n * (n - 1) / 2;

            if (targetEdges > maxEdges) {
                targetEdges = maxEdges;
            }

            Graph graph = generateGraph(n, targetEdges);

            Result primResult = prim(graph);
            Result kruskalResult = kruskal(graph);

            double primTime = measurePrim(graph);
            double kruskalTime = measureKruskal(graph);

            printf("%-10d %-10d %-15.4f %-15.4f %-15d\n",
                n,
                graph.edgeCount,
                primTime,
                kruskalTime,
                primResult.totalWeight);

            if (primResult.totalWeight != kruskalResult.totalWeight ||
                primResult.edgeCount != n - 1 ||
                kruskalResult.edgeCount != n - 1) {
                printf("Error: The algorithms produced different results!\n");
            }

            free(graph.edges);
        }
    }

    printf("-------------------------------------------------------------\n");

    return 0;
}
