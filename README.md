# Sistem Konsultasi Dokter dan Pasien

Tugas Besar Struktur Data — program C++ untuk mencatat konsultasi antara dokter dan pasien di sebuah klinik. Satu dokter dapat menangani banyak pasien, dan satu pasien dapat berkonsultasi ke banyak dokter.

## Struktur Data

Program memakai **Multi Linked-List versi 2 (MLL-02)** dan **Binary Search Tree (BST)**.

| Komponen | Peran | Struktur | Isi data |
|---|---|---|---|
| List Dokter | Parent | Singly Linked List (insert last) | ID, nama, spesialisasi, hari praktik |
| List Pasien | Child | Singly Linked List (insert first) | nomor rekam medis, nama, usia |
| List Konsultasi | Relasi (list terpisah) | Singly Linked List (insert first) | tanggal, keluhan, biaya, pointer ke dokter, pointer ke pasien |
| BST Pasien | Pencarian pasien | Binary Search Tree | key: nomor rekam medis |

Setiap elemen pada list relasi menghubungkan satu dokter dengan satu pasien, sehingga hubungan banyak-ke-banyak (N to M) dapat dicatat tanpa mengubah list parent maupun child. Node BST menyimpan alamat elemen pada list pasien, bukan salinan datanya.

## Fitur

**Fungsionalitas wajib**
1. Mendaftarkan konsultasi dengan pengecekan hari praktik dokter (hari dihitung otomatis dari tanggal). Pasien baru otomatis didaftarkan.
2. Menampilkan riwayat konsultasi seorang pasien (pasien dicari lewat BST).
3. Menampilkan dokter dengan jumlah konsultasi terbanyak per spesialisasi.
4. Menghitung total pendapatan klinik per dokter.

**Fungsionalitas tambahan**
- Nomor antrean konsultasi per dokter per hari.
- Menambah dokter, menampilkan data dokter, dan menampilkan data pasien terurut (inorder BST).

## Struktur File

| File | Keterangan |
|---|---|
| `main.cpp` | Program utama, menu, dan fungsionalitas |
| `dokter.h`, `dokter.cpp` | ADT List Dokter (parent) |
| `pasien.h`, `pasien.cpp` | ADT List Pasien (child) |
| `relasi.h`, `relasi.cpp` | ADT List Relasi / Konsultasi |
| `bst.h`, `bst.cpp` | ADT Binary Search Tree pasien |
| `util.h`, `util.cpp` | Fungsi bantu: input, validasi tanggal, nama hari |

## Cara Menjalankan

Pastikan compiler `g++` sudah terpasang, lalu jalankan di folder proyek:

```
g++ -std=c++11 main.cpp util.cpp dokter.cpp pasien.cpp relasi.cpp bst.cpp -o klinik
./klinik
```

Di Windows PowerShell, jalankan dengan `.\klinik.exe`.

Saat program dimulai, data contoh dimuat otomatis (5 dokter, 4 pasien, 9 konsultasi) agar semua menu bisa langsung dicoba.

## Contoh Penggunaan

```
=== SISTEM KONSULTASI DOKTER & PASIEN ===
1. Daftarkan konsultasi
2. Riwayat konsultasi pasien
3. Dokter konsultasi terbanyak per spesialisasi
4. Total pendapatan per dokter
5. Tambah dokter
6. Tampilkan data dokter
7. Tampilkan data pasien (inorder BST)
0. Keluar
```

Contoh: mendaftarkan konsultasi ke dr. Andi (praktik Senin, Rabu, Jumat) untuk pasien RM 1001 pada tanggal `21-12-2026` (hari Senin) akan berhasil dan menampilkan nomor antrean. Mendaftarkan ke dr. Budi (praktik Selasa dan Kamis) pada tanggal yang sama akan ditolak.

Format tanggal yang dipakai: `DD-MM-YYYY`.
