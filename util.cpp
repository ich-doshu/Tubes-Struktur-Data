/*
 * ============================================================================
 *  File    : util.cpp
 *  Modul   : Utilitas (implementasi fungsi bantu umum)
 * ============================================================================
 */
#include "util.h"

#include <cstdlib>
#include <iostream>
using namespace std;

/* ---------------------------------------------------------------------------
 * trim: membuang karakter kosong di kedua ujung teks.
 * Diperlukan karena getline bisa menyisakan '\r' (Windows) atau spasi.
 * ------------------------------------------------------------------------- */
string trim(const string &teks) {
    const string kosong = " \t\r\n";
    size_t awal = teks.find_first_not_of(kosong);
    if (awal == string::npos) return "";          // seluruh teks berisi spasi
    size_t akhir = teks.find_last_not_of(kosong);
    return teks.substr(awal, akhir - awal + 1);
}

/* keHurufKecil: menyalin teks lalu mengubah tiap karakter A-Z menjadi a-z. */
string keHurufKecil(const string &teks) {
    string hasil = teks;
    for (size_t i = 0; i < hasil.length(); i++) {
        if (hasil[i] >= 'A' && hasil[i] <= 'Z') hasil[i] = hasil[i] - 'A' + 'a';
    }
    return hasil;
}

/* mengandung: pencarian substring tanpa membedakan huruf besar/kecil. */
bool mengandung(const string &teks, const string &kataKunci) {
    return keHurufKecil(teks).find(keHurufKecil(kataKunci)) != string::npos;
}

/* ---------------------------------------------------------------------------
 * bacaBaris (fungsi internal): membaca satu baris dari keyboard.
 * Jika input habis (EOF, misalnya saat program diuji dengan file masukan),
 * program dihentikan dengan rapi agar tidak terjadi perulangan tak hingga.
 * ------------------------------------------------------------------------- */
static string bacaBaris(const string &prompt) {
    string baris;
    cout << prompt;
    if (!getline(cin, baris)) {
        cout << "\n[Input berakhir] Program dihentikan.\n";
        exit(0);
    }
    return trim(baris);
}

string bacaTeks(const string &prompt) {
    while (true) {
        string teks = bacaBaris(prompt);
        if (!teks.empty()) return teks;
        cout << "  ! Input tidak boleh kosong.\n";
    }
}

string bacaTeksOpsional(const string &prompt) {
    return bacaBaris(prompt);
}

/* ---------------------------------------------------------------------------
 * bacaLong: membaca bilangan bulat dengan validasi manual karakter demi
 * karakter, sehingga input seperti "abc" atau "12x" tidak membuat program
 * error (masalah umum jika memakai cin >> langsung).
 * ------------------------------------------------------------------------- */
long long bacaLong(const string &prompt, long long minimum, long long maksimum) {
    while (true) {
        string teks = bacaBaris(prompt);
        bool valid = !teks.empty() && teks.length() <= 15;
        size_t mulai = 0;
        if (valid && teks[0] == '-') {              // tanda minus di depan
            mulai = 1;
            if (teks.length() == 1) valid = false;
        }
        for (size_t i = mulai; valid && i < teks.length(); i++) {
            if (teks[i] < '0' || teks[i] > '9') valid = false;
        }
        if (!valid) {
            cout << "  ! Masukkan harus berupa angka.\n";
            continue;
        }
        long long nilai = atoll(teks.c_str());
        if (nilai < minimum || nilai > maksimum) {
            cout << "  ! Nilai harus antara " << minimum << " dan " << maksimum << ".\n";
            continue;
        }
        return nilai;
    }
}

int bacaInt(const string &prompt, int minimum, int maksimum) {
    return (int)bacaLong(prompt, minimum, maksimum);
}

/* formatRupiah: menyisipkan titik setiap tiga digit dari belakang. */
string formatRupiah(long long nilai) {
    bool negatif = nilai < 0;
    if (negatif) nilai = -nilai;
    string angka = to_string(nilai);
    string hasil = "";
    int hitung = 0;
    for (int i = (int)angka.length() - 1; i >= 0; i--) {
        hasil = angka[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i > 0) hasil = "." + hasil;
    }
    return string(negatif ? "-" : "") + "Rp " + hasil;
}

void garis(int panjang, char karakter) {
    cout << string(panjang, karakter) << "\n";
}

void judul(const string &teks) {
    cout << "\n";
    garis(78, '=');
    cout << "  " << teks << "\n";
    garis(78, '=');
}

void jeda() {
    bacaTeksOpsional("\nTekan Enter untuk melanjutkan...");
}
