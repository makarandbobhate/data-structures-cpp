// assignment_13_smart_city_road_navigation.cpp
// Assignment 13: Smart City Road Navigation and Connectivity System (Unit V)
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <climits>
#include <algorithm>
using namespace std;
struct Edge {
    int u, v, weight;
};
// Disjoint Set Union (Union-Find) for Kruskal's MST
class DSU {
    vector<int> parent, rnk;
public:
    DSU(int n) : parent(n), rnk(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        return (parent[x] == x) ? x : (parent[x] = find(parent[x]));
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rnk[a] < rnk[b]) swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b]) rnk[a]++;
        return true;
    }
};
// Divide & Conquer Merge Sort for Graph Edges (used by Kruskal's Algorithm)
void mergeEdges(vector<Edge>& e, int l, int m, int r) {
    vector<Edge> L(e.begin() + l, e.begin() + m + 1);
    vector<Edge> R(e.begin() + m + 1, e.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while (i < (int)L.size() && j < (int)R.size())
        e[k++] = (L[i].weight <= R[j].weight) ? L[i++] : R[j++];
    while (i < (int)L.size()) e[k++] = L[i++];
    while (j < (int)R.size()) e[k++] = R[j++];
}
void mergeSortEdges(vector<Edge>& e, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSortEdges(e, l, m);
        mergeSortEdges(e, m + 1, r);
        mergeEdges(e, l, m, r);
    }
}
class SmartCityGraph {
    int V;
    vector<string> names;
    vector<vector<pair<int, int>>> adj;
    vector<Edge> edges;
    void dfsUtil(int u, vector<bool>& vis) {
        vis[u] = true;
        cout << names[u] << " -> ";
        for (auto& nb : adj[u])
            if (!vis[nb.first]) dfsUtil(nb.first, vis);
    }
public:
    SmartCityGraph(vector<string> locations) : V(locations.size()), names(locations), adj(V) {}
    void addRoad(int u, int v, int km) {
        adj[u].push_back({v, km});
        adj[v].push_back({u, km});
        edges.push_back({u, v, km});
    }
    void bfs(int start) {
        vector<bool> vis(V, false);
        queue<int> q;
        vis[start] = true; q.push(start);
        cout << "BFS from " << names[start] << ": ";
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << names[u] << " -> ";
            for (auto& nb : adj[u]) {
                if (!vis[nb.first]) { vis[nb.first] = true; q.push(nb.first); }
            }
        }
        cout << "END\n";
    }
    void dfs(int start) {
        vector<bool> vis(V, false);
        cout << "DFS from " << names[start] << ": ";
        dfsUtil(start, vis);
        cout << "END\n";
    }
    void dijkstra(int src, int dest) {
        vector<int> dist(V, INT_MAX), parent(V, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        dist[src] = 0;
        pq.push({0, src});
        while (!pq.empty()) {
            int d = pq.top().first, u = pq.top().second;
            pq.pop();
            if (d > dist[u]) continue;
            for (auto& nb : adj[u]) {
                int v = nb.first, w = nb.second;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
        cout << "\n=== Dijkstra Shortest Path (" << names[src] << " -> " << names[dest] << ") ===\n";
        if (dist[dest] == INT_MAX) { cout << "Unreachable.\n"; return; }
        vector<int> path;
        for (int cur = dest; cur != -1; cur = parent[cur]) path.push_back(cur);
        reverse(path.begin(), path.end());
        cout << "Route: ";
        for (int i = 0; i < (int)path.size(); i++)
            cout << names[path[i]] << (i + 1 < (int)path.size() ? " -> " : "");
        cout << "\nTotal Distance: " << dist[dest] << " km\n";
    }
    void kruskalMST() {
        vector<Edge> sorted = edges;
        if (!sorted.empty()) mergeSortEdges(sorted, 0, sorted.size() - 1);
        DSU dsu(V);
        int totalCost = 0;
        cout << "\n=== Minimum-Cost Road Network (Kruskal's MST - Greedy + Merge Sort) ===\n";
        for (auto& e : sorted) {
            if (dsu.unite(e.u, e.v)) {
                cout << "Road: " << names[e.u] << " -- " << names[e.v] << " (" << e.weight << " km)\n";
                totalCost += e.weight;
            }
        }
        cout << "Minimum Total Road Length: " << totalCost << " km\n";
    }
};
int main() {
    SmartCityGraph city({"MIT-Campus", "Hadapsar", "Station", "Swargate", "Airport", "IT-Park"});
    city.addRoad(0, 1, 8);  // MIT-Campus - Hadapsar
    city.addRoad(0, 4, 18); // MIT-Campus - Airport
    city.addRoad(1, 2, 10); // Hadapsar - Station
    city.addRoad(1, 3, 7);  // Hadapsar - Swargate
    city.addRoad(2, 3, 5);  // Station - Swargate
    city.addRoad(2, 4, 9);  // Station - Airport
    city.addRoad(4, 5, 6);  // Airport - IT-Park
    city.addRoad(2, 5, 14); // Station - IT-Park
    city.bfs(0);
    city.dfs(0);
    city.dijkstra(0, 5);
    city.kruskalMST();
    return 0;
}
