#include <bits/stdc++.h>
using namespace std;

#define WHITE 0
#define GRAY 1
#define BLACK 2

int n;
vector<vector<int>> adj;

void BFS(int startNode) {
    vector<int> color(n, WHITE);
    vector<int> dist(n, INT_MAX);
    vector<int> parent(n, -1);

    queue<int> q;
    color[startNode] = GRAY;
    dist[startNode] = 0;
    q.push(startNode);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 0; v < n; v++) {
            if (adj[u][v] == 1 && color[v] == WHITE) {
                color[v] = GRAY;
                dist[v] = dist[u] + 1;
                parent[v] = u;
                q.push(v);
            }
        }
        color[u] = BLACK;
    }

    cout << "BFS from node " << startNode << ":\n";
    for (int i = 0; i < n; i++) {
        if (dist[i] == INT_MAX)
            cout << i << " is not reachable from " << startNode << "\n";
        else
            cout << i << " : Distance = " << dist[i] << ", Parent = " << parent[i] << "\n";
    }
    cout << "----------------------\n";
}

int main() {
    FILE* fp = fopen("GRAPH.TXT", "r");
    if (!fp) {
        cout << "File not found!\n";
        return 1;
    }

    fscanf(fp, "%d", &n);
    adj.assign(n, vector<int>(n, 0));

    int edges;
    fscanf(fp, "%d", &edges);

    for (int i = 0; i < edges; i++) {
        int a, b;
        fscanf(fp, "%d %d", &a, &b);
        adj[a][b] = 1;
    }
    fclose(fp);

    for (int start = 0; start < n; start++) {
        BFS(start);
    }

    return 0;
}
