#include "util.h"

bool adalahDigit(char c) {
    return (c >= '0' && c <= '9');
}

int bacaInt(string prompt) {
    /* I.S. : sembarang
       F.S. : mengembalikan bilangan bulat >= 0; jika input habis (EOF) mengembalikan 0 */
    string s;
    bool ok;
    int v;
    unsigned int i;
    do {
        cout << prompt;
        getline(cin, s);
        v = 0;
        if (cin.eof()) {
            ok = true;
        } else {
            ok = (s.length() > 0 && s.length() <= 9);
            i = 0;
            while (ok && i < s.length()) {
                if (adalahDigit(s[i])) {
                    v = v * 10 + (s[i] - '0');
                } else {
                    ok = false;
                }
                i++;
            }
            if (!ok) {
                cout << "[!] Input harus berupa angka.\n";
            }
        }
    } while (!ok);
    return v;
}

string bacaString(string prompt) {
    /* I.S. : sembarang
       F.S. : mengembalikan satu baris teks */
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

bool parseTanggal(string s, int &d, int &m, int &y) {
    /* I.S. : s berisi teks
       F.S. : true jika format DD-MM-YYYY dan tanggal valid; d, m, y terisi */
    bool ok = (s.length() == 10 && s[2] == '-' && s[5] == '-');
    int hariBulan = 31;
    if (ok) {
        ok = adalahDigit(s[0]) && adalahDigit(s[1]) && adalahDigit(s[3]) && adalahDigit(s[4])
          && adalahDigit(s[6]) && adalahDigit(s[7]) && adalahDigit(s[8]) && adalahDigit(s[9]);
    }
    if (ok) {
        d = (s[0] - '0') * 10 + (s[1] - '0');
        m = (s[3] - '0') * 10 + (s[4] - '0');
        y = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
        if (m < 1 || m > 12 || y < 1900) {
            ok = false;
        } else {
            if (m == 4 || m == 6 || m == 9 || m == 11) {
                hariBulan = 30;
            } else if (m == 2) {
                if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) {
                    hariBulan = 29;
                } else {
                    hariBulan = 28;
                }
            }
            ok = (d >= 1 && d <= hariBulan);
        }
    }
    return ok;
}

string namaHari(int d, int m, int y) {
    /* I.S. : d, m, y tanggal valid
       F.S. : nama hari dihitung dengan rumus Sakamoto */
    int t[12] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    string hari[7] = {"Minggu", "Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu"};
    int tahun = y;
    if (m < 3) {
        tahun = tahun - 1;
    }
    int idx = (tahun + tahun / 4 - tahun / 100 + tahun / 400 + t[m - 1] + d) % 7;
    return hari[idx];
}

bool hariCocok(string hariPraktik, string hari) {
    return (hariPraktik.find(hari) != string::npos);
}
