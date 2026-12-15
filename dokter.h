#ifndef DOKTER_H
#define DOKTER_H

#include <iostream>
#include <string>
using namespace std;

/* ADT List Dokter (PARENT) : Singly Linked List standar, hanya punya First */
struct Dokter {
    int id;
    string nama;
    string spesialisasi;
    string hariPraktik;   /* contoh: "Senin,Rabu,Jumat" */
};

struct ElmDokter;
typedef ElmDokter *adrDokter;

struct ElmDokter {
    Dokter info;
    adrDokter next;
};

struct ListDokter {
    adrDokter first;
};

/* I.S. : sembarang. F.S. : list kosong (first = nullptr) */
void createListDokter(ListDokter &L);

/* I.S. : x terdefinisi. F.S. : mengembalikan alamat elemen baru berisi x, next = nullptr */
adrDokter createElmDokter(Dokter x);

/* I.S. : L mungkin kosong, p elemen baru. F.S. : p menjadi elemen TERAKHIR list L */
void insertLastDokter(ListDokter &L, adrDokter p);

/* I.S. : L mungkin kosong. F.S. : mengembalikan alamat dokter dengan id tertentu, nullptr jika tidak ada */
adrDokter findDokter(ListDokter L, int id);

/* I.S. : L mungkin kosong. F.S. : seluruh dokter dalam L tercetak ke layar */
void printDokter(ListDokter L);

#endif
