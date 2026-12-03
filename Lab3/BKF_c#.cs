using System;
using System.Diagnostics;

class Program
{
    const int NUMBER_OF_NODES = 10;   // ezt kell atirni, ha mas meretu grafot akarsz (max. 20)
    const int MAX_NODES = 21;         // a csucsokat 1-tol szamozzuk
    const int MAX_PATHS = 20000;
    const int MEASUREMENT_REPEATS = 100000;
    const int NUMBER_OF_EDGES = 14;

    // az elek tablazata: {elso csucs, masodik csucs, suly}
    static int[,] edgeTable = {
        { 1, 2, 10 }, { 1, 5, 20 }, { 2, 3, 15 }, { 3, 7, 5 },
        { 4, 7, 20 }, { 5, 6, 10 }, { 6, 7, 25 }, { 2, 5, 12 },
        { 3, 8, 8 },  { 7, 8, 14 }, { 8, 9, 6 },  { 9, 10, 9 },
        { 4, 10, 11 }, { 6, 9, 18 }
    };

    // a BFS bejaras eredmenye
    static int[] visitOrder = new int[MAX_NODES];
    static int visitCount = 0;

    // az utvonal-kereseshez hasznalt sor
    static int[,] pathQueue = new int[MAX_PATHS, MAX_NODES];
    static int[] pathQueueLengths = new int[MAX_PATHS];

    // a megtalalt utvonalak
    static int[,] foundPaths = new int[MAX_PATHS, MAX_NODES];
    static int[] foundPathLengths = new int[MAX_PATHS];
    static int foundPathCount = 0;

    static int[,] undirectedGraph = new int[MAX_NODES, MAX_NODES];
    static int[,] directedGraph = new int[MAX_NODES, MAX_NODES];
    static int[,] weightedUndirectedGraph = new int[MAX_NODES, MAX_NODES];
    static int[,] weightedDirectedGraph = new int[MAX_NODES, MAX_NODES];

    static volatile int checksum = 0;

    static void AddUndirectedEdge(int[,] graph, int firstNode, int secondNode, int weight)
    {
        graph[firstNode, secondNode] = weight;
        graph[secondNode, firstNode] = weight;
    }

    static void AddDirectedEdge(int[,] graph, int fromNode, int toNode, int weight)
    {
        graph[fromNode, toNode] = weight;
    }

    // Az el-tablazatbol felepiti mind a negy grafot
    static void BuildGraphs()
    {
        for (int i = 0; i < NUMBER_OF_EDGES; i++)
        {
            int a = edgeTable[i, 0];
            int b = edgeTable[i, 1];
            int w = edgeTable[i, 2];
            AddUndirectedEdge(undirectedGraph, a, b, 1);
            AddDirectedEdge(directedGraph, a, b, 1);
            AddUndirectedEdge(weightedUndirectedGraph, a, b, w);
            AddDirectedEdge(weightedDirectedGraph, a, b, w);
        }
    }

    // a) es b) pont - szelessegi bejaras
    static void BfsTraversal(int numberOfNodes, int[,] graph, int startNode)
    {
        bool[] visited = new bool[MAX_NODES];
        int[] queue = new int[MAX_NODES];
        int queueFront = 0;
        int queueBack = 0;

        visitCount = 0;
        queue[queueBack++] = startNode;
        visited[startNode] = true;

        while (queueFront < queueBack)
        {
            int currentNode = queue[queueFront++];
            visitOrder[visitCount++] = currentNode;

            for (int neighbour = 1; neighbour <= numberOfNodes; neighbour++)
            {
                if (graph[currentNode, neighbour] != 0 && !visited[neighbour])
                {
                    queue[queueBack++] = neighbour;
                    visited[neighbour] = true;
                }
            }
        }
    }

    static void PrintVisitOrder()
    {
        for (int i = 0; i < visitCount; i++)
        {
            Console.Write(visitOrder[i] + " ");
        }
        Console.WriteLine();
    }

    // Megnezi, hogy a csucs benne van-e mar a sorban levo utvonalban
    static bool IsNodeInPath(int pathIndex, int node)
    {
        for (int i = 0; i < pathQueueLengths[pathIndex]; i++)
        {
            if (pathQueue[pathIndex, i] == node) return true;
        }
        return false;
    }

    // c) pont - ket csucs kozotti osszes utvonal BFS-sel
    static void FindAllPathsBfs(int numberOfNodes, int[,] graph, int startNode, int targetNode)
    {
        int queueFront = 0;
        int queueBack = 0;

        foundPathCount = 0;
        pathQueue[queueBack, 0] = startNode;
        pathQueueLengths[queueBack] = 1;
        queueBack++;

        while (queueFront < queueBack)
        {
            int currentIndex = queueFront++;
            int currentLength = pathQueueLengths[currentIndex];
            int lastNode = pathQueue[currentIndex, currentLength - 1];

            if (lastNode == targetNode)
            {
                for (int i = 0; i < currentLength; i++)
                {
                    foundPaths[foundPathCount, i] = pathQueue[currentIndex, i];
                }
                foundPathLengths[foundPathCount] = currentLength;
                foundPathCount++;
                continue;
            }

            for (int neighbour = 1; neighbour <= numberOfNodes; neighbour++)
            {
                bool hasEdge = graph[lastNode, neighbour] != 0;
                if (hasEdge && !IsNodeInPath(currentIndex, neighbour) && queueBack < MAX_PATHS)
                {
                    for (int i = 0; i < currentLength; i++)
                    {
                        pathQueue[queueBack, i] = pathQueue[currentIndex, i];
                    }
                    pathQueue[queueBack, currentLength] = neighbour;
                    pathQueueLengths[queueBack] = currentLength + 1;
                    queueBack++;
                }
            }
        }
    }

    // d) pont - egy megtalalt utvonal koltsege
    static int CalculatePathCost(int[,] graph, int pathIndex)
    {
        int totalCost = 0;
        for (int i = 0; i < foundPathLengths[pathIndex] - 1; i++)
        {
            totalCost += graph[foundPaths[pathIndex, i], foundPaths[pathIndex, i + 1]];
        }
        return totalCost;
    }

    // d) pont - legolcsobb es legdragabb utvonal kivalasztasa (out parameterrel)
    static void FindCheapestAndMostExpensive(int[,] graph, out int cheapestIndex, out int mostExpensiveIndex)
    {
        cheapestIndex = -1;
        mostExpensiveIndex = -1;
        if (foundPathCount == 0) return;

        cheapestIndex = 0;
        mostExpensiveIndex = 0;
        int cheapestCost = CalculatePathCost(graph, 0);
        int mostExpensiveCost = cheapestCost;

        for (int i = 1; i < foundPathCount; i++)
        {
            int cost = CalculatePathCost(graph, i);
            if (cost < cheapestCost)
            {
                cheapestCost = cost;
                cheapestIndex = i;
            }
            if (cost > mostExpensiveCost)
            {
                mostExpensiveCost = cost;
                mostExpensiveIndex = i;
            }
        }
    }

    static void PrintPathWithCost(int[,] graph, int pathIndex)
    {
        for (int i = 0; i < foundPathLengths[pathIndex]; i++)
        {
            Console.Write(foundPaths[pathIndex, i]);
            if (i < foundPathLengths[pathIndex] - 1) Console.Write(" -> ");
        }
        Console.WriteLine(" = " + CalculatePathCost(graph, pathIndex));
    }

    // f) pont - a graf elei a konzolon
    static void VisualizeGraph(int numberOfNodes, int[,] graph, bool isDirected)
    {
        Console.WriteLine("Elek:");
        for (int a = 1; a <= numberOfNodes; a++)
        {
            for (int b = 1; b <= numberOfNodes; b++)
            {
                if (graph[a, b] == 0) continue;
                if (isDirected)
                    Console.WriteLine("  " + a + " --" + graph[a, b] + "--> " + b);
                else if (a < b)
                    Console.WriteLine("  " + a + " --" + graph[a, b] + "-- " + b);
            }
        }
    }

    // f) pont - egy utvonal elenkenti koltsegekkel
    static void VisualizePath(int[,] graph, int pathIndex, bool isDirected)
    {
        Console.Write("  ");
        for (int i = 0; i < foundPathLengths[pathIndex]; i++)
        {
            Console.Write(foundPaths[pathIndex, i]);
            if (i < foundPathLengths[pathIndex] - 1)
            {
                int from = foundPaths[pathIndex, i];
                int to = foundPaths[pathIndex, i + 1];
                if (isDirected) Console.Write(" --" + graph[from, to] + "--> ");
                else Console.Write(" --" + graph[from, to] + "-- ");
            }
        }
        Console.WriteLine("  (osszesen: " + CalculatePathCost(graph, pathIndex) + ")");
    }

    // c), d), e) pont - egy teljes utvonal-keresesi szakasz kiirasa
    static void RunPathSection(string title, int numberOfNodes, int[,] graph,
                               bool isDirected, int startNode, int targetNode)
    {
        Console.WriteLine("\n" + title);
        VisualizeGraph(numberOfNodes, graph, isDirected);

        FindAllPathsBfs(numberOfNodes, graph, startNode, targetNode);

        Console.WriteLine("\nOsszes utvonal (" + startNode + " -> " + targetNode + "):");
        if (foundPathCount == 0)
        {
            Console.WriteLine("  Nincs utvonal!");
            return;
        }
        for (int i = 0; i < foundPathCount; i++)
        {
            Console.Write("  ");
            PrintPathWithCost(graph, i);
        }

        int cheapestIndex, mostExpensiveIndex;
        FindCheapestAndMostExpensive(graph, out cheapestIndex, out mostExpensiveIndex);

        Console.WriteLine("\nLegolcsobb utvonal:");
        VisualizePath(graph, cheapestIndex, isDirected);
        Console.WriteLine("Legdragabb utvonal:");
        VisualizePath(graph, mostExpensiveIndex, isDirected);
    }

    // meres: tobb futas atlaga, kiiras nelkul (az eredmeny mikroszekundum)
    static double MeasureTraversal(int numberOfNodes, int[,] graph, int startNode)
    {
        Stopwatch stopwatch = Stopwatch.StartNew();
        for (int run = 0; run < MEASUREMENT_REPEATS; run++)
        {
            BfsTraversal(numberOfNodes, graph, startNode);
            checksum += visitCount;
        }
        stopwatch.Stop();
        return stopwatch.Elapsed.TotalMilliseconds * 1000.0 / MEASUREMENT_REPEATS;
    }

    static double MeasurePathSearch(int numberOfNodes, int[,] graph, int startNode, int targetNode)
    {
        Stopwatch stopwatch = Stopwatch.StartNew();
        for (int run = 0; run < MEASUREMENT_REPEATS; run++)
        {
            FindAllPathsBfs(numberOfNodes, graph, startNode, targetNode);
            checksum += foundPathCount;
        }
        stopwatch.Stop();
        return stopwatch.Elapsed.TotalMilliseconds * 1000.0 / MEASUREMENT_REPEATS;
    }

    static void Main()
    {
        int numberOfNodes = NUMBER_OF_NODES;

        Console.Write("Kezdo csucs (1-" + numberOfNodes + "): ");
        int startNode = int.Parse(Console.ReadLine());
        Console.Write("Cel csucs (1-" + numberOfNodes + "): ");
        int targetNode = int.Parse(Console.ReadLine());

        if (startNode < 1 || startNode > numberOfNodes || targetNode < 1 || targetNode > numberOfNodes)
        {
            Console.WriteLine("Hibas adatok!");
            return;
        }

        BuildGraphs();

        Console.Write("\na) BFS bejaras (iranyitatlan): ");
        BfsTraversal(numberOfNodes, undirectedGraph, startNode);
        PrintVisitOrder();

        Console.Write("\nb) BFS bejaras (iranyitott): ");
        BfsTraversal(numberOfNodes, directedGraph, startNode);
        PrintVisitOrder();

        RunPathSection("c) + e) Iranyitott, sulyozott graf", numberOfNodes,
            weightedDirectedGraph, true, startNode, targetNode);

        RunPathSection("d) Iranyitatlan, sulyozott graf", numberOfNodes,
            weightedUndirectedGraph, false, startNode, targetNode);

        // bemelegites
        MeasureTraversal(numberOfNodes, undirectedGraph, startNode);
        MeasureTraversal(numberOfNodes, directedGraph, startNode);
        MeasurePathSearch(numberOfNodes, weightedUndirectedGraph, startNode, targetNode);
        MeasurePathSearch(numberOfNodes, weightedDirectedGraph, startNode, targetNode);

        // valodi meresek
        double t1 = MeasureTraversal(numberOfNodes, undirectedGraph, startNode);
        double t2 = MeasureTraversal(numberOfNodes, directedGraph, startNode);
        double t3 = MeasurePathSearch(numberOfNodes, weightedUndirectedGraph, startNode, targetNode);
        double t4 = MeasurePathSearch(numberOfNodes, weightedDirectedGraph, startNode, targetNode);

        Console.WriteLine("\nMERESEK (" + MEASUREMENT_REPEATS + " futas atlaga)");
        Console.WriteLine("BFS bejaras, iranyitatlan:       " + t1.ToString("F4") + " us");
        Console.WriteLine("BFS bejaras, iranyitott:         " + t2.ToString("F4") + " us");
        Console.WriteLine("Osszes utvonal, iranyitatlan:    " + t3.ToString("F4") + " us");
        Console.WriteLine("Osszes utvonal, iranyitott:      " + t4.ToString("F4") + " us");
    }
}
