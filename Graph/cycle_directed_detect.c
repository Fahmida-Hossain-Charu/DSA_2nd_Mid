#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int adj[MAX][MAX];
int visited[MAX], recStack[MAX];
int V;

int dfs(int v) {
    visited[v] = 1;
    recStack[v] = 1;
    for (int i = 0; i < V; i++) {
        if (adj[v][i]) {
            if (!visited[i] && dfs(i))
                return 1;
            else if (recStack[i])
                return 1;
        }
    }
    recStack[v] = 0;
    return 0;
}

int main() {
    int E, u, v;
    printf("Enter vertices and edges: ");
    scanf("%d %d", &V, &E);

    for (int i = 0; i < E; i++) {
        scanf("%d %d", &u, &v);
        adj[u][v] = 1;
    }

    for (int i = 0; i < V; i++) {
        if (!visited[i]) {
            if (dfs(i)) {
                printf("Cycle found\n");
                return 0;
            }
        }
    }
    printf("No cycle\n");
    return 0;
}
