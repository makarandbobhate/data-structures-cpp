// assignment_14_airline_route_flight_management.cpp
// Assignment 14: Airline Route and Flight Management System (Unit V)
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <climits>
#include <algorithm>
using namespace std;
struct FlightRoute {
    int u, v, fare;
};
// Divide & Conquer Quick Sort to rank flight corridors by fare
int partitionRoutes(vector<FlightRoute>& a, int low, int high) {
    int pivot = a[high].fare, i = low - 1;
    for (int j = low; j < high; j++)
        if (a[j].fare <= pivot) swap(a[++i], a[j]);
    swap(a[i + 1], a[high]);
    return i + 1;
}
void quickSortRoutes(vector<FlightRoute>& a, int low, int high) {
    if (low < high) {
        int p = partitionRoutes(a, low, high);
        quickSortRoutes(a, low, p - 1);
        quickSortRoutes(a, p + 1, high);
    }
}
class AirlineNetwork {
    int V;
    vector<string> airports;
    vector<vector<pair<int, int>>> adj;
    vector<FlightRoute> allRoutes;
    void dfsHelper(int u, vector<bool>& vis) {
        vis[u] = true;
        cout << airports[u] << " ";
        for (auto& nb : adj[u])
            if (!vis[nb.first]) dfsHelper(nb.first, vis);
    }
public:
    AirlineNetwork(vector<string> codes) : V(codes.size()), airports(codes), adj(V) {}
    void addFlight(int u, int v, int fareINR) {
        adj[u].push_back({v, fareINR});
        adj[v].push_back({u, fareINR});
        allRoutes.push_back({u, v, fareINR});
    }
    void exploreBFS(int start) {
        vector<int> hops(V, -1);
        queue<int> q;
        hops[start] = 0; q.push(start);
        cout << "BFS Reachability & Min Layovers from " << airports[start] << ":\n";
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << "  " << airports[u] << " (" << hops[u] << " flight leg(s))\n";
            for (auto& nb : adj[u]) {
                if (hops[nb.first] == -1) {
                    hops[nb.first] = hops[u] + 1;
                    q.push(nb.first);
                }
            }
        }
    }
    void exploreDFS(int start) {
        vector<bool> vis(V, false);
        cout << "DFS Connected Airports from " << airports[start] << ": ";
        dfsHelper(start, vis);
        cout << "\n";
    }
    void cheapestRouteDijkstra(int src, int dest) {
        vector<int> cost(V, INT_MAX), parent(V, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        cost[src] = 0; pq.push({0, src});
        while (!pq.empty()) {
            int c = pq.top().first, u = pq.top().second;
            pq.pop();
            if (c > cost[u]) continue;
            for (auto& nb : adj[u]) {
                int v = nb.first, w = nb.second;
                if (cost[u] + w < cost[v]) {
                    cost[v] = cost[u] + w;
                    parent[v] = u;
                    pq.push({cost[v], v});
                }
            }
        }
        cout << "\n=== Dijkstra Cheapest Flight Route (" << airports[src] << " -> " << airports[dest] << ") ===\n";
        if (cost[dest] == INT_MAX) { cout << "No connecting route.\n"; return; }
        vector<int> path;
        for (int cur = dest; cur != -1; cur = parent[cur]) path.push_back(cur);
        reverse(path.begin(), path.end());
        cout << "Itinerary: ";
        for (int i = 0; i < (int)path.size(); i++)
            cout << airports[path[i]] << (i + 1 < (int)path.size() ? " -> " : "");
        cout << " | Total Fare: Rs." << cost[dest] << "\n";
    }
    void minimumCostNetworkPrim(int hub = 0) {
        vector<int> key(V, INT_MAX), parent(V, -1);
        vector<bool> inMST(V, false);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        key[hub] = 0;
        pq.push({0, hub});
        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();
            if (inMST[u]) continue;
            inMST[u] = true;
            for (auto& nb : adj[u]) {
                int v = nb.first, w = nb.second;
                if (!inMST[v] && w < key[v]) {
                    key[v] = w;
                    parent[v] = u;
                    pq.push({key[v], v});
                }
            }
        }
        int total = 0;
        cout << "\n=== Minimum-Cost Airline Network (Prim's MST from Hub " << airports[hub] << ") ===\n";
        for (int i = 0; i < V; i++) {
            if (parent[i] != -1) {
                cout << "Corridor: " << airports[parent[i]] << " <-> " << airports[i]
                     << " (Cost: Rs." << key[i] << ")\n";
                total += key[i];
            }
        }
        cout << "Total Backbone Operating Cost: Rs." << total << "\n";
    }
    void showSortedCorridorsDC() {
        vector<FlightRoute> copy = allRoutes;
        if (!copy.empty()) quickSortRoutes(copy, 0, copy.size() - 1);
        cout << "\n=== Direct Flight Corridors Ranked by Fare (Quick Sort - D&C) ===\n";
        for (auto& r : copy)
            cout << airports[r.u] << " <-> " << airports[r.v] << " : Rs." << r.fare << "\n";
    }
};
int main() {
    AirlineNetwork air({"PNQ", "BOM", "DEL", "BLR", "HYD", "CCU"});
    air.addFlight(0, 1, 2200); // PNQ - BOM
    air.addFlight(0, 3, 3800); // PNQ - BLR
    air.addFlight(0, 4, 3100); // PNQ - HYD
    air.addFlight(1, 2, 4800); // BOM - DEL
    air.addFlight(1, 3, 4200); // BOM - BLR
    air.addFlight(3, 4, 2600); // BLR - HYD
    air.addFlight(4, 2, 4500); // HYD - DEL
    air.addFlight(4, 5, 4900); // HYD - CCU
    air.addFlight(2, 5, 4100); // DEL - CCU
    air.exploreBFS(0);
    air.exploreDFS(0);
    air.cheapestRouteDijkstra(0, 5);
    air.minimumCostNetworkPrim(0);
    air.showSortedCorridorsDC();
    return 0;
}
