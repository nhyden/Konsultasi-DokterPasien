#ifndef RELASI_H
#define RELASI_H

#include "dokter.h"
#include "pasien.h"

/* ADT List Relasi (Konsultasi) : list TERPISAH dari parent dan child (MLL-02).
   Tiap elemen menunjuk ke satu dokter dan satu pasien. */
struct Konsultasi {
    string tanggal;   /* format DD-MM-YYYY */
    string keluhan;
    int biaya;
};

struct ElmRelasi;
typedef ElmRelasi *adrRelasi;

struct ElmRelasi {
    Konsultasi info;
    adrDokter dokter;   /* pointer ke parent */
    adrPasien pasien;   /* pointer ke child */
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

/* I.S. : sembarang. F.S. : list kosong */
void createListRelasi(ListRelasi &L);

/* I.S. : x, d, p terdefinisi. F.S. : mengembalikan elemen relasi baru yang menghubungkan d dan p */
adrRelasi createElmRelasi(Konsultasi x, adrDokter d, adrPasien p);

/* I.S. : L mungkin kosong. F.S. : r menjadi elemen PERTAMA list relasi (konsultasi terbaru di depan) */
void insertFirstRelasi(ListRelasi &L, adrRelasi r);

/* I.S. : L mungkin kosong. F.S. : mengembalikan jumlah konsultasi milik dokter d */
int hitungKonsultasiDokter(ListRelasi L, adrDokter d);

/* I.S. : L mungkin kosong. F.S. : mengembalikan total biaya seluruh konsultasi dokter d */
int totalPendapatanDokter(ListRelasi L, adrDokter d);

/* I.S. : L mungkin kosong. F.S. : mengembalikan jumlah konsultasi dokter d pada tanggal tertentu */
int hitungAntrean(ListRelasi L, adrDokter d, string tanggal);

/* I.S. : L mungkin kosong, p pasien yang valid.
   F.S. : seluruh konsultasi milik pasien p tercetak (atau pesan jika belum ada) */
void printRiwayatPasien(ListRelasi L, adrPasien p);

#endif
