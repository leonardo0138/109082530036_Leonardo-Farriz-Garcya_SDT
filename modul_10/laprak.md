# <h1 align="center">Laporan Praktikum Modul 10 - Tree (Bagian Pertama)</h1> 

<p align="center">Leonardo Farriz Garcya - 109082530036</p>

# Dasar Teori
#### A. Fungsi Rekursif<br/>
 
Rekursif adalah proses pengulangan dengan cara memanggil diri sendiri, dan menjadi dasar penting untuk memahami operasi pada struktur data tree.
 
#### 1. Pengertian dan Kriteria Rekursif
 
Sub program rekursif adalah sub program yang memanggil dirinya sendiri selama kondisi pemanggilannya terpenuhi, dengan prinsip memecah suatu masalah menjadi bagian-bagian yang lebih kecil sampai mencapai kondisi dasar [1]. Agar berjalan dengan benar, sub program rekursif harus memiliki dua hal, yaitu kondisi khusus yang menghentikan pemanggilan (*base case*) dan pemanggilan diri sendiri yang dijalankan selama kondisi khusus tersebut belum terpenuhi. Contoh yang umum dipakai adalah perhitungan pangkat dan faktorial, di mana nilai akhir diperoleh dengan menyelesaikan pemanggilan yang lebih kecil terlebih dahulu.
 
#### 2. Kelebihan dan Kekurangan Rekursif
 
Penggunaan rekursif dapat menyederhanakan penulisan program karena solusi dari suatu permasalahan tampak lebih singkat dan mudah dimengerti, terutama pada masalah yang langkah penyelesaiannya terpola [1]. Di sisi lain, setiap pemanggilan membutuhkan memori tambahan untuk menyimpan *activation record* beserta variabel lokalnya, serta waktu untuk mengelola pemanggilan tersebut, sehingga secara algoritmis rekursif sering kurang efisien dibanding cara iteratif [1].
 
#### 3. Penerapan Rekursif pada Struktur Data Tree
 
Karena bentuk tree yang tersusun dari subtree-subtree dengan pola yang sama, banyak operasi pada tree lebih mudah ditulis secara rekursif. Operasi penyisipan dan pencarian node pada Binary Search Tree misalnya, dapat dikerjakan dengan memanggil fungsi yang sama pada subtree kiri atau kanan [3].
 
### B. Tree dan Binary Search Tree<br/>
 
Berbeda dengan list, stack, dan queue yang bersifat linear, tree termasuk struktur data non-linear yang datanya tersusun secara hierarkis.
 
#### 1. Pengertian dan Jenis Tree
 
Tree adalah struktur data hierarkis yang tersusun dari node-node yang saling terhubung, dengan satu node tanpa pendahulu yang disebut akar (*root*), sedangkan node lainnya hanya memiliki satu node pendahulu [3]. Beberapa istilah yang dipakai antara lain *child*, *parent*, *sibling*, *leaf* untuk node tanpa anak, serta *height* untuk kedalaman maksimum tree. Pada binary tree, setiap node memiliki paling banyak dua anak. Salah satu jenisnya adalah Binary Search Tree (BST), yaitu binary tree yang anak kirinya selalu lebih kecil dari parent-nya dan anak kanannya selalu lebih besar. Varian lainnya adalah AVL Tree, yaitu BST yang selisih tinggi subtree kiri dan kanannya dijaga maksimal 1 agar tetap seimbang [3].
 
#### 2. Operasi pada Binary Search Tree
 
Pada operasi *insert*, node baru dibandingkan dengan node yang sedang ditunjuk lalu dimasukkan ke subtree kiri jika lebih kecil, atau ke subtree kanan jika lebih besar. Pencarian dilakukan dengan cara serupa: nilai yang dicari dibandingkan dengan node saat itu, dan pencarian berpindah ke anak kiri atau kanan sampai nilainya ditemukan atau mencapai NULL. Karena aturan ini, pencarian pada BST rata-rata lebih cepat dibanding pencarian linear, meski bisa menurun menjadi O(n) jika data dimasukkan dalam keadaan sudah terurut [2], [3]. Pada operasi *delete*, node daun dapat langsung dihapus, node dengan satu anak digantikan oleh anaknya, sedangkan node dengan dua anak digantikan oleh node terkiri (*most-left*) pada subtree kanan atau node terkanan (*most-right*) pada subtree kiri.
 
#### 3. Traversal pada Binary Tree
 
Traversal adalah proses mengunjungi seluruh node dalam tree. Terdapat tiga cara utama, yaitu *pre-order* (akar, subtree kiri, subtree kanan), *in-order* (subtree kiri, akar, subtree kanan), dan *post-order* (subtree kiri, subtree kanan, akar). Pada BST, penelusuran *in-order* menghasilkan data yang terurut dari nilai terkecil ke terbesar, sehingga sering dipakai untuk menampilkan data secara berurutan [2].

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

<p>Program ini membuat *Binary Search Tree* (pohon pencarian biner) yang menyimpan bilangan bulat.Di `bst.cpp`, `createTree()` membuat pohon kosong dengan mengisi `tree` dengan `Nil`, dan `isEmpty()` mengecek apakah `tree` masih `Nil`. `alokasi()` membuat node baru dengan `new` dan mengisi `angka`, sedangkan `dealokasi()` menghapus node dari memori dengan `delete`. `insertNode()` menambah data secara rekursif: kalau posisi yang dituju kosong (`Nil`), node baru ditaruh di sana. Kalau angka baru lebih kecil dari angka di node saat ini, fungsi masuk ke anak kiri, dan kalau lebih besar, masuk ke anak kanan. Kalau angkanya sudah ada, node baru tidak dimasukkan dan dihapus lagi dari memori, dengan pesan bahwa data sudah ada.</p>
 
<p>`searchByData()` mencari angka dengan menelusuri pohon dari akar: ke kiri kalau angka yang dicari lebih kecil, ke kanan kalau lebih besar, dan berhenti kalau ketemu. Selama menelusuri, fungsi mencatat `parent` (node induk). Kalau data ditemukan, fungsi menampilkan angka itu, induknya (atau keterangan bahwa ia akar), saudaranya (*sibling*, yaitu anak lain dari induk yang sama), serta anak kiri dan anak kanannya. Tanda `-` ditampilkan kalau bagian itu tidak ada. Lalu ada tiga fungsi penelusuran rekursif. `preOrder()` mencetak node saat ini dulu, lalu anak kiri, lalu anak kanan (tengah, kiri, kanan). `inOrder()` mencetak anak kiri dulu, lalu node saat ini, lalu anak kanan (kiri, tengah, kanan), dan hasilnya selalu terurut menaik. `postOrder()` mencetak anak kiri, anak kanan, lalu node saat ini (kiri, kanan, tengah).</p>
 
<p>`deleteNode()` menghapus data dengan mencari node-nya secara rekursif, lalu menangani empat kasus. Kasus 1: node adalah daun (tidak punya anak), sehingga langsung dihapus. Kasus 2: node hanya punya anak kanan, sehingga posisinya digantikan oleh anak kanan itu. Kasus 3: node hanya punya anak kiri, sehingga posisinya digantikan oleh anak kiri itu. Kasus 4: node punya dua anak, sehingga angkanya diganti dengan angka dari `mostLeft()` pada subpohon kanan (node paling kiri di sebelah kanan, yaitu penerus atau *successor*), lalu node penerus itu dihapus dari subpohon kanan. Fungsi ini mengembalikan `true` kalau berhasil dan `false` kalau data tidak ditemukan. `mostLeft()` berjalan terus ke anak kiri sampai habis untuk mencari angka terkecil, dan `mostRight()` berjalan terus ke anak kanan untuk mencari angka terbesar. `deleteTree()` menghapus seluruh pohon dengan menghapus anak kiri, anak kanan, lalu node itu sendiri. `size()` menghitung jumlah node (`1 + size(kiri) + size(kanan)`), dan `height()` menghitung tinggi pohon dari akar sampai daun terjauh, dengan nilai -1 untuk pohon kosong, sehingga pohon yang hanya berisi satu node bertinggi 0. Parameter `BinTree &tree` memakai `&` (*call by reference*) pada fungsi yang mengubah pohon agar yang berubah adalah pohon aslinya.</p>
 
<p>Di `main()`, pohon dibuat kosong dengan `createTree()`, lalu program menampilkan menu dalam perulangan `do...while` yang berhenti kalau pengguna memilih 0. Pilihan menu diproses dengan `switch`: 1 untuk menambah node, 2 untuk menghapus node, 3 untuk mencari data, 4 sampai 6 untuk menampilkan pre-order, in-order, dan post-order, 7 untuk jumlah node, 8 untuk tinggi pohon, 9 dan 10 untuk node paling kanan dan paling kiri, serta 11 untuk menghapus seluruh pohon. Hampir semua menu mengecek `isEmpty()` dulu dan menampilkan "Tree kosong!" kalau pohonnya masih kosong.</p>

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
<img src = "https://github.com/leonardo0138/109082530036_Leonardo-Farriz-Garcya_SDT/blob/main/modul_10/output/soal.png" >

<p>Di `bstree.h`, `infotype` adalah nama lain untuk `int`, dan `struct Node` berisi `info` (angkanya) serta dua pointer, yaitu `left` dan `right`, yang menunjuk ke anak kiri dan anak kanan. `address` adalah nama lain untuk pointer ke `Node`, dan `Nil` dipakai sebagai tanda bahwa tidak ada node (nilainya `NULL`). Header ini juga memuat deklarasi sepuluh fungsi: `alokasi()`, `insertNode()`, `findNode()`, tiga fungsi penelusuran (`printInorder()`, `printPreorder()`, `printPostorder()`), dan tiga fungsi hitung (`hitungJumlahNode()`, `hitungTotalInfo()`, `hitungKedalaman()`). Baris `#ifndef`, `#define`, dan `#endif` mencegah header terbaca dua kali.</p>
 
<p>Di `bstree.cpp`, `alokasi()` membuat node baru dengan `new`, mengisi `info`, dan mengisi `left` dan `right` dengan `Nil`. `insertNode()` menambah data secara rekursif: kalau posisi yang dituju kosong (`Nil`), node baru dibuat di sana. Kalau angka baru lebih kecil dari `info` di node saat ini, fungsi masuk ke anak kiri, dan kalau lebih besar, masuk ke anak kanan. Kalau angkanya sama dengan yang sudah ada, tidak terjadi apa-apa, jadi angka kembar tidak dimasukkan. `findNode()` mencari angka dengan cara yang sama: berhenti dan mengembalikan alamat node kalau ketemu atau kalau sudah sampai `Nil` (artinya tidak ada), ke kiri kalau angka yang dicari lebih kecil, dan ke kanan kalau lebih besar. Parameter `address &root` pada `insertNode()` memakai `&` (*call by reference*) supaya yang berubah adalah pohon aslinya.</p>
 
<p>Tiga fungsi penelusuran bekerja secara rekursif dan mencetak `info` diikuti tanda ` - `. `printInorder()` mencetak anak kiri, node saat ini, lalu anak kanan (kiri, tengah, kanan), dan hasilnya selalu terurut menaik. `printPreorder()` mencetak node saat ini dulu, lalu anak kiri, lalu anak kanan (tengah, kiri, kanan). `printPostorder()` mencetak anak kiri, anak kanan, lalu node saat ini (kiri, kanan, tengah). Tiga fungsi hitung juga rekursif. `hitungJumlahNode()` menghitung banyak node dengan rumus `1 + jumlah(kiri) + jumlah(kanan)`, dan mengembalikan 0 untuk pohon kosong. `hitungTotalInfo()` menjumlahkan seluruh `info`: parameter `start` berperan sebagai penampung jumlah sementara, yang ditambah dengan `info` node saat ini lalu diteruskan ke anak kiri dan anak kanan. `hitungKedalaman()` menghitung kedalaman pohon: setiap turun satu tingkat, `start` ditambah 1, dan ketika sampai `Nil` fungsi mengembalikan nilai `start` itu. Dari hasil anak kiri dan anak kanan, diambil yang lebih besar. Karena akar dihitung sebagai level 1 (pemanggilan awal memakai `start = 0`), kedalaman pohon yang hanya berisi satu node adalah 1.</p>
 
<p>Di `main()`, ada dua pohon. Pohon pertama (`root`) diisi berurutan dengan 1, 2, 6, 4, 5, 3, 6, dan 7. Angka 6 yang kedua tidak dimasukkan karena sudah ada, sehingga pohonnya berisi tujuh node.</p>

## Kesimpulan

<p>Dari praktikum Modul 10 ini saya jadi paham kenapa rekursif hampir selalu muncul bersama tree. Hampir semua fungsi yang saya tulis, mulai dari `insertNode()`, `preOrder()`, `inOrder()`, `postOrder()`, `size()`, `height()`, sampai `deleteTree()`, bentuknya sama: kalau node yang dituju `Nil`, berhenti, kalau tidak, panggil fungsi yang sama untuk anak kiri dan anak kanan. Karena setiap subtree itu sendiri adalah tree yang lebih kecil, masalahnya memang cocok dipecah dengan cara ini, dan kodenya jadi jauh lebih ringkas dibanding kalau harus menulis perulangan dan menyimpan posisi node sendiri.
Aturan kecil pada Binary Search Tree, yaitu kiri lebih kecil dan kanan lebih besar, ternyata menentukan banyak hal. Pencarian cukup menelusuri satu jalur dari akar, dan penelusuran *in-order* selalu menghasilkan data yang terurut. Tiga jenis traversal pun ternyata hanya berbeda pada posisi satu baris `cout` terhadap dua pemanggilan rekursif, tetapi urutan keluarannya bisa berbeda jauh. Saat menghapus node, saya juga melihat bahwa kasus node dengan dua anak tidak bisa langsung dihapus, melainkan harus digantikan lebih dulu oleh penerusnya (*most-left* dari subtree kanan) supaya aturan BST tetap terjaga.</p>
 
<p>Jadi truktur data non-linear tidak harus rumit selama pola rekursifnya sudah dipahami. Meski begitu, BST yang diisi data berurutan bisa melebar ke satu sisi saja dan berperilaku seperti list biasa, sehingga materi tentang tree yang seimbang seperti AVL menjadi kelanjutan yang masuk akal.</p>

## Referensi

<br> [1] R. N. Aeni, A. P. A. Salwa, M. F. Abiy, M. N. S. Sofi, dan I. P. Pujiono, "Perbandingan Efisiensi Memori dan Waktu Komputasi Algoritma Pengurutan Rekursif dan Iteratif di Python (Merge Sort dan Quick Sort)," *Jurnal Elektro & Informatika Swadharma (JEIS)*, vol. 6, no. 2, hlm. 22–29, Juli 2026.
 
<br> [2] S. Badriya, H. A. Azzahra, dan B. A. Kusuma, "Optimasi Pencarian Data Santri Menggunakan Algoritma Binary Search Tree di PPM Al-Islam," *DNS – Digital Nexus Systematic Journal*, vol. 2, no. 1, hlm. 32–38, Januari 2026.
 
<br> [3] S. H. Zamili, A. Namira, K. H. Margolang, A. Soleha, dan A. Perdana, "Analisis Perbandingan Kinerja Binary Search Tree dan AVL Tree dalam Sistem Pencarian Data Mahasiswa," *Biner: Jurnal Ilmu Komputer, Teknik dan Multimedia*, vol. 3, no. 6, hlm. 652–660, Februari 2026.