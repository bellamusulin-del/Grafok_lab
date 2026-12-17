
package com.mycompany.edge;

import java.util.*;

class GraphEdge {
    int u;
    int v;
    int weight;

    GraphEdge(int u, int v, int weight) {
        this.u = u;
        this.v = v;
        this.weight = weight;
    }
}

class Result {
    int totalWeight;
    int edgeCount;

    Result(int totalWeight, int edgeCount) {
        this.totalWeight = totalWeight;
        this.edgeCount = edgeCount;
    }
}

class Graph {
    int vertices;
    ArrayList<GraphEdge> edges;

    Graph(int vertices) {
        this.vertices = vertices;
        this.edges = new ArrayList<>();
    }
}

public class Edge {

    static final int REPETITIONS = 10;
    static Random random = new Random();

    static Graph generateGraph(int n, int targetEdges) {
        Graph graph = new Graph(n);
        HashSet<String> used = new HashSet<>();

        for (int i = 1; i < n; i++) {
            int parent = random.nextInt(i);
            int weight = random.nextInt(100) + 1;

            graph.edges.add(new GraphEdge(i, parent, weight));

            used.add(Math.min(i, parent) + "-" + Math.max(i, parent));
        }

        while (graph.edges.size() < targetEdges) {
            int u = random.nextInt(n);
            int v = random.nextInt(n);

            if (u != v) {
                String key = Math.min(u, v) + "-" + Math.max(u, v);

                if (!used.contains(key)) {
                    int weight = random.nextInt(100) + 1;

                    graph.edges.add(new GraphEdge(u, v, weight));
                    used.add(key);
                }
            }
        }

        return graph;
    }

    static Result prim(Graph graph) {
        int n = graph.vertices;

        boolean[] visited = new boolean[n];
        int[] best = new int[n];

        Arrays.fill(best, Integer.MAX_VALUE);
        best[0] = 0;

        int totalWeight = 0;
        int edgeCount = 0;

        for (int i = 0; i < n; i++) {
            int current = -1;

            for (int j = 0; j < n; j++) {
                if (!visited[j]) {
                    if (current == -1 || best[j] < best[current]) {
                        current = j;
                    }
                }
            }

            if (current == -1 || best[current] == Integer.MAX_VALUE) {
                break;
            }

            visited[current] = true;
            totalWeight += best[current];

            if (i > 0) {
                edgeCount++;
            }

            for (GraphEdge edge : graph.edges) {
                int neighbor = -1;

                if (edge.u == current) {
                    neighbor = edge.v;
                } else if (edge.v == current) {
                    neighbor = edge.u;
                }

                if (neighbor != -1 &&
                    !visited[neighbor] &&
                    edge.weight < best[neighbor]) {

                    best[neighbor] = edge.weight;
                }
            }
        }

        return new Result(totalWeight, edgeCount);
    }

    static int findParent(int[] parent, int vertex) {
        while (parent[vertex] != vertex) {
            parent[vertex] = parent[parent[vertex]];
            vertex = parent[vertex];
        }

        return vertex;
    }

    static void unionSets(int[] parent, int[] rank, int a, int b) {
        int rootA = findParent(parent, a);
        int rootB = findParent(parent, b);

        if (rootA == rootB) {
            return;
        }

        if (rank[rootA] < rank[rootB]) {
            parent[rootA] = rootB;
        } else if (rank[rootA] > rank[rootB]) {
            parent[rootB] = rootA;
        } else {
            parent[rootB] = rootA;
            rank[rootA]++;
        }
    }

    static Result kruskal(Graph graph) {
        int n = graph.vertices;

        ArrayList<GraphEdge> sortedEdges =
                new ArrayList<>(graph.edges);

        sortedEdges.sort(
                Comparator.comparingInt(edge -> edge.weight)
        );

        int[] parent = new int[n];
        int[] rank = new int[n];

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        int totalWeight = 0;
        int edgeCount = 0;

        for (GraphEdge edge : sortedEdges) {
            if (findParent(parent, edge.u) !=
                findParent(parent, edge.v)) {

                totalWeight += edge.weight;
                edgeCount++;

                unionSets(parent, rank, edge.u, edge.v);

                if (edgeCount == n - 1) {
                    break;
                }
            }
        }

        return new Result(totalWeight, edgeCount);
    }

    static double measurePrim(Graph graph) {
        long start = System.nanoTime();

        int total = 0;

        for (int i = 0; i < REPETITIONS; i++) {
            Result result = prim(graph);
            total += result.totalWeight;
        }

        long end = System.nanoTime();

        if (total < 0) {
            System.out.println(total);
        }

        return (end - start) / 1_000_000.0 / REPETITIONS;
    }

    static double measureKruskal(Graph graph) {
        long start = System.nanoTime();

        int total = 0;

        for (int i = 0; i < REPETITIONS; i++) {
            Result result = kruskal(graph);
            total += result.totalWeight;
        }

        long end = System.nanoTime();

        if (total < 0) {
            System.out.println(total);
        }

        return (end - start) / 1_000_000.0 / REPETITIONS;
    }

    public static void main(String[] args) {

        int[] sizes = {100, 300, 600, 1000};
        int[] densities = {2, 5, 10};

        System.out.println("--------------------------------------------------------------------------------");
        System.out.printf("%-12s %-12s %-18s %-18s %-12s%n",
                "Vertices",
                "Edges",
                "Prim (ms)",
                "Kruskal (ms)",
                "MST Weight");

        System.out.println("--------------------------------------------------------------------------------");

        for (int n : sizes) {
            for (int density : densities) {

                int targetEdges = density * n;
                int maxEdges = n * (n - 1) / 2;

                targetEdges = Math.min(targetEdges, maxEdges);

                Graph graph = generateGraph(n, targetEdges);

                Result primResult = prim(graph);
                Result kruskalResult = kruskal(graph);

                double primTime = measurePrim(graph);
                double kruskalTime = measureKruskal(graph);

                System.out.printf("%-12d %-12d %-18.6f %-18.6f %-12d%n",
                        n,
                        graph.edges.size(),
                        primTime,
                        kruskalTime,
                        primResult.totalWeight);

                if (primResult.totalWeight != kruskalResult.totalWeight ||
                    primResult.edgeCount != n - 1 ||
                    kruskalResult.edgeCount != n - 1) {

                    System.out.println(
                            "Error: The algorithms produced different results!"
                    );
                }
            }
        }

        System.out.println("--------------------------------------------------------------------------------");
    }
}
