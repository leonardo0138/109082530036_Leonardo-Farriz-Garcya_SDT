# <h1 align="center">Laporan Praktikum Modul 14 - Graph</h1> 

<p align="center">Leonardo Farriz Garcya - 109082530036</p>

# Dasar Teori
#### A. Konsep Graph<br/>
 
Graph adalah struktur data yang dipakai untuk menggambarkan hubungan antar objek, misalnya antar kota, antar mata kuliah, atau antar tugas dalam sebuah proyek.
 
#### 1. Pengertian dan Jenis Graph
 
Graph terdiri dari himpunan tidak kosong berisi simpul (*node* atau *vertex*) dan sisi (*edge*) yang menghubungkan simpul-simpul tersebut. Contohnya pada jaringan jalan, persimpangan dimodelkan sebagai simpul dan ruas jalan di antaranya sebagai sisi [1]. Berdasarkan arah sisinya, graph dibedakan menjadi graph berarah (*directed graph*), yang sisinya memiliki arah, dan graph tak berarah (*undirected graph*), yang sisinya tidak memiliki arah sehingga dua simpul dikatakan bertetangga bila terhubung oleh sebuah sisi. Sisi juga dapat diberi bobot, seperti jarak atau waktu tempuh, sehingga terbentuk graph berbobot (*weighted graph*) [4].
 
#### 2. Representasi Graph
 
Ada dua cara representasi yang dibahas pada modul. Cara pertama adalah *adjacency matrix*, yaitu array dua dimensi berukuran n x n yang bernilai 1 bila dua simpul bertetangga dan 0 bila tidak. Cara kedua adalah multi linked list, di mana setiap simpul menyimpan list berisi alamat simpul-simpul yang bertetangga dengannya. Pada praktikum dipakai multi linked list karena sifatnya yang dinamis. Dalam penelitian lain, representasi serupa berbentuk *adjacency list* dipilih untuk graph jaringan jalan karena graph tersebut bersifat jarang (*sparse*), yakni jumlah sisinya jauh lebih sedikit dibanding kemungkinan maksimalnya [1].
 
#### 3. Topological Sort
 
Topological sort adalah proses mengubah urutan parsial (*partial order*) pada graph berarah menjadi urutan linear. Penerapannya antara lain untuk menyusun urutan mata kuliah berdasarkan prasyarat, urutan pengerjaan tugas pada proyek, dan urutan pembuatan tabel yang saling bergantung. Proses ini hanya dapat dilakukan pada graph berarah tanpa siklus (*directed acyclic graph*/DAG), dan salah satu algoritmanya, yaitu algoritma Kahn, bekerja dengan menghapus simpul tanpa prasyarat secara berulang; bila jumlah simpul yang berhasil diproses kurang dari jumlah seluruh simpul, berarti graph tersebut mengandung siklus [3]. Pada modul, solusi pertama memakai multi linked list dengan list *Leader* yang mencatat jumlah *predecessor* dan list *Trailer* untuk simpul penerus, dikerjakan dalam dua tahap. Solusi kedua bersifat fungsional, memakai list linear sederhana berisi pasangan *<Precc, Succ>*.
 
### B. Implementasi dan Penelusuran Graph dalam C++<br/>
 
Di C++, graph diwujudkan sebagai ADT yang dipecah ke dalam file header dan body, sama seperti ADT pada modul-modul sebelumnya, lalu dilengkapi dengan algoritma penelusuran.
 
#### 1. Struktur ADT Graph dan Primitifnya
 
Graph disusun dari tiga tipe: `ElmNode` yang menyimpan *info*, penanda *Visited*, jumlah *Pred*, pointer *firstEdge* ke list sisi, dan pointer *Next* ke simpul berikutnya; `ElmEdge` yang menyimpan alamat simpul tujuan (*Node*) dan pointer *Next*; serta `Graph` yang hanya memuat pointer *First* ke simpul pertama. Primitif yang disediakan meliputi `AllocateNode()`, `AllocateEdge()`, `CreateGraph()`, `InsertNode()`, `DeleteNode()`, `ConnectNode()`, `DisconnectNode()`, `FindNode()`, `FindEdge()`, `PrintInfoGraph()`, dan `PrintTopologicalSort()`. Pada latihan, ADT graph tak berarah dibuat dengan info bertipe `char` dan primitif `CreateGraph()`, `InsertNode()`, `ConnectNode()`, serta `PrintInfoGraph()`.
 
#### 2. Penelusuran Breadth First Search (BFS)
 
BFS menelusuri graph level demi level: simpul awal dikunjungi lebih dulu, disusul seluruh tetangganya, lalu tetangga dari tetangga tersebut, dan seterusnya. Penelusuran ini memakai antrian (*queue*) dengan prinsip FIFO [2]. Pada graph contoh di modul dengan simpul A sampai H, urutan kunjungannya adalah A B C D E F G H. Sebuah penelitian pada graph jaringan jalan menggambarkan pola ini sebagai penyebaran radial dari titik awal [1].
 
#### 3. Penelusuran Depth First Search (DFS)
 
DFS menelusuri satu cabang sampai ke simpul terdalam, lalu kembali dan mencoba cabang lain. Penelusuran ini memakai tumpukan (*stack*) dengan prinsip LIFO, atau secara setara dengan rekursi [2]. Pada graph contoh yang sama, urutan kunjungannya adalah A B D H E F C G. Dibanding BFS, DFS lebih hemat memori karena kebutuhan ruangnya hanya O(b x d), tetapi tidak menjamin ditemukannya jalur terpendek [2]. Pada penelitian rute kurir, DFS dinilai cocok karena menuntaskan satu kawasan sebelum berpindah ke kawasan lain [1].
 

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

<p>Pada adjacency list, setiap node menyimpan daftar node yang bertetangga dengannya. Di `graph.h`, `infoGraph` adalah nama lain untuk `char`, jadi tiap node diberi nama berupa satu huruf. `ElmNode` menyimpan `info` (nama node), `visited` (penanda 0 atau 1 yang dipakai saat penelusuran), `firstEdge` (penunjuk ke edge pertama milik node itu), dan `Next` (penunjuk ke node berikutnya di daftar utama). `ElmEdge` menyimpan `Node` (node tujuan dari edge itu) dan `Next` (edge berikutnya milik node yang sama). `adrNode` dan `adrEdge` adalah nama lain untuk pointer ke `ElmNode` dan `ElmEdge`, dan `struct Graph` hanya punya `First`, yaitu penunjuk ke node pertama. Jadi graph ini terdiri dari satu linked list node, dan tiap node punya linked list edge sendiri. Header ini juga memuat deklarasi semua fungsi, dan baris `#ifndef`, `#define`, dan `#endif` mencegah header terbaca dua kali.</p>
 
<p>Di `graph.cpp`, `CreateGraph()` membuat graph kosong dengan mengisi `First` dengan `NULL`. `AlokasiNode()` dan `AlokasiEdge()` membuat node dan edge baru dengan `new`, dengan `visited` diawali 0. `InsertNode()` menambah node di akhir daftar node, dan `FindNode()` menelusuri daftar node untuk mencari alamat node berdasarkan `info`-nya, atau mengembalikan `NULL` kalau tidak ada. `ConnectNode()` menghubungkan dua node dengan mencari kedua node-nya lebih dulu. Karena graph ini tidak berarah, dibuat dua edge: satu dari `info1` ke `info2` dan satu lagi dari `info2` ke `info1`, masing-masing disisipkan di depan list edge. Kalau salah satu node tidak ditemukan, muncul pesan "Node tidak ditemukan!". Karena edge baru selalu disisipkan di depan, tetangga yang ditambahkan paling akhir akan tampil paling awal pada daftar.</p>
 
<p>`DisconnectNode()` menghapus satu edge dari `node1` yang mengarah ke `node2`: list edge milik `node1` ditelusuri sambil mencatat edge sebelumnya, lalu edge yang cocok dilepas dan dihapus dari memori. `DeleteNode()` menghapus sebuah node beserta semua edge-nya dalam lima langkah. Pertama, node yang akan dihapus dicari dengan `FindNode()`. Kedua, setiap node lain diperiksa dan edge yang mengarah ke node itu diputus dengan `DisconnectNode()`. Ketiga, seluruh edge milik node itu sendiri dihapus. Keempat, node dilepas dari daftar utama (kasus di awal atau di tengah/akhir). Kelima, node dihapus dari memori dengan `delete`. `PrintInfoGraph()` mencetak setiap node beserta tetangga-tetangganya, dan `ResetVisited()` mengembalikan `visited` semua node ke 0 sebelum penelusuran dimulai.</p>
 
<p>Ada dua cara menelusuri graph. `PrintBFS()` (*Breadth First Search*) memakai *queue* dari pustaka `<queue>`, dan menjelajah graph level demi level. Node awal dimasukkan ke queue dan ditandai sudah dikunjungi. Selama queue belum kosong, node paling depan diambil lalu dicetak, kemudian semua tetangganya yang belum dikunjungi ditandai dan dimasukkan ke queue. `PrintDFS()` (*Depth First Search*) memakai *stack* dari pustaka `<stack>`, dan menjelajah sedalam mungkin ke satu arah sebelum kembali. Node awal dimasukkan ke stack. Selama stack belum kosong, node teratas diambil, dan kalau belum dikunjungi, node itu ditandai, dicetak, lalu semua tetangganya yang belum dikunjungi dimasukkan ke stack. Karena stack bersifat LIFO, tetangga yang dimasukkan terakhir (yang tampil paling awal di daftar) dikunjungi lebih dulu.</p>
 
<p>Di `main()`, graph dibuat dengan enam node (A sampai F), lalu dihubungkan dengan delapan edge: A-B, A-D, B-C, D-C, B-E, C-E, C-F, dan E-F. Bentuk graph-nya seperti ini:
 
```
A ---- B ---- E
|      |    / |
|      |  /   |
D ---- C ---- F
```
 
<p>Program menampilkan adjacency list, lalu hasil BFS dan DFS yang dimulai dari A. BFS menelusuri A, lalu tetangga A (D dan B), lalu tetangga selanjutnya (C, E, F), sedangkan DFS dari A masuk ke B terlebih dulu, lalu C, lalu D, E, dan F. Setelah itu node E dihapus dengan `DeleteNode()`, dilanjutkan dengan `FindNode()` untuk memastikan E sudah tidak ada. Adjacency list dan hasil penelusuran ditampilkan lagi: sekarang E hilang dari semua daftar tetangga, dan kedua penelusuran hanya melewati lima node yang tersisa (A, B, C, D, F).</p>

## Unguided

### soal1.

## graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H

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
void ResetVisited(Graph &G);

void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif
```
## graph.cpp
```C++
#include <iostream>
#include <queue>
#include "graph.h"
using namespace std;

void CreateGraph(Graph &G) {
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) return P;
        P = P->Next;
    }
    return NULL;
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) return;

    adrEdge E1 = new ElmEdge;
    E1->Node = N2;
    E1->Next = N1->firstEdge;
    N1->firstEdge = E1;

    adrEdge E2 = new ElmEdge;
    E2->Node = N1;
    E2->Next = N2->firstEdge;
    N2->firstEdge = E2;
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << P->info << " -> ";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

static void DFS(adrNode N) {
    if (N == NULL) return;
    N->visited = 1;
    cout << N->info << " ";
    adrEdge E = N->firstEdge;
    while (E != NULL) {
        if (E->Node->visited == 0) {
            DFS(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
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
        adrNode P = Q.front();
        Q.pop();
        cout << P->info << " ";

        adrEdge E = P->firstEdge;
        while (E != NULL) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
            E = E->Next;
        }
    }
    cout << endl;
}

```
## main.cpp
```C++
#include <iostream>
#include "graph.h"
using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode Gn = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, Gn);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(Gn, H);

    cout << "=== Isi Graph (Adjacency List) ===" << endl;
    PrintInfoGraph(G);

    cout << endl << "=== Penelusuran DFS (mulai dari A) ===" << endl;
    PrintDFS(G, A);

    cout << endl << "=== Penelusuran BFS (mulai dari A) ===" << endl;
    PrintBFS(G, A);

    return 0;
}

```

### Output Unguided 1 :
<img src = "https://github.com/leonardo0138/109082530036_Leonardo-Farriz-Garcya_SDT/blob/main/modul_14/output/image.png" >

<p>Di `graph.h`, `infoGraph` adalah nama lain untuk `char`, jadi tiap node diberi nama berupa satu huruf. `ElmNode` menyimpan `info` (nama node), `visited` (penanda 0 atau 1 yang dipakai saat penelusuran), `firstEdge` (penunjuk ke edge pertama milik node itu), dan `Next` (penunjuk ke node berikutnya di daftar utama). `ElmEdge` menyimpan `Node` (node tujuan dari edge itu) dan `Next` (edge berikutnya milik node yang sama). `adrNode` dan `adrEdge` adalah nama lain untuk pointer ke `ElmNode` dan `ElmEdge`, dan `struct Graph` hanya punya `first`, yaitu penunjuk ke node pertama. Jadi graph ini terdiri dari satu linked list node, dan tiap node punya linked list edge sendiri. Header ini juga memuat deklarasi delapan fungsi, dan baris `#ifndef`, `#define`, dan `#endif` mencegah header terbaca dua kali.</p>
 
<p>Di `graph.cpp`, `CreateGraph()` membuat graph kosong dengan mengisi `first` dengan `NULL`. `InsertNode()` membuat node baru dengan `new`, mengisi `info`, mengisi `visited` dengan 0, lalu menaruhnya di akhir daftar node. `FindNode()` menelusuri daftar node untuk mencari alamat node berdasarkan `info`-nya, atau mengembalikan `NULL` kalau tidak ada. `ConnectNode()` menghubungkan dua node yang alamatnya sudah diketahui. Karena graph ini tidak berarah, dibuat dua edge: satu dari `N1` ke `N2` dan satu lagi dari `N2` ke `N1`, masing-masing disisipkan di depan list edge. Akibatnya, tetangga yang ditambahkan paling akhir akan tampil paling awal pada daftar. `PrintInfoGraph()` mencetak setiap node diikuti tetangga-tetangganya, dan `ResetVisited()` mengembalikan `visited` semua node ke 0 sebelum penelusuran dimulai.</p>
 
<p>Ada dua cara menelusuri graph. `PrintDFS()` (*Depth First Search*) memanggil `ResetVisited()` lalu fungsi `DFS()` yang bekerja secara rekursif. Fungsi `DFS()` ditulis `static`, artinya hanya bisa dipakai di dalam file `graph.cpp`. Pada tiap node, `visited` diisi 1 dan `info` dicetak, lalu fungsi menelusuri semua tetangganya dan memanggil dirinya sendiri untuk tetangga yang belum dikunjungi. Dengan begitu penelusuran masuk sedalam mungkin ke satu arah dulu, baru kembali dan mencoba arah lain. `PrintBFS()` (*Breadth First Search*) memakai *queue* dari pustaka `<queue>`, dan menjelajah graph level demi level. Node awal ditandai dan dimasukkan ke queue. Selama queue belum kosong, node paling depan diambil lalu dicetak, kemudian semua tetangganya yang belum dikunjungi ditandai dan dimasukkan ke queue. Penanda `visited` dipakai di kedua cara supaya node yang sama tidak dikunjungi dua kali, karena graph bisa punya jalur yang membentuk lingkaran.</p>
 
<p>Di `main()`, graph dibuat dengan delapan node (A sampai H), dan alamat tiap node dicari dengan `FindNode()` lalu disimpan di variabel masing-masing. Node G disimpan di variabel `Gn` karena nama `G` sudah dipakai untuk graph-nya. Lalu sepuluh edge dibuat dengan `ConnectNode()`: A-B, A-C, B-D, B-E, C-F, C-G, D-H, E-H, F-H, dan G-H. Struktur graph-nya bisa digambarkan per level seperti ini, dengan H terhubung ke D, E, F, dan G:
 
```
Level 0:              A
Level 1:           B     C
Level 2:         D   E  F   G
Level 3:              H
```
 
<p>Program menampilkan adjacency list, lalu hasil DFS dan BFS yang dimulai dari A. DFS dari A masuk ke C lebih dulu karena C berada paling depan di daftar tetangga A, lalu turun ke G, H, F, dan E, baru kembali ke B dan D. BFS dari A mengunjungi kedua tetangga A (C lalu B), lalu tetangga-tetangga mereka (G, F, E, D), dan terakhir H di level paling bawah.</p>

## Kesimpulan
 
<p>BFS dan DFS ternyata mirip sekali. Keduanya memakai penanda <code>visited</code> agar simpul yang bisa dicapai lewat beberapa jalur, seperti H pada unguided yang terhubung ke empat simpul, tidak dicetak berulang dan penelusuran tidak berputar di lingkaran. Yang membedakan hanya tempat simpul menunggu gilirannya. Pada BFS simpul antre di queue sehingga penelusuran melebar per level (A C B G F E D H), sedangkan pada DFS simpul ditumpuk di stack atau lewat rekursi sehingga penelusuran masuk sedalam mungkin lebih dulu (A C G H F E B D). Rekursi pada unguided dan stack eksplisit pada guided mengerjakan hal yang sama, bedanya rekursi memakai call stack milik program. Sisi baru selalu disisipkan di depan list, penelusuran dari A pada unguided masuk ke C lebih dulu, bukan B yang lebih awal dihubungkan.</p>
 
<p>Graph terasa seperti tempat bertemunya semua yang sudah dipelajari. Linked list menjadi wadah datanya, queue dan stack menjadi mesin penelusurannya, dan tree yang punya aturan hierarki kini diperlonggar: hubungan antar simpul boleh bercabang ke banyak arah dan boleh membentuk lingkaran. Hal-hal lama itu tidak diganti, hanya dipakai ulang dengan cara yang lebih bebas, dan itu yang membuat graph bisa dipakai untuk masalah yang tidak muat di struktur sebelumnya, seperti jaringan jalan atau urutan prasyarat.</p>

## Referensi

<br> [1] T. B. Prasetyo, N. L. D. Sintiari, dan K. Telaumbanua, "Analisis Komparatif Pola Traversal BFS dan DFS pada Graf Jaringan Jalan Nyata untuk Sistem Distribusi Kurir," *Jurnal Sifo Mikroskil (JSM)*, vol. 27, no. 1, hlm. 127–146, April 2026.
 
<br> [2] Budiansyah, I. R. Komala, dan L. Nurhayati, "Analisis Komparatif Strategi Algoritma Pencarian Dalam Penyelesaian Masalah Kecerdasan Buatan," *Infoman's: Jurnal Ilmu-ilmu Informatika dan Manajemen*, vol. 19, no. 2, November 2025.
 
<br> [3] I. Fauzan, M. A. Hasbi, dan F. A. Sukmono, "Topological Sorting Berbasis Decrease and Conquer: Implementasi Algoritma Kahn Menggunakan Java dan Analisis Kompleksitas Waktu," *Jurnal Inovasi Informatika dan Bisnis Digital (JIIBD)*, vol. 1, no. 3, hlm. 91–96, Juli 2026.
 