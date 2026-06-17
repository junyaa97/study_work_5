#include "Graph.h"

#include <algorithm>
#include <climits>
#include <fstream>
#include <queue>
#include <stdexcept>

using namespace std;

void task5_02::clear() {
    for (Vertex* vertex : G) {
        delete vertex;
    }
    G.clear();
}

void task5_02::copyFrom(const task5_02& other) {
    for (size_t i = 0; i < other.G.size(); ++i) {
        Vertex* vertex = new Vertex;
        vertex->index = other.G[i]->index;
        G.push_back(vertex);
    }

    for (size_t i = 0; i < other.G.size(); ++i) {
        for (size_t j = 0; j < other.G[i]->adjacent.size(); ++j) {
            int adjacentIndex = other.G[i]->adjacent[j]->index;
            G[i]->adjacent.push_back(G[adjacentIndex]);
            G[i]->weight.push_back(other.G[i]->weight[j]);
        }
    }
}

void task5_02::readAdjMatrix(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Can't open input file: " + filename);
    }

    int n;
    file >> n;

    if (!file || n <= 0) {
        throw runtime_error("Invalid number of vertices in file");
    }

    vector<vector<int>> matrix(n, vector<int>(n));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            file >> matrix[i][j];
            if (!file) {
                throw runtime_error("Invalid adjacency matrix in file");
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        Vertex* vertex = new Vertex;
        vertex->index = i;
        G.push_back(vertex);
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (matrix[i][j] != 0) {
                G[i]->adjacent.push_back(G[j]);
                G[i]->weight.push_back(matrix[i][j]);
            }
        }
    }
}

int task5_02::getWeight(int from, int to) const {
    for (size_t i = 0; i < G[from]->adjacent.size(); ++i) {
        if (G[from]->adjacent[i]->index == to) {
            return G[from]->weight[i];
        }
    }
    return 0;
}

task5_02::task5_02(const string& filename) {
    readAdjMatrix(filename);
}

task5_02::task5_02(const task5_02& other) {
    copyFrom(other);
}

task5_02& task5_02::operator=(const task5_02& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

task5_02::~task5_02() {
    clear();
}

void task5_02::BFS(ostream& out) const {
    if (G.empty()) {
        out << "Graph is empty";
        return;
    }

    vector<bool> visited(G.size(), false);
    queue<int> q;

    for (size_t start = 0; start < G.size(); ++start) {
        if (!visited[start]) {
            visited[start] = true;
            q.push(static_cast<int>(start));

            while (!q.empty()) {
                int current = q.front();
                q.pop();

                out << current << ' ';

                for (Vertex* next : G[current]->adjacent) {
                    int nextIndex = next->index;
                    if (!visited[nextIndex]) {
                        visited[nextIndex] = true;
                        q.push(nextIndex);
                    }
                }
            }
        }
    }
}

void task5_02::Dijkstra(int start, const string& outFile) const {
    if (start < 0 || start >= static_cast<int>(G.size())) {
        throw runtime_error("Invalid start vertex");
    }

    const int INF = INT_MAX;
    int n = static_cast<int>(G.size());

    vector<int> dist(n, INF);
    vector<int> parent(n, -1);
    vector<bool> used(n, false);

    dist[start] = 0;

    for (int step = 0; step < n; ++step) {
        int v = -1;

        for (int i = 0; i < n; ++i) {
            if (!used[i] && (v == -1 || dist[i] < dist[v])) {
                v = i;
            }
        }

        if (v == -1 || dist[v] == INF) {
            break;
        }

        used[v] = true;

        for (size_t i = 0; i < G[v]->adjacent.size(); ++i) {
            int to = G[v]->adjacent[i]->index;
            int weight = G[v]->weight[i];

            if (!used[to] && dist[v] <= INF - weight && dist[v] + weight < dist[to]) {
                dist[to] = dist[v] + weight;
                parent[to] = v;
            }
        }
    }

    ofstream out(outFile);
    if (!out.is_open()) {
        throw runtime_error("Can't open output file: " + outFile);
    }

    out << "Shortest paths from vertex " << start << "\n";

    for (int finish = 0; finish < n; ++finish) {
        out << start << " -> " << finish << ": ";

        if (dist[finish] == INF) {
            out << "no path\n";
            continue;
        }

        vector<int> path;
        for (int v = finish; v != -1; v = parent[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end());

        out << "distance = " << dist[finish] << ", path = ";
        for (int vertex : path) {
            out << vertex << ' ';
        }
        out << '\n';
    }
}

ostream& operator<<(ostream& out, const task5_02& graph) {
    graph.BFS(out);
    return out;
}
