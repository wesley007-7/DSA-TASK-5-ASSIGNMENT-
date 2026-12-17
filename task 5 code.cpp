#include <iostream>
#include <vector>
#include <queue>
#include <stack>

using namespace std;

// BFS using a Queue (FIFO)
vector<int> bfs(const vector<vector<int>>& graph, int start) {
    vector<bool> visited(graph.size(), false);
    queue<int> q;
    vector<int> order;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        order.push_back(current);

        for (int neighbor : graph[current]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    return order;
}

// Helper for Recursive DFS
void dfsHelper(const vector<vector<int>>& graph, int current,
               vector<bool>& visited, vector<int>& order) {
    visited[current] = true;
    order.push_back(current);

    for (int neighbor : graph[current]) {
        if (!visited[neighbor]) {
            dfsHelper(graph, neighbor, visited, order);
        }
    }
}

vector<int> dfsRecursive(const vector<vector<int>>& graph, int start) {
    vector<bool> visited(graph.size(), false);
    vector<int> order;
    dfsHelper(graph, start, visited, order);
    return order;
}

// Iterative DFS using a Stack (LIFO)
vector<int> dfsIterative(const vector<vector<int>>& graph, int start) {
    vector<bool> visited(graph.size(), false);
    stack<int> s;
    vector<int> order;

    visited[start] = true;
    s.push(start);

    while (!s.empty()) {
        int current = s.top();
        s.pop();
        order.push_back(current);

        // Iterate in reverse so the leftmost neighbor is popped first
        for (auto it = graph[current].rbegin(); it != graph[current].rend(); ++it) {
            if (!visited[*it]) {
                visited[*it] = true;
                s.push(*it);
            }
        }
    }
    return order;
}

void printOrder(const string& label, const vector<int>& order) {
    cout << label;
    for (int node : order) {
        cout << node << " ";
    }
    cout << "\n";
}

int main() {
    
    vector<vector<int>> graph = {
        {1, 2, 3}, // 0
        {4, 5},    // 1
        {6},       // 2
        {7},       // 3
        {},        // 4
        {},        // 5
        {},        // 6
        {}         // 7
    };

    printOrder("BFS Traversal:        ", bfs(graph, 0));
    printOrder("DFS Traversal (Rec):  ", dfsRecursive(graph, 0));
    printOrder("DFS Traversal (Iter): ", dfsIterative(graph, 0));

    return 0;
}