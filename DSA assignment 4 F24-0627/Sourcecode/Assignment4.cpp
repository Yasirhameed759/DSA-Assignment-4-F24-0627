#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <iomanip>
#include <limits>
#include <functional>
using namespace std;

// Student Information
string studentName = "Yasir Hameed";
string rollNumber = "F24-0627";

// Total locations
const int V = 7;

string locations[V] = {
    "University of Wah",
    "COMSATS Wah Campus",
    "POF Hospital",
    "POF Central Library",
    "Aslam Market",
    "POF Sports Complex",
    "Wah General Hospital"
};

// Graph for road distances
vector<pair<int, double> > graph[V];

// Function to add an undirected road
void addRoad(int u, int v, double distance) {
    graph[u].push_back(make_pair(v, distance));
    graph[v].push_back(make_pair(u, distance));
}

// Hashing using Linear Probing
void hashing() {
    cout << "\n========== HASHING ==========\n";

    const int SIZE = 10;
    int hashTable[SIZE];

    for (int i = 0; i < SIZE; i++)
        hashTable[i] = -1;

    int keys[] = {627, 101, 203, 304, 405};

    for (int i = 0; i < 5; i++) {
        int index = keys[i] % SIZE;

        while (hashTable[index] != -1) {
            index = (index + 1) % SIZE;
        }

        hashTable[index] = keys[i];
    }

    cout << "Hash Table:\n";

    for (int i = 0; i < SIZE; i++) {
        cout << "Index " << i << " : ";

        if (hashTable[i] == -1)
            cout << "Empty";
        else
            cout << hashTable[i];

        cout << endl;
    }

    int searchKey = 627;
    bool found = false;

    for (int i = 0; i < SIZE; i++) {
        if (hashTable[i] == searchKey) {
            cout << "Key " << searchKey
                 << " found at index " << i << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Key not found.\n";
}

// Binary Search Tree
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = NULL;
        right = NULL;
    }
};

Node* insertBST(Node* root, int value) {
    if (root == NULL)
        return new Node(value);

    if (value < root->data)
        root->left = insertBST(root->left, value);
    else if (value > root->data)
        root->right = insertBST(root->right, value);

    return root;
}

void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

bool searchBST(Node* root, int key) {
    if (root == NULL)
        return false;

    if (root->data == key)
        return true;

    if (key < root->data)
        return searchBST(root->left, key);

    return searchBST(root->right, key);
}

void binarySearchTree() {
    cout << "\n========== BINARY SEARCH TREE ==========\n";

    Node* root = NULL;

    int values[] = {50, 30, 70, 20, 40, 60, 80};

    for (int i = 0; i < 7; i++)
        root = insertBST(root, values[i]);

    cout << "Inorder Traversal: ";
    inorder(root);

    cout << "\nSearching for 60: ";

    if (searchBST(root, 60))
        cout << "Found\n";
    else
        cout << "Not Found\n";
}

// Breadth First Search
void BFS(int start) {
    cout << "\n========== BREADTH FIRST SEARCH ==========\n";

    bool visited[V] = {false};
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS Traversal: ";

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << "(" << locations[u] << ") ";

        for (int i = 0; i < graph[u].size(); i++) {
            int v = graph[u][i].first;

            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }

    cout << endl;
}

// Depth First Search
void DFSUtil(int u, bool visited[]) {
    visited[u] = true;

    cout << u << "(" << locations[u] << ") ";

    for (int i = 0; i < graph[u].size(); i++) {
        int v = graph[u][i].first;

        if (!visited[v])
            DFSUtil(v, visited);
    }
}

void DFS(int start) {
    cout << "\n========== DEPTH FIRST SEARCH ==========\n";

    bool visited[V] = {false};

    cout << "DFS Traversal: ";
    DFSUtil(start, visited);

    cout << endl;
}

// Dijkstra's Shortest Path
void dijkstra(int start) {
    cout << "\n========== DIJKSTRA ALGORITHM ==========\n";

    vector<double> distance(V,
        numeric_limits<double>::max());

    priority_queue<
        pair<double, int>,
        vector<pair<double, int> >,
        greater<pair<double, int> >
    > pq;

    distance[start] = 0.0;
    pq.push(make_pair(0.0, start));

    while (!pq.empty()) {
        int u = pq.top().second;
        double currentDistance = pq.top().first;
        pq.pop();

        if (currentDistance > distance[u])
            continue;

        for (int i = 0; i < graph[u].size(); i++) {
            int v = graph[u][i].first;
            double weight = graph[u][i].second;

            if (distance[u] + weight < distance[v]) {
                distance[v] = distance[u] + weight;

                pq.push(make_pair(distance[v], v));
            }
        }
    }

    cout << fixed << setprecision(2);

    cout << "Shortest distances from "
         << locations[start] << ":\n";

    for (int i = 0; i < V; i++) {
        cout << locations[i] << " : ";

        if (distance[i] ==
            numeric_limits<double>::max())
            cout << "Unreachable";
        else
            cout << distance[i] << " km";

        cout << endl;
    }
}

// Topological Sort using Kahn's Algorithm
void topologicalSort() {
    cout << "\n========== TOPOLOGICAL SORT ==========\n";

    vector<int> adj[V];
    int indegree[V] = {0};

    // Directed connections for topological ordering
    int edges[][2] = {
        {0, 1},
        {0, 3},
        {1, 3},
        {1, 4},
        {2, 3},
        {2, 5},
        {2, 6},
        {3, 4},
        {4, 5},
        {5, 6}
    };

    int E = 10;

    for (int i = 0; i < E; i++) {
        int u = edges[i][0];
        int v = edges[i][1];

        adj[u].push_back(v);
        indegree[v]++;
    }

    queue<int> q;

    for (int i = 0; i < V; i++) {
        if (indegree[i] == 0)
            q.push(i);
    }

    int count = 0;

    cout << "Topological Order: ";

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << " ";
        count++;

        for (int i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];

            indegree[v]--;

            if (indegree[v] == 0)
                q.push(v);
        }
    }

    if (count != V)
        cout << "\nGraph contains a cycle.";

    cout << endl;
}

// Main Function
int main() {

    cout << "====================================\n";
    cout << "       DSA ASSIGNMENT 4\n";
    cout << "====================================\n";

    cout << "Student Name: " << studentName << endl;
    cout << "Roll Number: " << rollNumber << endl;

    // Actual Google Maps road distances (km)
    addRoad(0, 1, 1.0);
    addRoad(0, 3, 3.8);
    addRoad(1, 3, 3.5);
    addRoad(1, 4, 3.1);
    addRoad(2, 3, 2.9);
    addRoad(2, 5, 1.6);
    addRoad(2, 6, 6.0);
    addRoad(3, 4, 1.4);
    addRoad(4, 5, 1.6);
    addRoad(5, 6, 5.0);

    cout << "\n========== LOCATIONS ==========\n";

    for (int i = 0; i < V; i++) {
        cout << i << " : " << locations[i] << endl;
    }

    hashing();

    binarySearchTree();

    BFS(0);

    DFS(0);

    dijkstra(0);

    topologicalSort();

    cout << "\n====================================\n";
    cout << "       ASSIGNMENT COMPLETED\n";
    cout << "====================================\n";

    return 0;
}
