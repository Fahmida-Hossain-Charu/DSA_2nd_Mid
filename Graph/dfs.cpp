#include <bits/stdc++.h>
using namespace std;

#define WHITE 0
#define GRAY 1
#define BLACK 2

int n, timeGlobal;
vector<vector<int>> adj;
vector<int> color, d, f, parent;

void DFSVisit(int u) {
    timeGlobal++;
    d[u] = timeGlobal;
    color[u] = GRAY;

    for (int v = 0; v < n; v++) {
        if (adj[u][v] == 1 && color[v] == WHITE) {
            parent[v] = u;
            DFSVisit(v);
        }
    }

    color[u] = BLACK;
    timeGlobal++;
    f[u] = timeGlobal;
}

void DFS() {
    color.assign(n, WHITE);
    d.assign(n, 0);
    f.assign(n, 0);
    parent.assign(n, -1);
    timeGlobal = 0;

    for (int u = 0; u < n; u++) {
        if (color[u] == WHITE)
            DFSVisit(u);
    }

    cout << "Vertex : discovery/finish times\n";
    for (int i = 0; i < n; i++) {
        cout << i << " : " << d[i] << "/" << f[i] << "\n";
    }
}

int main() {
    FILE* fp = fopen("GRAPH.TXT", "r");
    if (!fp) {
        cout << "File not found!" << endl;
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

    DFS();

    return 0;
}
