#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <algorithm>
#include <utility> // Required for pair and make_pair
using namespace std;

class Graph {
    // Structure to store a destination vertex and route distance/weight
    struct Edge {
        int to;
        int weight;
        Edge(int t, int w) : to(t), weight(w) {}
    };

    vector<string> names;
    vector< vector<Edge> > adj; // Space between '> >' for older compiler compatibility

    // Helper function to find the internal index of a city name
    int indexOf(const string &name) const {
        for (size_t i = 0; i < names.size(); i++) {
            if (names[i] == name) return (int)i;
        }
        return -1;
    }

    // Recursive helper function for Depth-First Search (DFS)
    void dfsRec(int u, vector<bool> &visited) const {
        visited[u] = true;
        cout << names[u] << " ";
        for (size_t i = 0; i < adj[u].size(); i++) {
            int nextNode = adj[u][i].to;
            if (!visited[nextNode]) {
                dfsRec(nextNode, visited);
            }
        }
    }

public:
    // Add a new city/place to the graph
    void addPlace(const string &name) {
        if (indexOf(name) != -1) {
            cout << name << " already exists.\n";
            return;
        }
        names.push_back(name);
        adj.push_back(vector<Edge>()); // Compatible empty vector push
    }

    // Add a two-way (undirected) weighted route between two places
    void addRoute(const string &a, const string &b, int weight) {
        int u = indexOf(a), v = indexOf(b);
        if (u == -1 || v == -1) {
            cout << "Both places must exist first.\n";
            return;
        }
        if (weight <= 0) {
            cout << "Weight must be positive.\n";
            return;
        }
        adj[u].push_back(Edge(v, weight));
        adj[v].push_back(Edge(u, weight));
    }

    // Display the adjacency list with route weights
    void display() const {
        cout << "Graph Connections:\n";
        for (size_t i = 0; i < names.size(); i++) {
            cout << names[i] << " -> ";
            for (size_t j = 0; j < adj[i].size(); j++) {
                cout << names[adj[i][j].to] << "(" << adj[i][j].weight << ") ";
            }
            cout << "\n";
        }
        cout << "\n";
    }

    // Perform Depth-First Search (DFS) starting from a given city
    void DFS(const string &start) const {
        int s = indexOf(start);
        if (s == -1) {
            cout << "Place not found.\n";
            return;
        }
        vector<bool> visited(names.size(), false);
        cout << "DFS from " << start << ": ";
        dfsRec(s, visited);
        cout << "\n";
    }

    // Perform Breadth-First Search (BFS) starting from a given city
    void BFS(const string &start) const {
        int s = indexOf(start);
        if (s == -1) {
            cout << "Place not found.\n";
            return;
        }
        vector<bool> visited(names.size(), false);
        queue<int> q;
        visited[s] = true;
        q.push(s);

        cout << "BFS from " << start << ": ";
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << names[u] << " ";
            for (size_t i = 0; i < adj[u].size(); i++) {
                int nextNode = adj[u][i].to;
                if (!visited[nextNode]) {
                    visited[nextNode] = true;
                    q.push(nextNode);
                }
            }
        }
        cout << "\n";
    }

    // Find the shortest path between two cities using Dijkstra's Algorithm
    void shortestPath(const string &from, const string &to) const {
        int s = indexOf(from), t = indexOf(to);
        if (s == -1 || t == -1) {
            cout << "Place not found.\n";
            return;
        }

        const int INF = numeric_limits<int>::max();
        int n = (int)names.size();
        vector<int> dist(n, INF), prev(n, -1);

        // Min-heap priority queue storing (distance, vertex_index)
        priority_queue< pair<int, int>, vector< pair<int, int> >, greater< pair<int, int> > > pq;

        dist[s] = 0;
        pq.push(make_pair(0, s));

        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > dist[u]) continue;

            for (size_t i = 0; i < adj[u].size(); i++) {
                Edge e = adj[u][i];
                if (dist[u] + e.weight < dist[e.to]) {
                    dist[e.to] = dist[u] + e.weight;
                    prev[e.to] = u;
                    pq.push(make_pair(dist[e.to], e.to));
                }
            }
        }

        if (dist[t] == INF) {
            cout << "No route from " << from << " to " << to << ".\n";
            return;
        }

        // Reconstruct the shortest path from destination back to source
        vector<int> path;
        for (int v = t; v != -1; v = prev[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end());

        cout << "Shortest path from " << from << " to " << to << " (" << dist[t] << " km): ";
        for (size_t i = 0; i < path.size(); i++) {
            cout << names[path[i]] << (i + 1 < path.size() ? " -> " : "\n");
        }
    }
};

int main() {
    Graph g;

    // Add cities to the graph
    const char* cities[] = {"Islamabad", "Rawalpindi", "Lahore", "Peshawar", "Multan", "Karachi"};
    for (int i = 0; i < 6; i++) {
        g.addPlace(cities[i]);
    }

    // Add routes with distances
    g.addRoute("Islamabad", "Rawalpindi", 15);
    g.addRoute("Islamabad", "Peshawar", 180);
    g.addRoute("Rawalpindi", "Lahore", 370);
    g.addRoute("Islamabad", "Lahore", 380);
    g.addRoute("Lahore", "Multan", 340);
    g.addRoute("Multan", "Karachi", 890);

    // Run graph operations
    g.display();
    g.DFS("Islamabad");
    g.BFS("Islamabad");
    g.shortestPath("Peshawar", "Karachi");
    g.shortestPath("Islamabad", "Lahore");

    return 0;
}

