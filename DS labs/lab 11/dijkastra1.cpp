#include <iostream>
#include <vector>
using namespace std;

class Graph {
    int V; // Number of vertices
    vector< vector<int> > adj; // Adjacency list (space between '> >' for older compilers)

    // Recursive helper function for Depth-First Search (DFS)
    void dfsRec(int u, vector<bool> &visited) {
        visited[u] = true; // Mark the current vertex as visited
        cout << u << " ";

        // Traverse all adjacent vertices using a standard index loop
        for (int i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (!visited[v]) {
                dfsRec(v, visited);
            }
        }
    }

public:
    // Constructor to initialize graph with given number of vertices
    Graph(int vertices) : V(vertices), adj(vertices) {}

    // Function to add an undirected edge between vertex u and vertex v
    void addEdge(int u, int v) {
        if (u < 0 || v < 0 || u >= V || v >= V) {
            cout << "Invalid edge\n";
            return;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Function to start DFS traversal from a given starting vertex
    void DFS(int start) {
        if (start < 0 || start >= V) {
            cout << "Invalid start vertex\n";
            return;
        }
        vector<bool> visited(V, false); // Track visited vertices
        cout << "DFS Traversal: ";
        dfsRec(start, visited);
        cout << "\n";
    }
};

int main() {
    // Create a graph with 7 vertices (0 to 6)
    Graph g(7);

    // Add edges to the graph
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);
    g.addEdge(2, 6);

    // Perform DFS starting from vertex 0
    g.DFS(0);

    return 0;
}

