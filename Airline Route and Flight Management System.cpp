
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

struct Edge {
    int from, to, cost;
};

// Add an undirected flight connection
void addFlight(vector<vector<pair<int, int>>>& graph,
               int from, int to, int cost) {
    graph[from].push_back({to, cost});
    graph[to].push_back({from, cost});
}

// BFS Traversal
void traverse(const vector<vector<pair<int, int>>>& graph,
              int start) {
    vector<bool> visited(graph.size(), false);
    queue<int> q;

    q.push(start);
    visited[start] = true;

    cout << "Reachable airports (BFS): ";

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << " ";

        for (auto [v, cost] : graph[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }

    cout << '\n';
}

// Dijkstra's Shortest Route Algorithm
void shortestRoutes(
    const vector<vector<pair<int, int>>>& graph, int src) {

    const int INF = INT_MAX;
    vector<int> dist(graph.size(), INF);

    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d != dist[u])
            continue;

        for (auto [v, cost] : graph[u]) {
            if (dist[u] != INF &&
                dist[u] + cost < dist[v]) {

                dist[v] = dist[u] + cost;
                pq.push({dist[v], v});
            }
        }
    }

    for (int i = 0; i < (int)dist.size(); i++) {
        cout << "Minimum route cost from " << src
             << " to " << i << " = "
             << (dist[i] == INF ? -1 : dist[i])
             << '\n';
    }
}

// Disjoint Set Union
struct DSU {
    vector<int> p, r;

    DSU(int n) : p(n), r(n, 0) {
        for (int i = 0; i < n; i++)
            p[i] = i;
    }

    int find(int x) {
        return p[x] == x ? x : p[x] = find(p[x]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return false;

        if (r[a] < r[b])
            swap(a, b);

        p[b] = a;

        if (r[a] == r[b])
            r[a]++;

        return true;
    }
};

// Kruskal's Minimum Spanning Tree
void kruskal(int n, vector<Edge> edges) {
    sort(edges.begin(), edges.end(),
         [](Edge a, Edge b) {
             return a.cost < b.cost;
         });

    DSU dsu(n);
    int total = 0;

    cout << "Minimum-cost flight network:\n";

    for (Edge e : edges) {
        if (dsu.unite(e.from, e.to)) {
            cout << e.from << " - " << e.to
                 << " : " << e.cost << '\n';

            total += e.cost;
        }
    }

    cout << "Total network cost: " << total << '\n';
}

int main() {
    int n, m;

    cout << "Number of airports and flight connections: ";
    cin >> n >> m;

    vector<vector<pair<int, int>>> graph(n);
    vector<Edge> edges;

    cout << "Enter connections: airport1 airport2 cost\n";

    for (int i = 0; i < m; i++) {
        int u, v, cost;
        cin >> u >> v >> cost;

        addFlight(graph, u, v, cost);
        edges.push_back({u, v, cost});
    }

    int source;

    cout << "Source airport: ";
    cin >> source;

    traverse(graph, source);
    shortestRoutes(graph, source);
    kruskal(n, edges);

    return 0;
}
