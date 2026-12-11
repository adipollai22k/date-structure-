
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

struct Edge {
    int u, v, cost;
};

// Add an undirected road
void addRoad(vector<vector<pair<int, int>>>& graph,
             int u, int v, int cost) {
    graph[u].push_back({v, cost});
    graph[v].push_back({u, cost});
}

// BFS - Find reachable delivery locations
void findReachable(
    const vector<vector<pair<int, int>>>& graph, int start) {

    vector<bool> visited(graph.size(), false);
    queue<int> q;

    q.push(start);
    visited[start] = true;

    cout << "Reachable delivery locations: ";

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

// Dijkstra - Find shortest delivery route
void shortestDeliveryRoute(
    const vector<vector<pair<int, int>>>& graph,
    int source, int destination) {

    const int INF = INT_MAX;
    int n = graph.size();

    vector<int> dist(n, INF), parent(n, -1);

    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d != dist[u])
            continue;

        for (auto [v, cost] : graph[u]) {
            if (dist[u] != INF &&
                dist[u] + cost < dist[v]) {

                dist[v] = dist[u] + cost;
                parent[v] = u;

                pq.push({dist[v], v});
            }
        }
    }

    if (dist[destination] == INF) {
        cout << "No route is available.\n";
        return;
    }

    vector<int> path;

    for (int v = destination; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());

    cout << "Shortest route: ";

    for (int v : path)
        cout << v << " ";

    cout << "\nTotal delivery cost/distance: "
         << dist[destination] << '\n';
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

// Kruskal - Minimum Cost Network
void minimumCostNetwork(int n, vector<Edge> edges) {
    sort(edges.begin(), edges.end(),
         [](Edge a, Edge b) {
             return a.cost < b.cost;
         });

    DSU dsu(n);
    int total = 0;

    cout << "Minimum-cost delivery network (Kruskal):\n";

    for (Edge e : edges) {
        if (dsu.unite(e.u, e.v)) {
            cout << e.u << " - " << e.v
                 << " : " << e.cost << '\n';

            total += e.cost;
        }
    }

    cout << "Total network cost: " << total << '\n';
}

int main() {
    int n, m;

    cout << "Number of delivery locations and roads: ";
    cin >> n >> m;

    vector<vector<pair<int, int>>> graph(n);
    vector<Edge> edges;

    cout << "Enter each road: location1 location2 distance/cost\n";

    for (int i = 0; i < m; i++) {
        int u, v, cost;
        cin >> u >> v >> cost;

        addRoad(graph, u, v, cost);
        edges.push_back({u, v, cost});
    }

    int warehouse, destination;

    cout << "Warehouse/source location: ";
    cin >> warehouse;

    cout << "Destination location: ";
    cin >> destination;

    findReachable(graph, warehouse);

    shortestDeliveryRoute(graph, warehouse, destination);

    minimumCostNetwork(n, edges);

    return 0;
}
