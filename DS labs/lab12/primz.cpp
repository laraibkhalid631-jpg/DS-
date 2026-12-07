#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

class Graph {
    // Structure to store destination vertex and route weight
    struct Edge {
        int to;
        int weight;
        Edge(int t, int w) : to(t), weight(w) {}
    };

    // Custom structure for Min-Heap entries (replaces C++11 tuple)
    struct HeapNode {
        int weight;
        int vertex;
        int parent;
        HeapNode(int w, int v, int p) : weight(w), vertex(v), parent(p) {}

        // Overloading '>' operator so priority_queue works as a Min-Heap
        bool operator>(const HeapNode &other) const {
            return weight > other.weight;
        }
    };

    vector<string> names;
    vector< vector<Edge> > adj; // Space between '> >' for older compilers

    // Helper function to find the index of a place by name
    int indexOf(const string &name) const {
        for (size_t i = 0; i < names.size(); i++) {
            if (names[i] == name) return (int)i;
        }
        return -1;
    }

public:
    // Add a new place/city to the graph
    void addPlace(const string &name) {
        if (indexOf(name) != -1) {
            cout << name << " already exists.\n";
            return;
        }
        names.push_back(name);
        adj.push_back(vector<Edge>());
    }

    // Add an undirected weighted route between two places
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

    // Prim's algorithm with a min-heap: O(E log V)
    void primMST(const string &start) const {
        int s = indexOf(start);
        if (s == -1) {
            cout << "Place not found.\n";
            return;
        }

        int n = (int)names.size();
        vector<bool> inMST(n, false);

        // Min-heap storing HeapNode(weight, vertex, parent)
        priority_queue< HeapNode, vector<HeapNode>, greater<HeapNode> > pq;

        pq.push(HeapNode(0, s, -1));
        int total = 0, edgesUsed = 0;

        cout << "Edge\t\t\tWeight\n";
        while (!pq.empty()) {
            HeapNode current = pq.top();
            pq.pop();

            int w = current.weight;
            int u = current.vertex;
            int p = current.parent;

            // Already in the tree, skip
            if (inMST[u]) continue;

            inMST[u] = true;
            if (p != -1) {
                cout << names[p] << " - " << names[u] << "\t\t" << w << "\n";
                total += w;
                edgesUsed++;
            }

            // Explore all unvisited adjacent vertices
            for (size_t i = 0; i < adj[u].size(); i++) {
                Edge e = adj[u][i];
                if (!inMST[e.to]) {
                    pq.push(HeapNode(e.weight, e.to, u));
                }
            }
        }

        cout << "Total weight of MST: " << total << "\n";
        if (edgesUsed != n - 1) {
            cout << "Warning: graph is not connected, only the part reachable from "
                 << start << " is covered.\n";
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

    // Add weighted routes between cities
    g.addRoute("Islamabad", "Rawalpindi", 15);
    g.addRoute("Islamabad", "Peshawar", 180);
    g.addRoute("Rawalpindi", "Lahore", 370);
    g.addRoute("Islamabad", "Lahore", 380);
    g.addRoute("Lahore", "Multan", 340);
    g.addRoute("Multan", "Karachi", 890);
    g.addRoute("Lahore", "Karachi", 1200);

    // Find Minimum Spanning Tree starting from Islamabad
    g.primMST("Islamabad");

    return 0;
}

