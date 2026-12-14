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