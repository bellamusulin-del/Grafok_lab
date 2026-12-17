
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <numeric>

using namespace std;

struct Edge {
    int u, v, weight;
};

struct Result {
    long long totalWeight;
    int edgeCount;
};

struct DSU {
    vector<int> parent;
    vector<int> size;

    DSU(int n) {
        parent.resize(n);
        size.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) {
            return false;
        }

        if (size[a] < size[b]) {
            swap(a, b);
        }

        parent[b] = a;
        size[a] += size[b];

        return true;
    }
};

// Graph generation

void generateGraph(int n, int targetEdges,
    vector<Edge>& edges,
    vector<vector<pair<int, int>>>& graph,
    mt19937& rng) {

    edges.clear();
    graph.assign(n, vector<pair<int, int>>());

    vector<vector<bool>> used(n, vector<bool>(n, false));

    uniform_int_distribution<int> weightDist(1, 1000);

    auto addEdge = [&](int u, int v) {
        if (u == v || used[u][v]) {
            return;
        }

        int weight = weightDist(rng);

        used[u][v] = true;
        used[v][u] = true;

        edges.push_back({ u, v, weight });

        graph[u].push_back({ v, weight });
        graph[v].push_back({ u, weight });
        };

    // Create a connected graph

    for (int i = 1; i < n; i++) {
        uniform_int_distribution<int> parentDist(0, i - 1);
        int parent = parentDist(rng);

        addEdge(i, parent);
    }

    // Add extra edges

    uniform_int_distribution<int> vertexDist(0, n - 1);

    while ((int)edges.size() < targetEdges) {
        int u = vertexDist(rng);
        int v = vertexDist(rng);

        addEdge(u, v);
    }
}

// Prim algorithm

Result prim(int n, const vector<vector<pair<int, int>>>& graph) {
    vector<bool> visited(n, false);

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    pq.push({ 0, 0 });

    long long totalWeight = 0;
    int edgeCount = 0;

    while (!pq.empty()) {
        int weight = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (visited[node]) {
            continue;
        }

        visited[node] = true;
        totalWeight += weight;

        if (node != 0) {
            edgeCount++;
        }

        for (auto edge : graph[node]) {
            int next = edge.first;
            int nextWeight = edge.second;

            if (!visited[next]) {
                pq.push({ nextWeight, next });
            }
        }
    }

    return { totalWeight, edgeCount };
}

// Kruskal algorithm

Result kruskal(int n, vector<Edge> edges) {
    sort(edges.begin(), edges.end(),
        [](const Edge& a, const Edge& b) {
            return a.weight < b.weight;
        });

    DSU dsu(n);

    long long totalWeight = 0;
    int edgeCount = 0;

    for (const Edge& edge : edges) {
        if (dsu.unite(edge.u, edge.v)) {
            totalWeight += edge.weight;
            edgeCount++;

            if (edgeCount == n - 1) {
                break;
            }
        }
    }

    return { totalWeight, edgeCount };
}

// Time measurement

template <typename Function>
double measureTime(Function function, int repetitions) {
    double totalTime = 0;

    for (int i = 0; i < repetitions; i++) {
        auto start = chrono::high_resolution_clock::now();

        function();

        auto end = chrono::high_resolution_clock::now();

        double elapsed =
            chrono::duration<double, milli>(end - start).count();

        totalTime += elapsed;
    }

    return totalTime / repetitions;
}

int main() {
    const int REPETITIONS = 10;

    vector<int> sizes = { 100, 300, 600, 1000 };
    vector<int> densities = { 2, 5, 10 };

    mt19937 rng(42);

    cout << fixed << setprecision(4);

    cout << "PRIM VS KRUSKAL - PERFORMANCE COMPARISON\n\n";

    cout << left
        << setw(10) << "Vertices"
        << setw(12) << "Edges"
        << setw(16) << "Prim (ms)"
        << setw(16) << "Kruskal (ms)"
        << setw(16) << "MST Weight"
        << endl;

    cout << string(70, '-') << endl;

    for (int n : sizes) {
        for (int density : densities) {

            int maxEdges = n * (n - 1) / 2;
            int targetEdges = min(density * n, maxEdges);

            vector<Edge> edges;
            vector<vector<pair<int, int>>> graph;

            generateGraph(n, targetEdges, edges, graph, rng);

            Result primResult;
            Result kruskalResult;

            double primTime = measureTime([&]() {
                primResult = prim(n, graph);
                }, REPETITIONS);

            double kruskalTime = measureTime([&]() {
                kruskalResult = kruskal(n, edges);
                }, REPETITIONS);

            cout << left
                << setw(10) << n
                << setw(12) << edges.size()
                << setw(16) << primTime
                << setw(16) << kruskalTime
                << setw(16) << primResult.totalWeight
                << endl;

            if (primResult.totalWeight != kruskalResult.totalWeight ||
                primResult.edgeCount != n - 1 ||
                kruskalResult.edgeCount != n - 1) {

                cout << "ERROR: The results are different!" << endl;
            }
        }
    }

    cout << "\nMeasurements completed." << endl;

    return 0;
}
