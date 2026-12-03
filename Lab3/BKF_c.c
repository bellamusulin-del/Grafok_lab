#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>
#include <time.h>

#define NUMBER_OF_NODES 10     // ezt kell atirni, ha mas meretu grafot akarsz (max. 20)
#define MAX_NODES 21           // a csucsokat 1-tol szamozzuk
#define MAX_PATHS 20000
#define MEASUREMENT_REPEATS 100000
#define NUMBER_OF_EDGES 14

// az elek tablazata: {elso csucs, masodik csucs, suly}
int edgeTable[NUMBER_OF_EDGES][3] = {
    { 1, 2, 10 }, { 1, 5, 20 }, { 2, 3, 15 }, { 3, 7, 5 },
    { 4, 7, 20 }, { 5, 6, 10 }, { 6, 7, 25 }, { 2, 5, 12 },
    { 3, 8, 8 },  { 7, 8, 14 }, { 8, 9, 6 },  { 9, 10, 9 },
    { 4, 10, 11 }, { 6, 9, 18 }
};

// a BFS bejaras eredmenye
int visitOrder[MAX_NODES];
int visitCount = 0;

// az utvonal-kereseshez hasznalt sor
int pathQueue[MAX_PATHS][MAX_NODES];
int pathQueueLengths[MAX_PATHS];

// a megtalalt utvonalak
int foundPaths[MAX_PATHS][MAX_NODES];
int foundPathLengths[MAX_PATHS];
int foundPathCount = 0;

int undirectedGraph[MAX_NODES][MAX_NODES];
int directedGraph[MAX_NODES][MAX_NODES];
int weightedUndirectedGraph[MAX_NODES][MAX_NODES];
int weightedDirectedGraph[MAX_NODES][MAX_NODES];

volatile int checksum = 0;

void addUndirectedEdge(int graph[MAX_NODES][MAX_NODES], int firstNode, int secondNode, int weight) {
    graph[firstNode][secondNode] = weight;
    graph[secondNode][firstNode] = weight;
}

void addDirectedEdge(int graph[MAX_NODES][MAX_NODES], int fromNode, int toNode, int weight) {
    graph[fromNode][toNode] = weight;
}

// Az el-tablazatbol felepiti mind a negy grafot
void buildGraphs() {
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
void bfsTraversal(int numberOfNodes, int graph[MAX_NODES][MAX_NODES], int startNode) {
    bool visited[MAX_NODES] = { false };
    int queue[MAX_NODES];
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

void printVisitOrder() {
    for (int i = 0; i < visitCount; i++) {
        printf("%d ", visitOrder[i]);
    }
    printf("\n");
}

// Megnezi, hogy a csucs benne van-e mar a sorban levo utvonalban
bool isNodeInPath(int pathIndex, int node) {
    for (int i = 0; i < pathQueueLengths[pathIndex]; i++) {
        if (pathQueue[pathIndex][i] == node) return true;
    }
    return false;
}

// c) pont - ket csucs kozotti osszes utvonal BFS-sel
void findAllPathsBfs(int numberOfNodes, int graph[MAX_NODES][MAX_NODES], int startNode, int targetNode) {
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
            bool hasEdge = graph[lastNode][neighbour] != 0;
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
int calculatePathCost(int graph[MAX_NODES][MAX_NODES], int pathIndex) {
    int totalCost = 0;
    for (int i = 0; i < foundPathLengths[pathIndex] - 1; i++) {
        totalCost += graph[foundPaths[pathIndex][i]][foundPaths[pathIndex][i + 1]];
    }
    return totalCost;
}

// d) pont - legolcsobb es legdragabb utvonal kivalasztasa
void findCheapestAndMostExpensive(int graph[MAX_NODES][MAX_NODES], int* cheapestIndex, int* mostExpensiveIndex) {
    *cheapestIndex = -1;
    *mostExpensiveIndex = -1;
    if (foundPathCount == 0) return;

    *cheapestIndex = 0;
    *mostExpensiveIndex = 0;
    int cheapestCost = calculatePathCost(graph, 0);
    int mostExpensiveCost = cheapestCost;

    for (int i = 1; i < foundPathCount; i++) {
        int cost = calculatePathCost(graph, i);
        if (cost < cheapestCost) {
            cheapestCost = cost;
            *cheapestIndex = i;
        }
        if (cost > mostExpensiveCost) {
            mostExpensiveCost = cost;
            *mostExpensiveIndex = i;
        }
    }
}

void printPathWithCost(int graph[MAX_NODES][MAX_NODES], int pathIndex) {
    for (int i = 0; i < foundPathLengths[pathIndex]; i++) {
        printf("%d", foundPaths[pathIndex][i]);
        if (i < foundPathLengths[pathIndex] - 1) printf(" -> ");
    }
    printf(" = %d\n", calculatePathCost(graph, pathIndex));
}

// f) pont - a graf elei a konzolon
void visualizeGraph(int numberOfNodes, int graph[MAX_NODES][MAX_NODES], bool isDirected) {
    printf("Elek:\n");
    for (int a = 1; a <= numberOfNodes; a++) {
        for (int b = 1; b <= numberOfNodes; b++) {
            if (graph[a][b] == 0) continue;
            if (isDirected) {
                printf("  %d --%d--> %d\n", a, graph[a][b], b);
            }
            else if (a < b) {
                printf("  %d --%d-- %d\n", a, graph[a][b], b);
            }
        }
    }
}

// f) pont - egy utvonal elenkenti koltsegekkel
void visualizePath(int graph[MAX_NODES][MAX_NODES], int pathIndex, bool isDirected) {
    printf("  ");
    for (int i = 0; i < foundPathLengths[pathIndex]; i++) {
        printf("%d", foundPaths[pathIndex][i]);
        if (i < foundPathLengths[pathIndex] - 1) {
            int from = foundPaths[pathIndex][i];
            int to = foundPaths[pathIndex][i + 1];
            if (isDirected) printf(" --%d--> ", graph[from][to]);
            else printf(" --%d-- ", graph[from][to]);
        }
    }
    printf("  (osszesen: %d)\n", calculatePathCost(graph, pathIndex));
}

// c), d), e) pont - egy teljes utvonal-keresesi szakasz kiirasa
void runPathSection(const char* title, int numberOfNodes, int graph[MAX_NODES][MAX_NODES],
    bool isDirected, int startNode, int targetNode) {
    printf("\n%s\n", title);
    visualizeGraph(numberOfNodes, graph, isDirected);

    findAllPathsBfs(numberOfNodes, graph, startNode, targetNode);

    printf("\nOsszes utvonal (%d -> %d):\n", startNode, targetNode);
    if (foundPathCount == 0) {
        printf("  Nincs utvonal!\n");
        return;
    }
    for (int i = 0; i < foundPathCount; i++) {
        printf("  ");
        printPathWithCost(graph, i);
    }

    int cheapestIndex, mostExpensiveIndex;
    findCheapestAndMostExpensive(graph, &cheapestIndex, &mostExpensiveIndex);

    printf("\nLegolcsobb utvonal:\n");
    visualizePath(graph, cheapestIndex, isDirected);
    printf("Legdragabb utvonal:\n");
    visualizePath(graph, mostExpensiveIndex, isDirected);
}

// meres: tobb futas atlaga, kiiras nelkul (az eredmeny mikroszekundum)
double measureTraversal(int numberOfNodes, int graph[MAX_NODES][MAX_NODES], int startNode) {
    clock_t startTime = clock();
    for (int run = 0; run < MEASUREMENT_REPEATS; run++) {
        bfsTraversal(numberOfNodes, graph, startNode);
        checksum += visitCount;
    }
    clock_t endTime = clock();
    double totalMicro = (double)(endTime - startTime) * 1000000.0 / CLOCKS_PER_SEC;
    return totalMicro / MEASUREMENT_REPEATS;
}

double measurePathSearch(int numberOfNodes, int graph[MAX_NODES][MAX_NODES], int startNode, int targetNode) {
    clock_t startTime = clock();
    for (int run = 0; run < MEASUREMENT_REPEATS; run++) {
        findAllPathsBfs(numberOfNodes, graph, startNode, targetNode);
        checksum += foundPathCount;
    }
    clock_t endTime = clock();
    double totalMicro = (double)(endTime - startTime) * 1000000.0 / CLOCKS_PER_SEC;
    return totalMicro / MEASUREMENT_REPEATS;
}

int main() {
    int numberOfNodes = NUMBER_OF_NODES;
    int startNode, targetNode;

    printf("Kezdo csucs (1-%d): ", numberOfNodes);
    scanf("%d", &startNode);
    printf("Cel csucs (1-%d): ", numberOfNodes);
    scanf("%d", &targetNode);

    if (startNode < 1 || startNode > numberOfNodes || targetNode < 1 || targetNode > numberOfNodes) {
        printf("Hibas adatok!\n");
        return 0;
    }

    buildGraphs();

    printf("\na) BFS bejaras (iranyitatlan): ");
    bfsTraversal(numberOfNodes, undirectedGraph, startNode);
    printVisitOrder();

    printf("\nb) BFS bejaras (iranyitott): ");
    bfsTraversal(numberOfNodes, directedGraph, startNode);
    printVisitOrder();

    runPathSection("c) + e) Iranyitott, sulyozott graf", numberOfNodes,
        weightedDirectedGraph, true, startNode, targetNode);

    runPathSection("d) Iranyitatlan, sulyozott graf", numberOfNodes,
        weightedUndirectedGraph, false, startNode, targetNode);

    // bemelegites
    measureTraversal(numberOfNodes, undirectedGraph, startNode);
    measureTraversal(numberOfNodes, directedGraph, startNode);
    measurePathSearch(numberOfNodes, weightedUndirectedGraph, startNode, targetNode);
    measurePathSearch(numberOfNodes, weightedDirectedGraph, startNode, targetNode);

    // valodi meresek
    double t1 = measureTraversal(numberOfNodes, undirectedGraph, startNode);
    double t2 = measureTraversal(numberOfNodes, directedGraph, startNode);
    double t3 = measurePathSearch(numberOfNodes, weightedUndirectedGraph, startNode, targetNode);
    double t4 = measurePathSearch(numberOfNodes, weightedDirectedGraph, startNode, targetNode);

    printf("\nMERESEK (%d futas atlaga)\n", MEASUREMENT_REPEATS);
    printf("BFS bejaras, iranyitatlan:       %.4f us\n", t1);
    printf("BFS bejaras, iranyitott:         %.4f us\n", t2);
    printf("Osszes utvonal, iranyitatlan:    %.4f us\n", t3);
    printf("Osszes utvonal, iranyitott:      %.4f us\n", t4);

    return 0;
}