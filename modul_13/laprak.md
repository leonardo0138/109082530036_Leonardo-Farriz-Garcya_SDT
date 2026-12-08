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

## bst.h
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
#include <cstddef>
using namespace std;

typedef struct Node *node;

struct Node {
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif

```

## bst.cpp
```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new Node;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
    else
    {
        cout << "Node " << nodeBaru->angka << " sudah ada di dalam tree!" << endl;
        dealokasi(nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
}

```
## main.cpp
```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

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

## bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
#define Nil NULL

using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void printPreorder(address root);
void printPostorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

#endif
```
## bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    start = start + root->info;
    start = hitungTotalInfo(root->left, start);
    start = hitungTotalInfo(root->right, start);
    return start;
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    if (kiri > kanan) {
        return kiri;
    }
    return kanan;
}

```
## main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    address root2 = Nil;
    insertNode(root2, 6);
    insertNode(root2, 4);
    insertNode(root2, 7);
    insertNode(root2, 2);
    insertNode(root2, 5);
    insertNode(root2, 1);
    insertNode(root2, 3);

    cout << "\npre-order : ";
    printPreorder(root2);
    cout << "\npost-order : ";
    printPostorder(root2);
    cout << endl;

    return 0;
}

```

### Output Unguided 1 :
<img src = "" >

<p>Di `bstree.h`, `infotype` adalah nama lain untuk `int`, dan `struct Node` berisi `info` (angkanya) serta dua pointer, yaitu `left` dan `right`, yang menunjuk ke anak kiri dan anak kanan. `address` adalah nama lain untuk pointer ke `Node`, dan `Nil` dipakai sebagai tanda bahwa tidak ada node (nilainya `NULL`). Header ini juga memuat deklarasi sepuluh fungsi: `alokasi()`, `insertNode()`, `findNode()`, tiga fungsi penelusuran (`printInorder()`, `printPreorder()`, `printPostorder()`), dan tiga fungsi hitung (`hitungJumlahNode()`, `hitungTotalInfo()`, `hitungKedalaman()`). Baris `#ifndef`, `#define`, dan `#endif` mencegah header terbaca dua kali.</p>
 
<p>Di `bstree.cpp`, `alokasi()` membuat node baru dengan `new`, mengisi `info`, dan mengisi `left` dan `right` dengan `Nil`. `insertNode()` menambah data secara rekursif: kalau posisi yang dituju kosong (`Nil`), node baru dibuat di sana. Kalau angka baru lebih kecil dari `info` di node saat ini, fungsi masuk ke anak kiri, dan kalau lebih besar, masuk ke anak kanan. Kalau angkanya sama dengan yang sudah ada, tidak terjadi apa-apa, jadi angka kembar tidak dimasukkan. `findNode()` mencari angka dengan cara yang sama: berhenti dan mengembalikan alamat node kalau ketemu atau kalau sudah sampai `Nil` (artinya tidak ada), ke kiri kalau angka yang dicari lebih kecil, dan ke kanan kalau lebih besar. Parameter `address &root` pada `insertNode()` memakai `&` (*call by reference*) supaya yang berubah adalah pohon aslinya.</p>
 
<p>Tiga fungsi penelusuran bekerja secara rekursif dan mencetak `info` diikuti tanda ` - `. `printInorder()` mencetak anak kiri, node saat ini, lalu anak kanan (kiri, tengah, kanan), dan hasilnya selalu terurut menaik. `printPreorder()` mencetak node saat ini dulu, lalu anak kiri, lalu anak kanan (tengah, kiri, kanan). `printPostorder()` mencetak anak kiri, anak kanan, lalu node saat ini (kiri, kanan, tengah). Tiga fungsi hitung juga rekursif. `hitungJumlahNode()` menghitung banyak node dengan rumus `1 + jumlah(kiri) + jumlah(kanan)`, dan mengembalikan 0 untuk pohon kosong. `hitungTotalInfo()` menjumlahkan seluruh `info`: parameter `start` berperan sebagai penampung jumlah sementara, yang ditambah dengan `info` node saat ini lalu diteruskan ke anak kiri dan anak kanan. `hitungKedalaman()` menghitung kedalaman pohon: setiap turun satu tingkat, `start` ditambah 1, dan ketika sampai `Nil` fungsi mengembalikan nilai `start` itu. Dari hasil anak kiri dan anak kanan, diambil yang lebih besar. Karena akar dihitung sebagai level 1 (pemanggilan awal memakai `start = 0`), kedalaman pohon yang hanya berisi satu node adalah 1.</p>
 
<p>Di `main()`, ada dua pohon. Pohon pertama (`root`) diisi berurutan dengan 1, 2, 6, 4, 5, 3, 6, dan 7. Angka 6 yang kedua tidak dimasukkan karena sudah ada, sehingga pohonnya berisi tujuh node.</p>

## Kesimpulan

<p></p>
 
<p> </p>

## Referensi

<br> [1] R. D. Setiyawan, D. Hermawan, A. F. Abdillah, A. Mujayanah, dan R. Vindua, "Penggunaan Struktur Data Stack dalam Pemrograman C++ dengan Pendekatan Array dan Linked List," *Jutech (Jurnal Teknologi)*, Universitas Pamulang, vol. 5, no. 2, hlm. 484–498, Desember 2024.
 
<br> [2] M. T. Mbejo, L. A. Nopa, J. S. Putri, dan M. Risky, "Analisis Struktur Data Linked List dalam Pengolahan Data Mahasiswa," *Jurnal Sains Informatika Terapan (JSIT)*, vol. 2, no. 2, hlm. 441–444, Agustus 2025.
 
<br> [3] M. R. A. Fitra, A. A. S. Effendi, dan F. Ramadhani, "Implementasi Python dalam Pengolahan Data Pribadi Mahasiswa Ilmu Komputer Angkatan 23 pada Universitas Negeri Medan Menggunakan Struktur Data Linked List," *JATI (Jurnal Mahasiswa Teknik Informatika)*, vol. 9, no. 1, hlm. 51–58, Februari 2025.