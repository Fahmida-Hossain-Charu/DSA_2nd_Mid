#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    queue<int> q;

    FILE* fp = fopen("GRAPH.TXT", "r");
    if (fp == NULL) {
        cout << "File not found!" << endl;
        return 1;
    }

    fscanf(fp, "%d", &n);

    int arr[n][n];
    memset(arr, 0, sizeof(arr));

    int edges;
    fscanf(fp, "%d", &edges);

    for (int i = 0; i < edges; i++) {
        int a, b;
        fscanf(fp, "%d %d", &a, &b);
        arr[a][b] = 1;
    }

    int inDegree[n];
    memset(inDegree, 0, sizeof(inDegree));

    // Compute in-degree of each vertex
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (arr[j][i] == 1) {
                inDegree[i]++;
            }
        }
    }

    // Enqueue vertices with zero in-degree
    for (int i = 0; i < n; i++) {
        if (inDegree[i] == 0) {
            q.push(i);
        }
    }

    vector<int> topOrder;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topOrder.push_back(u);

        // Remove all edges from u and update in-degree
        for (int v = 0; v < n; v++) {
            if (arr[u][v] == 1) {
                arr[u][v] = 0;
                inDegree[v]--;
                if (inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
    }

    // Check for cycle
    if ((int)topOrder.size() != n) {
        cout << "Graph has a cycle; topological sort not possible.\n";
        return 1;
    }

    cout << "Topological Order:\n";
    for (int node : topOrder) {
        cout << node << " ";
    }
    cout << endl;

    fclose(fp);
    return 0;
}
