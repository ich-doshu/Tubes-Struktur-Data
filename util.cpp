#include "util.h"
#include <cstdlib>
#include <iostream>
using namespace std;

// Teks tidak boleh kosong
string inputTeks(string pesan) {
    string teks;
    while (true) {
        cout << pesan;
        if (!getline(cin, teks)) exit(0);                    // input habis
        if (!teks.empty() && teks[teks.length() - 1] == '\r') teks.erase(teks.length() - 1);
        if (!teks.empty()) return teks;
        cout << "  Tidak boleh kosong!\n";
    }
}

// Selain angka pada rentang minimal-maksimal, input diminta ulang
int inputAngka(string pesan, int minimal, int maksimal) {
    while (true) {
        string teks = inputTeks(pesan);
        bool angka = teks.length() <= 9;
        for (int i = 0; i < (int)teks.length(); i++) {
            if (teks[i] < '0' || teks[i] > '9') angka = false;
        }
        if (angka) {
            int nilai = stoi(teks);
            if (nilai >= minimal && nilai <= maksimal) return nilai;
        }
        cout << "  Masukkan angka " << minimal << " sampai " << maksimal << "!\n";
    }
}
