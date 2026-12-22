# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH </h1>

<p align="center">Imroatun Sholikha - 109082500111</p>

## **Dasar Teori**

Graph adalah himpunan tidak kosong yang terdiri dari simpul (node atau vertex) dan sisi (edge) yang menghubungkan antar simpul. Sebagai contoh, tempat kos dan Common Lab dapat dianggap sebagai dua simpul, sedangkan jalan yang menghubungkan keduanya merupakan sisinya. Dua simpul dikatakan bertetangga apabila dihubungkan langsung oleh sebuah sisi. [1]

**A. Jenis - jenis graph**

Graph Berarah (Directed Graph). Pada graph berarah, setiap sisinya mempunyai arah. Jika simpul A terhubung ke simpul B, belum tentu B terhubung ke A. [1][2]

Graph Tidak Berarah (Undirected Graph). Sisi pada graph ini tidak memiliki arah, sehingga hubungan antara A dan B berlaku dua arah. [1][2]

**B. Representasi graph**

Graph dapat direpresentasikan dengan matriks ketetanggaan (adjacency matrix) berupa array dua dimensi, atau dengan multi linked list. Pada praktikum ini digunakan multi linked list karena sifatnya dinamis. Setiap simpul disimpan dalam list induk dan memiliki list sisi yang menunjuk ke simpul tetangganya. [1]

**C. Topological sort**

Topological sort adalah proses menyusun elemen yang memiliki keterurutan parsial pada graph berarah menjadi urutan linear, misalnya urutan mata kuliah berdasarkan prasyaratnya. Prosesnya dilakukan dengan memilih simpul tanpa pendahulu (predecessor), memindahkannya ke list hasil, lalu mengulanginya sampai semua simpul habis. [1]


## Guided

### 1. 


## graph.h

```C++

#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void PrintInfoGraph(Graph G);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);      

#endif
```

## graph.cpp

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}        

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus diawal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus ditengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue <adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}


```

## main.cpp

```C++
#include "graph.h"
#include <iostream>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```

## Unguided

### 1. Buatlah ADT Graph tidak berarah file “graph.h”:

## graph.h

```C++

#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

adrNode FindNode(Graph G, infoGraph X);
void ResetVisited(Graph G);

void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif



```
Kode ini berisi deklarasi ADT Graph tidak berarah dengan representasi multi linked list. Terdapat dua tipe pointer, yaitu adrNode (menunjuk elemen simpul) dan adrEdge (menunjuk elemen sisi). Struct ElmNode menyimpan info bertipe char, penanda visited, pointer firstEdge ke list sisi miliknya, serta pointer Next ke simpul berikutnya. Struct ElmEdge menyimpan pointer Node ke simpul tujuan dan pointer Next ke sisi berikutnya. Karena setiap simpul memiliki list sisinya sendiri, struktur ini membentuk multi linked list. Struct Graph hanya menyimpan first, yaitu simpul pertama. Fungsi dan prosedur dikelompokkan menjadi pembuatan graph, penambahan dan penghubungan simpul, menampilkan isi graph, fungsi bantu (pencarian simpul dan reset penanda), serta penelusuran DFS dan BFS. Include guard GRAPH_H_INCLUDED mencegah header di-include lebih dari satu kali.

## graph.cpp

```C++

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

```
Kode ini berisi implementasi dari fungsi dan prosedur yang dideklarasikan di graph.h. CreateGraph mengosongkan graph dengan mengisi first menjadi NULL. InsertNode mengalokasikan simpul baru dan menyisipkannya di akhir list, kecuali jika info tersebut sudah ada. FindNode mencari simpul berdasarkan info dan mengembalikan NULL jika tidak ditemukan. AddEdge menambahkan sisi satu arah di akhir list sisi jika belum ada, sedangkan ConnectNode memanggilnya dua kali agar hubungan berlaku dua arah. PrintInfoGraph menampilkan setiap simpul beserta tetangganya. ResetVisited mengembalikan semua penanda visited menjadi 0 sebelum penelusuran. PrintDFS memanggil fungsi rekursif DFS yang menelusuri sedalam mungkin sebelum mundur, sedangkan PrintBFS menelusuri simpul per tingkat menggunakan queue.

## main.cpp

```C++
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


```
Kode ini berisi program utama untuk menguji ADT Graph. Program membuat graph kosong, lalu memasukkan simpul A sampai H menggunakan perulangan. Sepuluh pasangan simpul disimpan dalam array edge, kemudian setiap pasangan dicari alamatnya dengan FindNode dan dihubungkan dengan ConnectNode sesuai Gambar 14-14. Setelah itu program menampilkan daftar ketetanggaan, hasil penelusuran DFS, dan hasil penelusuran BFS yang keduanya dimulai dari simpul A. Hasil DFS adalah A B D H E F C G, sedangkan hasil BFS adalah A B C D E F G H, sama dengan contoh di modul.

### Output Unguided 1 :

##### Output 1

![Screenshot Output Unguided](https://github.com/imrtn/Modul-14/blob/7d5352363b23dcdbb60fc6552f9576594968f9d2/Modul%2014/Output/main.png)


## Kesimpulan

Graph terdiri dari simpul (node) dan sisi (edge), dan pada praktikum ini direpresentasikan dengan multi linked list, di mana setiap simpul memiliki list sisinya sendiri yang menunjuk ke simpul tetangganya. Pada Unguided 1, ADT Graph tidak berarah berhasil dibuat, meliputi pembuatan graph, penambahan simpul, penghubungan antar simpul, dan menampilkan isi graph. Karena graph tidak berarah, setiap penghubungan dua simpul menambahkan sisi pada kedua arah. Pada Unguided 2, penelusuran Depth First Search (DFS) berhasil diimplementasikan secara rekursif dengan menelusuri sedalam mungkin sebelum kembali ke simpul sebelumnya, sehingga menghasilkan urutan A B D H E F C G. Pada Unguided 3, penelusuran Breadth First Search (BFS) berhasil diimplementasikan menggunakan queue dengan mengunjungi simpul per tingkat, sehingga menghasilkan urutan A B C D E F G H. Penanda visited digunakan pada kedua penelusuran agar setiap simpul hanya dikunjungi satu kali. Dengan praktikum ini, dapat dipahami cara kerja graph serta perbedaan penelusuran DFS dan BFS dalam mengunjungi data yang saling terhubung.

## Referensi

[1] Modul 14 Graph, Praktikum Struktur Data, Fakultas Informatika, Telkom University.

[2] Himawan, B., Maulana, D., Amelia, V., & Hidayat, T. (2008). Implementasi Graf dalam Penyimpanan Data Struktur Bangunan. Seminar Nasional Aplikasi Teknologi Informasi (SNATI), Yogyakarta.

[3] Munir, R. (2026). Breadth/Depth First Search (BFS/DFS), Bagian 1. Bahan Kuliah Strategi Algoritma, ITB.

[4] Briandelo, W. G. (2025). Pencarian Rute Transjakarta dengan BFS dan DFS. Makalah IF2211 Strategi Algoritma, ITB.
