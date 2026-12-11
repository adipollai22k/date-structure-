
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

struct Edge {
    int u, v, w;
};

// Add an undirected edge
void addEdge(vector<vector<pair<int, int>>>& g,
             int u, int v, int w) {
    g[u].push_back({v, w});
    g[v].push_back({u, w});
}

// Breadth First Search
void bfs(const vector<vector<pair<int, int>>>& g, int start) {
    vector<bool> visited(g.size(), false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS: ";

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << " ";

        for (auto edge : g[u]) {
            if (!visited[edge.first]) {
                visited[edge.first] = true;
                q.push(edge.first);
            }
        }
    }

    cout << '\n';
}

// Depth First Search
void dfsVisit(const vector<vector<pair<int, int>>>& g,
              int u, vector<bool>& visited) {
    visited[u] = true;
    cout << u << " ";

    for (auto edge : g[u]) {
        if (!visited[edge.first]) {
            dfsVisit(g, edge.first, visited);
        }
    }
}

// Dijkstra's Shortest Path Algorithm
void dijkstra(const vector<vector<pair<int, int>>>& g,
              int source) {
    const int INF = INT_MAX;
    vector<int> dist(g.size(), INF);

    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d != dist[u])
            continue;

        for (auto edge : g[u]) {
            int v = edge.first;
            int w = edge.second;

            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    for (int i = 0; i < (int)dist.size(); i++) {
        cout << "Distance from " << source << " to " << i
             << ": "
             << (dist[i] == INF ? -1 : dist[i]) << '\n';
    }
}

// Prim's Minimum Spanning Tree
void prim(const vector<vector<pair<int, int>>>& g) {
    int n = g.size(), total = 0;
    vector<bool> used(n, false);

    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    pq.push({0, 0});

    while (!pq.empty()) {
        auto [w, u] = pq.top();
        pq.pop();

        if (used[u])
            continue;

        used[u] = true;
        total += w;

        for (auto [v, cost] : g[u]) {
            if (!used[v]) {
                pq.push({cost, v});
            }
        }
    }

    cout << "Prim MST total cost (if graph connected): "
         << total << '\n';
}

// Disjoint Set Union
struct DSU {
    vector<int> parent, rankValue;

    DSU(int n) : parent(n), rankValue(n, 0) {
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return false;

        if (rankValue[a] < rankValue[b])
            swap(a, b);

        parent[b] = a;

        if (rankValue[a] == rankValue[b])
            rankValue[a]++;

        return true;
    }
};

// Kruskal's Minimum Spanning Tree
void kruskal(int n, vector<Edge> edges) {
    sort(edges.begin(), edges.end(),
         [](Edge a, Edge b) {
             return a.w < b.w;
         });

    DSU dsu(n);
    int total = 0;

    cout << "Kruskal MST edges:\n";

    for (Edge e : edges) {
        if (dsu.unite(e.u, e.v)) {
            cout << e.u << " - " << e.v
                 << " : " << e.w << '\n';

            total += e.w;
        }
    }

    cout << "Total cost: " << total << '\n';
}

int main() {
    int n, m;

    cout << "Number of locations and roads: ";
    cin >> n >> m;

    vector<vector<pair<int, int>>> graph(n);
    vector<Edge> edges;

    cout << "Enter each road as: from to cost (vertices 0 to "
         << n - 1 << ")\n";

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        addEdge(graph, u, v, w);
        edges.push_back({u, v, w});
    }

    int start;

    cout << "Starting location: ";
    cin >> start;

    bfs(graph, start);

    vector<bool> visited(n, false);

    cout << "DFS: ";
    dfsVisit(graph, start, visited);
    cout << '\n';

    dijkstra(graph, start);
    prim(graph);
    kruskal(n, edges);

    return 0;
}
