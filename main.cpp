/*
 * Tugas Besar Struktur Data
 * Topik : Konsultasi Dokter dan Pasien (MLL-02) + BST
 *
 * Parent : Dokter   (Singly Linked List, insert LAST)
 * Child  : Pasien   (Singly Linked List, insert FIRST)
 * Relasi : Konsultasi (Singly Linked List terpisah, insert FIRST)
 * BST    : Pasien dengan key nomor rekam medis
 */

#include <iostream>
#include <string>
#include "util.h"
#include "dokter.h"
#include "pasien.h"
#include "relasi.h"
#include "bst.h"

using namespace std;

/* I.S. : LD mungkin kosong. F.S. : dokter baru tersisip di akhir LD */
void tambahDokter(ListDokter &LD, int id, string nama, string spesialisasi, string hari) {
    Dokter x;
    x.id = id;
    x.nama = nama;
    x.spesialisasi = spesialisasi;
    x.hariPraktik = hari;
    insertLastDokter(LD, createElmDokter(x));
}

/* I.S. : noRM belum terdaftar di BST.
   F.S. : pasien baru masuk ke list pasien (insert first) dan ke BST; mengembalikan alamatnya */
adrPasien registrasiPasien(ListPasien &LP, adrNode &root, int noRM, string nama, int usia) {
    Pasien x;
    x.noRM = noRM;
    x.nama = nama;
    x.usia = usia;
    adrPasien p = createElmPasien(x);
    insertFirstPasien(LP, p);
    insertBST(root, p);
    return p;
}

/* I.S. : d dan p valid. F.S. : konsultasi baru tercatat di depan list relasi */
void catatKonsultasi(ListRelasi &LR, adrDokter d, adrPasien p, string tanggal, string keluhan, int biaya) {
    Konsultasi k;
    k.tanggal = tanggal;
    k.keluhan = keluhan;
    k.biaya = biaya;
    insertFirstRelasi(LR, createElmRelasi(k, d, p));
}

/* I.S. : semua list dan BST kosong. F.S. : terisi data contoh untuk uji coba */
void isiDataContoh(ListDokter &LD, ListPasien &LP, adrNode &root, ListRelasi &LR) {
    tambahDokter(LD, 1, "dr. Andi", "Umum", "Senin,Rabu,Jumat");
    tambahDokter(LD, 2, "dr. Budi", "Umum", "Selasa,Kamis");
    tambahDokter(LD, 3, "drg. Citra", "Gigi", "Senin,Kamis");
    tambahDokter(LD, 4, "dr. Dewi", "Anak", "Rabu,Sabtu");
    tambahDokter(LD, 5, "drg. Fajar", "Gigi", "Selasa,Jumat");

    registrasiPasien(LP, root, 1003, "Sari", 8);
    registrasiPasien(LP, root, 1001, "Rina", 25);
    registrasiPasien(LP, root, 1004, "Tono", 60);
    registrasiPasien(LP, root, 1002, "Joko", 40);

    catatKonsultasi(LR, findDokter(LD, 1), searchBST(root, 1001), "14-12-2026", "Demam", 150000);
    catatKonsultasi(LR, findDokter(LD, 3), searchBST(root, 1002), "14-12-2026", "Sakit gigi", 200000);
    catatKonsultasi(LR, findDokter(LD, 2), searchBST(root, 1003), "15-12-2026", "Batuk", 120000);
    catatKonsultasi(LR, findDokter(LD, 1), searchBST(root, 1002), "16-12-2026", "Pusing", 150000);
    catatKonsultasi(LR, findDokter(LD, 4), searchBST(root, 1003), "16-12-2026", "Flu", 180000);
    catatKonsultasi(LR, findDokter(LD, 2), searchBST(root, 1001), "17-12-2026", "Maag", 120000);
    catatKonsultasi(LR, findDokter(LD, 3), searchBST(root, 1001), "17-12-2026", "Gigi berlubang", 250000);
    catatKonsultasi(LR, findDokter(LD, 1), searchBST(root, 1004), "18-12-2026", "Tekanan darah tinggi", 150000);
    catatKonsultasi(LR, findDokter(LD, 4), searchBST(root, 1003), "19-12-2026", "Demam", 180000);
}

/* ---------- Fungsionalitas 1 ---------- */
/* I.S. : LD, LP, root, LR terdefinisi.
   F.S. : jika dokter ada dan tanggal sesuai hari praktik, konsultasi tercatat di LR
          (pasien baru otomatis didaftarkan); jika tidak, pesan kesalahan ditampilkan */
void menuDaftarKonsultasi(ListDokter LD, ListPasien &LP, adrNode &root, ListRelasi &LR) {
    int idDokter, noRM, usia, biaya, d, m, y, antrean;
    string nama, tanggal, keluhan, hari;
    bool tglOk;
    adrDokter dok;
    adrPasien pas;

    cout << "\n--- Daftar Konsultasi ---\n";
    printDokter(LD);
    idDokter = bacaInt("ID dokter          : ");
    dok = findDokter(LD, idDokter);
    if (dok == nullptr) {
        cout << "[!] Dokter tidak ditemukan.\n";
    } else {
        noRM = bacaInt("No. rekam medis    : ");
        pas = searchBST(root, noRM);
        if (pas == nullptr) {
            cout << "Pasien baru, silakan isi data.\n";
            nama = bacaString("Nama pasien        : ");
            usia = bacaInt("Usia               : ");
            pas = registrasiPasien(LP, root, noRM, nama, usia);
        } else {
            cout << "Pasien ditemukan  : " << pas->info.nama << " (usia " << pas->info.usia << ")\n";
        }

        d = 0; m = 0; y = 0;
        do {
            tanggal = bacaString("Tanggal (DD-MM-YYYY): ");
            tglOk = parseTanggal(tanggal, d, m, y);
            if (!tglOk && !cin.eof()) {
                cout << "[!] Format tanggal salah atau tanggal tidak valid.\n";
            }
        } while (!tglOk && !cin.eof());

        if (tglOk) {
            hari = namaHari(d, m, y);
            if (!hariCocok(dok->info.hariPraktik, hari)) {
                cout << "[!] Ditolak: " << tanggal << " jatuh pada hari " << hari
                     << ", sedangkan " << dok->info.nama << " praktik pada "
                     << dok->info.hariPraktik << ".\n";
            } else {
                keluhan = bacaString("Keluhan           : ");
                biaya = bacaInt("Biaya (Rp)        : ");
                antrean = hitungAntrean(LR, dok, tanggal) + 1;
                catatKonsultasi(LR, dok, pas, tanggal, keluhan, biaya);
                cout << "[OK] Konsultasi tercatat. " << pas->info.nama << " dengan " << dok->info.nama
                     << " pada " << hari << ", " << tanggal << ".\n";
                cout << "     Nomor antrean: " << antrean << "\n";
            }
        }
    }
}

/* ---------- Fungsionalitas 2 ---------- */
/* I.S. : root dan LR terdefinisi. F.S. : riwayat konsultasi pasien (dicari via BST) tercetak */
void menuRiwayatPasien(adrNode root, ListRelasi LR) {
    int noRM = bacaInt("\nNo. rekam medis pasien: ");
    adrPasien pas = searchBST(root, noRM);
    if (pas == nullptr) {
        cout << "[!] Pasien dengan RM " << noRM << " tidak ditemukan.\n";
    } else {
        cout << "Riwayat konsultasi " << pas->info.nama << " (RM " << pas->info.noRM << "):\n";
        printRiwayatPasien(LR, pas);
    }
}

/* ---------- Fungsionalitas 3 ---------- */
/* I.S. : p anggota LD. F.S. : true jika p adalah dokter pertama dengan spesialisasinya di LD */
bool pertamaSpesialisasi(ListDokter LD, adrDokter p) {
    adrDokter r = LD.first;
    while (r != p && r->info.spesialisasi != p->info.spesialisasi) {
        r = r->next;
    }
    return (r == p);
}

/* I.S. : LD dan LR terdefinisi.
   F.S. : untuk tiap spesialisasi, dokter dengan konsultasi terbanyak tercetak (semua jika seri) */
void tampilDokterTerbanyak(ListDokter LD, ListRelasi LR) {
    adrDokter p, q;
    int maks, c;

    cout << "\n--- Dokter dengan Konsultasi Terbanyak per Spesialisasi ---\n";
    p = LD.first;
    if (p == nullptr) {
        cout << "Belum ada data dokter.\n";
    }
    while (p != nullptr) {
        if (pertamaSpesialisasi(LD, p)) {
            maks = 0;
            q = LD.first;
            while (q != nullptr) {
                if (q->info.spesialisasi == p->info.spesialisasi) {
                    c = hitungKonsultasiDokter(LR, q);
                    if (c > maks) {
                        maks = c;
                    }
                }
                q = q->next;
            }
            cout << "Spesialisasi " << p->info.spesialisasi << ":\n";
            if (maks == 0) {
                cout << "  Belum ada konsultasi.\n";
            } else {
                q = LD.first;
                while (q != nullptr) {
                    if (q->info.spesialisasi == p->info.spesialisasi
                        && hitungKonsultasiDokter(LR, q) == maks) {
                        cout << "  " << q->info.nama << " (" << maks << " konsultasi)\n";
                    }
                    q = q->next;
                }
            }
        }
        p = p->next;
    }
}

/* ---------- Fungsionalitas 4 ---------- */
/* I.S. : LD dan LR terdefinisi. F.S. : total pendapatan tiap dokter dan total klinik tercetak */
void tampilPendapatan(ListDokter LD, ListRelasi LR) {
    adrDokter p = LD.first;
    int total, semua = 0;

    cout << "\n--- Total Pendapatan Klinik per Dokter ---\n";
    if (p == nullptr) {
        cout << "Belum ada data dokter.\n";
    }
    while (p != nullptr) {
        total = totalPendapatanDokter(LR, p);
        semua = semua + total;
        cout << "  " << p->info.nama << " (" << p->info.spesialisasi << ") : Rp" << total
             << " dari " << hitungKonsultasiDokter(LR, p) << " konsultasi\n";
        p = p->next;
    }
    cout << "Total pendapatan klinik: Rp" << semua << "\n";
}

/* ---------- Menu tambahan ---------- */
/* I.S. : LD terdefinisi. F.S. : dokter baru tersisip di akhir LD jika ID belum dipakai */
void menuTambahDokter(ListDokter &LD) {
    int id = bacaInt("\nID dokter baru  : ");
    string nama, spes, hari;
    if (findDokter(LD, id) != nullptr) {
        cout << "[!] ID sudah dipakai.\n";
    } else {
        nama = bacaString("Nama            : ");
        spes = bacaString("Spesialisasi    : ");
        hari = bacaString("Hari praktik (contoh Senin,Rabu): ");
        tambahDokter(LD, id, nama, spes, hari);
        cout << "[OK] Dokter ditambahkan.\n";
    }
}

int main() {
    ListDokter LD;
    ListPasien LP;
    ListRelasi LR;
    adrNode root;
    int pilihan;

    createListDokter(LD);
    createListPasien(LP);
    createListRelasi(LR);
    createBST(root);
    isiDataContoh(LD, LP, root, LR);
    cout << "[i] Data contoh dimuat (5 dokter, 4 pasien, 9 konsultasi).\n";

    do {
        cout << "\n=== SISTEM KONSULTASI DOKTER & PASIEN ===\n";
        cout << "1. Daftarkan konsultasi\n";
        cout << "2. Riwayat konsultasi pasien\n";
        cout << "3. Dokter konsultasi terbanyak per spesialisasi\n";
        cout << "4. Total pendapatan per dokter\n";
        cout << "5. Tambah dokter\n";
        cout << "6. Tampilkan data dokter\n";
        cout << "7. Tampilkan data pasien (inorder BST)\n";
        cout << "0. Keluar\n";
        pilihan = bacaInt("Pilih menu: ");

        if (pilihan == 1) {
            menuDaftarKonsultasi(LD, LP, root, LR);
        } else if (pilihan == 2) {
            menuRiwayatPasien(root, LR);
        } else if (pilihan == 3) {
            tampilDokterTerbanyak(LD, LR);
        } else if (pilihan == 4) {
            tampilPendapatan(LD, LR);
        } else if (pilihan == 5) {
            menuTambahDokter(LD);
        } else if (pilihan == 6) {
            cout << "\n--- Data Dokter ---\n";
            printDokter(LD);
        } else if (pilihan == 7) {
            cout << "\n--- Data Pasien (terurut No. RM) ---\n";
            inorderBST(root);
        } else if (pilihan != 0) {
            cout << "[!] Menu tidak valid.\n";
        }
    } while (pilihan != 0);

    cout << "\nTerima kasih! Program selesai.\n";
    return 0;
}
