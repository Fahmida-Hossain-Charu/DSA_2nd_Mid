#include <stdio.h>

#define MAX 100

int main() {
    FILE *fin = fopen("GRAPH.TXT", "r");
    if (fin == NULL) {
        printf("Error opening input.txt\n");
        return 1;
    }

    int N, M;
    fscanf(fin, "%d", &N);
    fscanf(fin, "%d", &M);

    int undirectedAdj[MAX][MAX] = {0};
    int directedAdj[MAX][MAX] = {0};
    int inDegree[MAX] = {0};
    int outDegree[MAX] = {0};

    for (int i = 0; i < M; i++) {
        int u, v;
        fscanf(fin, "%d %d", &u, &v);
        
        undirectedAdj[u-1][v-1] = 1;
        undirectedAdj[v-1][u-1] = 1;

        directedAdj[u-1][v-1] = 1;

        
        outDegree[u-1]++;
        inDegree[v-1]++;
    }

    fclose(fin);

  
    printf("Adjacency Matrix (Undirected):\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", undirectedAdj[i][j]);
        }
        printf("\n");
    }

    
    printf("\nIn-degree and Out-degree (Directed):\n");
    for (int i = 0; i < N; i++) {
        printf("Node %d: In-degree = %d\n", i+1, inDegree[i]);
    }

    int queue[MAX];
    int front = 0, rear = 0;

    printf("\nNodes with in-degree 0:\n");
    for (int i = 0; i < N; i++) {
        if (inDegree[i] == 0) {
            printf("%d ", i+1);
            queue[rear++] = i;
        }
    }
    printf("\n");
    


    printf("\nProcessing nodes with in-degree 0:\n");
    while (front < rear) {
        int node = queue[front++];
        printf("Node %d points to: ", node+1);

        int hasAdj = 0;
        for (int j = 0; j < N; j++) {
            if (directedAdj[node][j] == 1) {
                printf("%d ", j+1);
                hasAdj = 1;
            }
        }
        if (!hasAdj) {
            printf("No adjacent nodes");
        }
        printf("\n");
    }


    return 0;
}