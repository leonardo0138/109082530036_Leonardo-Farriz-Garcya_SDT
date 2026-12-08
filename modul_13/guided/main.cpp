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