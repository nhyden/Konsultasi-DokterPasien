#ifndef UTIL_H
#define UTIL_H

#include <iostream>
#include <string>
using namespace std;

/* I.S. : sembarang. F.S. : mengembalikan bilangan bulat >= 0 hasil input (diulang sampai valid) */
int bacaInt(string prompt);

/* I.S. : sembarang. F.S. : mengembalikan satu baris teks hasil input */
string bacaString(string prompt);

/* I.S. : s berisi teks tanggal. F.S. : true jika s berformat DD-MM-YYYY dan tanggalnya valid,
   d, m, y terisi nilai tanggal tersebut */
bool parseTanggal(string s, int &d, int &m, int &y);

/* I.S. : d, m, y adalah tanggal valid. F.S. : mengembalikan nama hari (Minggu..Sabtu) */
string namaHari(int d, int m, int y);

/* I.S. : hariPraktik berisi daftar hari, misal "Senin,Rabu". F.S. : true jika hari ada di daftar */
bool hariCocok(string hariPraktik, string hari);

#endif
