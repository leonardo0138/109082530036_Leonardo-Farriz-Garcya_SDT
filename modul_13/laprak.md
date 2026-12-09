# <h1 align="center">Laporan Praktikum Modul 13 - Multi Linked List </h1> 

<p align="center">Leonardo Farriz Garcya - 109082530036</p>

# Dasar Teori
#### A.  Konsep Multi Linked List<br/>
 
Multi linked list merupakan pengembangan dari linked list biasa yang dipakai ketika satu data perlu menyimpan sekumpulan data lain yang berkaitan dengannya.
 
#### 1. Pengertian Multi Linked List
 
Multi linked list adalah sekumpulan list berbeda yang memiliki keterhubungan satu sama lain, di mana setiap elemen dalam list dapat membentuk list-nya sendiri. Biasanya terdapat list induk dan list anak, misalnya list pegawai sebagai induk dan list anak milik masing-masing pegawai, sehingga setiap elemen induk menunjuk ke satu list anak. Konsep ini dibangun di atas linked list yang pada dasarnya menyimpan data dalam simpul-simpul yang saling terhubung lewat pointer [3].
 
#### 2. Struktur Data Multi Linked List
 
Secara struktur, elemen anak berisi *info* beserta pointer *next* dan *prev*, sedangkan list anak memiliki pointer *first* dan *last*. Elemen induk memiliki *info*, satu list anak, serta pointer *next* dan *prev* ke elemen induk lainnya, dan list induk juga memiliki pointer *first* dan *last*. Dengan demikian, baik list induk maupun list anak sama-sama berbentuk doubly linked list, yaitu list yang tiap simpulnya terhubung oleh dua pointer sehingga dapat ditelusuri dari dua arah [1].
 
#### 3. Operasi Insert dan Delete pada Induk dan Anak
 
Untuk menambah atau menghapus elemen anak, elemen induknya harus diketahui lebih dulu lewat proses pencarian, kemudian operasi dilakukan pada list anak milik induk tersebut, misalnya *insert last* yang meletakkan anak baru di posisi terakhir list anak. Sementara itu, penambahan elemen induk mengikuti konsep *insert* pada singly, doubly, dan circular linked list. Pada penghapusan elemen induk, seluruh anak milik induk tersebut juga harus ikut dihapus agar tidak ada elemen anak yang tertinggal di memori.
 
### B. Implementasi Multi Linked List dan Varian Linked List dalam C++<br/>
 
Pada praktiknya, ADT multi linked list di C++ disusun dari primitif yang mirip dengan list biasa, hanya saja dibuat untuk dua jenis list sekaligus.
 
#### 1. Primitif ADT Multi Linked List
 
Karena terdiri dari dua list, hampir setiap primitif pada multi linked list memiliki pasangan untuk induk dan anak, seperti `CreateList()` dan `CreateListAnak()`, `alokasi()` dan `alokasiAnak()`, `insertFirst()` dan `insertFirstAnak()`, serta `delFirst()` dan `delFirstAnak()`. Selain itu tersedia pula primitif pencarian (`findElm()`), penampilan data (`printInfo()`), penghitungan jumlah elemen (`nbList()`), dan `delAll()` untuk menghapus seluruh elemen sekaligus dealokasinya. Seluruhnya dipisahkan dalam file header (.h) dan body (.cpp) seperti penerapan ADT pada modul-modul sebelumnya.
 
#### 2. Varian Circular Linked List
 
Selain doubly linked list, terdapat juga circular linked list, yaitu list yang elemen terakhirnya menunjuk kembali ke elemen pertama sehingga membentuk lingkaran [1]. Pada latihan, ADT circular list dibuat dengan elemen yang hanya memiliki satu pointer *next* dan list yang hanya memiliki pointer *first*, dengan data berupa mahasiswa yang terdiri dari nama, NIM, jenis kelamin, dan IPK. Pencarian elemen pada list ini dilakukan berdasarkan NIM.
 
#### 3. Keunggulan Linked List dalam Pengelolaan Data
 
Linked list memakai alokasi memori dinamis sehingga tidak memerlukan ukuran yang ditentukan di awal seperti array, dan elemen dapat ditambah atau dihapus tanpa menggeser elemen lainnya. Karena itulah struktur ini cocok untuk data yang sering berubah, meski elemennya hanya bisa diakses secara berurutan mulai dari simpul awal dan tidak bisa langsung diloncati seperti pada array [2].

## Guided

### 1. 

## mll.h
```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct kategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    kategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// IsEmpty & Create List
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// Alokasi & Dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// Operasi Parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// Operasi Child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// Operasi Print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// Operasi Hapus List
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

## mll.cpp
```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    return (LInduk.first == NULL);
}

bool isEmptyAnak(listAnak LAnak)
{
    return (LAnak.first == NULL);
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// Alokasi & Dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// Operasi pada Parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk))
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan ke urutan pertama!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk))
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan ke urutan terakhir!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
        return;
    }
    if (nodePrevParent == LInduk.last)
    {
        insertLastParent(LInduk, nodeBaruParent);
    }
    else
    {
        nodeBaruParent->next = nodePrevParent->next;
        nodeBaruParent->prev = nodePrevParent;
        (nodePrevParent->next)->prev = nodeBaruParent;
        nodePrevParent->next = nodeBaruParent;
        cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan setelah " << nodePrevParent->isidata.namaKategori << endl;
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List Induk kosong!" << endl;
        return;
    }
    NodeParent nodeHapus = LInduk.first;
    if (LInduk.first == LInduk.last)
    {
        LInduk.first = LInduk.last = NULL;
    }
    else
    {
        LInduk.first = LInduk.first->next;
        LInduk.first->prev = NULL;
        nodeHapus->next = NULL;
    }
    if (nodeHapus->L_Anak.first != NULL)
    {
        hapusListAnak(nodeHapus->L_Anak);
    }
    dealokasiNodeParent(nodeHapus);
    cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List Induk kosong!" << endl;
        return;
    }
    NodeParent nodeHapus = LInduk.last;
    if (LInduk.first == LInduk.last)
    {
        LInduk.first = LInduk.last = NULL;
    }
    else
    {
        LInduk.last = LInduk.last->prev;
        nodeHapus->prev = NULL;
        LInduk.last->next = NULL;
    }
    if (nodeHapus->L_Anak.first != NULL)
    {
        hapusListAnak(nodeHapus->L_Anak);
    }
    dealokasiNodeParent(nodeHapus);
    cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
        return;
    }
    if (nodePrev != NULL && nodePrev->next != NULL)
    {
        NodeParent nodeHapus = nodePrev->next;
        nodePrev->next = nodeHapus->next;
        if (nodeHapus->next != NULL)
        {
            (nodeHapus->next)->prev = nodePrev;
        }
        else
        {
            LInduk.last = nodePrev;
        }
        nodeHapus->next = NULL;
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus!" << endl;
    }
    else
    {
        cout << "Node prev tidak valid!" << endl;
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
        return;
    }
    NodeParent nodeBantu = LInduk.first;
    int index = 1;
    bool ketemu = false;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->isidata.idKategori == IDCari)
        {
            cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
            cout << "ID : " << nodeBantu->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
            ketemu = true;
            break;
        }
        nodeBantu = nodeBantu->next;
        index++;
    }
    if (!ketemu)
    {
        cout << "Data ID parent tidak ditemukan di dalam list induk!" << endl;
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List Induk kosong!" << endl;
        return;
    }
    NodeParent nodeBantu = LInduk.first;
    bool ketemu = false;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->isidata.idKategori == IDCari)
        {
            nodeBantu->isidata.namaKategori = newNamaKategori;
            cout << "Update Parent Berhasil! Nama Kategori baru: " << newNamaKategori << endl;
            ketemu = true;
            break;
        }
        nodeBantu = nodeBantu->next;
    }
    if (!ketemu)
    {
        cout << "Data ID parent tidak ditemukan!" << endl;
    }
}

// Operasi Child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL) return;
    if (nodePrevChild == LAnak.last)
    {
        insertLastChild(LAnak, nodeBaruChild);
    }
    else
    {
        nodeBaruChild->next = nodePrevChild->next;
        nodeBaruChild->prev = nodePrevChild;
        (nodePrevChild->next)->prev = nodeBaruChild;
        nodePrevChild->next = nodeBaruChild;
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak)) return;
    NodeChild nodeHapus = LAnak.first;
    if (LAnak.first == LAnak.last)
    {
        LAnak.first = LAnak.last = NULL;
    }
    else
    {
        LAnak.first = LAnak.first->next;
        LAnak.first->prev = NULL;
        nodeHapus->next = NULL;
    }
    dealokasiNodeChild(nodeHapus);
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak)) return;
    NodeChild nodeHapus = LAnak.last;
    if (LAnak.first == LAnak.last)
    {
        LAnak.first = LAnak.last = NULL;
    }
    else
    {
        LAnak.last = LAnak.last->prev;
        nodeHapus->prev = NULL;
        LAnak.last->next = NULL;
    }
    dealokasiNodeChild(nodeHapus);
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) || nodePrev == NULL || nodePrev->next == NULL) return;
    NodeChild nodeHapus = nodePrev->next;
    nodePrev->next = nodeHapus->next;
    if (nodeHapus->next != NULL)
    {
        (nodeHapus->next)->prev = nodePrev;
    }
    else
    {
        LAnak.last = nodePrev;
    }
    nodeHapus->next = NULL;
    dealokasiNodeChild(nodeHapus);
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk)) return;
    NodeParent p = LInduk.first;
    bool ketemu = false;
    while (p != NULL)
    {
        NodeChild c = p->L_Anak.first;
        while (c != NULL)
        {
            if (c->isidata.idMakanan == IDCari)
            {
                cout << "Child ditemukan di Kategori " << p->isidata.namaKategori << ": " << c->isidata.namaMakanan << " - Rp" << c->isidata.harga << endl;
                ketemu = true;
                break;
            }
            c = c->next;
        }
        p = p->next;
    }
    if (!ketemu) cout << "Child ID " << IDCari << " tidak ditemukan." << endl;
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk)) return;
    NodeParent p = LInduk.first;
    bool ketemu = false;
    while (p != NULL)
    {
        NodeChild c = p->L_Anak.first;
        while (c != NULL)
        {
            if (c->isidata.idMakanan == IDCari)
            {
                c->isidata.namaMakanan = newNamaMakanan;
                c->isidata.harga = newHarga;
                cout << "Child ID " << IDCari << " berhasil diupdate." << endl;
                ketemu = true;
                break;
            }
            c = c->next;
        }
        p = p->next;
    }
    if (!ketemu) cout << "Child ID " << IDCari << " tidak ditemukan." << endl;
}

// Operasi Print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "MLL Kosong." << endl;
        return;
    }
    NodeParent p = LInduk.first;
    while (p != NULL)
    {
        cout << "[" << p->isidata.idKategori << "] " << p->isidata.namaKategori << endl;
        NodeChild c = p->L_Anak.first;
        while (c != NULL)
        {
            cout << "  - (" << c->isidata.idMakanan << ") " << c->isidata.namaMakanan << " - Rp" << c->isidata.harga << endl;
            c = c->next;
        }
        p = p->next;
    }
}

void printListInduk(listInduk &LInduk)
{
    NodeParent p = LInduk.first;
    while (p != NULL)
    {
        cout << "[" << p->isidata.idKategori << "] " << p->isidata.namaKategori << endl;
        p = p->next;
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (nodeInduk == NULL) return;
    NodeChild c = nodeInduk->L_Anak.first;
    while (c != NULL)
    {
        cout << "  - (" << c->isidata.idMakanan << ") " << c->isidata.namaMakanan << " - Rp" << c->isidata.harga << endl;
        c = c->next;
    }
}

// Operasi Hapus List
void hapusListAnak(listAnak &LAnak)
{
    while (!isEmptyAnak(LAnak))
    {
        deleteFirstChild(LAnak);
    }
}

void hapusListInduk(listInduk &LInduk)
{
    while (!isEmptyInduk(LInduk))
    {
        deleteFirstParent(LInduk);
    }
}

```
## main.cpp
```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

int main()
{
    listInduk LInduk;
    createListInduk(LInduk);

    // Membuat Parent (Kategori Makanan)
    NodeParent p1 = alokasiNodeParent("K01", "Makanan Berat");
    NodeParent p2 = alokasiNodeParent("K02", "Minuman");
    NodeParent p3 = alokasiNodeParent("K03", "Dessert");

    insertLastParent(LInduk, p1);
    insertLastParent(LInduk, p2);
    insertLastParent(LInduk, p3);

    // Menambahkan Child ke K01
    NodeChild c1 = alokasiNodeChild("M01", "Nasi Goreng", 18000);
    NodeChild c2 = alokasiNodeChild("M02", "Ayam Bakar", 25000);
    insertLastChild(p1->L_Anak, c1);
    insertLastChild(p1->L_Anak, c2);

    // Menambahkan Child ke K02
    NodeChild c3 = alokasiNodeChild("M03", "Es Teh", 5000);
    NodeChild c4 = alokasiNodeChild("M04", "Jus Alpukat", 12000);
    insertLastChild(p2->L_Anak, c3);
    insertLastChild(p2->L_Anak, c4);

    // Menambahkan Child ke K03
    NodeChild c5 = alokasiNodeChild("M05", "Puding Coklat", 10000);
    insertLastChild(p3->L_Anak, c5);

    cout << "\n=== STRUKTUR MLL AWAL ===" << endl;
    printStrukturMLL(LInduk);

    cout << "\n=== CARI & UPDATE ===" << endl;
    findParentByID(LInduk, "K02");
    updateDataParentByID(LInduk, "K02", "Minuman Segar");
    findChildByID(LInduk, "M01");
    updateDataChildByID(LInduk, "M01", "Nasi Goreng Spesial", 22000);

    cout << "\n=== STRUKTUR MLL SETELAH UPDATE ===" << endl;
    printStrukturMLL(LInduk);

    cout << "\n=== HAPUS LIST ===" << endl;
    hapusListInduk(LInduk);
    printStrukturMLL(LInduk);

    return 0;
}
```

<p>MLL adalah linked list yang tiap node-nya punya list lain di dalamnya. Di sini, list induk (*parent*) menyimpan kategori makanan, dan setiap kategori punya list anak (*child*) yang menyimpan daftar makanan di kategori itu. Kedua list berbentuk *doubly linked list*, jadi tiap node punya pointer `next` ke node sesudahnya dan `prev` ke node sebelumnya. Di `mll.h`, `struct DataMakanan` berisi `idMakanan`, `namaMakanan`, dan `harga`, sedangkan `struct kategoriMakanan` berisi `idKategori` dan `namaKategori`. `nodeChild` membungkus satu `DataMakanan` bersama pointer `next` dan `prev`, dan `listAnak` menyimpan penunjuk `first` dan `last` dari list anak. `nodeParent` membungkus satu `kategoriMakanan`, pointer `next` dan `prev`, serta satu list anak (`L_Anak`) milik kategori itu sendiri. `listInduk` menyimpan `first` dan `last` dari list induk. `NodeParent` dan `NodeChild` adalah nama lain untuk pointer ke `nodeParent` dan `nodeChild`. Header ini juga memuat deklarasi semua fungsi, dan baris `#ifndef`, `#define`, dan `#endif` mencegah header terbaca dua kali.</p>
 
<p>Di `mll.cpp`, fungsi dasarnya adalah `createListInduk()` dan `createListAnak()` yang membuat list kosong dengan mengisi `first` dan `last` dengan `NULL`, serta `isEmptyInduk()` dan `isEmptyAnak()` yang mengecek apakah `first` masih `NULL`. `alokasiNodeParent()` dan `alokasiNodeChild()` membuat node baru dengan `new` dan mengisi datanya. Khusus `alokasiNodeParent()`, list anak di dalam node itu juga langsung dikosongkan dengan `createListAnak()`. `dealokasiNodeParent()` dan `dealokasiNodeChild()` menghapus node dari memori dengan `delete` lalu mengisi pointernya dengan `NULL`.</p>
 
<p>Operasi penambahan ada untuk kedua list, masing-masing dalam tiga posisi. `insertFirstParent()` dan `insertFirstChild()` menaruh node baru di depan list, dan `insertLastParent()` dan `insertLastChild()` menaruhnya di belakang. Kalau list masih kosong, node baru langsung menjadi `first` sekaligus `last`, dan kalau tidak, pointer `next` dan `prev` disambungkan ulang. `insertAfterParent()` dan `insertAfterChild()` menyisipkan node baru setelah node yang ditunjuk. Kalau node itu ternyata yang terakhir, fungsi memakai `insertLast`, dan kalau node itu `NULL`, muncul pesan bahwa node tidak valid. Operasi penghapusan juga ada tiga posisi: `deleteFirst`, `deleteLast`, dan `deleteAfter` untuk parent dan child. Kasus khususnya adalah list yang hanya berisi satu node, sehingga `first` dan `last` sama-sama dikembalikan ke `NULL`. Bedanya, saat sebuah parent dihapus, seluruh anaknya ikut dihapus lewat `hapusListAnak()` supaya tidak ada memori yang tertinggal.</p>
 
<p>Untuk pencarian dan pembaruan, `findParentByID()` menelusuri list induk sampai menemukan `idKategori` yang cocok, lalu menampilkan ID, posisi, dan nama kategorinya. `findChildByID()` menelusuri setiap parent beserta list anaknya, dan kalau `idMakanan` ketemu, fungsi menampilkan data makanan itu beserta data parent yang memilikinya. `updateDataParentByID()` mengganti `namaKategori`, dan `updateDataChildByID()` mengganti `namaMakanan` dan `harga` pada node yang ID-nya cocok. Fungsi pencetakan ada tiga: `printStrukturMLL()` menampilkan seluruh parent beserta anak-anaknya, `printListInduk()` hanya menampilkan list parent, dan `printListAnak()` menampilkan anak dari satu parent tertentu. Terakhir, `hapusListInduk()` menghapus seluruh parent sambil memanggil `hapusListAnak()` untuk menghapus anak-anaknya, dan `hapusListAnak()` menghapus semua node di satu list anak. Parameter list yang diubah memakai `&` (*call by reference*) agar yang berubah adalah list aslinya.</p>
 
<p>Di `main()`, list induk dibuat dan diisi tiga kategori: Makanan Berat (K01) lewat `insertFirstParent()`, Minuman (K02) lewat `insertAfterParent()` setelah K01, dan Dessert (K03) lewat `insertLastParent()`. Pointer tiap kategori disimpan di variabel `Kat1`, `Kat2`, dan `Kat3` supaya anak-anaknya mudah dimasukkan lewat `Kat1->L_Anak` dan seterusnya. Kategori K01 diisi dua makanan, K02 diisi dua minuman (Jus Alpukat dimasukkan di depan Es Teh Manis), dan K03 diisi satu dessert. Struktur datanya berbentuk seperti ini:</p>

<p> 
```
K01 Makanan Berat <-> K02 Minuman <-> K03 Dessert
 |                     |                |
 M01 <-> M02           D02 <-> D01      S01
```
</p>
<p>Setelah struktur ditampilkan, program mencoba pencarian (parent K02, child M01, dan child X99 yang memang tidak ada), lalu pembaruan (nama kategori K03 menjadi "Makanan Penutup" dan makanan M01 menjadi "Nasgor Gila" dengan harga 28000), dan menampilkan hasilnya dengan `printListInduk()` dan `printListAnak()`. Bagian terakhir mencoba penghapusan: `deleteFirstChild()` menghapus Jus Alpukat (D02) dari kategori Minuman, dan `deleteLastParent()` menghapus kategori terakhir (K03) beserta anaknya. Setelah struktur akhir ditampilkan, `hapusListInduk()` dipanggil untuk membersihkan seluruh memori sebelum program selesai.</p>

## Unguided

### soal1.

## multilist.h
```C++
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#include <cstddef>
using namespace std;

#define Nil NULL
typedef bool boolean;
typedef int infotypeanak;
typedef int infotypeinduk;

typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

boolean ListEmpty(listinduk L);
boolean ListEmptyAnak(listanak L);

void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
boolean fFindElm(listinduk L, address P);
boolean fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

void delAll(listinduk &L);
void delAllAnak(listanak &L);

#endif
```

## multilist.cpp
```C++
#include "multilist.h"

boolean ListEmpty(listinduk L) { return L.first == Nil; }
boolean ListEmptyAnak(listanak L) { return L.first == Nil; }

void CreateList(listinduk &L) { L.first = Nil; L.last = Nil; }
void CreateListAnak(listanak &L) { L.first = Nil; L.last = Nil; }

address alokasi(infotypeinduk P) {
    address Q = new elemen_list_induk;
    if (Q != Nil) {
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
        CreateListAnak(Q->lanak);
    }
    return Q;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak Q = new elemen_list_anak;
    if (Q != Nil) {
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}

void dealokasi(address P) { delete P; }
void dealokasiAnak(address_anak P) { delete P; }

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil) {
        if (P->info == X) return P;
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil) {
        if (P->info == X) return P;
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) return true;
        Q = Q->next;
    }
    return false;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q == P) return true;
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (!fFindElm(L, P)) return Nil;
    return P->prev;
}

/* Jika P tidak Nil: kembalikan elemen sebelum P (P harus ada di list).
   Jika P Nil: cari elemen dengan info == X, kembalikan elemen sebelumnya. */
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    if (P == Nil) P = findElm(Lanak, X);
    if (P == Nil || !fFindElmanak(Lanak, P)) return Nil;
    return P->prev;
}

void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil) return;
    if (Prec == L.last) {
        insertLast(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) return;
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P == Nil || Prec == Nil) return;
    if (Prec == L.last) {
        insertLastAnak(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    P = L.first;
    if (P == Nil) return;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLast(listinduk &L, address &P) {
    P = L.last;
    if (P == Nil) return;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;
    if (Prec == Nil || Prec->next == Nil) return;
    if (Prec->next == L.last) {
        delLast(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

/* hapus induk berinfo X beserta SEMUA anaknya */
void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) return;
    address D = Nil;
    if (P == L.first) {
        delFirst(L, D);
    } else if (P == L.last) {
        delLast(L, D);
    } else {
        delAfter(L, D, P->prev);
    }
    if (D != Nil) {
        delAllAnak(D->lanak);
        dealokasi(D);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    P = L.first;
    if (P == Nil) return;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    P = L.last;
    if (P == Nil) return;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    P = Nil;
    if (Prec == Nil || Prec->next == Nil) return;
    if (Prec->next == L.last) {
        delLastAnak(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P == Nil) return;
    address_anak D = Nil;
    if (P == L.first) {
        delFirstAnak(L, D);
    } else if (P == L.last) {
        delLastAnak(L, D);
    } else {
        delAfterAnak(L, D, P->prev);
    }
    if (D != Nil) {
        dealokasiAnak(D);
    }
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "(list pegawai kosong)" << endl;
        return;
    }
    address P = L.first;
    while (P != Nil) {
        cout << "Pegawai " << P->info << " -> ";
        printInfoAnak(P->lanak);
        P = P->next;
    }
}

int nbList(listinduk L) {
    int n = 0;
    address P = L.first;
    while (P != Nil) { n++; P = P->next; }
    return n;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "(tidak punya anak)" << endl;
        return;
    }
    address_anak P = Lanak.first;
    while (P != Nil) {
        cout << "[anak " << P->info << "] ";
        P = P->next;
    }
    cout << endl;
}

int nbListAnak(listanak Lanak) {
    int n = 0;
    address_anak P = Lanak.first;
    while (P != Nil) { n++; P = P->next; }
    return n;
}

void delAllAnak(listanak &L) {
    address_anak P;
    while (!ListEmptyAnak(L)) {
        delFirstAnak(L, P);
        dealokasiAnak(P);
    }
}

void delAll(listinduk &L) {
    address P;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        delAllAnak(P->lanak);
        dealokasi(P);
    }
}
```

## main.cpp
```C++
#include "multilist.h"

/* Insert anak: induk harus dicari dulu, lalu anak ditaruh di akhir list anak */
void tambahAnak(listinduk &L, infotypeinduk idInduk, infotypeanak infoAnak) {
    address induk = findElm(L, idInduk);
    if (induk == Nil) {
        cout << "Pegawai " << idInduk << " tidak ditemukan!" << endl;
        return;
    }
    insertLastAnak(induk->lanak, alokasiAnak(infoAnak));
}

int main() {
    listinduk L;
    CreateList(L);

    cout << "1. Insert induk (pegawai 1, 2, 3)" << endl;
    insertLast(L, alokasi(1));
    insertLast(L, alokasi(2));
    insertLast(L, alokasi(3));

    cout << "2. Insert anak" << endl;
    tambahAnak(L, 1, 11);
    tambahAnak(L, 1, 12);
    tambahAnak(L, 1, 13);
    tambahAnak(L, 3, 31);
    tambahAnak(L, 3, 32);
    tambahAnak(L, 9, 99);
    printInfo(L);
    cout << "Jumlah pegawai       : " << nbList(L) << endl;
    address p1 = findElm(L, 1);
    if (p1 != Nil) {
        cout << "Jumlah anak pegawai 1: " << nbListAnak(p1->lanak) << endl;
    }

    cout << endl << "3. Delete anak terakhir pegawai 1" << endl;
    address_anak A = Nil;
    if (p1 != Nil) {
        delLastAnak(p1->lanak, A);
    }
    if (A != Nil) {
        cout << "Anak yang dihapus: " << A->info << endl;
        dealokasiAnak(A);
    } else {
        cout << "Tidak ada anak yang dihapus." << endl;
    }
    printInfo(L);

    cout << endl << "4. Delete anak 31 milik pegawai 3 (delPAnak)" << endl;
    address p3 = findElm(L, 3);
    if (p3 != Nil) {
        delPAnak(p3->lanak, 31);
    }
    printInfo(L);

    cout << endl << "5. Cari elemen" << endl;
    cout << "Pegawai 2 " << (findElm(L, 2) != Nil ? "ada" : "tidak ada") << endl;
    cout << "Pegawai 7 " << (findElm(L, 7) != Nil ? "ada" : "tidak ada") << endl;
    cout << "Anak 12 di pegawai 1 "
         << ((p1 != Nil && findElm(p1->lanak, 12) != Nil) ? "ada" : "tidak ada") << endl;

    cout << endl << "6. Delete induk pegawai 1 (anaknya ikut terhapus)" << endl;
    delP(L, 1);
    printInfo(L);

    cout << endl << "7. Delete semua" << endl;
    delAll(L);
    printInfo(L);
    return 0;
}
```

### Output Unguided 1 :
<img src = "https://github.com/leonardo0138/109082530036_Leonardo-Farriz-Garcya_SDT/blob/main/modul_13/output/soal1.png" >

<p>Program ini membuat *Multi Linked List* (MLL) yang menyimpan data pegawai (induk) beserta anak-anaknya, dan kodenya dibagi jadi tiga file: `multilist.h`, `multilist.cpp`, dan `main.cpp`. MLL adalah linked list yang tiap node-nya punya list lain di dalamnya. Di sini, setiap pegawai punya list anak sendiri, dan kedua list berbentuk *doubly linked list*, jadi tiap node punya pointer `next` ke node sesudahnya dan `prev` ke node sebelumnya. Di `multilist.h`, `infotypeinduk` dan `infotypeanak` adalah nama lain untuk `int`, jadi data yang disimpan berupa angka (nomor pegawai dan nomor anak). `elemen_list_anak` berisi `info`, `next`, dan `prev`, dan `listanak` menyimpan penunjuk `first` dan `last` dari satu list anak. `elemen_list_induk` berisi `info`, satu list anak (`lanak`) miliknya sendiri, serta `next` dan `prev`, dan `listinduk` menyimpan `first` dan `last` dari list induk. `address` dan `address_anak` adalah nama lain untuk pointer ke elemen induk dan elemen anak, `Nil` dipakai sebagai tanda tidak ada node (nilainya `NULL`), dan `boolean` adalah nama lain untuk `bool`. Header ini juga memuat deklarasi semua fungsi, dan baris `#ifndef`, `#define`, dan `#endif` mencegah header terbaca dua kali.</p>
 
<p>Di `multilist.cpp`, `CreateList()` dan `CreateListAnak()` membuat list kosong dengan mengisi `first` dan `last` dengan `Nil`, sedangkan `ListEmpty()` dan `ListEmptyAnak()` mengecek apakah `first` masih `Nil`. `alokasi()` dan `alokasiAnak()` membuat node baru dengan `new` dan mengisi datanya. Khusus `alokasi()`, list anak di dalam node induk itu juga langsung dikosongkan dengan `CreateListAnak()`. `dealokasi()` dan `dealokasiAnak()` menghapus node dari memori dengan `delete`. Untuk pencarian, `findElm()` ditulis dua kali dengan parameter berbeda (*overloading*): satu menelusuri list induk dan satu menelusuri list anak, dan keduanya mengembalikan alamat node yang `info`-nya sama dengan `X`, atau `Nil` kalau tidak ketemu. `fFindElm()` dan `fFindElmanak()` mengecek apakah suatu alamat node benar-benar ada di list. `findBefore()` mengembalikan node sebelum `P` di list induk, dan `findBeforeAnak()` melakukan hal yang sama di list anak, dengan tambahan: kalau `P` kosong, node dicari dulu dari nilai `X`.</p>
 
<p>Operasi penambahan ada untuk kedua list, masing-masing dalam tiga posisi. `insertFirst()` dan `insertFirstAnak()` menaruh node baru di depan list, dan `insertLast()` serta `insertLastAnak()` menaruhnya di belakang. Kalau list masih kosong, node baru langsung menjadi `first` sekaligus `last`, dan kalau tidak, pointer `next` dan `prev` disambungkan ulang. `insertAfter()` dan `insertAfterAnak()` menyisipkan node baru setelah node `Prec`; kalau `Prec` ternyata node terakhir, fungsi memakai `insertLast`. Operasi penghapusan juga tiga posisi. `delFirst()` dan `delLast()` melepas node paling depan atau paling belakang, dengan kasus khusus kalau list hanya berisi satu node, sehingga `first` dan `last` dikembalikan ke `Nil`. `delAfter()` melepas node setelah `Prec`. Hasil pelepasan dikembalikan lewat parameter `P` (`address &P`), jadi pemanggil yang memutuskan kapan node itu dihapus dari memori. Versi anaknya adalah `delFirstAnak()`, `delLastAnak()`, dan `delAfterAnak()`.</p>
 
<p>`delP()` menghapus pegawai yang `info`-nya sama dengan `X`: node dicari dengan `findElm()`, dilepas dari list sesuai posisinya (awal, akhir, atau tengah), lalu seluruh anaknya dihapus dengan `delAllAnak()` sebelum node induk dihapus dari memori. `delPAnak()` melakukan hal serupa untuk satu anak dalam sebuah list anak. `printInfo()` menampilkan setiap pegawai beserta anak-anaknya lewat `printInfoAnak()`, dan menampilkan "(list pegawai kosong)" atau "(tidak punya anak)" kalau list-nya kosong. `nbList()` dan `nbListAnak()` menghitung jumlah node. `delAllAnak()` menghapus semua anak dalam satu list, dan `delAll()` menghapus semua pegawai beserta anak-anaknya, sehingga tidak ada memori yang tertinggal. Parameter list yang diubah memakai `&` (*call by reference*) agar yang berubah adalah list aslinya.</p>
 
<p>Di `main()`, ada fungsi bantu `tambahAnak()` yang mencari pegawai dengan `findElm()` lalu menaruh anak baru di akhir list anak pegawai itu, atau menampilkan pesan kalau pegawainya tidak ada. Program berjalan dalam tujuh langkah. Langkah 1 memasukkan pegawai 1, 2, dan 3. Langkah 2 memasukkan anak 11, 12, dan 13 ke pegawai 1, serta anak 31 dan 32 ke pegawai 3, sementara percobaan menambah anak 99 ke pegawai 9 gagal karena pegawai 9 tidak ada. Setelah itu data ditampilkan bersama jumlah pegawai (3) dan jumlah anak pegawai 1 (3). Langkah 3 menghapus anak terakhir pegawai 1 (anak 13) dengan `delLastAnak()` lalu membebaskan memorinya. Langkah 4 menghapus anak 31 milik pegawai 3 dengan `delPAnak()`. Langkah 5 mencari elemen: pegawai 2 ada, pegawai 7 tidak ada, dan anak 12 di pegawai 1 ada. Langkah 6 menghapus pegawai 1 dengan `delP()` sehingga anak-anaknya ikut terhapus, dan langkah 7 menghapus semuanya dengan `delAll()`.</p>


### soal2.

## circularlist.h
```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
#include <cstddef>
using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};
typedef mahasiswa infotype;

typedef struct ElmList *address;
struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

void CreateList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);

void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);

void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);

address findElm(List L, infotype x);
void printInfo(List L);

#endif
```

## circularlist.cpp
```C++
#include "circularlist.h"

void CreateList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    if (P != Nil) {
        P->info = x;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    } else {
        address last = L.First;
        while (last->next != L.First) last = last->next;
        P->next = L.First;
        last->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (Prec == Nil) return;
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P) {
    if (L.First == Nil) {
        insertFirst(L, P);
    } else {
        address last = L.First;
        while (last->next != L.First) last = last->next;
        last->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    P = Nil;
    if (L.First == Nil) return;
    P = L.First;
    if (P->next == P) {
        L.First = Nil;
    } else {
        address last = L.First;
        while (last->next != L.First) last = last->next;
        L.First = P->next;
        last->next = L.First;
    }
    P->next = Nil;
}

void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;
    if (Prec == Nil || Prec->next == Prec) return;
    P = Prec->next;
    if (P == L.First) {
        deleteFirst(L, P);
        return;
    }
    Prec->next = P->next;
    P->next = Nil;
}

void deleteLast(List &L, address &P) {
    P = Nil;
    if (L.First == Nil) return;
    if (L.First->next == L.First) {
        deleteFirst(L, P);
        return;
    }
    address Q = L.First;
    while (Q->next->next != L.First) Q = Q->next;
    P = Q->next;
    Q->next = L.First;
    P->next = Nil;
}

address findElm(List L, infotype x) {
    if (L.First == Nil) return Nil;
    address P = L.First;
    do {
        if (P->info.nim == x.nim) return P;
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        cout << "(list kosong)" << endl;
        return;
    }
    address P = L.First;
    do {
        cout << "Nama : " << P->info.nama << endl;
        cout << "NIM  : " << P->info.nim << endl;
        cout << "L/P  : " << P->info.jenis_kelamin << endl;
        cout << "IPK  : " << P->info.ipk << endl;
        cout << endl;
        P = P->next;
    } while (P != L.First);
}
```

## main.cpp
```C++
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main() {
    List L;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    CreateList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);
    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);
    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);
    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);
    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);

    printInfo(L);

    address D;
    cout << "deleteFirst" << endl;
    deleteFirst(L, D);
    cout << "Dihapus: " << D->info.nama << endl << endl;
    dealokasi(D);

    cout << "deleteLast" << endl;
    deleteLast(L, D);
    cout << "Dihapus: " << D->info.nama << endl << endl;
    dealokasi(D);

    cout << "deleteAfter (setelah NIM 03)" << endl;
    x.nim = "03";
    P1 = findElm(L, x);
    deleteAfter(L, P1, D);
    cout << "Dihapus: " << D->info.nama << endl << endl;
    dealokasi(D);

    cout << "findElm NIM 99" << endl;
    x.nim = "99";
    cout << (findElm(L, x) == Nil ? "Tidak ditemukan (Nil)" : "Ditemukan") << endl << endl;

    cout << "isi list sekarang" << endl;
    printInfo(L);
    return 0;
}
```

### Output Unguided 2 :
<img src = "https://github.com/leonardo0138/109082530036_Leonardo-Farriz-Garcya_SDT/blob/main/modul_13/output/soal2.png" >
<img src = "https://github.com/leonardo0138/109082530036_Leonardo-Farriz-Garcya_SDT/blob/main/modul_13/output/soal2.1.png" >

<p>Program ini membuat *circular singly linked list* untuk menyimpan data mahasiswa, dan kodenya dibagi jadi tiga file: `circularlist.h`, `circularlist.cpp`, dan `main.cpp`. Bedanya dengan singly linked list biasa, node terakhir pada circular list tidak menunjuk ke `Nil`, tetapi kembali ke node pertama, sehingga list membentuk lingkaran. Di `circularlist.h`, `struct mahasiswa` berisi `nama` dan `nim` (`string`), `jenis_kelamin` (`char`), dan `ipk` (`float`), dan `infotype` adalah nama lain untuk `mahasiswa`. `ElmList` membungkus satu `info` bersama pointer `next`, dan `address` adalah nama lain untuk pointer ke `ElmList`. `struct List` hanya punya `First`, yaitu penunjuk ke node pertama, dan `Nil` dipakai sebagai tanda list kosong (nilainya `NULL`). Header ini juga memuat deklarasi sebelas fungsi, dan baris `#ifndef`, `#define`, dan `#endif` mencegah header terbaca dua kali.</p>
 
<p>Di `circularlist.cpp`, `CreateList()` membuat list kosong dengan mengisi `First` dengan `Nil`. `alokasi()` membuat node baru dengan `new` dan mengisi `info`, sedangkan `dealokasi()` menghapus node dari memori dengan `delete` lalu mengisi pointernya dengan `Nil`. Untuk penambahan, `insertFirst()` menangani dua keadaan: kalau list kosong, node baru menjadi `First` dan `next`-nya menunjuk ke dirinya sendiri, dan kalau tidak, fungsi mencari node terakhir (node yang `next`-nya adalah `First`), lalu node baru disambungkan di depan dan `First` dipindah ke node baru. `insertLast()` mencari node terakhir dengan cara yang sama lalu menyambungkan node baru di belakangnya dan mengarahkan `next` node baru ke `First`. Kalau list kosong, ia memakai `insertFirst()`. `insertAfter()` menyisipkan node `P` tepat setelah node `Prec`: `next` milik `P` diarahkan ke node sesudah `Prec`, lalu `next` milik `Prec` diarahkan ke `P`.</p>
 
<p>Untuk penghapusan, node yang dilepas dikembalikan lewat parameter `P` (`address &P`), jadi pemanggil yang memutuskan kapan node itu dihapus dari memori. `deleteFirst()` melepas node pertama: kalau list hanya berisi satu node (`P->next == P`), `First` dikembalikan ke `Nil`, dan kalau tidak, `First` dipindah ke node berikutnya dan `next` dari node terakhir diarahkan ke `First` yang baru. `deleteLast()` mencari node kedua dari belakang (`Q`), melepas node setelahnya, lalu mengarahkan `Q->next` ke `First`. Kalau hanya ada satu node, fungsi memakai `deleteFirst()`. `deleteAfter()` melepas node setelah `Prec` dengan menyambungkan `Prec->next` ke node sesudahnya. Kalau node yang akan dilepas ternyata `First`, fungsi memakai `deleteFirst()` agar `First` ikut diperbarui. `findElm()` mencari node berdasarkan `nim` dengan perulangan `do...while` yang berhenti begitu kembali ke `First`, sehingga tidak berputar tanpa henti, dan mengembalikan alamat node atau `Nil` kalau tidak ketemu. `printInfo()` mencetak seluruh isi list dengan pola penelusuran yang sama.</p>
 
<p>Di `main()`, fungsi bantu `createData()` membungkus pembuatan satu node mahasiswa: nilai-nilainya dimasukkan ke variabel `infotype` lalu dialokasikan dengan `alokasi()`. Program lalu membangun list dengan urutan berikut. `insertFirst` memasukkan Danu, `insertLast` memasukkan Fahmi, `insertFirst` memasukkan Bobi, `insertFirst` memasukkan Ali, dan `insertLast` memasukkan Gita, sehingga urutannya Ali (01), Bobi (02), Danu (04), Fahmi (06), Gita (07). Setelah itu `insertAfter` menyisipkan Cindi (03) setelah NIM 02, Hilmi (08) setelah NIM 07, dan Eli (05) setelah NIM 04, dengan posisi yang dicari lebih dulu memakai `findElm()`. Hasilnya delapan mahasiswa yang terurut dari NIM 01 sampai 08, lalu isinya ditampilkan. Bagian berikutnya mencoba penghapusan: `deleteFirst()` melepas Ali, `deleteLast()` melepas Hilmi, dan `deleteAfter()` melepas node setelah NIM 03, yaitu Danu. Tiap node yang dilepas ditampilkan namanya lalu dibebaskan dengan `dealokasi()`. Terakhir `findElm()` dipakai untuk mencari NIM 99 yang tidak ada (hasilnya `Nil`), dan isi list ditampilkan lagi, sehingga tersisa Bobi, Cindi, Eli, Fahmi, dan Gita. </p>

## Kesimpulan

<p> Multi linked list pada dasarnya hanyalah linked list yang ditumpuk, tetapi tumpukan itu mengubah cara berpikir saat memakainya. Pada program pegawai, anak tidak bisa langsung dimasukkan ke list mana saja: induknya harus dicari lebih dulu lewat `findElm()`, baru anak ditaruh di list anak milik induk tersebut. Itu sebabnya percobaan menambah anak ke pegawai 9 gagal, karena induknya memang tidak ada. Hubungan induk dan anak jadi aturan yang harus dijaga di setiap operasi, bukan sekadar susunan data.</p>
 
<p>Aturan yang sama juga terlihat pada pengelolaan memori. Menghapus induk lewat `delP()` atau `delAll()` ternyata tidak cukup dengan melepas node induknya, karena seluruh anaknya harus dihapus lebih dulu lewat `delAllAnak()`. Kalau tidak, node anak akan tertinggal di memori tanpa ada pointer yang menunjuknya. Di sini saya jadi lebih paham bahwa semakin berlapis suatu struktur data, semakin banyak yang harus diingat saat melepas dan membebaskan simpulnya.</p>
 
<p>Pada latihan circular list, perbedaannya terasa di hal-hal yang tadinya sepele. Karena node terakhir menunjuk kembali ke `First`, penelusuran tidak lagi berhenti di `Nil` dan harus memakai `do...while` yang berhenti saat kembali ke `First`. Mengetahui node terakhir pun butuh perulangan, dan kasus list dengan satu node harus ditangani khusus supaya `First` tidak salah arah. Secara keseluruhan, modul ini mengajarkan bahwa ragam bentuk linked list hanya soal cara pointer disambungkan, dan pemahaman itu menjadi bekal yang baik sebelum masuk ke struktur yang lebih kompleks seperti graph.</p>


## Referensi

<br> [1] R. D. Setiyawan, D. Hermawan, A. F. Abdillah, A. Mujayanah, dan R. Vindua, "Penggunaan Struktur Data Stack dalam Pemrograman C++ dengan Pendekatan Array dan Linked List," *Jutech (Jurnal Teknologi)*, Universitas Pamulang, vol. 5, no. 2, hlm. 484–498, Desember 2024.
 
<br> [2] M. T. Mbejo, L. A. Nopa, J. S. Putri, dan M. Risky, "Analisis Struktur Data Linked List dalam Pengolahan Data Mahasiswa," *Jurnal Sains Informatika Terapan (JSIT)*, vol. 2, no. 2, hlm. 441–444, Agustus 2025.
 
<br> [3] M. R. A. Fitra, A. A. S. Effendi, dan F. Ramadhani, "Implementasi Python dalam Pengolahan Data Pribadi Mahasiswa Ilmu Komputer Angkatan 23 pada Universitas Negeri Medan Menggunakan Struktur Data Linked List," *JATI (Jurnal Mahasiswa Teknik Informatika)*, vol. 9, no. 1, hlm. 51–58, Februari 2025.