
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define N 10000
#define RUNS 100
#define MAX 64
#define ROWS 5
#define COLS 8

volatile unsigned long long checksum = 0;

// a) Binary tree traversals

typedef struct Node {
    int value;
    struct Node* left;
    struct Node* right;
} Node;

Node* createTree(Node* nodes, int n) {
    int i;

    for (i = 0; i < n; i++) {
        nodes[i].value = i + 1;

        if (2 * i + 1 < n)
            nodes[i].left = &nodes[2 * i + 1];
        else
            nodes[i].left = NULL;

        if (2 * i + 2 < n)
            nodes[i].right = &nodes[2 * i + 2];
        else
            nodes[i].right = NULL;
    }

    return &nodes[0];
}

unsigned long long inorder(Node* root) {
    if (root == NULL)
        return 0;

    return inorder(root->left)
        + root->value
        + inorder(root->right);
}

unsigned long long preorder(Node* root) {
    if (root == NULL)
        return 0;

    return root->value
        + preorder(root->left)
        + preorder(root->right);
}

unsigned long long postorder(Node* root) {
    if (root == NULL)
        return 0;

    return postorder(root->left)
        + postorder(root->right)
        + root->value;
}

double measureTime(unsigned long long (*function)(Node*), Node* root) {
    LARGE_INTEGER frequency, start, end;
    double total = 0;
    int i;

    QueryPerformanceFrequency(&frequency);

    for (i = 0; i < RUNS; i++) {
        QueryPerformanceCounter(&start);

        checksum += function(root);

        QueryPerformanceCounter(&end);

        total += (double)(end.QuadPart - start.QuadPart)
            * 1000.0 / frequency.QuadPart;
    }

    return total / RUNS;
}

// b-f) Graph operations

typedef struct {
    int n;
    int directed;
    int adj[MAX][MAX];
} Graph;

void initGraph(Graph* g, int n, int directed) {
    int i, j;

    g->n = n;
    g->directed = directed;

    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            g->adj[i][j] = 0;
        }
    }
}

void addEdge(Graph* g, int u, int v) {
    if (u < 0 || u >= g->n || v < 0 || v >= g->n)
        return;

    g->adj[u][v] = 1;

    if (!g->directed)
        g->adj[v][u] = 1;
}

// b) Cycle detection in undirected graphs

int dfsUndirected(Graph* g, int u, int parent, int visited[]) {
    int v;

    visited[u] = 1;

    for (v = 0; v < g->n; v++) {
        if (g->adj[u][v]) {
            if (!visited[v]) {
                if (dfsUndirected(g, v, u, visited))
                    return 1;
            }
            else if (v != parent) {
                return 1;
            }
        }
    }

    return 0;
}

int hasCycleUndirected(Graph* g) {
    int visited[MAX] = { 0 };
    int i;

    for (i = 0; i < g->n; i++) {
        if (!visited[i]) {
            if (dfsUndirected(g, i, -1, visited))
                return 1;
        }
    }

    return 0;
}

// b) Cycle detection in directed graphs

int dfsDirected(Graph* g, int u, int state[]) {
    int v;

    state[u] = 1;

    for (v = 0; v < g->n; v++) {
        if (g->adj[u][v]) {
            if (state[v] == 1)
                return 1;

            if (state[v] == 0) {
                if (dfsDirected(g, v, state))
                    return 1;
            }
        }
    }

    state[u] = 2;

    return 0;
}

int hasCycleDirected(Graph* g) {
    int state[MAX] = { 0 };
    int i;

    for (i = 0; i < g->n; i++) {
        if (state[i] == 0) {
            if (dfsDirected(g, i, state))
                return 1;
        }
    }

    return 0;
}

// c) Topological sorting of a DAG

void dfsTopo(Graph* g, int u, int visited[], int result[], int* index) {
    int v;

    visited[u] = 1;

    for (v = 0; v < g->n; v++) {
        if (g->adj[u][v] && !visited[v]) {
            dfsTopo(g, v, visited, result, index);
        }
    }

    result[(*index)++] = u;
}

int topologicalSort(Graph* g, int result[]) {
    int visited[MAX] = { 0 };
    int index = 0;
    int i;

    if (!g->directed || hasCycleDirected(g))
        return 0;

    for (i = 0; i < g->n; i++) {
        if (!visited[i]) {
            dfsTopo(g, i, visited, result, &index);
        }
    }

    for (i = 0; i < index / 2; i++) {
        int temp = result[i];
        result[i] = result[index - 1 - i];
        result[index - 1 - i] = temp;
    }

    return index;
}

// d) Find all simple paths between two vertices

void dfsPaths(
    Graph* g,
    int u,
    int destination,
    int visited[],
    int path[],
    int depth,
    int* count
) {
    int v, i;

    visited[u] = 1;
    path[depth] = u;
    depth++;

    if (u == destination) {
        (*count)++;

        printf("Path %d: ", *count);

        for (i = 0; i < depth; i++) {
            printf("%d", path[i]);

            if (i < depth - 1)
                printf(" -> ");
        }

        printf("\n");
    }
    else {
        for (v = 0; v < g->n; v++) {
            if (g->adj[u][v] && !visited[v]) {
                dfsPaths(g, v, destination, visited,
                    path, depth, count);
            }
        }
    }

    visited[u] = 0;
}

int findAllPaths(Graph* g, int source, int destination) {
    int visited[MAX] = { 0 };
    int path[MAX];
    int count = 0;

    if (source < 0 || source >= g->n ||
        destination < 0 || destination >= g->n)
        return 0;

    dfsPaths(g, source, destination, visited,
        path, 0, &count);

    return count;
}

// e) Flood Fill using DFS

HANDLE consoleHandle;

void setColor(char color) {
    WORD attribute = 7;

    switch (color) {
    case '.':
        attribute = 7;
        break;
    case '#':
        attribute = 8;
        break;
    case 'R':
        attribute = 12;
        break;
    case 'G':
        attribute = 10;
        break;
    case 'B':
        attribute = 9;
        break;
    }

    SetConsoleTextAttribute(consoleHandle, attribute);
}

void printGrid(char grid[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            setColor(grid[i][j]);
            printf("%c ", grid[i][j]);
        }

        printf("\n");
    }

    SetConsoleTextAttribute(consoleHandle, 7);
}

void floodFill(
    char grid[ROWS][COLS],
    int r,
    int c,
    char oldColor,
    char newColor,
    int* steps
) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS)
        return;

    if (grid[r][c] != oldColor)
        return;

    grid[r][c] = newColor;
    (*steps)++;

    printf("\nStep %d:\n", *steps);
    printGrid(grid);

    floodFill(grid, r - 1, c, oldColor, newColor, steps);
    floodFill(grid, r + 1, c, oldColor, newColor, steps);
    floodFill(grid, r, c - 1, oldColor, newColor, steps);
    floodFill(grid, r, c + 1, oldColor, newColor, steps);
}

// f) Graph visualization

void printGraph(Graph* g, const char* title) {
    int i, j;

    printf("\n===== %s =====\n", title);

    for (i = 0; i < g->n; i++) {
        printf("%d: ", i);

        for (j = 0; j < g->n; j++) {
            if (g->adj[i][j])
                printf("%d ", j);
        }

        printf("\n");
    }
}

// Main

int main() {
    Node* nodes;
    Node* root;

    double inorderTime;
    double preorderTime;
    double postorderTime;

    Graph ug, dg, dag, pg;

    int topo[MAX];
    int topoLength;
    int paths;
    int i, steps;

    char grid[ROWS][COLS] = {
        { '.', '.', '.', '.', '#', '.', '.', '.' },
        { '.', '#', '.', '.', '#', '.', '#', '.' },
        { '.', '#', '.', '.', '.', '.', '#', '.' },
        { '.', '.', '.', '#', '.', '.', '.', '.' },
        { '#', '.', '.', '.', '.', '#', '.', '.' }
    };

    consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

    // a) Binary tree traversals

    printf("===== a) Binary Tree Traversals =====\n\n");

    nodes = (Node*)malloc(N * sizeof(Node));

    if (nodes == NULL) {
        printf("Memory allocation error!\n");
        return 1;
    }

    root = createTree(nodes, N);

    inorderTime = measureTime(inorder, root);
    preorderTime = measureTime(preorder, root);
    postorderTime = measureTime(postorder, root);

    printf("Number of nodes: %d\n", N);
    printf("Number of runs: %d\n\n", RUNS);

    printf("Inorder time:   %.6f ms\n", inorderTime);
    printf("Preorder time:  %.6f ms\n", preorderTime);
    printf("Postorder time: %.6f ms\n", postorderTime);

    free(nodes);

    // b) Cycle detection

    printf("\n===== b) Cycle Detection =====\n");

    initGraph(&ug, 4, 0);

    addEdge(&ug, 0, 1);
    addEdge(&ug, 1, 2);
    addEdge(&ug, 2, 0);
    addEdge(&ug, 2, 3);

    printf("Undirected graph contains cycle: %s\n",
        hasCycleUndirected(&ug) ? "YES" : "NO");

    initGraph(&dg, 4, 1);

    addEdge(&dg, 0, 1);
    addEdge(&dg, 1, 2);
    addEdge(&dg, 2, 0);
    addEdge(&dg, 2, 3);

    printf("Directed graph contains cycle: %s\n",
        hasCycleDirected(&dg) ? "YES" : "NO");

    // c) DAG and topological sorting

    printf("\n===== c) DAG Topological Sorting =====\n");

    initGraph(&dag, 6, 1);

    addEdge(&dag, 5, 2);
    addEdge(&dag, 5, 0);
    addEdge(&dag, 4, 0);
    addEdge(&dag, 4, 1);
    addEdge(&dag, 2, 3);
    addEdge(&dag, 3, 1);

    topoLength = topologicalSort(&dag, topo);

    if (topoLength > 0) {
        printf("The graph is a DAG.\n");
        printf("Topological order: ");

        for (i = 0; i < topoLength; i++)
            printf("%d ", topo[i]);

        printf("\n");
    }
    else {
        printf("The graph is not a DAG.\n");
    }

    // d) All paths between two vertices

    printf("\n===== d) All Paths (0 -> 4) =====\n");

    initGraph(&pg, 5, 1);

    addEdge(&pg, 0, 1);
    addEdge(&pg, 0, 2);
    addEdge(&pg, 1, 3);
    addEdge(&pg, 2, 3);
    addEdge(&pg, 2, 4);
    addEdge(&pg, 3, 4);

    paths = findAllPaths(&pg, 0, 4);

    printf("Number of paths: %d\n", paths);

    // e) Flood Fill

    printf("\n===== e) Flood Fill DFS =====\n");

    steps = 0;

    printf("Initial grid:\n");
    printGrid(grid);

    printf("\nFlood Fill starting at (0,0):\n");

    floodFill(grid, 0, 0, '.', 'R', &steps);

    printf("\nTotal steps: %d\n", steps);

    // f) Graph visualization

    printf("\n===== f) Graph Visualization =====\n");

    printGraph(&dag, "DAG");

    printf("\nProgram finished successfully.\n");

    return 0;
}
