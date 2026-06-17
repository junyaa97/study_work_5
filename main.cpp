#include "Graph.h"

#include <exception>
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "enter data.txt\n";
        return 1;
    }

    try {
        task5_02 graph(argv[1]);

        cout << "BFS graph in width:" << graph << '\n';

        int startVertex;
        cout << "Enter start vertex: ";
        cin >> startVertex;

        graph.Dijkstra(startVertex, "result.txt");
        cout << "Shortest ways saved to result.txt\n";

        task5_02 copy(graph);
        cout << "Copy constructor: " << copy << '\n';

        task5_02 assigned(argv[1]);
        assigned = graph;
        cout << "Operator = : " << assigned << '\n';
    }
    catch (const exception& error) {
        cout << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
