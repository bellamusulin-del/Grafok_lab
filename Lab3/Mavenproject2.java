package com.mycompany.mavenproject2;

import java.util.Scanner;

public class Mavenproject2 {
    static final int NUMBER_OF_NODES = 10;   // ezt kell atirni, ha mas meretu grafot akarsz (max. 20)
    static final int MAX_NODES = 21;         // a csucsokat 1-tol szamozzuk
    static final int MAX_PATHS = 20000;
    static final int MEASUREMENT_REPEATS = 100000;
    static final int NUMBER_OF_EDGES = 14;

    // az elek tablazata: {elso csucs, masodik csucs, suly}
    static int[][] edgeTable = {
        { 1, 2, 10 }, { 1, 5, 20 }, { 2, 3, 15 }, { 3, 7, 5 },
        { 4, 7, 20 }, { 5, 6, 10 }, { 6, 7, 25 }, { 2, 5, 12 },
        { 3, 8, 8 },  { 7, 8, 14 }, { 8, 9, 6 },  { 9, 10, 9 },
        { 4, 10, 11 }, { 6, 9, 18 }
    };

    // a BFS bejaras eredmenye
    static int[] visitOrder = new int[MAX_NODES];
    static int visitCount = 0;

    // az utvonal-kereseshez hasznalt sor
    static int[][] pathQueue = new int[MAX_PATHS][MAX_NODES];
    static int[] pathQueueLengths = new int[MAX_PATHS];

    // a megtalalt utvonalak
    static int[][] foundPaths = new int[MAX_PATHS][MAX_NODES];
    static int[] foundPathLengths = new int[MAX_PATHS];
    static int foundPathCount = 0;

    static int[][] undirectedGraph = new int[MAX_NODES][MAX_NODES];
    static int[][] directedGraph = new int[MAX_NODES][MAX_NODES];
    static int[][] weightedUndirectedGraph = new int[MAX_NODES][MAX_NODES];
    static int[][] weightedDirectedGraph = new int[MAX_NODES][MAX_NODES];

    static volatile int checksum = 0;

    static void addUndirectedEdge(int[][] graph, int firstNode, int secondNode, int weight) {
        graph[firstNode][secondNode] = weight;
        graph[secondNode][firstNode] = weight;
    }

    static void addDirectedEdge(int[][] graph, int fromNode, int toNode, int weight) {
        graph[fromNode][toNode] = weight;
    }

    // Az el-tablazatbol felepiti mind a negy grafot
    static void buildGraphs() {
        for (int i = 0; i < NUMBER_OF_EDGES; i++) {
            int a = edgeTable[i][0];
            int b = edgeTable[i][1];
            int w = edgeTable[i][2];
            addUndirectedEdge(undirectedGraph, a, b, 1);
            addDirectedEdge(directedGraph, a, b, 1);
            addUndirectedEdge(weightedUndirectedGraph, a, b, w);
            addDirectedEdge(weightedDirectedGraph, a, b, w);
        }
    }

    // a) es b) pont - szelessegi bejaras
    static void bfsTraversal(int numberOfNodes, int[][] graph, int startNode) {
        boolean[] visited = new boolean[MAX_NODES];
        int[] queue = new int[MAX_NODES];
        int queueFront = 0;
        int queueBack = 0;

        visitCount = 0;
        queue[queueBack++] = startNode;
        visited[startNode] = true;

        while (queueFront < queueBack) {
            int currentNode = queue[queueFront++];
            visitOrder[visitCount++] = currentNode;

            for (int neighbour = 1; neighbour <= numberOfNodes; neighbour++) {
                if (graph[currentNode][neighbour] != 0 && !visited[neighbour]) {
                    queue[queueBack++] = neighbour;
                    visited[neighbour] = true;
                }
            }
        }
    }

    static void printVisitOrder() {
        for (int i = 0; i < visitCount; i++) {
            System.out.print(visitOrder[i] + " ");
        }
        System.out.println();
    }

    // Megnezi, hogy a csucs benne van-e mar a sorban levo utvonalban
    static boolean isNodeInPath(int pathIndex, int node) {
        for (int i = 0; i < pathQueueLengths[pathIndex]; i++) {
            if (pathQueue[pathIndex][i] == node) return true;
        }
        return false;
    }

    // c) pont - ket csucs kozotti osszes utvonal BFS-sel
    static void findAllPathsBfs(int numberOfNodes, int[][] graph, int startNode, int targetNode) {
        int queueFront = 0;
        int queueBack = 0;

        foundPathCount = 0;
        pathQueue[queueBack][0] = startNode;
        pathQueueLengths[queueBack] = 1;
        queueBack++;

        while (queueFront < queueBack) {
            int currentIndex = queueFront++;
            int currentLength = pathQueueLengths[currentIndex];
            int lastNode = pathQueue[currentIndex][currentLength - 1];

            if (lastNode == targetNode) {
                for (int i = 0; i < currentLength; i++) {
                    foundPaths[foundPathCount][i] = pathQueue[currentIndex][i];
                }
                foundPathLengths[foundPathCount] = currentLength;
                foundPathCount++;
                continue;
            }

            for (int neighbour = 1; neighbour <= numberOfNodes; neighbour++) {
                boolean hasEdge = graph[lastNode][neighbour] != 0;
                if (hasEdge && !isNodeInPath(currentIndex, neighbour) && queueBack < MAX_PATHS) {
                    for (int i = 0; i < currentLength; i++) {
                        pathQueue[queueBack][i] = pathQueue[currentIndex][i];
                    }
                    pathQueue[queueBack][currentLength] = neighbour;
                    pathQueueLengths[queueBack] = currentLength + 1;
                    queueBack++;
                }
            }
        }
    }

    // d) pont - egy megtalalt utvonal koltsege
    static int calculatePathCost(int[][] graph, int pathIndex) {
        int totalCost = 0;
        for (int i = 0; i < foundPathLengths[pathIndex] - 1; i++) {
            totalCost += graph[foundPaths[pathIndex][i]][foundPaths[pathIndex][i + 1]];
        }
        return totalCost;
    }

    // d) pont - legolcsobb es legdragabb utvonal kivalasztasa
    // (Javaban nincs referencia-parameter, ezert tombben adjuk vissza: [0] = legolcsobb, [1] = legdragabb)
    static int[] findCheapestAndMostExpensive(int[][] graph) {
        int[] result = { -1, -1 };
        if (foundPathCount == 0) return result;

        result[0] = 0;
        result[1] = 0;
        int cheapestCost = calculatePathCost(graph, 0);
        int mostExpensiveCost = cheapestCost;

        for (int i = 1; i < foundPathCount; i++) {
            int cost = calculatePathCost(graph, i);
            if (cost < cheapestCost) {
                cheapestCost = cost;
                result[0] = i;
            }
            if (cost > mostExpensiveCost) {
                mostExpensiveCost = cost;
                result[1] = i;
            }
        }
        return result;
    }

    static void printPathWithCost(int[][] graph, int pathIndex) {
        for (int i = 0; i < foundPathLengths[pathIndex]; i++) {
            System.out.print(foundPaths[pathIndex][i]);
            if (i < foundPathLengths[pathIndex] - 1) System.out.print(" -> ");
        }
        System.out.println(" = " + calculatePathCost(graph, pathIndex));
    }

    // f) pont - a graf elei a konzolon
    static void visualizeGraph(int numberOfNodes, int[][] graph, boolean isDirected) {
        System.out.println("Elek:");
        for (int a = 1; a <= numberOfNodes; a++) {
            for (int b = 1; b <= numberOfNodes; b++) {
                if (graph[a][b] == 0) continue;
                if (isDirected) {
                    System.out.println("  " + a + " --" + graph[a][b] + "--> " + b);
                } else if (a < b) {
                    System.out.println("  " + a + " --" + graph[a][b] + "-- " + b);
                }
            }
        }
    }

    // f) pont - egy utvonal elenkenti koltsegekkel
    static void visualizePath(int[][] graph, int pathIndex, boolean isDirected) {
        System.out.print("  ");
        for (int i = 0; i < foundPathLengths[pathIndex]; i++) {
            System.out.print(foundPaths[pathIndex][i]);
            if (i < foundPathLengths[pathIndex] - 1) {
                int from = foundPaths[pathIndex][i];
                int to = foundPaths[pathIndex][i + 1];
                if (isDirected) System.out.print(" --" + graph[from][to] + "--> ");
                else System.out.print(" --" + graph[from][to] + "-- ");
            }
        }
        System.out.println("  (osszesen: " + calculatePathCost(graph, pathIndex) + ")");
    }

    // c), d), e) pont - egy teljes utvonal-keresesi szakasz kiirasa
    static void runPathSection(String title, int numberOfNodes, int[][] graph,
                               boolean isDirected, int startNode, int targetNode) {
        System.out.println("\n" + title);
        visualizeGraph(numberOfNodes, graph, isDirected);

        findAllPathsBfs(numberOfNodes, graph, startNode, targetNode);

        System.out.println("\nOsszes utvonal (" + startNode + " -> " + targetNode + "):");
        if (foundPathCount == 0) {
            System.out.println("  Nincs utvonal!");
            return;
        }
        for (int i = 0; i < foundPathCount; i++) {
            System.out.print("  ");
            printPathWithCost(graph, i);
        }

        int[] best = findCheapestAndMostExpensive(graph);

        System.out.println("\nLegolcsobb utvonal:");
        visualizePath(graph, best[0], isDirected);
        System.out.println("Legdragabb utvonal:");
        visualizePath(graph, best[1], isDirected);
    }

    // meres: tobb futas atlaga, kiiras nelkul (az eredmeny mikroszekundum)
    static double measureTraversal(int numberOfNodes, int[][] graph, int startNode) {
        long startTime = System.nanoTime();
        for (int run = 0; run < MEASUREMENT_REPEATS; run++) {
            bfsTraversal(numberOfNodes, graph, startNode);
            checksum += visitCount;
        }
        long endTime = System.nanoTime();
        return (endTime - startTime) / 1000.0 / MEASUREMENT_REPEATS;
    }

    static double measurePathSearch(int numberOfNodes, int[][] graph, int startNode, int targetNode) {
        long startTime = System.nanoTime();
        for (int run = 0; run < MEASUREMENT_REPEATS; run++) {
            findAllPathsBfs(numberOfNodes, graph, startNode, targetNode);
            checksum += foundPathCount;
        }
        long endTime = System.nanoTime();
        return (endTime - startTime) / 1000.0 / MEASUREMENT_REPEATS;
    }

    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        int numberOfNodes = NUMBER_OF_NODES;

        System.out.print("Kezdo csucs (1-" + numberOfNodes + "): ");
        int startNode = scanner.nextInt();
        System.out.print("Cel csucs (1-" + numberOfNodes + "): ");
        int targetNode = scanner.nextInt();

        if (startNode < 1 || startNode > numberOfNodes || targetNode < 1 || targetNode > numberOfNodes) {
            System.out.println("Hibas adatok!");
            return;
        }

        buildGraphs();

        System.out.print("\na) BFS bejaras (iranyitatlan): ");
        bfsTraversal(numberOfNodes, undirectedGraph, startNode);
        printVisitOrder();

        System.out.print("\nb) BFS bejaras (iranyitott): ");
        bfsTraversal(numberOfNodes, directedGraph, startNode);
        printVisitOrder();

        runPathSection("c) + e) Iranyitott, sulyozott graf", numberOfNodes,
                weightedDirectedGraph, true, startNode, targetNode);

        runPathSection("d) Iranyitatlan, sulyozott graf", numberOfNodes,
                weightedUndirectedGraph, false, startNode, targetNode);

        // bemelegites (a Java JIT miatt kulonosen fontos)
        measureTraversal(numberOfNodes, undirectedGraph, startNode);
        measureTraversal(numberOfNodes, directedGraph, startNode);
        measurePathSearch(numberOfNodes, weightedUndirectedGraph, startNode, targetNode);
        measurePathSearch(numberOfNodes, weightedDirectedGraph, startNode, targetNode);

        // valodi meresek
        double t1 = measureTraversal(numberOfNodes, undirectedGraph, startNode);
        double t2 = measureTraversal(numberOfNodes, directedGraph, startNode);
        double t3 = measurePathSearch(numberOfNodes, weightedUndirectedGraph, startNode, targetNode);
        double t4 = measurePathSearch(numberOfNodes, weightedDirectedGraph, startNode, targetNode);

        System.out.println("\nMERESEK (" + MEASUREMENT_REPEATS + " futas atlaga)");
        System.out.printf("BFS bejaras, iranyitatlan:       %.4f us%n", t1);
        System.out.printf("BFS bejaras, iranyitott:         %.4f us%n", t2);
        System.out.printf("Osszes utvonal, iranyitatlan:    %.4f us%n", t3);
        System.out.printf("Osszes utvonal, iranyitott:      %.4f us%n", t4);
    }
}