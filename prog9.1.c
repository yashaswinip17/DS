#include <stdio.h>
#include <stdlib.h>

#define MAX 20 // Maximum number of vertices

int adj[MAX][MAX]; // Adjacency matrix
int visited[MAX];  // Array to track visited vertices
int queue[MAX];    // Queue for BFS
int front = -1, rear = -1;

// Enqueue operation
void enqueue(int vertex) {
    if (rear == MAX - 1) {
        return;
    }
    if (front == -1) {
        front = 0;
    }
    queue[++rear] = vertex;
}

// Dequeue operation
int dequeue() {
    if (front == -1 || front > rear) {
        return -1;
    }
    return queue[front++];
}

// Breadth-First Search traversal starting from 'startVertex'
void bfs(int startVertex, int n) {
    int currentVertex;

    // Initialize visited array to 0 (unvisited)
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    // Reset queue pointers
    front = rear = -1;

    // Mark starting vertex as visited and enqueue it
    visited[startVertex] = 1;
    enqueue(startVertex);

    printf("\nBFS Traversal starting from vertex %d:\n", startVertex);

    while (front != -1 && front <= rear) {
        currentVertex = dequeue();
        printf("%d  ", currentVertex);

        // Explore all adjacent vertices of currentVertex
        for (int i = 0; i < n; i++) {
            if (adj[currentVertex][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                enqueue(i);
            }
        }
    }
    printf("\n");
}

int main() {
    int n, startVertex;

    printf("Enter the number of vertices (1 to %d): ", MAX);
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("\nEnter the adjacency matrix (%d x %d):\n", n, n);
    printf("(Enter 1 if an edge exists between vertices, 0 otherwise)\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    printf("\nEnter the starting vertex (0 to %d): ", n - 1);
    scanf("%d", &startVertex);

    if (startVertex < 0 || startVertex >= n) {
        printf("Invalid starting vertex.\n");
        return 1;
    }

    bfs(startVertex, n);

    return 0;
}
