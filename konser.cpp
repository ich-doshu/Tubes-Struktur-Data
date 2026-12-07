/*
 * ============================================================================
 *  File    : konser.cpp
 *  Modul   : Data Konser dan Kategori Tiket
 *  Struktur: MULTIPLE LINKED LIST (implementasi)
 * ============================================================================
 */
#include "konser.h"
#include "util.h"

#include <iomanip>
#include <iostream>
using namespace std;

/* ====================== OPERASI LIST INDUK (KONSER) ====================== */

void buatListKonser(ListKonser &L) {
    L.first = nullptr;
    L.idBerikutnya = 1;     // ID konser dimulai dari 1
}

/* ---------------------------------------------------------------------------
 * tambahKonser (insert last pada list induk)
 * Langkah: (1) alokasi node baru, (2) isi data, (3) jika list kosong node
 * menjadi elemen pertama, jika tidak telusuri sampai elemen terakhir lalu
 * sambungkan.
 * ------------------------------------------------------------------------- */
Konser *tambahKonser(ListKonser &L, const string &nama, const string &artis,
                     const string &tanggal, const string &lokasi) {
    Konser *baru = new Konser;              // alokasi memori dinamis
    baru->id = L.idBerikutnya++;
    baru->nama = nama;
    baru->artis = artis;
    baru->tanggal = tanggal;
    baru->lokasi = lokasi;
    baru->firstKategori = nullptr;          // belum punya kategori (anak)
    baru->next = nullptr;

    if (L.first == nullptr) {
        L.first = baru;
    } else {
        Konser *p = L.first;
        while (p->next != nullptr) p = p->next;   // menuju elemen terakhir
        p->next = baru;
    }
    return baru;
}

/* cariKonserById: penelusuran sekuensial dari elemen pertama. */
Konser *cariKonserById(const ListKonser &L, int id) {
    Konser *p = L.first;
    while (p != nullptr) {
        if (p->id == id) return p;
        p = p->next;
    }
    return nullptr;
}

/* Mencetak kepala tabel konser (dipakai oleh beberapa fungsi tampil). */
static void cetakKepalaTabelKonser() {
    garis();
    cout << left << setw(4) << "ID" << setw(26) << "Nama Konser" << setw(18) << "Artis"
         << setw(12) << "Tanggal" << setw(10) << "Kategori" << "Terjual/Kuota\n";
    garis();
}

/* Mencetak satu baris konser pada tabel. */
static void cetakBarisKonser(const Konser *k) {
    cout << left << setw(4) << k->id
         << setw(26) << k->nama.substr(0, 24)
         << setw(18) << k->artis.substr(0, 16)
         << setw(12) << k->tanggal.substr(0, 10)
         << setw(10) << hitungKategori(k)
         << totalTerjualKonser(k) << "/" << totalKuotaKonser(k) << "\n";
}

int cariKonserByKataKunci(const ListKonser &L, const string &kataKunci) {
    int jumlah = 0;
    for (Konser *p = L.first; p != nullptr; p = p->next) {
        if (mengandung(p->nama, kataKunci) || mengandung(p->artis, kataKunci) ||
            mengandung(p->lokasi, kataKunci)) {
            if (jumlah == 0) cetakKepalaTabelKonser();   // kepala dicetak sekali
            cetakBarisKonser(p);
            jumlah++;
        }
    }
    if (jumlah > 0) garis();
    return jumlah;
}

/* ---------------------------------------------------------------------------
 * hapusKonser (delete pada list induk + seluruh list anaknya)
 * Langkah: (1) cari node dan node sebelumnya, (2) lepaskan dari rantai,
 * (3) hapus semua kategori miliknya, (4) dealokasi node konser.
 * ------------------------------------------------------------------------- */
bool hapusKonser(ListKonser &L, int id) {
    Konser *sebelum = nullptr;
    Konser *p = L.first;
    while (p != nullptr && p->id != id) {
        sebelum = p;
        p = p->next;
    }
    if (p == nullptr) return false;             // ID tidak ditemukan

    if (sebelum == nullptr) L.first = p->next;  // yang dihapus elemen pertama
    else sebelum->next = p->next;

    Kategori *k = p->firstKategori;             // hapus seluruh anak
    while (k != nullptr) {
        Kategori *hapus = k;
        k = k->next;
        delete hapus;
    }
    delete p;
    return true;
}

void tampilSemuaKonser(const ListKonser &L) {
    if (L.first == nullptr) {
        cout << "  (Belum ada data konser)\n";
        return;
    }
    cetakKepalaTabelKonser();
    for (Konser *p = L.first; p != nullptr; p = p->next) cetakBarisKonser(p);
    garis();
    cout << "Total konser: " << hitungKonser(L) << "\n";
}

void tampilDetailKonser(const Konser *konser) {
    if (konser == nullptr) return;
    garis();
    cout << "ID Konser : " << konser->id << "\n";
    cout << "Nama      : " << konser->nama << "\n";
    cout << "Artis     : " << konser->artis << "\n";
    cout << "Tanggal   : " << konser->tanggal << "\n";
    cout << "Lokasi    : " << konser->lokasi << "\n";
    cout << "Kategori tiket:\n";
    if (konser->firstKategori == nullptr) {
        cout << "  (Belum ada kategori tiket)\n";
    } else {
        cout << "  " << left << setw(4) << "No" << setw(16) << "Kategori" << setw(18) << "Harga"
             << setw(8) << "Kuota" << setw(9) << "Terjual" << "Sisa\n";
        int no = 1;
        // Menelusuri list anak milik konser ini
        for (Kategori *k = konser->firstKategori; k != nullptr; k = k->next) {
            cout << "  " << left << setw(4) << no++ << setw(16) << k->nama.substr(0, 14)
                 << setw(18) << formatRupiah(k->harga) << setw(8) << k->kuota
                 << setw(9) << k->terjual << (k->kuota - k->terjual) << "\n";
        }
    }
    garis();
}

void hapusSemuaKonser(ListKonser &L) {
    while (L.first != nullptr) hapusKonser(L, L.first->id);
}

/* ===================== OPERASI LIST ANAK (KATEGORI) ====================== */

Kategori *cariKategori(const Konser *konser, const string &nama) {
    if (konser == nullptr) return nullptr;
    string dicari = keHurufKecil(nama);
    for (Kategori *k = konser->firstKategori; k != nullptr; k = k->next) {
        if (keHurufKecil(k->nama) == dicari) return k;
    }
    return nullptr;
}

/* ---------------------------------------------------------------------------
 * tambahKategori (insert last pada list anak)
 * Nama kategori harus unik di dalam satu konser, sehingga dicek dulu.
 * ------------------------------------------------------------------------- */
Kategori *tambahKategori(Konser *konser, const string &nama, long long harga, int kuota) {
    if (konser == nullptr || cariKategori(konser, nama) != nullptr) return nullptr;

    Kategori *baru = new Kategori;
    baru->nama = nama;
    baru->harga = harga;
    baru->kuota = kuota;
    baru->terjual = 0;
    baru->next = nullptr;

    if (konser->firstKategori == nullptr) {
        konser->firstKategori = baru;
    } else {
        Kategori *k = konser->firstKategori;
        while (k->next != nullptr) k = k->next;
        k->next = baru;
    }
    return baru;
}

/* hapusKategori: delete pada list anak (pola sama dengan hapusKonser). */
bool hapusKategori(Konser *konser, const string &nama) {
    if (konser == nullptr) return false;
    string dicari = keHurufKecil(nama);
    Kategori *sebelum = nullptr;
    Kategori *k = konser->firstKategori;
    while (k != nullptr && keHurufKecil(k->nama) != dicari) {
        sebelum = k;
        k = k->next;
    }
    if (k == nullptr) return false;

    if (sebelum == nullptr) konser->firstKategori = k->next;
    else sebelum->next = k->next;
    delete k;
    return true;
}

/* ========================= FUNGSI PENGHITUNG ============================= */

int hitungKonser(const ListKonser &L) {
    int jumlah = 0;
    for (Konser *p = L.first; p != nullptr; p = p->next) jumlah++;
    return jumlah;
}

int hitungKategori(const Konser *konser) {
    int jumlah = 0;
    for (Kategori *k = konser->firstKategori; k != nullptr; k = k->next) jumlah++;
    return jumlah;
}

int totalKuotaKonser(const Konser *konser) {
    int total = 0;
    for (Kategori *k = konser->firstKategori; k != nullptr; k = k->next) total += k->kuota;
    return total;
}

int totalTerjualKonser(const Konser *konser) {
    int total = 0;
    for (Kategori *k = konser->firstKategori; k != nullptr; k = k->next) total += k->terjual;
    return total;
}
