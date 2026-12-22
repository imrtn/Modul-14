#include <queue>
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}


void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != NULL) return;   

    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) Q = Q->Next;
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL && P->info != X) P = P->Next;
    return P;
}


static void AddEdge(adrNode N1, adrNode N2) {
    adrEdge last = NULL;
    for (adrEdge E = N1->firstEdge; E != NULL; E = E->Next) {
        if (E->Node == N2) return;        
        last = E;
    }

    adrEdge baru = new ElmEdge;
    baru->Node = N2;
    baru->Next = NULL;

    if (last == NULL) N1->firstEdge = baru;
    else last->Next = baru;
}


void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) return;
    AddEdge(N1, N2);
    AddEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    for (adrNode P = G.first; P != NULL; P = P->Next) {
        cout << P->info << " :";
        for (adrEdge E = P->firstEdge; E != NULL; E = E->Next) {
            cout << " " << E->Node->info;
        }
        cout << endl;
    }
}

void ResetVisited(Graph G) {
    for (adrNode P = G.first; P != NULL; P = P->Next) P->visited = 0;
}

static void DFS(adrNode N) {
    N->visited = 1;
    cout << N->info << " ";
    for (adrEdge E = N->firstEdge; E != NULL; E = E->Next) {
        if (E->Node->visited == 0) DFS(E->Node);
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);
    DFS(N);
    cout << endl;
}

void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);

    queue<adrNode> Q;
    N->visited = 1;                    
    Q.push(N);

    while (!Q.empty()) {
        adrNode X = Q.front();
        Q.pop();
        cout << X->info << " ";

        for (adrEdge E = X->firstEdge; E != NULL; E = E->Next) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
        }
    }
    cout << endl;
}
