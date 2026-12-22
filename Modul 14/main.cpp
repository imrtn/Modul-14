#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) InsertNode(G, c);

    const char *edge[] = {"AB", "AC", "BD", "BE", "CF",
                          "CG", "DH", "EH", "FH", "GH"};
    for (const char *e : edge) {
        ConnectNode(FindNode(G, e[0]), FindNode(G, e[1]));
    }

    cout << "Adjacency list:" << endl;
    PrintInfoGraph(G);

    cout << "\nDFS dari A : ";
    PrintDFS(G, FindNode(G, 'A'));

    cout << "BFS dari A : ";
    PrintBFS(G, FindNode(G, 'A'));

    return 0;
}
