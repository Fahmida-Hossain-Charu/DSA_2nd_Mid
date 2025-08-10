#include <stdio.h>

#define MAX 100
int queue[MAX], front = -1, rear = -1;
int visited[MAX], dist[MAX];

void enqueue(int v) {
    if (rear == MAX - 1) return;
    if (front == -1) front = 0;
    queue[++rear] = v;
}

int dequeue() {
    if (front == -1 || front > rear) return -1;
    return queue[front++];
}

void bfs(int adj[MAX][MAX], int n, int start) {
    int i, u;
    for (i = 0; i < n; i++) {
        visited[i] = 0;
        dist[i] = -1;
    }

    enqueue(start);
    visited[start] = 1;
    dist[start] = 0;

    while (front <= rear) {
        u = dequeue();
        for (i = 0; i < n; i++) {
            if (adj[u][i] && !visited[i]) {
                visited[i] = 1;
                dist[i] = dist[u] + 1;
                enqueue(i);
            }
        }
    }
}

int main() {
    int n, i, j, start;
    int adj[MAX][MAX];

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    printf("Enter starting vertex (0 to %d): ", n - 1);
    scanf("%d", &start);

    bfs(adj, n, start);

    printf("Shortest distances from vertex %d:\n", start);
    for (i = 0; i < n; i++) {
        printf("To %d: %d\n", i, dist[i]);
    }

    return 0;
}
