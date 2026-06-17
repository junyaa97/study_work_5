#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Vertex {
    int index;
    vector<Vertex*> adjacent;
    vector<int> weight;
};

class task5_02 {
private:
    vector<Vertex*> G;

    void clear();
    void readAdjMatrix(const string& filename);
    int getWeight(int from, int to) const;
    void copyFrom(const task5_02& other);

public:
    explicit task5_02(const string& filename);
    task5_02(const task5_02& other);
    task5_02& operator=(const task5_02& other);
    ~task5_02();

    void BFS(ostream& out) const;
    void Dijkstra(int start, const string& outFile) const;

    friend ostream& operator<<(ostream& out, const task5_02& graph);
};

#endif
