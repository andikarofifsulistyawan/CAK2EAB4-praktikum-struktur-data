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