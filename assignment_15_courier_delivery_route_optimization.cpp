// assignment_15_courier_delivery_route_optimization.cpp
// Assignment 15: Courier Delivery Route Optimization System (Unit V)
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <climits>
#include <algorithm>
#include <iomanip>
using namespace std;
struct RouteEdge {
    int u, v, cost;
};
struct Parcel {
    string id;
    double weightKg;
    double priorityValue;
};
class UnionFind {
    vector<int> p, r;
public:
    UnionFind(int n) : p(n), r(n, 0) { for (int i = 0; i < n; i++) p[i] = i; }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
        return true;
    }
};
class CourierNetwork {
    int V;
    vector<string> hubs;
    vector<vector<pair<int, int>>> adj;
    vector<RouteEdge> edges;
    void dfsUtil(int u, vector<bool>& vis) {
        vis[u] = true;
        cout << hubs[u] << " -> ";
        for (auto& nb : adj[u])
            if (!vis[nb.first]) dfsUtil(nb.first, vis);
    }
public:
    CourierNetwork(vector<string> names) : V(names.size()), hubs(names), adj(V) {}
    void addRoute(int u, int v, int distKm) {
        adj[u].push_back({v, distKm});
        adj[v].push_back({u, distKm});
        edges.push_back({u, v, distKm});
    }
    void checkReachability(int warehouse) {
        vector<bool> vis(V, false);
        queue<int> q;
        vis[warehouse] = true; q.push(warehouse);
        cout << "=== Reachability Analysis from " << hubs[warehouse] << " (BFS) ===\n";
        cout << "Reachable Hubs  : ";
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << hubs[u] << "  ";
            for (auto& nb : adj[u])
                if (!vis[nb.first]) { vis[nb.first] = true; q.push(nb.first); }
        }
        cout << "\nUnreachable Hubs: ";
        bool anyUnreachable = false;
        for (int i = 0; i < V; i++) {
            if (!vis[i]) { cout << hubs[i] << " [ISOLATED] "; anyUnreachable = true; }
        }
        if (!anyUnreachable) cout << "None (100% Connected)";
        cout << "\n";
        vector<bool> visDFS(V, false);
        cout << "DFS Dispatch Order: ";
        dfsUtil(warehouse, visDFS);
        cout << "END\n";
    }
    void shortestRoutesFromWarehouse(int src) {
        vector<int> dist(V, INT_MAX), parent(V, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        dist[src] = 0; pq.push({0, src});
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
        cout << "\n=== Shortest Delivery Routes from " << hubs[src] << " (Dijkstra) ===\n";
        for (int i = 0; i < V; i++) {
            if (i == src) continue;
            cout << "To " << left << setw(15) << hubs[i] << ": ";
            if (dist[i] == INT_MAX) { cout << "UNREACHABLE\n"; continue; }
            vector<int> path;
            for (int cur = i; cur != -1; cur = parent[cur]) path.push_back(cur);
            reverse(path.begin(), path.end());
            for (int j = 0; j < (int)path.size(); j++)
                cout << hubs[path[j]] << (j + 1 < (int)path.size() ? " -> " : "");
            cout << " (" << dist[i] << " km)\n";
        }
    }
    void minimumTransportNetwork() {
        vector<RouteEdge> sorted = edges;
        sort(sorted.begin(), sorted.end(), [](const RouteEdge& a, const RouteEdge& b) {
            return a.cost < b.cost;
        });
        UnionFind uf(V);
        int totalCost = 0;
        cout << "\n=== Minimum-Cost Transportation Network (Kruskal's MST) ===\n";
        for (auto& e : sorted) {
            if (uf.unite(e.u, e.v)) {
                cout << "Link: " << hubs[e.u] << " -- " << hubs[e.v] << " (" << e.cost << " km)\n";
                totalCost += e.cost;
            }
        }
        cout << "Total Minimum Network Length: " << totalCost << " km\n";
    }
};
// Greedy Fractional Knapsack for Express Van Parcel Loading
void optimizeVanLoading(vector<Parcel> parcels, double capacityKg) {
    sort(parcels.begin(), parcels.end(), [](const Parcel& a, const Parcel& b) {
        return (a.priorityValue / a.weightKg) > (b.priorityValue / b.weightKg);
    });
    cout << "\n=== Greedy Express Van Parcel Loading (Capacity: " << capacityKg << " kg) ===\n";
    double totalVal = 0.0;
    for (auto& p : parcels) {
        if (capacityKg <= 0) break;
        if (p.weightKg <= capacityKg) {
            capacityKg -= p.weightKg;
            totalVal += p.priorityValue;
            cout << "Loaded 100% of " << p.id << " (" << p.weightKg << " kg, Val: " << p.priorityValue << ")\n";
        } else {
            double frac = capacityKg / p.weightKg;
            totalVal += p.priorityValue * frac;
            cout << "Loaded " << fixed << setprecision(1) << (frac * 100.0) << "% of " << p.id
                 << " (" << capacityKg << " kg, Val: " << p.priorityValue * frac << ")\n";
            capacityKg = 0;
        }
    }
    cout << "Maximum Delivery Priority Value Loaded: " << fixed << setprecision(2) << totalVal << "\n";
}
int main() {
    CourierNetwork cn({"Main-Warehouse", "Pune-East", "Pune-West", "Pimpri-Hub", "Satara-Depot", "Remote-Outpost"});
    cn.addRoute(0, 1, 12);
    cn.addRoute(0, 2, 18);
    cn.addRoute(1, 2, 9);
    cn.addRoute(1, 3, 15);
    cn.addRoute(2, 3, 7);
    cn.addRoute(2, 4, 24);
    cn.addRoute(3, 4, 20);
    // Hub 5 (Remote-Outpost) has no road yet -> tests unreachable hub detection!
    cn.checkReachability(0);
    cn.shortestRoutesFromWarehouse(0);
    cn.minimumTransportNetwork();
    vector<Parcel> batch = {
        {"PKG-MedKit", 10, 120},
        {"PKG-Electronics", 20, 160},
        {"PKG-Books", 15, 90}
    };
    optimizeVanLoading(batch, 30.0);
    return 0;
}
