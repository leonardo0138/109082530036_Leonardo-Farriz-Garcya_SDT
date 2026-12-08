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