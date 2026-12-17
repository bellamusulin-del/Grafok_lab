
package com.mycompany.mavenproject3;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Queue;

public class Main {

    static final int N = 10000;
    static final int RUNS = 100;
    static final int MAX = 64;

    static int[][] graph = new int[MAX][MAX];
    static int graphSize = 0;
    static boolean directed = false;

    static class Node {
        int value;
        Node left;
        Node right;

        Node(int value) {
            this.value = value;
            this.left = null;
            this.right = null;
        }
    }

    interface Traversal {
        long execute(Node node);
    }

    // A) Binary tree

    static Node createTree(int n) {
        Node[] nodes = new Node[n];

        for (int i = 0; i < n; i++) {
            nodes[i] = new Node(i + 1);
        }

        for (int i = 0; i < n; i++) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < n) {
                nodes[i].left = nodes[left];
            }

            if (right < n) {
                nodes[i].right = nodes[right];
            }
        }

        return nodes[0];
    }

    static long inorder(Node node) {
        if (node == null) {
            return 0;
        }

        long sum = 0;
        sum += inorder(node.left);
        sum += node.value;
        sum += inorder(node.right);

        return sum;
    }

    static long preorder(Node node) {
        if (node == null) {
            return 0;
        }

        long sum = node.value;
        sum += preorder(node.left);
        sum += preorder(node.right);

        return sum;
    }

    static long postorder(Node node) {
        if (node == null) {
            return 0;
        }

        long sum = 0;
        sum += postorder(node.left);
        sum += postorder(node.right);
        sum += node.value;

        return sum;
    }

    static void measureTraversal(String name, Traversal traversal, Node root) {
        long checksum = 0;

        for (int i = 0; i < 10; i++) {
            checksum += traversal.execute(root);
        }

        long start = System.nanoTime();

        for (int i = 0; i < RUNS; i++) {
            checksum += traversal.execute(root);
        }

        long end = System.nanoTime();

        double average = (end - start) / 1_000_000.0 / RUNS;

        System.out.printf("%s: %.4f ms%n", name, average);
        System.out.println("Checksum: " + checksum);
    }

    // Graph functions

    static void clearGraph(int size, boolean isDirected) {
        graphSize = size;
        directed = isDirected;

        for (int i = 0; i < MAX; i++) {
            Arrays.fill(graph[i], 0);
        }
    }

    static void addEdge(int u, int v) {
        graph[u][v] = 1;

        if (!directed) {
            graph[v][u] = 1;
        }
    }

    // B) Cycle detection

    static void createUndirectedGraph() {
        clearGraph(4, false);

        addEdge(0, 1);
        addEdge(1, 2);
        addEdge(2, 0);
        addEdge(2, 3);
    }

    static void createDirectedGraph() {
        clearGraph(4, true);

        addEdge(0, 1);
        addEdge(1, 2);
        addEdge(2, 0);
        addEdge(2, 3);
    }

    static boolean undirectedDFS(int node, int parent, boolean[] visited) {
        visited[node] = true;

        for (int i = 0; i < graphSize; i++) {
            if (graph[node][i] == 1) {
                if (!visited[i]) {
                    if (undirectedDFS(i, node, visited)) {
                        return true;
                    }
                } else if (i != parent) {
                    return true;
                }
            }
        }

        return false;
    }

    static boolean hasUndirectedCycle() {
        boolean[] visited = new boolean[graphSize];

        for (int i = 0; i < graphSize; i++) {
            if (!visited[i]) {
                if (undirectedDFS(i, -1, visited)) {
                    return true;
                }
            }
        }

        return false;
    }

    static boolean directedDFS(int node, int[] state) {
        state[node] = 1;

        for (int i = 0; i < graphSize; i++) {
            if (graph[node][i] == 1) {
                if (state[i] == 1) {
                    return true;
                }

                if (state[i] == 0) {
                    if (directedDFS(i, state)) {
                        return true;
                    }
                }
            }
        }

        state[node] = 2;
        return false;
    }

    static boolean hasDirectedCycle() {
        int[] state = new int[graphSize];

        for (int i = 0; i < graphSize; i++) {
            if (state[i] == 0) {
                if (directedDFS(i, state)) {
                    return true;
                }
            }
        }

        return false;
    }

    // C) Topological sorting

    static void createDAG() {
        clearGraph(6, true);

        addEdge(0, 1);
        addEdge(0, 2);
        addEdge(1, 3);
        addEdge(2, 3);
        addEdge(3, 4);
        addEdge(4, 5);
    }

    static void topologicalSort() {
        int[] indegree = new int[graphSize];

        for (int i = 0; i < graphSize; i++) {
            for (int j = 0; j < graphSize; j++) {
                if (graph[i][j] == 1) {
                    indegree[j]++;
                }
            }
        }

        Queue<Integer> queue = new ArrayDeque<>();

        for (int i = 0; i < graphSize; i++) {
            if (indegree[i] == 0) {
                queue.add(i);
            }
        }

        List<Integer> result = new ArrayList<>();

        while (!queue.isEmpty()) {
            int node = queue.remove();
            result.add(node);

            for (int i = 0; i < graphSize; i++) {
                if (graph[node][i] == 1) {
                    indegree[i]--;

                    if (indegree[i] == 0) {
                        queue.add(i);
                    }
                }
            }
        }

        if (result.size() != graphSize) {
            System.out.println("The graph contains a cycle.");
            return;
        }

        System.out.println("Topological order:");

        for (int node : result) {
            System.out.print(node + " ");
        }

        System.out.println();
    }

    // D) All paths between two nodes

    static void createPathGraph() {
        clearGraph(5, false);

        addEdge(0, 1);
        addEdge(0, 2);
        addEdge(1, 3);
        addEdge(2, 3);
        addEdge(1, 2);
        addEdge(3, 4);
    }

    static void findPathsDFS(int node, int end,
                             boolean[] visited, List<Integer> path) {

        visited[node] = true;
        path.add(node);

        if (node == end) {
            for (int i = 0; i < path.size(); i++) {
                System.out.print(path.get(i));

                if (i < path.size() - 1) {
                    System.out.print(" -> ");
                }
            }

            System.out.println();
        } else {
            for (int i = 0; i < graphSize; i++) {
                if (graph[node][i] == 1 && !visited[i]) {
                    findPathsDFS(i, end, visited, path);
                }
            }
        }

        path.remove(path.size() - 1);
        visited[node] = false;
    }

    static void findAllPaths(int start, int end) {
        boolean[] visited = new boolean[graphSize];
        List<Integer> path = new ArrayList<>();

        System.out.println("Paths from " + start + " to " + end + ":");

        findPathsDFS(start, end, visited, path);
    }

    // E) Flood Fill

    static void printGrid(char[][] grid) {
        for (int i = 0; i < grid.length; i++) {
            for (int j = 0; j < grid[i].length; j++) {
                System.out.print(grid[i][j] + " ");
            }

            System.out.println();
        }

        System.out.println();
    }

    static void floodFill(char[][] grid, int row, int col,
                          char oldColor, char newColor) {

        int rows = grid.length;
        int cols = grid[0].length;

        if (row < 0 || row >= rows || col < 0 || col >= cols) {
            return;
        }

        if (grid[row][col] != oldColor) {
            return;
        }

        grid[row][col] = newColor;

        printGrid(grid);

        floodFill(grid, row - 1, col, oldColor, newColor);
        floodFill(grid, row + 1, col, oldColor, newColor);
        floodFill(grid, row, col - 1, oldColor, newColor);
        floodFill(grid, row, col + 1, oldColor, newColor);
    }

    // F) Graph display

    static void displayGraph() {
        System.out.println("Adjacency matrix:");

        for (int i = 0; i < graphSize; i++) {
            for (int j = 0; j < graphSize; j++) {
                System.out.print(graph[i][j] + " ");
            }

            System.out.println();
        }

        System.out.println("\nGraph connections:");

        for (int i = 0; i < graphSize; i++) {
            System.out.print(i + ": ");

            for (int j = 0; j < graphSize; j++) {
                if (graph[i][j] == 1) {
                    System.out.print(j + " ");
                }
            }

            System.out.println();
        }
    }

    // MAIN

    public static void main(String[] args) {

        System.out.println("===== A) Binary tree DFS =====");

        Node root = createTree(N);

        measureTraversal("Inorder", Main::inorder, root);
        measureTraversal("Preorder", Main::preorder, root);
        measureTraversal("Postorder", Main::postorder, root);

        System.out.println("\n===== B) Cycle detection =====");

        createUndirectedGraph();

        System.out.println("Undirected graph has cycle: "
                + hasUndirectedCycle());

        createDirectedGraph();

        System.out.println("Directed graph has cycle: "
                + hasDirectedCycle());

        System.out.println("\n===== C) Topological sorting =====");

        createDAG();
        topologicalSort();

        System.out.println("\n===== D) All paths between two nodes =====");

        createPathGraph();
        findAllPaths(0, 4);

        System.out.println("\n===== E) Flood Fill =====");

        char[][] grid = {
            {'R', 'R', 'G', 'G', 'B'},
            {'R', 'R', 'G', 'B', 'B'},
            {'G', 'G', 'G', 'B', 'B'},
            {'Y', 'Y', 'G', 'G', 'B'},
            {'Y', 'Y', 'Y', 'G', 'G'}
        };

        System.out.println("Original grid:");
        printGrid(grid);

        System.out.println("Flood Fill:");
        floodFill(grid, 0, 0, 'R', 'P');

        System.out.println("\n===== F) Graph display =====");

        createPathGraph();
        displayGraph();
    }
}
