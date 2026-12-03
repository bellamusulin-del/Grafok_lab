#include <iostream>
#include <iomanip>
#include <chrono>
#include <string>
using namespace std;

const int NUMBER_OF_NODES = 10;    // ezt kell atirni, ha mas meretu grafot akarsz (max. 20)
const int MAX_NODES = 21;          // a csucsokat 1-tol szamozzuk
const int MAX_PATHS = 20000;
const int MEASUREMENT_REPEATS = 100000;

// az elek tablazata: {elso csucs, masodik csucs, suly}
// iranyitott grafnal az el az elso csucsbol a masodik felé mutat
const int NUMBER_OF_EDGES = 14;
int edgeTable[NUMBER_OF_EDGES][3] = {
    { 1, 2, 10 },
    { 1, 5, 20 },
    { 2, 3, 15 },
    { 3, 7, 5 },
    { 4, 7, 20 },
    { 5, 6, 10 },
    { 6, 7, 25 },
    { 2, 5, 12 },
    { 3, 8, 8 },
    { 7, 8, 14 },
    { 8, 9, 6 },
    { 9, 10, 9 },
    { 4, 10, 11 },
    { 6, 9, 18 }
};

// a BFS bejaras eredmenye
int visitOrder[MAX_NODES];
int visitCount = 0;

// az utvonal-kereseshez hasznalt sor (egy elem = egy reszleges utvonal)
int pathQueue[MAX_PATHS][MAX_NODES];
int pathQueueLengths[MAX_PATHS];

// a megtalalt utvonalak
int foundPaths[MAX_PATHS][MAX_NODES];
int foundPathLengths[MAX_PATHS];
int foundPathCount = 0;

int undirectedGraph[MAX_NODES][MAX_NODES] = { 0 };
int directedGraph[MAX_NODES][MAX_NODES] = { 0 };
int weightedUndirectedGraph[MAX_NODES][MAX_NODES] = { 0 };
int weightedDirectedGraph[MAX_NODES][MAX_NODES] = { 0 };

// a meresnel hasznaljuk: igy a fordito nem hagyhatja ki a mert fuggvenyeket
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
    for (int edgeIndex = 0; edgeIndex < NUMBER_OF_EDGES; edgeIndex++) {
        int firstNode = edgeTable[edgeIndex][0];
        int secondNode = edgeTable[edgeIndex][1];
        int weight = edgeTable[edgeIndex][2];

        // a) iranyitatlan graf (suly nelkul, a suly mindenhol 1)
        addUndirectedEdge(undirectedGraph, firstNode, secondNode, 1);

        // b) iranyitott graf (suly nelkul)
        addDirectedEdge(directedGraph, firstNode, secondNode, 1);

        // d) sulyozott iranyitatlan graf
        addUndirectedEdge(weightedUndirectedGraph, firstNode, secondNode, weight);

        // c) es e) sulyozott iranyitott graf
        addDirectedEdge(weightedDirectedGraph, firstNode, secondNode, weight);
    }
}

// a) es b) pont - szelessegi bejaras (iranyitatlan es iranyitott grafra is jo)
void bfsTraversal(int numberOfNodes, int graph[MAX_NODES][MAX_NODES], int startNode) {
    bool visited[MAX_NODES] = { false };
    int queue[MAX_NODES];
    int queueFront = 0;
    int queueBack = 0;

    visitCount = 0;

    // kezdo csucs betetele a sorba
    queue[queueBack] = startNode;
    queueBack++;
    visited[startNode] = true;

    while (queueFront < queueBack) {
        // kovetkezo csucs kivetele a sorbol
        int currentNode = queue[queueFront];
        queueFront++;

        visitOrder[visitCount] = currentNode;
        visitCount++;

        // a nem latogatott szomszedok betetele a sorba
        for (int neighbour = 1; neighbour <= numberOfNodes; neighbour++) {
            if (graph[currentNode][neighbour] != 0 && !visited[neighbour]) {
                queue[queueBack] = neighbour;
                queueBack++;
                visited[neighbour] = true;
            }
        }
    }
}

void printVisitOrder() {
    for (int position = 0; position < visitCount; position++) {
        cout << visitOrder[position] << " ";
    }
    cout << endl;
}

// Megnezi, hogy a csucs benne van-e mar a sorban levo utvonalban
bool isNodeInPath(int pathIndex, int node) {
    for (int position = 0; position < pathQueueLengths[pathIndex]; position++) {
        if (pathQueue[pathIndex][position] == node) {
            return true;
        }
    }
    return false;
}

// c) pont - ket csucs kozotti osszes utvonal BFS-sel
void findAllPathsBfs(int numberOfNodes, int graph[MAX_NODES][MAX_NODES], int startNode, int targetNode) {
    int queueFront = 0;
    int queueBack = 0;

    foundPathCount = 0;

    // kezdo utvonal: csak a kezdo csucs
    pathQueue[queueBack][0] = startNode;
    pathQueueLengths[queueBack] = 1;
    queueBack++;

    while (queueFront < queueBack) {
        int currentIndex = queueFront;
        queueFront++;

        int currentLength = pathQueueLengths[currentIndex];
        int lastNode = pathQueue[currentIndex][currentLength - 1];

        if (lastNode == targetNode) {
            // az utvonal elerte a celt: eltaroljuk
            for (int position = 0; position < currentLength; position++) {
                foundPaths[foundPathCount][position] = pathQueue[currentIndex][position];
            }
            foundPathLengths[foundPathCount] = currentLength;
            foundPathCount++;
            continue;
        }

        // az utvonal tovabbvitele minden olyan szomszeddal, ami meg nincs benne
        for (int neighbour = 1; neighbour <= numberOfNodes; neighbour++) {
            bool hasEdge = graph[lastNode][neighbour] != 0;

            if (hasEdge && !isNodeInPath(currentIndex, neighbour) && queueBack < MAX_PATHS) {
                for (int position = 0; position < currentLength; position++) {
                    pathQueue[queueBack][position] = pathQueue[currentIndex][position];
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
    for (int position = 0; position < foundPathLengths[pathIndex] - 1; position++) {
        int fromNode = foundPaths[pathIndex][position];
        int toNode = foundPaths[pathIndex][position + 1];
        totalCost += graph[fromNode][toNode];
    }
    return totalCost;
}

// d) pont - legolcsobb es legdragabb utvonal kivalasztasa
void findCheapestAndMostExpensive(int graph[MAX_NODES][MAX_NODES], int& cheapestIndex, int& mostExpensiveIndex) {
    cheapestIndex = -1;
    mostExpensiveIndex = -1;

    if (foundPathCount == 0) {
        return;
    }

    cheapestIndex = 0;
    mostExpensiveIndex = 0;
    int cheapestCost = calculatePathCost(graph, 0);
    int mostExpensiveCost = cheapestCost;

    for (int pathIndex = 1; pathIndex < foundPathCount; pathIndex++) {
        int currentCost = calculatePathCost(graph, pathIndex);

        if (currentCost < cheapestCost) {
            cheapestCost = currentCost;
            cheapestIndex = pathIndex;
        }
        if (currentCost > mostExpensiveCost) {
            mostExpensiveCost = currentCost;
            mostExpensiveIndex = pathIndex;
        }
    }
}

void printPathWithCost(int graph[MAX_NODES][MAX_NODES], int pathIndex) {
    for (int position = 0; position < foundPathLengths[pathIndex]; position++) {
        cout << foundPaths[pathIndex][position];
        if (position < foundPathLengths[pathIndex] - 1) {
            cout << " -> ";
        }
    }
    cout << " = " << calculatePathCost(graph, pathIndex) << endl;
}

// f) pont - a graf elei a konzolon
void visualizeGraph(int numberOfNodes, int graph[MAX_NODES][MAX_NODES], bool isDirected) {
    cout << "Elek:" << endl;
    for (int firstNode = 1; firstNode <= numberOfNodes; firstNode++) {
        for (int secondNode = 1; secondNode <= numberOfNodes; secondNode++) {
            if (graph[firstNode][secondNode] == 0) {
                continue;
            }
            if (isDirected) {
                cout << "  " << firstNode << " --" << graph[firstNode][secondNode]
                    << "--> " << secondNode << endl;
            }
            else if (firstNode < secondNode) {
                cout << "  " << firstNode << " --" << graph[firstNode][secondNode]
                    << "-- " << secondNode << endl;
            }
        }
    }
}

// f) pont - egy utvonal elenkenti koltsegekkel
void visualizePath(int graph[MAX_NODES][MAX_NODES], int pathIndex, bool isDirected) {
    cout << "  ";
    for (int position = 0; position < foundPathLengths[pathIndex]; position++) {
        cout << foundPaths[pathIndex][position];
        if (position < foundPathLengths[pathIndex] - 1) {
            int fromNode = foundPaths[pathIndex][position];
            int toNode = foundPaths[pathIndex][position + 1];
            if (isDirected) {
                cout << " --" << graph[fromNode][toNode] << "--> ";
            }
            else {
                cout << " --" << graph[fromNode][toNode] << "-- ";
            }
        }
    }
    cout << "  (osszesen: " << calculatePathCost(graph, pathIndex) << ")" << endl;
}

// c), d), e) pont - egy teljes utvonal-keresesi szakasz kiirasa
void runPathSection(string title, int numberOfNodes, int graph[MAX_NODES][MAX_NODES],
    bool isDirected, int startNode, int targetNode) {
    cout << "\n" << title << endl;
    visualizeGraph(numberOfNodes, graph, isDirected);

    findAllPathsBfs(numberOfNodes, graph, startNode, targetNode);

    cout << "\nOsszes utvonal (" << startNode << " -> " << targetNode << "):" << endl;
    if (foundPathCount == 0) {
        cout << "  Nincs utvonal!" << endl;
        return;
    }
    for (int pathIndex = 0; pathIndex < foundPathCount; pathIndex++) {
        cout << "  ";
        printPathWithCost(graph, pathIndex);
    }

    int cheapestIndex;
    int mostExpensiveIndex;
    findCheapestAndMostExpensive(graph, cheapestIndex, mostExpensiveIndex);

    cout << "\nLegolcsobb utvonal:" << endl;
    visualizePath(graph, cheapestIndex, isDirected);
    cout << "Legdragabb utvonal:" << endl;
    visualizePath(graph, mostExpensiveIndex, isDirected);
}

// meres: tobb futas atlaga, kiiras nelkul (az eredmeny milliszekundum)
double measureTraversal(int numberOfNodes, int graph[MAX_NODES][MAX_NODES], int startNode) {
    auto startTime = chrono::steady_clock::now();
    for (int run = 0; run < MEASUREMENT_REPEATS; run++) {
        bfsTraversal(numberOfNodes, graph, startNode);
        checksum += visitCount;
    }
    auto endTime = chrono::steady_clock::now();
    double totalMilliseconds = chrono::duration<double, milli>(endTime - startTime).count();
    return totalMilliseconds / MEASUREMENT_REPEATS;
}

double measurePathSearch(int numberOfNodes, int graph[MAX_NODES][MAX_NODES], int startNode, int targetNode) {
    auto startTime = chrono::steady_clock::now();
    for (int run = 0; run < MEASUREMENT_REPEATS; run++) {
        findAllPathsBfs(numberOfNodes, graph, startNode, targetNode);
        checksum += foundPathCount;
    }
    auto endTime = chrono::steady_clock::now();
    double totalMilliseconds = chrono::duration<double, milli>(endTime - startTime).count();
    return totalMilliseconds / MEASUREMENT_REPEATS;
}

int main() {
    int numberOfNodes = NUMBER_OF_NODES;
    int startNode;
    int targetNode;

    cout << "Kezdo csucs (1-" << numberOfNodes << "): ";
    cin >> startNode;
    cout << "Cel csucs (1-" << numberOfNodes << "): ";
    cin >> targetNode;

    if (startNode < 1 || startNode > numberOfNodes || targetNode < 1 || targetNode > numberOfNodes) {
        cout << "Hibas adatok!" << endl;
        return 0;
    }

    buildGraphs();

    // a) BFS iranyitatlan grafon
    cout << "\na) BFS bejaras (iranyitatlan): ";
    bfsTraversal(numberOfNodes, undirectedGraph, startNode);
    printVisitOrder();

    // b) BFS iranyitott grafon
    cout << "\nb) BFS bejaras (iranyitott): ";
    bfsTraversal(numberOfNodes, directedGraph, startNode);
    printVisitOrder();

    // c) es e) iranyitott, sulyozott graf
    runPathSection("c) + e) Iranyitott, sulyozott graf", numberOfNodes,
        weightedDirectedGraph, true, startNode, targetNode);

    // d) iranyitatlan, sulyozott graf
    runPathSection("d) Iranyitatlan, sulyozott graf", numberOfNodes,
        weightedUndirectedGraph, false, startNode, targetNode);

    // bemelegites: mind a negy meres egyszer lefut, az eredmenyt eldobjuk
    measureTraversal(numberOfNodes, undirectedGraph, startNode);
    measureTraversal(numberOfNodes, directedGraph, startNode);
    measurePathSearch(numberOfNodes, weightedUndirectedGraph, startNode, targetNode);
    measurePathSearch(numberOfNodes, weightedDirectedGraph, startNode, targetNode);

    // valodi meresek
    double traversalUndirectedTime = measureTraversal(numberOfNodes, undirectedGraph, startNode);
    double traversalDirectedTime = measureTraversal(numberOfNodes, directedGraph, startNode);
    double pathSearchUndirectedTime = measurePathSearch(numberOfNodes, weightedUndirectedGraph, startNode, targetNode);
    double pathSearchDirectedTime = measurePathSearch(numberOfNodes, weightedDirectedGraph, startNode, targetNode);

    // az ms erteket szorozzuk 1000-rel, igy mikroszekundumot kapunk
    cout << fixed << setprecision(4);
    cout << "\nMERESEK (" << MEASUREMENT_REPEATS << " futas atlaga)" << endl;
    cout << "BFS bejaras, iranyitatlan:       " << traversalUndirectedTime * 1000.0 << " us" << endl;
    cout << "BFS bejaras, iranyitott:         " << traversalDirectedTime * 1000.0 << " us" << endl;
    cout << "Osszes utvonal, iranyitatlan:    " << pathSearchUndirectedTime * 1000.0 << " us" << endl;
    cout << "Osszes utvonal, iranyitott:      " << pathSearchDirectedTime * 1000.0 << " us" << endl;

    return 0;
}