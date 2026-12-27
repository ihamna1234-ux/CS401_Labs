
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <queue>
#include <limits>
#include <algorithm>
using namespace std;

// DIJKSTRA'S SHORTEST PATH ALGORITHM
void dijkstra(
    const vector<vector<pair<int, int>>>& graph,
    const vector<string>& towns,
    int source
) {
    int n = graph.size();

    vector<int> distance(n, numeric_limits<int>::max());
    vector<int> parent(n, -1);

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    distance[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int currentDistance = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (currentDistance > distance[u])
            continue;

        for (auto edge : graph[u]) {
            int v = edge.first;
            int weight = edge.second;

            if (distance[u] + weight < distance[v]) {
                distance[v] = distance[u] + weight;
                parent[v] = u;

                pq.push({distance[v], v});
            }
        }
    }

    cout << "\n===== SHORTEST ROUTES FROM "
         << towns[source] << " =====\n";

    for (int i = 0; i < n; i++) {
        cout << "\nDestination: " << towns[i] << endl;

        if (distance[i] == numeric_limits<int>::max()) {
            cout << "No route available.\n";
            continue;
        }

        cout << "Distance: " << distance[i] << " km\n";

        vector<int> path;
        int current = i;

        while (current != -1) {
            path.push_back(current);
            current = parent[current];
        }

        reverse(path.begin(), path.end());

        cout << "Route: ";

        for (int j = 0; j < path.size(); j++) {
            cout << towns[path[j]];

            if (j < path.size() - 1)
                cout << " -> ";
        }

        cout << endl;
    }
}

// TOPOLOGICAL SORT USING KAHN'S ALGORITHM
void kahnSort(
    const vector<vector<int>>& graph,
    const vector<string>& courses
) {
    int n = graph.size();
    vector<int> indegree(n, 0);

    for (int u = 0; u < n; u++) {
        for (int v : graph[u]) {
            indegree[v]++;
        }
    }

    queue<int> q;

    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0)
            q.push(i);
    }

    vector<int> order;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        order.push_back(u);

        for (int v : graph[u]) {
            indegree[v]--;

            if (indegree[v] == 0)
                q.push(v);
        }
    }

    cout << "\nKahn's Topological Order:\n";

    if (order.size() != n) {
        cout << "Cycle detected! No valid course order.\n";
        return;
    }

    for (int course : order)
        cout << courses[course] << endl;
}

// TOPOLOGICAL SORT USING DFS
void dfsHelper(
    int u,
    const vector<vector<int>>& graph,
    vector<bool>& visited,
    vector<bool>& active,
    vector<int>& order,
    bool& cycle
) {
    visited[u] = true;
    active[u] = true;

    for (int v : graph[u]) {
        if (!visited[v]) {
            dfsHelper(v, graph, visited, active, order, cycle);
        }
        else if (active[v]) {
            cycle = true;
        }
    }

    active[u] = false;
    order.push_back(u);
}

void dfsSort(
    const vector<vector<int>>& graph,
    const vector<string>& courses
) {
    int n = graph.size();

    vector<bool> visited(n, false);
    vector<bool> active(n, false);
    vector<int> order;
    bool cycle = false;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfsHelper(i, graph, visited, active, order, cycle);
        }
    }

    cout << "\nDFS Topological Order:\n";

    if (cycle) {
        cout << "Cycle detected! No valid course order.\n";
        return;
    }

    reverse(order.begin(), order.end());

    for (int course : order)
        cout << courses[course] << endl;
}

int main() {

    // LOAD ROAD NETWORK FROM CSV
    ifstream file("roads.csv");

    if (!file.is_open()) {
        cout << "Could not open roads.csv\n";
        return 1;
    }

    map<string, int> townIndex;
    vector<string> towns;
    vector<vector<pair<int, int>>> roadGraph;

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string from, to, weightText;

        getline(ss, from, ',');
        getline(ss, to, ',');
        getline(ss, weightText, ',');

        if (from.empty() || to.empty() || weightText.empty())
            continue;

        int weight;

        try {
            weight = stoi(weightText);
        }
        catch (...) {
            continue;
        }

        if (weight < 0) {
            cout << "Negative road distance is invalid.\n";
            return 1;
        }

        if (townIndex.find(from) == townIndex.end()) {
            int index = towns.size();
            townIndex[from] = index;
            towns.push_back(from);
            roadGraph.push_back({});
        }

        if (townIndex.find(to) == townIndex.end()) {
            int index = towns.size();
            townIndex[to] = index;
            towns.push_back(to);
            roadGraph.push_back({});
        }

        int u = townIndex[from];
        int v = townIndex[to];

        // Roads are treated as undirected
        roadGraph[u].push_back({v, weight});
        roadGraph[v].push_back({u, weight});
    }

    file.close();

    if (towns.empty()) {
        cout << "No valid road data found.\n";
        return 1;
    }

    int source = townIndex["Multan"];

    // SHORTEST ROUTES
    dijkstra(roadGraph, towns, source);

    // COURSE PREREQUISITE GRAPH
    vector<string> courses = {
        "Programming Fundamentals",
        "Object Oriented Programming",
        "Data Structures",
        "Algorithms",
        "Database Systems",
        "Artificial Intelligence"
    };

    vector<vector<int>> courseGraph(courses.size());

    // Prerequisite -> Course
    courseGraph[0].push_back(1);
    courseGraph[1].push_back(2);
    courseGraph[2].push_back(3);
    courseGraph[1].push_back(4);
    courseGraph[3].push_back(5);
    courseGraph[4].push_back(5);

    cout << "\n===== COURSE PREREQUISITE ORDER =====\n";

    kahnSort(courseGraph, courses);
    dfsSort(courseGraph, courses);

    return 0;
}
