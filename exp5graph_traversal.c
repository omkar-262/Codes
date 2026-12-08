#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 20

// Global Variables
int adj[MAX_VERTICES][MAX_VERTICES];
int visited[MAX_VERTICES];
int n; // Number of vertices

// Queue variables for BFS
int queue[MAX_VERTICES];
int front = -1, rear = -1;

// Function to reset visited array before each traversal
void resetVisited() {
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }
}

// Queue functions for BFS
void enqueue(int vertex) {
    if (rear == MAX_VERTICES - 1) return;
    if (front == -1) front = 0;
    queue[++rear] = vertex;
}

int dequeue() {
    if (front == -1 || front > rear) return -1;
    return queue[front++];
}

int isQueueEmpty() {
    return (front == -1 || front > rear);
}

// Depth First Search (DFS) implementation
void DFS(int j) {
    printf("%d ", j);     // Print current node
    visited[j] = 1;       // Mark node j as visited
    
    // Find out nearest node corresponding to j
    for (int i = 0; i < n; i++) {
        if (adj[j][i] == 1 && !visited[i]) {
            DFS(i);       // Recursive call for adjacent unvisited nodes
        }
    }
}

// Breadth First Search (BFS) implementation
void BFS(int startNode) {
    front = -1; rear = -1; // Reset queue
    enqueue(startNode);
    visited[startNode] = 1;
    
    while (!isQueueEmpty()) {
        int v = dequeue();
        printf("%d ", v);
        
        // For i is 0 to n
        for (int i = 0; i < n; i++) {
            if (adj[v][i] == 1 && !visited[i]) {
                enqueue(i);
                visited[i] = 1;
            }
        }
    }
}

int main() {
    int choice, startNode;

    printf("=== Graph Traversal (DFS & BFS) ===\n");
    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    printf("Enter the adjacency matrix (%dx%d):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    do {
        printf("\n--- Main Menu ---\n");
        printf("1. Depth First Search (DFS)\n");
        printf("2. Breadth First Search (BFS)\n");
        printf("3. Exit\n");
        printf("Ask user to enter the choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Accept starting node index j: ");
                scanf("%d", &startNode);
                if (startNode >= 0 && startNode < n) {
                    resetVisited();
                    printf("DFS Traversal Output: [ ");
                    DFS(startNode);
                    printf("]\n");
                } else {
                    printf("Invalid starting node!\n");
                }
                break;
            case 2:
                printf("Accept starting node index j: ");
                scanf("%d", &startNode);
                if (startNode >= 0 && startNode < n) {
                    resetVisited();
                    printf("BFS Traversal Output: [ ");
                    BFS(startNode);
                    printf("]\n");
                } else {
                    printf("Invalid starting node!\n");
                }
                break;
            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 3);

    return 0;
}