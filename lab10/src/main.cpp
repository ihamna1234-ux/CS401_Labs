
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
private:
    int vertices;
    vector<vector<int>> adjList;
    vector<vector<int>> adjMatrix;

public:
    Graph(int v) {
        vertices = v;
        adjList.resize(v);
        adjMatrix.resize(v, vector<int>(v, 0));
    }

    // Add an undirected edge
    void addEdge(int u, int v) {
        if (u < 0 || v < 0 || u >= vertices || v >= vertices) {
            cout << "Invalid vertex!\n";
            return;
        }

        adjList[u].push_back(v);
        adjList[v].push_back(u);

        adjMatrix[u][v] = 1;
        adjMatrix[v][u] = 1;
    }

    // Display adjacency list
    void displayList() {
        cout << "\nAdjacency List:\n";

        for (int i = 0; i < vertices; i++) {
            cout << i << " -> ";

            for (int neighbor : adjList[i]) {
                cout << neighbor << " ";
            }

            cout << endl;
        }
    }

    // Display adjacency matrix
    void displayMatrix() {
        cout << "\nAdjacency Matrix:\n";

        for (int i = 0; i < vertices; i++) {
            for (int j = 0; j < vertices; j++) {
                cout << adjMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }

    // Breadth-First Search
    void BFS(int start) {
        if (start < 0 || start >= vertices) {
            cout << "Invalid starting vertex!\n";
            return;
        }

        vector<bool> visited(vertices, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "BFS: ";

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            cout << current << " ";

            for (int neighbor : adjList[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }

        cout << endl;
    }

    // Depth-First Search helper
    void DFSHelper(int vertex, vector<bool>& visited) {
        visited[vertex] = true;
        cout << vertex << " ";

        for (int neighbor : adjList[vertex]) {
            if (!visited[neighbor]) {
                DFSHelper(neighbor, visited);
            }
        }
    }

    // Depth-First Search
    void DFS(int start) {
        if (start < 0 || start >= vertices) {
            cout << "Invalid starting vertex!\n";
            return;
        }

        vector<bool> visited(vertices, false);

        cout << "DFS: ";
        DFSHelper(start, visited);
        cout << endl;
    }
};

int main() {
    int vertices, edges;

    cout << "Enter number of vertices: ";
    cin >> vertices;

    if (vertices <= 0) {
        cout << "Invalid number of vertices.\n";
        return 0;
    }

    Graph graph(vertices);

    cout << "Enter number of edges: ";
    cin >> edges;

    if (edges < 0) {
        cout << "Invalid number of edges.\n";
        return 0;
    }

    for (int i = 0; i < edges; i++) {
        int u, v;

        cout << "Enter edge (u v): ";
        cin >> u >> v;

        graph.addEdge(u, v);
    }

    int choice;

    do {
        cout << "\n===== GRAPH MENU =====\n";
        cout << "1. Display Adjacency List\n";
        cout << "2. Display Adjacency Matrix\n";
        cout << "3. BFS Traversal\n";
        cout << "4. DFS Traversal\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                graph.displayList();
                break;

            case 2:
                graph.displayMatrix();
                break;

            case 3: {
                int start;
                cout << "Enter starting vertex: ";
                cin >> start;
                graph.BFS(start);
                break;
            }

            case 4: {
                int start;
                cout << "Enter starting vertex: ";
                cin >> start;
                graph.DFS(start);
                break;
            }

            case 0:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}