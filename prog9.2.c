#include <stdio.h>

#define MAX 20 // Maximum number of vertices

int adj[MAX][MAX]; // Adjacency matrix
int visited[MAX];  // Array to track visited vertices

// Recursive Depth-First Search function
void dfs(int vertex, int n) {
    visited[vertex] = 1; // Mark current vertex as visited
    printf("%d  ", vertex);

    // Explore all unvisited adjacent vertices
    for (int i = 0; i < n; i++) {
        if (adj[vertex][i] == 1 && visited[i] == 0) {
            dfs(i, n);
        }
    }
}

int main() {
    int n, visitedCount = 0;

    printf("Enter the number of vertices (1 to %d): ", MAX);
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("\nEnter the adjacency matrix (%d x %d):\n", n, n);
    printf("(Enter 1 if an edge exists between vertices, 0 otherwise)\n");
    for (int i = 0; i < n; i++) {
        visited[i] = 0; // Initialize visited array
        for (int j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    // Start DFS traversal from vertex 0
    printf("\nDFS Traversal starting from vertex 0:\n");
    dfs(0, n);
    printf("\n");

    // Count how many vertices were visited during DFS
    for (int i = 0; i < n; i++) {
        if (visited[i] == 1) {
            visitedCount++;
        }
    }

    // Check if all vertices were reached
    printf("\nConnectivity Status:\n");
    if (visitedCount == n) {
        printf("The given graph IS CONNECTED (all %d vertices are reachable).\n", n);
    } else {
        printf("The given graph IS NOT CONNECTED (only %d out of %d vertices are reachable).\n", visitedCount, n);
    }

    return 0;
}
