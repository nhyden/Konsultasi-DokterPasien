#include "relasi.h"

void createListRelasi(ListRelasi &L) {
    L.first = nullptr;
}

adrRelasi createElmRelasi(Konsultasi x, adrDokter d, adrPasien p) {
    adrRelasi r = new ElmRelasi;
    r->info = x;
    r->dokter = d;
    r->pasien = p;
    r->next = nullptr;
    return r;
}

void insertFirstRelasi(ListRelasi &L, adrRelasi r) {
    r->next = L.first;
    L.first = r;
}

int hitungKonsultasiDokter(ListRelasi L, adrDokter d) {
    int jumlah = 0;
    adrRelasi r = L.first;
    while (r != nullptr) {
        if (r->dokter == d) {
            jumlah++;
        }
        r = r->next;
    }
    return jumlah;
}

int totalPendapatanDokter(ListRelasi L, adrDokter d) {
    int total = 0;
    adrRelasi r = L.first;
    while (r != nullptr) {
        if (r->dokter == d) {
            total = total + r->info.biaya;
        }
        r = r->next;
    }
    return total;
}

int hitungAntrean(ListRelasi L, adrDokter d, string tanggal) {
    int jumlah = 0;
    adrRelasi r = L.first;
    while (r != nullptr) {
        if (r->dokter == d && r->info.tanggal == tanggal) {
            jumlah++;
        }
        r = r->next;
    }
    return jumlah;
}

void printRiwayatPasien(ListRelasi L, adrPasien p) {
    int jumlah = 0;
    adrRelasi r = L.first;
    while (r != nullptr) {
        if (r->pasien == p) {
            jumlah++;
            cout << "  " << jumlah << ". " << r->info.tanggal
                 << " | " << r->dokter->info.nama << " (" << r->dokter->info.spesialisasi << ")"
                 << " | Keluhan: " << r->info.keluhan
                 << " | Biaya: Rp" << r->info.biaya << "\n";
        }
        r = r->next;
    }
    if (jumlah == 0) {
        cout << "  Pasien ini belum memiliki riwayat konsultasi.\n";
    }
}
