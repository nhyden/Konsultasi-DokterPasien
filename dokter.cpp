#include "dokter.h"

void createListDokter(ListDokter &L) {
    L.first = nullptr;
}

adrDokter createElmDokter(Dokter x) {
    adrDokter p = new ElmDokter;
    p->info = x;
    p->next = nullptr;
    return p;
}

void insertLastDokter(ListDokter &L, adrDokter p) {
    adrDokter q;
    if (L.first == nullptr) {
        L.first = p;
    } else {
        q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

adrDokter findDokter(ListDokter L, int id) {
    adrDokter p = L.first;
    while (p != nullptr && p->info.id != id) {
        p = p->next;
    }
    return p;
}

void printDokter(ListDokter L) {
    adrDokter p = L.first;
    if (p == nullptr) {
        cout << "Belum ada data dokter.\n";
    } else {
        while (p != nullptr) {
            cout << "  [" << p->info.id << "] " << p->info.nama
                 << " | " << p->info.spesialisasi
                 << " | Praktik: " << p->info.hariPraktik << "\n";
            p = p->next;
        }
    }
}
