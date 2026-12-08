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
    cout << "Jumlah anak pegawai 1: " << nbListAnak(findElm(L, 1)->lanak) << endl;

    cout << endl << "3. Delete anak terakhir pegawai 1" << endl;
    address_anak A;
    delLastAnak(findElm(L, 1)->lanak, A);
    cout << "Anak yang dihapus: " << A->info << endl;
    dealokasiAnak(A);
    printInfo(L);

    cout << endl << "4. Delete anak 31 milik pegawai 3 (delPAnak)" << endl;
    delPAnak(findElm(L, 3)->lanak, 31);
    printInfo(L);

    cout << endl << "5. Cari elemen" << endl;
    cout << "Pegawai 2 " << (findElm(L, 2) != Nil ? "ada" : "tidak ada") << endl;
    cout << "Pegawai 7 " << (findElm(L, 7) != Nil ? "ada" : "tidak ada") << endl;
    cout << "Anak 12 di pegawai 1 "
         << (findElm(findElm(L, 1)->lanak, 12) != Nil ? "ada" : "tidak ada") << endl;

    cout << endl << "6. Delete induk pegawai 1 (anaknya ikut terhapus)" << endl;
    delP(L, 1);
    printInfo(L);

    cout << endl << "7. Delete semua" << endl;
    delAll(L);
    printInfo(L);
    return 0;
}