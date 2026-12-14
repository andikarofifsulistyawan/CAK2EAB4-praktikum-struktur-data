# <h1 align="center">Laporan Praktikum Modul 13 - Multi Linked List</h1>
<p align="center">Andika Rofif Sulistyawan - 109082500013</p>

## Dasar Teori

### A. Struktur Data
Struktur data adalah cara untuk mengorganisasi dan menyimpan data agar data dapat diakses serta dikelola sesuai kebutuhan. Salah satu struktur data adalah linked list yang menyimpan elemen secara terpisah dan menghubungkannya menggunakan pointer. Ketika data yang dikelola saling berhubungan, misalnya seorang pegawai yang memiliki beberapa anak, satu list saja tidak cukup untuk menggambarkan hubungan tersebut sehingga diperlukan struktur yang menggabungkan beberapa list, yaitu multi linked list

### B. Abstract Data Type (ADT)
Abstract Data Type (ADT) adalah model yang menjelaskan jenis data dan operasi yang dapat dilakukan terhadap data tanpa mengharuskan pengguna mengetahui detail implementasinya. Pada praktikum ini ADT diwujudkan dalam tiga file. File header (`.h`) berisi definisi struktur data dan prototype fungsi atau prosedur beserta keterangan kondisi awal (I.S.) dan kondisi akhir (F.S.), file `.cpp` berisi implementasi dari prototype tersebut, dan `main.cpp` berfungsi sebagai program utama yang memanggil operasi-operasi yang tersedia

### C. Linked List
#### 1. Pengertian Linked List
Linked list atau senarai berantai adalah struktur data linear yang elemennya disebut node, dengan setiap node terdiri dari bagian data dan pointer yang menunjuk ke node lain. Berbeda dengan array, memori untuk node dialokasikan secara dinamis saat program berjalan sehingga jumlah elemen dapat bertambah atau berkurang tanpa perlu menentukan kapasitas di awal. Penambahan dan penghapusan node juga cukup dilakukan dengan mengubah pointer tanpa menggeser elemen lain. Konsekuensinya, node tidak dapat diakses langsung melalui indeks, sehingga pencarian harus dimulai dari node pertama lalu ditelusuri satu per satu [1]

#### 2. Jenis Linked List
Berdasarkan jumlah pointer dan cara node saling terhubung, linked list dibedakan menjadi tiga jenis. Pada singly linked list, setiap node hanya memiliki satu pointer yaitu `next` yang menunjuk ke node berikutnya, dan node terakhir bernilai `Nil`. Doubly linked list merupakan perluasan dari singly linked list karena setiap node memiliki dua pointer, yaitu `next` ke node berikutnya dan `prev` ke node sebelumnya, sehingga list dapat ditelusuri dari dua arah. Circular linked list membentuk lingkaran karena node terakhir menunjuk kembali ke node pertama, sehingga tidak ada pointer yang bernilai `Nil` kecuali ketika list kosong [1]

#### 3. Operasi Dasar dan Pointer Last
Operasi dasar pada linked list meliputi pembuatan list kosong (`createList`), alokasi dan dealokasi node, penambahan node di awal, setelah node tertentu, dan di akhir list (`insertFirst`, `insertAfter`, `insertLast`), penghapusan node pada posisi yang sama (`deleteFirst`, `deleteAfter`, `deleteLast`), pencarian node (`findElm`), serta penampilan seluruh isi list (`printInfo`). Jika list hanya menyimpan pointer ke node pertama, penambahan di akhir list memerlukan penelusuran dari node pertama sampai node terakhir. Penelusuran tersebut dapat dihindari dengan menyimpan pointer `last` yang selalu menunjuk node terakhir, sehingga penambahan di akhir cukup dilakukan secara langsung [1]. Dari sisi penghapusan, linked list tergolong efisien karena hanya pointer yang perlu diubah, tetapi setiap node membawa pointer tambahan sehingga penggunaan memorinya lebih besar daripada array [2]

#### 4. Circular Linked List dengan Pointer First
Pada ADT circular linked list yang hanya menyimpan pointer `First`, node terakhir tidak disimpan secara langsung. Node terakhir dikenali dari pointer `next` yang menunjuk kembali ke `First`, sehingga operasi seperti `insertFirst`, `insertLast`, dan `deleteLast` perlu menelusuri list terlebih dahulu. List dinyatakan kosong jika `First` bernilai `Nil`, sedangkan list yang hanya berisi satu node memiliki `next` yang menunjuk ke dirinya sendiri. Karena tidak ada pointer yang bernilai `Nil` di ujung list, penelusuran dan penampilan data tidak bisa berhenti pada `Nil`, melainkan harus berhenti ketika penelusuran kembali ke `First`, sehingga perulangan `do-while` lebih sesuai dibandingkan `while`

### D. Multi Linked List
#### 1. Pengertian Multi Linked List
Multi linked list adalah sekumpulan list yang berbeda dan memiliki keterhubungan satu sama lain. Biasanya terdapat list induk dan list anak, dengan setiap elemen induk memiliki list anaknya sendiri. Contohnya pada list pegawai sebagai induk dan list anak pegawai sebagai anak, di mana satu pegawai dapat memiliki beberapa anak sedangkan pegawai lain mungkin tidak memiliki anak sama sekali. Pada guided, hubungan yang sama diterapkan pada kategori makanan sebagai induk dan menu makanan sebagai anak. Hubungan seperti ini disebut hubungan satu ke banyak (*one-to-many*)

#### 2. Struktur Data Multi Linked List
Multi linked list dibangun dari dua jenis elemen. Elemen anak menyimpan `info` serta pointer `next` dan `prev`, dan kumpulan elemen anak dikelola oleh struktur `listanak` yang berisi `first` dan `last`. Elemen induk menyimpan `info`, pointer `next` dan `prev`, serta satu field bertipe `listanak` yang menjadi list anak milik induk tersebut, sedangkan kumpulan elemen induk dikelola oleh struktur `listinduk` yang juga berisi `first` dan `last`. Dengan susunan ini, list anak menjadi bagian dari elemen induk sehingga elemen anak hanya dapat dijangkau melalui induknya. Konsekuensi lainnya, jumlah pointer yang harus dijaga menjadi lebih banyak dan kode yang dibutuhkan lebih panjang dibandingkan list tunggal karena pengelolaan pointer, serta memori yang digunakan semakin besar seiring bertambahnya data [2]

#### 3. Operasi Insert pada Multi Linked List
Insert elemen induk sama dengan insert pada singly, doubly, maupun circular linked list biasa, yaitu dapat dilakukan di awal, setelah elemen tertentu, atau di akhir list induk. Insert elemen anak berbeda karena induknya harus diketahui terlebih dahulu. Induk dicari menggunakan fungsi pencarian pada list induk, kemudian elemen anak yang sudah dialokasikan disisipkan ke list anak milik induk tersebut, misalnya sebagai elemen terakhir (*insert last*). Elemen anak yang baru dialokasikan belum terhubung ke induk mana pun sampai proses insert dilakukan

#### 4. Operasi Delete pada Multi Linked List
Delete elemen anak juga diawali dengan mencari induknya, kemudian elemen anak dilepas dari list anak milik induk tersebut dan didealokasi. Delete elemen induk memiliki aturan tambahan, yaitu seluruh anak dari induk tersebut harus ikut dihapus. Jika induk didealokasi tanpa menghapus anak-anaknya lebih dulu, elemen anak masih berada di memori tetapi tidak ada lagi pointer yang menunjuk ke elemen tersebut sehingga terjadi kebocoran memori (*memory leak*). Oleh karena itu, list anak dikosongkan terlebih dahulu sebelum induk didealokasi. Penghapusan pada linked list memang hanya mengubah pointer [2], tetapi pada multi linked list satu kali penghapusan induk tetap menelusuri seluruh anak miliknya

#### 5. Pencarian, Pembaruan, dan Penampilan Data
Pencarian elemen induk dilakukan dengan menelusuri list induk dari node pertama hingga data ditemukan. Pencarian elemen anak tanpa mengetahui induknya memerlukan penelusuran bertingkat, yaitu menelusuri setiap induk lalu menelusuri list anak dari induk tersebut sampai data ditemukan. Karena pencarian pada linked list bersifat berurutan [1], waktu pencarian bergantung pada posisi data dan pada kasus terburuk seluruh induk beserta seluruh anaknya harus diperiksa. Pembaruan data mengikuti pola pencarian yang sama, hanya saja setelah data ditemukan isi `info`-nya diganti. Penampilan seluruh data juga menggunakan penelusuran bertingkat, yaitu menampilkan setiap induk kemudian seluruh anaknya

## Guided 

### 1. Guided 1: ADT Multi Linked List Kategori Makanan

**`mll.h`**
```h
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

struct KategoriMakanan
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
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

**`mll.cpp`**
```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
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

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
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
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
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
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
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
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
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
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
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
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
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
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

**`main.cpp`**
```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```

Program di atas merupakan implementasi ADT Multi Linked List untuk menyimpan data kategori makanan beserta menu makanan pada setiap kategori. List induk menyimpan kategori (ID dan nama kategori), sedangkan setiap node induk memiliki list anak yang menyimpan makanan (ID, nama, dan harga). Kedua list berupa doubly linked list dengan pointer `first` dan `last`, sehingga setiap node memiliki pointer `next` dan `prev`

File `mll.h` berfungsi sebagai header yang mendefinisikan struktur data dan seluruh prototype. Struct `DataMakanan` dan `KategoriMakanan` menyimpan isi data anak dan induk. Struct `nodeChild` berisi `isidata`, `next`, dan `prev`, dikelola oleh `listAnak` yang memiliki `first` dan `last`. Struct `nodeParent` berisi `isidata`, `next`, `prev`, dan field `L_Anak` bertipe `listAnak` yang menjadi list anak milik induk tersebut, dikelola oleh `listInduk`. Prototype dikelompokkan menjadi pengecekan dan pembuatan list, alokasi dan dealokasi, operasi pada induk, operasi pada anak, operasi penampilan data, serta operasi penghapusan seluruh list

File `mll.cpp` berisi implementasi seluruh prototype tersebut. Fungsi `isEmptyInduk` dan `isEmptyAnak` memeriksa apakah `first` bernilai `NULL`. Fungsi `alokasiNodeParent` memanggil `createListAnak` sehingga setiap induk yang dialokasikan langsung memiliki list anak kosong. Prosedur `insertFirst`, `insertLast`, dan `insertAfter` pada induk maupun anak menangani kondisi list kosong, dan `insertAfter` memanggil `insertLast` jika node sebelumnya adalah node terakhir. Prosedur `deleteFirst`, `deleteLast`, dan `deleteAfter` menangani kasus list yang hanya berisi satu elemen. Khusus penghapusan induk, `hapusListAnak` dipanggil terlebih dahulu sebelum node induk didealokasi sehingga seluruh anaknya ikut terhapus. Prosedur `findParentByID` menelusuri list induk sambil menghitung posisi, sedangkan `findChildByID` dan `updateDataChildByID` menelusuri seluruh anak dari setiap induk menggunakan dua perulangan bersarang. Prosedur `printStrukturMLL` menampilkan setiap induk diikuti seluruh anaknya, dan `hapusListInduk` menghapus seluruh list dengan memanggil `hapusListAnak` pada tiap induk

File `main.cpp` berfungsi sebagai program utama yang menguji seluruh operasi. Pertama dibuat tiga kategori, yaitu Makanan Berat (`insertFirst`), Minuman (`insertAfter` setelah Makanan Berat), dan Dessert (`insertLast`). Selanjutnya makanan dimasukkan ke masing-masing kategori. Pada Makanan Berat, Nasi Goreng Spesial dimasukkan dengan `insertFirstChild` lalu Ayam Bakar Madu dengan `insertLastChild`. Pada Minuman, Es Teh Manis dimasukkan dengan `insertLastChild` kemudian Jus Alpukat dengan `insertFirstChild`, sehingga Jus Alpukat berada di urutan pertama. Dessert hanya memiliki Puding Coklat. Pada pengujian pencarian, kategori `K02` ditemukan di posisi ke-2 list induk, makanan `M01` ditemukan pada posisi ke-1 di kategori Makanan Berat, sedangkan `X99` dinyatakan tidak ditemukan. Pada pengujian pembaruan, nama kategori `K03` berubah dari Dessert menjadi Makanan Penutup dan makanan `M01` berubah menjadi Nasgor Gila dengan harga 28000. Pada pengujian penghapusan, `deleteFirstChild` menghapus Jus Alpukat dari kategori Minuman, kemudian `deleteLastParent` menghapus kategori terakhir beserta Puding Coklat. Tampilan akhir menunjukkan dua kategori yang tersisa, yaitu Makanan Berat dengan Nasgor Gila dan Ayam Bakar Madu, serta Minuman dengan Es Teh Manis

## Unguided 

### 1. Unguided 1: Implementasi ADT Multi Linked List

#### Soal
Perhatikan program 46 multilist.h, buat multilist.cpp untuk implementasi semua fungsi pada multilist.h. Buat main.cpp untuk pemanggilan fungsi-fungsi tersebut.

#### Jawaban
**`multilist.h`**
```h
/* file : multilist.h
   contoh ADT list berkait dengan representasi fisik pointer
   representasi address dengan pointer */
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#include <cstddef>

using namespace std;

#define Nil NULL

/* info tipe adalah integer */
typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

/* list kosong jika L.first = Nil
   setiap elemen address P dapat diacu P->info atau P->next */

struct elemen_list_anak {
    /* struct ini untuk menyimpan elemen anak dan pointer penunjuk
       elemen tetangganya */
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    /* struct ini digunakan untuk menyimpan list anak itu sendiri */
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    /* struct ini untuk menyimpan elemen induk dan pointer penunjuk
       elemen tetangganya */
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    /* struct ini digunakan untuk menyimpan list induk itu sendiri */
    address first;
    address last;
};

/********* pengecekan apakah list kosong ***********/
bool ListEmpty(listinduk L);
/* mengembalikan nilai true jika list induk kosong */
bool ListEmptyAnak(listanak L);
/* mengembalikan nilai true jika list anak kosong */

/********* pembuatan list kosong *********/
void CreateList(listinduk &L);
/* I.S. sembarang
   F.S. terbentuk list induk kosong */
void CreateListAnak(listanak &L);
/* I.S. sembarang
   F.S. terbentuk list anak kosong */

/********* manajemen memori *********/
address alokasi(infotypeinduk P);
/* mengirimkan address dari alokasi sebuah elemen induk
   jika alokasi berhasil, maka nilai address tidak Nil dan jika gagal
   nilai address Nil */
address_anak alokasiAnak(infotypeanak P);
/* mengirimkan address dari alokasi sebuah elemen anak
   jika alokasi berhasil, maka nilai address tidak Nil dan jika gagal
   nilai address_anak Nil */
void dealokasi(address P);
/* I.S. P terdefinisi
   F.S. memori yang digunakan P dikembalikan ke sistem */
void dealokasiAnak(address_anak P);
/* I.S. P terdefinisi
   F.S. memori yang digunakan P dikembalikan ke sistem */

/********* pencarian sebuah elemen list *********/
address findElm(listinduk L, infotypeinduk X);
/* mencari apakah ada elemen list dengan P->info = X
   jika ada, mengembalikan address elemen tsb, dan Nil jika sebaliknya */
address_anak findElm(listanak Lanak, infotypeanak X);
/* mencari apakah ada elemen list dengan P->info = X
   jika ada, mengembalikan address elemen tsb, dan Nil jika sebaliknya */
bool fFindElm(listinduk L, address P);
/* mencari apakah ada elemen list dengan alamat P
   mengembalikan true jika ada dan false jika tidak ada */
bool fFindElmanak(listanak Lanak, address_anak P);
/* mencari apakah ada elemen list dengan alamat P
   mengembalikan true jika ada dan false jika tidak ada */
address findBefore(listinduk L, address P);
/* mengembalikan address elemen sebelum P
   jika P berada pada awal list, maka mengembalikan nilai Nil */
address_anak findBeforeAnak(listanak Lanak, infotypeanak X, address_anak P);
/* mengembalikan address elemen sebelum P dimana P->info = X
   jika P berada pada awal list, maka mengembalikan nilai Nil */

/********* penambahan elemen **********/
void insertFirst(listinduk &L, address P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada awal list */
void insertAfter(listinduk &L, address P, address Prec);
/* I.S. sembarang, P dan Prec alamat salah satu elemen list
   F.S. menempatkan elemen beralamat P sesudah elemen beralamat Prec */
void insertLast(listinduk &L, address P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada akhir list */
void insertFirstAnak(listanak &L, address_anak P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada awal list */
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
/* I.S. sembarang, P dan Prec alamat salah satu elemen list
   F.S. menempatkan elemen beralamat P sesudah elemen beralamat Prec */
void insertLastAnak(listanak &L, address_anak P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada akhir list */

/********* penghapusan sebuah elemen *********/
void delFirst(listinduk &L, address &P);
/* I.S. list tidak kosong
   F.S. P adalah alamat elemen pertama list sebelum dihapus
        elemen pertama list hilang beserta seluruh anaknya
        first elemen yang baru adalah successor first elemen yang lama */
void delLast(listinduk &L, address &P);
/* I.S. list tidak kosong
   F.S. P adalah alamat elemen terakhir list sebelum dihapus
        elemen terakhir list hilang beserta seluruh anaknya
        last elemen yang baru adalah predecessor last elemen yang lama */
void delAfter(listinduk &L, address &P, address Prec);
/* I.S. list tidak kosong, Prec alamat salah satu elemen list
   F.S. P adalah alamat dari Prec->next, menghapus Prec->next dari list
        beserta seluruh anaknya */
void delP(listinduk &L, infotypeinduk X);
/* I.S. sembarang
   F.S. jika ada elemen list dengan alamat P, dimana P->info = X,
        maka P dihapus beserta seluruh anaknya dan P di-dealokasi,
        jika tidak ada maka list tetap */
void delFirstAnak(listanak &L, address_anak &P);
/* I.S. list tidak kosong
   F.S. P adalah alamat elemen pertama list sebelum dihapus
        elemen pertama list hilang dan list mungkin menjadi kosong
        first elemen yang baru adalah successor first elemen yang lama */
void delLastAnak(listanak &L, address_anak &P);
/* I.S. list tidak kosong
   F.S. P adalah alamat elemen terakhir list sebelum dihapus
        elemen terakhir list hilang dan list mungkin menjadi kosong
        last elemen yang baru adalah predecessor last elemen yang lama */
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
/* I.S. list tidak kosong, Prec alamat salah satu elemen list
   F.S. P adalah alamat dari Prec->next, menghapus Prec->next dari list */
void delPAnak(listanak &L, infotypeanak X);
/* I.S. sembarang
   F.S. jika ada elemen list dengan alamat P, dimana P->info = X,
        maka P dihapus dan P di-dealokasi,
        jika tidak ada maka list tetap, list mungkin akan menjadi kosong
        karena penghapusan */

/********** proses semua elemen list *********/
void printInfo(listinduk L);
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong menampilkan semua info yang ada pada list
        beserta list anak dari masing-masing induk */
int nbList(listinduk L);
/* mengembalikan jumlah elemen pada list */
void printInfoAnak(listanak Lanak);
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong menampilkan semua info yang ada pada list */
int nbListAnak(listanak Lanak);
/* mengembalikan jumlah elemen pada list anak */

/********** proses terhadap list **********/
void delAll(listinduk &L);
/* menghapus semua elemen list dan semua elemen di-dealokasi */

#endif
```

**`multilist.cpp`**
```C++
#include "multilist.h"

bool ListEmpty(listinduk L) {
    return L.first == Nil;
}

bool ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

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

void dealokasi(address P) {
    delete P;
}

void dealokasiAnak(address_anak P) {
    delete P;
}

address findElm(listinduk L, infotypeinduk X) {
    address Q = L.first;
    while (Q != Nil && Q->info != X) {
        Q = Q->next;
    }
    return Q;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak Q = Lanak.first;
    while (Q != Nil && Q->info != X) {
        Q = Q->next;
    }
    return Q;
}

bool fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

bool fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    address Q = L.first;
    if (P == Nil || Q == P) {
        return Nil;
    }
    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }
    return Q;
}

address_anak findBeforeAnak(listanak Lanak, infotypeanak X, address_anak P) {
    address_anak Q = Lanak.first;
    if (P == Nil || P->info != X || Q == P) {
        return Nil;
    }
    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }
    return Q;
}

void insertFirst(listinduk &L, address P) {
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
    if (Prec == Nil) {
        cout << "Prec tidak valid" << endl;
    } else if (Prec == L.last) {
        insertLast(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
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
    if (Prec == Nil) {
        cout << "Prec tidak valid" << endl;
    } else if (Prec == L.last) {
        insertLastAnak(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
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
    if (ListEmpty(L)) {
        P = Nil;
        cout << "List induk kosong" << endl;
    } else {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = P->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
        address_anak Q;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, Q);
            dealokasiAnak(Q);
        }
    }
}

void delLast(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        cout << "List induk kosong" << endl;
    } else {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = P->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
        address_anak Q;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, Q);
            dealokasiAnak(Q);
        }
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    if (Prec == Nil || Prec->next == Nil) {
        P = Nil;
        cout << "Tidak ada elemen setelah Prec" << endl;
    } else {
        P = Prec->next;
        Prec->next = P->next;
        if (P->next != Nil) {
            P->next->prev = Prec;
        } else {
            L.last = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
        address_anak Q;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, Q);
            dealokasiAnak(Q);
        }
    }
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) {
        cout << "Elemen induk " << X << " tidak ditemukan" << endl;
    } else if (P == L.first) {
        delFirst(L, P);
        dealokasi(P);
    } else if (P == L.last) {
        delLast(L, P);
        dealokasi(P);
    } else {
        address Prec = P->prev;
        delAfter(L, P, Prec);
        dealokasi(P);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        cout << "List anak kosong" << endl;
    } else {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = P->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        cout << "List anak kosong" << endl;
    } else {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = P->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    if (Prec == Nil || Prec->next == Nil) {
        P = Nil;
        cout << "Tidak ada elemen setelah Prec" << endl;
    } else {
        P = Prec->next;
        Prec->next = P->next;
        if (P->next != Nil) {
            P->next->prev = Prec;
        } else {
            L.last = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P == Nil) {
        cout << "Elemen anak " << X << " tidak ditemukan" << endl;
    } else if (P == L.first) {
        delFirstAnak(L, P);
        dealokasiAnak(P);
    } else if (P == L.last) {
        delLastAnak(L, P);
        dealokasiAnak(P);
    } else {
        address_anak Prec = P->prev;
        delAfterAnak(L, P, Prec);
        dealokasiAnak(P);
    }
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List induk kosong" << endl;
    } else {
        address P = L.first;
        while (P != Nil) {
            cout << "Induk " << P->info << " : ";
            printInfoAnak(P->lanak);
            P = P->next;
        }
    }
}

int nbList(listinduk L) {
    int jumlah = 0;
    address P = L.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "(tidak punya anak)" << endl;
    } else {
        address_anak P = Lanak.first;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
        cout << endl;
    }
}

int nbListAnak(listanak Lanak) {
    int jumlah = 0;
    address_anak P = Lanak.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(listinduk &L) {
    address P;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        dealokasi(P);
    }
}
```

**`main.cpp`**
```C++
#include <iostream>
#include "multilist.h"

using namespace std;

int main() {
    listinduk L;
    address P, Q;
    address_anak A;

    CreateList(L);

    cout << "=== Membuat list induk (pegawai 1, 2, 3) ===" << endl;
    insertLast(L, alokasi(1));
    insertLast(L, alokasi(2));
    insertLast(L, alokasi(3));
    cout << "Jumlah induk : " << nbList(L) << endl << endl;

    cout << "=== Insert anak pada induk 1 (insert last) ===" << endl;
    P = findElm(L, 1);
    insertLastAnak(P->lanak, alokasiAnak(11));
    insertLastAnak(P->lanak, alokasiAnak(12));
    insertLastAnak(P->lanak, alokasiAnak(13));
    printInfo(L);
    cout << endl;

    cout << "=== Insert anak pada induk 3 (insert first dan last) ===" << endl;
    P = findElm(L, 3);
    insertFirstAnak(P->lanak, alokasiAnak(31));
    insertLastAnak(P->lanak, alokasiAnak(32));
    printInfo(L);
    cout << endl;

    cout << "=== Insert after anak 11 pada induk 1 ===" << endl;
    P = findElm(L, 1);
    A = findElm(P->lanak, 11);
    insertAfterAnak(P->lanak, alokasiAnak(111), A);
    printInfoAnak(P->lanak);
    cout << "Jumlah anak induk 1 : " << nbListAnak(P->lanak) << endl << endl;

    cout << "=== Pencarian ===" << endl;
    if (findElm(L, 2) != Nil) {
        cout << "Induk 2 ditemukan" << endl;
    }
    if (findElm(L, 9) == Nil) {
        cout << "Induk 9 tidak ditemukan" << endl;
    }
    A = findElm(P->lanak, 12);
    if (A != Nil) {
        cout << "Anak 12 ditemukan, anak sebelumnya : " << findBeforeAnak(P->lanak, 12, A)->info << endl;
    }
    cout << "Alamat anak 12 ada di list anak induk 1 : " << (fFindElmanak(P->lanak, A) ? "ya" : "tidak") << endl << endl;

    cout << "=== Delete anak terakhir induk 1 ===" << endl;
    delLastAnak(P->lanak, A);
    cout << "Anak yang dihapus : " << A->info << endl;
    dealokasiAnak(A);
    printInfoAnak(P->lanak);
    cout << endl;

    cout << "=== Delete anak 12 dengan delPAnak ===" << endl;
    delPAnak(P->lanak, 12);
    printInfoAnak(P->lanak);
    cout << endl;

    cout << "=== Delete induk pertama (induk 1 beserta anaknya) ===" << endl;
    delFirst(L, Q);
    cout << "Induk yang dihapus : " << Q->info << endl;
    dealokasi(Q);
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl << endl;

    cout << "=== Delete induk 2 dengan delP ===" << endl;
    delP(L, 2);
    printInfo(L);
    cout << endl;

    cout << "=== Delete semua elemen ===" << endl;
    delAll(L);
    printInfo(L);

    return 0;
}
```

#### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/andikarofifsulistyawan/CAK2EAB4-praktikum-struktur-data/blob/main/Modul%2013/Unguided/Output/output-unguided1-1.png)

Program di atas merupakan implementasi ADT Multi Linked List yang terdiri dari list induk dan list anak, dengan setiap elemen induk menyimpan sebuah list anak miliknya sendiri. Kedua list berupa doubly linked list dengan pointer `first` dan `last`. Seluruh fungsi dan prosedur pada `multilist.h` dari modul diimplementasikan, dengan insert dan delete anak yang selalu dilakukan melalui induk yang sudah ditemukan terlebih dahulu

File `multilist.h` berisi definisi struct elemen anak (`info`, `next`, `prev`), `listanak` (`first`, `last`), elemen induk (`info`, `lanak`, `next`, `prev`), dan `listinduk` (`first`, `last`), serta prototype seluruh fungsi dan prosedur. Ada beberapa penyesuaian terhadap header pada modul agar dapat dikompilasi di C++. Tipe `boolean` diganti `bool`, tipe `list` pada `printInfo` dan `nbList` diganti `listinduk`, tipe `info` pada elemen induk diganti `infotypeinduk`, parameter `X` pada `findBeforeAnak` diganti `infotypeanak`, dan ditambahkan `#include <iostream>` serta `<cstddef>` agar `cout` dan `NULL` dikenali

File `multilist.cpp` berisi implementasi dari seluruh prototype tersebut. Fungsi `alokasi` memanggil `CreateListAnak` sehingga setiap induk baru langsung memiliki list anak kosong. Fungsi `findElm` untuk induk maupun anak menggunakan perulangan `while` yang berhenti saat elemen ditemukan atau list habis, sehingga aman dipakai pada list kosong. Fungsi `fFindElm` dan `fFindElmanak` memeriksa keberadaan elemen berdasarkan alamat, sedangkan `findBefore` dan `findBeforeAnak` mengembalikan elemen sebelum `P` atau `Nil` jika `P` berada di awal list. Prosedur `insertFirst`, `insertLast`, dan `insertAfter` menangani kondisi list kosong, dan `insertAfter` memanggil `insertLast` jika `Prec` adalah elemen terakhir. Prosedur `delFirst`, `delLast`, dan `delAfter` menangani kasus list dengan satu elemen serta memperbarui `last` bila diperlukan. Pada ketiga prosedur penghapusan induk tersebut, seluruh anak dihapus lebih dulu. Prosedur `delP` dan `delPAnak` mencari elemen dengan info `X`, memilih prosedur penghapusan yang sesuai dengan posisinya, lalu mendealokasi elemen tersebut. Prosedur `printInfo` menampilkan setiap induk diikuti seluruh anaknya, `nbList` dan `nbListAnak` menghitung jumlah elemen, dan `delAll` menghapus seluruh induk beserta anaknya hingga list kosong

File `main.cpp` berfungsi sebagai program utama yang menguji operasi-operasi tersebut. Program membuat tiga induk dengan info 1, 2, dan 3 menggunakan `insertLast`. Induk 1 diberi anak 11, 12, dan 13, sedangkan induk 3 diberi anak 31 dan 32, sehingga susunan awalnya sama dengan Gambar 13-1 pada modul, yaitu induk 1 memiliki tiga anak, induk 2 tidak memiliki anak, dan induk 3 memiliki dua anak. Selanjutnya anak 111 disisipkan setelah anak 11 pada induk 1 menggunakan `insertAfterAnak`, sehingga urutan anak induk 1 menjadi 11, 111, 12, 13 dan jumlahnya menjadi empat. Pada pengujian pencarian, induk 2 ditemukan, induk 9 tidak ditemukan, dan elemen sebelum anak 12 adalah anak 111. Setelah itu `delLastAnak` menghapus anak 13 dan `delPAnak` menghapus anak 12 sehingga tersisa anak 11 dan 111. Untuk pengujian penghapusan induk, `delFirst` menghapus induk 1 beserta seluruh anaknya sehingga jumlah induk menjadi dua, kemudian `delP` menghapus induk 2 sehingga hanya induk 3 dengan anak 31 dan 32 yang tersisa. Terakhir `delAll` menghapus seluruh elemen dan `printInfo` menampilkan pesan bahwa list induk kosong

### 2. Unguided 2: ADT Circular Linked List Data Mahasiswa

#### Soal
Buatlah ADT Multi Linked list sebagai berikut di dalam file "circularlist.h":
```text
Type infotype : mahasiswa <
    Nama:string
    Nim:string
    Jenis_kelamin:char
    Ipk:float>
Type address : pointer to ElmList
Type ElmList <
    info : infotype
    next :address> 
Type List <
    First : address> 
```

Terdapat 11 fungsi/prosedur untuk ADT circularlist:
- procedure CreateList( input/output L : List )
- function alokasi( x : infotype ) → address
- procedure dealokasi( input/output t P : address )
- procedure insertFirst( input/output L : List, input P : address )
- procedure insertAfter( input/output L : List, input Prec : address, P : address)
- procedure insertLast( input/output L : List, input P : address )
- procedure deleteFirst( input/output L : List, input/output P : address )
- procedure deleteAfter( input/output L : List, input Prec : address, input/output t P : address )
- procedure deleteLast( input/output L : List, P : address )
- function findElm( L : List, x : infotype ) → address
- procedure printInfo( input L : List )

Keterangan:
- fungsi findElm mencari elemen di dalam list L berdasarkan nim
- fungsi mengembalikan elemen dengan dengan info nim == x.nim jika ditemukan
- fungsi mengembalikan NIL jika tidak ditemukan

Buatlah implementasi ADT Doubly Linked list pada file "circularlist.cpp". Tambahkan fungsi/prosedur berikut pada file "main.cpp"
- fungsi createData( in nama, nim : string, jenis_kelamin : char, ipk : float ) 
    - fungsi disediakan, ketik ulang code yang diberikan
    - fungsi mengalokasikan sebuah elemen list dengan info sesuai input

```C++
address createData(string nama, string nim, char jenis_kelamin, float ipk) 
{
    /**
    * PR : mengalokasikan sebuah elemen list dengan info dengan info sesuai input
    * FS : address P menunjuk elemen dengan info sesuai input
    */
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}
```

Cobalah hasil implementasi ADT pada file "main.cpp"
```C++
int main() 
{ 
    List L, A, B, L2; 
    address P1 = Nil; 
    address P2 = Nil; 
    infotype x; 
    createList(L); 
    cout<<"coba insert first, last, dan after"<<endl; 
    P1 = createData("Danu", "04", 'l', 4.0); 
    insertFirst(L,P1); 
    P1 = createData("Fahmi", "06", 'l',3.45); 
    insertLast(L,P1); 
    P1 = createData("Bobi", "02", 'l',3.71);
    insertFirst(L,P1); 
    P1 = createData("Ali", "01", 'l', 3.3); 
    insertFirst(L,P1); 
    P1 = createData("Gita", "07", 'p', 3.75); 
    insertLast(L,P1); 
    x.nim = "07"; 
    P1 = findElm(L,x); 
    P2 = createData("Cindi", "03", 'p', 3.5); 
    insertAfter(L, P1, P2); 
    x.nim = "02"; 
    P1 = findElm(L,x); 
    P2 = createData("Hilmi", "08", 'p', 3.3); 
    insertAfter(L, P1, P2); 
    x.nim = "04"; 
    P1 = findElm(L,x); 
    P2 = createData("Eli", "05", 'p', 3.4); 
    insertAfter(L, P1, P2); 
    printInfo(L); 
    return 0; 
}
```

#### Jawaban
**`circularlist.h`**
```h
#ifndef CIRCULARLIST_H
#define CIRCULARLIST_H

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

void createList(List &L);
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

**`circularlist.cpp`**
```C++
#include <iostream>
#include "circularlist.h"

using namespace std;

void createList(List &L) {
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
        while (last->next != L.First) {
            last = last->next;
        }
        P->next = L.First;
        last->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (Prec == Nil) {
        cout << "Prec tidak valid" << endl;
    } else {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void insertLast(List &L, address P) {
    if (L.First == Nil) {
        insertFirst(L, P);
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        last->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
        cout << "List kosong" << endl;
    } else {
        P = L.First;
        if (P->next == P) {
            L.First = Nil;
        } else {
            address last = L.First;
            while (last->next != L.First) {
                last = last->next;
            }
            L.First = P->next;
            last->next = L.First;
        }
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    if (L.First == Nil || Prec == Nil) {
        P = Nil;
        cout << "List kosong atau Prec tidak valid" << endl;
    } else if (Prec->next == L.First) {
        deleteFirst(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
        cout << "List kosong" << endl;
    } else if (L.First->next == L.First) {
        deleteFirst(L, P);
    } else {
        address Prec = L.First;
        while (Prec->next->next != L.First) {
            Prec = Prec->next;
        }
        P = Prec->next;
        Prec->next = L.First;
        P->next = Nil;
    }
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }
    address P = L.First;
    do {
        if (P->info.nim == x.nim) {
            return P;
        }
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        cout << "List kosong" << endl;
    } else {
        address P = L.First;
        do {
            cout << "Nama : " << P->info.nama << endl;
            cout << "NIM : " << P->info.nim << endl;
            cout << "L/P : " << P->info.jenis_kelamin << endl;
            cout << "IPK : " << P->info.ipk << endl;
            cout << endl;
            P = P->next;
        } while (P != L.First);
    }
}
```

**`main.cpp`**
```C++
#include <iostream>
#include <string>
#include "circularlist.h"

using namespace std;

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
    /**
    * PR : mengalokasikan sebuah elemen list dengan info dengan info sesuai input
    * FS : address P menunjuk elemen dengan info sesuai input
    */
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main()
{
    List L, A, B, L2;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);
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
    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);
    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);
    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);
    printInfo(L);
    return 0;
}
```

#### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/andikarofifsulistyawan/CAK2EAB4-praktikum-struktur-data/blob/main/Modul%2013/Unguided/Output/output-unguided2-1.png)

Program di atas merupakan implementasi ADT circular linked list untuk menyimpan data mahasiswa berupa nama, NIM, jenis kelamin, dan IPK. Pada soal tertulis bahwa ADT yang dibuat adalah doubly linked list, tetapi struktur yang diminta hanya memiliki `First` dan pointer `next`, sehingga implementasinya berupa circular singly linked list, yaitu elemen terakhir menunjuk kembali ke elemen pertama. Prosedur pembuatan list ditulis dengan nama `createList` mengikuti pemanggilan pada `main.cpp`

File `circularlist.h` berisi definisi struct `mahasiswa` yang di-`typedef` menjadi `infotype`, struct `ElmList` yang berisi `info` dan `next`, serta struct `List` yang hanya berisi pointer `First`. File tersebut juga memuat prototype kesebelas fungsi dan prosedur pada soal

File `circularlist.cpp` berisi implementasi seluruh prototype. Prosedur `createList` mengatur `First` menjadi `Nil`, fungsi `alokasi` membuat elemen baru dengan `new`, dan prosedur `dealokasi` menghapus elemen lalu mengatur `P` menjadi `Nil`. Prosedur `insertFirst` menangani list kosong dengan membuat elemen menunjuk dirinya sendiri, sedangkan pada list tidak kosong prosedur ini menelusuri list sampai elemen terakhir, mengarahkan `next` elemen baru ke `First`, mengarahkan `next` elemen terakhir ke elemen baru, lalu memindahkan `First`. Prosedur `insertLast` menelusuri list yang sama lalu menyambungkan elemen baru sebelum kembali ke `First`, dan `insertAfter` menyisipkan elemen tepat setelah `Prec`. Prosedur `deleteFirst` menangani list satu elemen dengan mengatur `First` menjadi `Nil`, sedangkan pada kondisi lain elemen terakhir diarahkan ke elemen kedua sebelum `First` dipindahkan. Prosedur `deleteLast` mencari elemen sebelum elemen terakhir, dan `deleteAfter` memanggil `deleteFirst` jika elemen yang akan dihapus adalah `First`. Fungsi `findElm` menelusuri list dengan perulangan `do-while` yang berhenti ketika kembali ke `First`, membandingkan `nim` elemen dengan `nim` pada `x`, dan mengembalikan `Nil` jika tidak ditemukan. Prosedur `printInfo` menampilkan nama, NIM, jenis kelamin, dan IPK setiap elemen dengan cara penelusuran yang sama

File `main.cpp` berisi fungsi `createData` yang disediakan oleh soal untuk mengalokasikan elemen dengan info sesuai input, serta program utama yang menguji ADT. Program memasukkan Danu dengan `insertFirst`, Fahmi dengan `insertLast`, Bobi dan Ali dengan `insertFirst`, lalu Gita dengan `insertLast`, sehingga urutan sementara adalah Ali, Bobi, Danu, Fahmi, dan Gita. Setelah itu Cindi disisipkan setelah elemen ber-NIM 07 (Gita), Hilmi setelah elemen ber-NIM 02 (Bobi), dan Eli setelah elemen ber-NIM 04 (Danu), masing-masing dengan `findElm` dan `insertAfter`. Hasil `printInfo` berurutan Ali, Bobi, Hilmi, Danu, Eli, Fahmi, Gita, dan Cindi. Urutan Cindi dan Hilmi pada hasil ini berbeda dengan Gambar 13-11 pada modul, yang menampilkan Cindi setelah Bobi dan Hilmi setelah Gita. Perbedaan tersebut berasal dari data pada `main.cpp` soal, karena Cindi disisipkan setelah NIM 07 dan Hilmi setelah NIM 02, bukan dari implementasi ADT

## Kesimpulan
Multi linked list merupakan sekumpulan list yang saling terhubung, umumnya berupa list induk dan list anak, di mana setiap elemen induk memiliki list anaknya sendiri. Dalam implementasinya menggunakan bahasa C++, list anak disimpan sebagai field di dalam elemen induk sehingga elemen anak hanya dapat dijangkau melalui induknya. Karena itu insert dan delete anak selalu diawali dengan mencari induknya, sedangkan delete induk harus menghapus seluruh anaknya terlebih dahulu agar memori yang digunakan anak tidak tertinggal. Pencarian anak tanpa mengetahui induknya dilakukan dengan penelusuran bertingkat pada setiap induk dan anaknya

## Referensi

[1] Mbejo, M. T., Nopa, L. A., Putri, J. S., & Risky, M. (2025). "Analisis Struktur Data Linked List dalam Pengolahan Data Mahasiswa." *Jurnal Sains Informatika Terapan*, 4(2), 441–444. Diakses melalui [https://rcf-indonesia.org/jurnal/index.php/jsit/article/download/591/418](https://rcf-indonesia.org/jurnal/index.php/jsit/article/download/591/418).<br>
[2] Yolandari, N. A., Zulfi, M. F., Butarbutar, L. E., & Rajagukguk, G. (2024). "Menganalisis Tingkat Efisiensi Struktur Data Array dan Linked List untuk Mengelola Data Mahasiswa dari Segi Kecepatan Eksekusi dan Penggunaan Memori." *Jurnal Kajian Ilmiah Multidisipliner*, 8(10), 222–227. Diakses melalui [https://sejurnal.com/pub/index.php/jkim/article/view/9553](https://sejurnal.com/pub/index.php/jkim/article/view/9553).<br>