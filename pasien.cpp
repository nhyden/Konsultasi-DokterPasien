#include "pasien.h"

void createListPasien(ListPasien &L) {
    L.first = nullptr;
}

adrPasien createElmPasien(Pasien x) {
    adrPasien p = new ElmPasien;
    p->info = x;
    p->next = nullptr;
    return p;
}

void insertFirstPasien(ListPasien &L, adrPasien p) {
    p->next = L.first;
    L.first = p;
}
