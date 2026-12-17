
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;

class Edge
{
    public int U;
    public int V;
    public int Weight;

    public Edge(int u, int v, int weight)
    {
        U = u;
        V = v;
        Weight = weight;
    }
}

class Result
{
    public int TotalWeight;
    public int EdgeCount;

    public Result(int totalWeight, int edgeCount)
    {
        TotalWeight = totalWeight;
        EdgeCount = edgeCount;
    }
}

class Graph
{
    public int Vertices;
    public List<Edge> Edges;

    public Graph(int vertices)
    {
        Vertices = vertices;
        Edges = new List<Edge>();
    }
}

class Program
{
    const int REPETITIONS = 10;

    static Random random = new Random();

    static Graph GenerateGraph(int n, int targetEdges)
    {
        Graph graph = new Graph(n);
        HashSet<string> used = new HashSet<string>();

        // Generate a connected random tree
        for (int i = 1; i < n; i++)
        {
            int parent = random.Next(i);
            int weight = random.Next(1, 101);

            graph.Edges.Add(new Edge(i, parent, weight));

            used.Add(Math.Min(i, parent) + "-" + Math.Max(i, parent));
        }

        // Add random edges
        while (graph.Edges.Count < targetEdges)
        {
            int u = random.Next(n);
            int v = random.Next(n);

            if (u != v)
            {
                string key = Math.Min(u, v) + "-" + Math.Max(u, v);

                if (!used.Contains(key))
                {
                    int weight = random.Next(1, 101);

                    graph.Edges.Add(new Edge(u, v, weight));
                    used.Add(key);
                }
            }
        }

        return graph;
    }

    static Result Prim(Graph graph)
    {
        int n = graph.Vertices;

        bool[] visited = new bool[n];
        int[] best = new int[n];

        for (int i = 0; i < n; i++)
        {
            best[i] = int.MaxValue;
        }

        best[0] = 0;

        int totalWeight = 0;
        int edgeCount = 0;

        for (int i = 0; i < n; i++)
        {
            int current = -1;

            for (int j = 0; j < n; j++)
            {
                if (!visited[j])
                {
                    if (current == -1 || best[j] < best[current])
                    {
                        current = j;
                    }
                }
            }

            if (current == -1 || best[current] == int.MaxValue)
            {
                break;
            }

            visited[current] = true;
            totalWeight += best[current];

            if (i > 0)
            {
                edgeCount++;
            }

            foreach (Edge edge in graph.Edges)
            {
                int neighbor = -1;

                if (edge.U == current)
                {
                    neighbor = edge.V;
                }
                else if (edge.V == current)
                {
                    neighbor = edge.U;
                }

                if (neighbor != -1 &&
                    !visited[neighbor] &&
                    edge.Weight < best[neighbor])
                {
                    best[neighbor] = edge.Weight;
                }
            }
        }

        return new Result(totalWeight, edgeCount);
    }

    static int FindParent(int[] parent, int vertex)
    {
        while (parent[vertex] != vertex)
        {
            parent[vertex] = parent[parent[vertex]];
            vertex = parent[vertex];
        }

        return vertex;
    }

    static void UnionSets(int[] parent, int[] rank, int a, int b)
    {
        int rootA = FindParent(parent, a);
        int rootB = FindParent(parent, b);

        if (rootA == rootB)
        {
            return;
        }

        if (rank[rootA] < rank[rootB])
        {
            parent[rootA] = rootB;
        }
        else if (rank[rootA] > rank[rootB])
        {
            parent[rootB] = rootA;
        }
        else
        {
            parent[rootB] = rootA;
            rank[rootA]++;
        }
    }

    static Result Kruskal(Graph graph)
    {
        int n = graph.Vertices;

        List<Edge> sortedEdges = graph.Edges
            .OrderBy(edge => edge.Weight)
            .ToList();

        int[] parent = new int[n];
        int[] rank = new int[n];

        for (int i = 0; i < n; i++)
        {
            parent[i] = i;
        }

        int totalWeight = 0;
        int edgeCount = 0;

        foreach (Edge edge in sortedEdges)
        {
            if (FindParent(parent, edge.U) != FindParent(parent, edge.V))
            {
                totalWeight += edge.Weight;
                edgeCount++;

                UnionSets(parent, rank, edge.U, edge.V);

                if (edgeCount == n - 1)
                {
                    break;
                }
            }
        }

        return new Result(totalWeight, edgeCount);
    }

    static double MeasurePrim(Graph graph)
    {
        Stopwatch stopwatch = Stopwatch.StartNew();

        int total = 0;

        for (int i = 0; i < REPETITIONS; i++)
        {
            Result result = Prim(graph);
            total += result.TotalWeight;
        }

        stopwatch.Stop();

        return stopwatch.Elapsed.TotalMilliseconds / REPETITIONS;
    }

    static double MeasureKruskal(Graph graph)
    {
        Stopwatch stopwatch = Stopwatch.StartNew();

        int total = 0;

        for (int i = 0; i < REPETITIONS; i++)
        {
            Result result = Kruskal(graph);
            total += result.TotalWeight;
        }

        stopwatch.Stop();

        return stopwatch.Elapsed.TotalMilliseconds / REPETITIONS;
    }

    static void Main(string[] args)
    {
        int[] sizes = { 100, 300, 600, 1000 };
        int[] densities = { 2, 5, 10 };

        Console.WriteLine("--------------------------------------------------------------------------------");
        Console.WriteLine(
            "{0,-12}{1,-12}{2,-18}{3,-18}{4,-12}",
            "Vertices",
            "Edges",
            "Prim (ms)",
            "Kruskal (ms)",
            "MST Weight"
        );
        Console.WriteLine("--------------------------------------------------------------------------------");

        foreach (int n in sizes)
        {
            foreach (int density in densities)
            {
                int targetEdges = density * n;
                int maxEdges = n * (n - 1) / 2;

                targetEdges = Math.Min(targetEdges, maxEdges);

                Graph graph = GenerateGraph(n, targetEdges);

                Result primResult = Prim(graph);
                Result kruskalResult = Kruskal(graph);

                double primTime = MeasurePrim(graph);
                double kruskalTime = MeasureKruskal(graph);

                Console.WriteLine(
                    "{0,-12}{1,-12}{2,-18:F6}{3,-18:F6}{4,-12}",
                    n,
                    graph.Edges.Count,
                    primTime,
                    kruskalTime,
                    primResult.TotalWeight
                );

                if (primResult.TotalWeight != kruskalResult.TotalWeight ||
                    primResult.EdgeCount != n - 1 ||
                    kruskalResult.EdgeCount != n - 1)
                {
                    Console.WriteLine("Error: The algorithms produced different results!");
                }
            }
        }

        Console.WriteLine("--------------------------------------------------------------------------------");
        Console.ReadLine();
    }
}
