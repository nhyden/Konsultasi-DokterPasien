#ifndef PASIEN_H
#define PASIEN_H

#include <iostream>
#include <string>
using namespace std;

/* ADT List Pasien (CHILD) : Singly Linked List standar, hanya punya First */
struct Pasien {
    int noRM;     /* nomor rekam medis */
    string nama;
    int usia;
};

struct ElmPasien;
typedef ElmPasien *adrPasien;

struct ElmPasien {
    Pasien info;
    adrPasien next;
};

struct ListPasien {
    adrPasien first;
};

/* I.S. : sembarang. F.S. : list kosong */
void createListPasien(ListPasien &L);

/* I.S. : x terdefinisi. F.S. : mengembalikan alamat elemen baru berisi x, next = nullptr */
adrPasien createElmPasien(Pasien x);

/* I.S. : L mungkin kosong, p elemen baru. F.S. : p menjadi elemen PERTAMA list L */
void insertFirstPasien(ListPasien &L, adrPasien p);

#endif
