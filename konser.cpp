#include "konser.h"
#include <iomanip>
#include <iostream>
using namespace std;

Konser *daftarKonser = NULL;
int idKonserBaru = 1;           // ID konser dibuat otomatis

// Insert last pada list induk
Konser *tambahKonser(string nama, string artis, string tanggal) {
    Konser *baru = new Konser;
    baru->id = idKonserBaru++;
    baru->nama = nama;
    baru->artis = artis;
    baru->tanggal = tanggal;
    baru->anak = NULL;
    baru->next = NULL;

    if (daftarKonser == NULL) {
        daftarKonser = baru;
    } else {
        Konser *p = daftarKonser;
        while (p->next != NULL) p = p->next;
        p->next = baru;
    }
    return baru;
}

// Insert last pada list anak
void tambahKategori(Konser *konser, string nama, int harga, int kuota) {
    Kategori *baru = new Kategori;
    baru->nama = nama;
    baru->harga = harga;
    baru->kuota = kuota;
    baru->terjual = 0;
    baru->next = NULL;

    if (konser->anak == NULL) {
        konser->anak = baru;
    } else {
        Kategori *p = konser->anak;
        while (p->next != NULL) p = p->next;
        p->next = baru;
    }
}

Konser *cariKonser(int id) {
    Konser *p = daftarKonser;
    while (p != NULL && p->id != id) p = p->next;
    return p;
}

Kategori *cariKategori(Konser *konser, string nama) {
    if (konser == NULL) return NULL;
    Kategori *p = konser->anak;
    while (p != NULL && p->nama != nama) p = p->next;
    return p;
}

// Mengambil kategori urutan ke-'nomor' (dipakai saat pengguna memilih nomor)
Kategori *kategoriKe(Konser *konser, int nomor) {
    Kategori *p = konser->anak;
    for (int i = 1; p != NULL && i < nomor; i++) p = p->next;
    return p;
}

int tiketTerjual(Konser *konser) {
    int total = 0;
    for (Kategori *p = konser->anak; p != NULL; p = p->next) total += p->terjual;
    return total;
}

void tampilSatuKonser(Konser *k) {
    cout << "[" << k->id << "] " << k->nama << " - " << k->artis << " (" << k->tanggal << ")\n";
    if (k->anak == NULL) cout << "      (belum ada kategori tiket)\n";
    int nomor = 1;
    for (Kategori *p = k->anak; p != NULL; p = p->next) {
        cout << "      " << nomor++ << ". " << left << setw(10) << p->nama
             << " Rp " << setw(9) << p->harga << " kuota " << setw(5) << p->kuota
             << " terjual " << setw(5) << p->terjual << " sisa " << p->kuota - p->terjual << "\n";
    }
}

void tampilKonser() {
    if (daftarKonser == NULL) cout << "Belum ada konser.\n";
    for (Konser *k = daftarKonser; k != NULL; k = k->next) tampilSatuKonser(k);
}

// Delete: lepaskan konser dari list induk, lalu hapus semua anaknya
void hapusKonser(int id) {
    Konser *sebelum = NULL;
    Konser *p = daftarKonser;
    while (p != NULL && p->id != id) {
        sebelum = p;
        p = p->next;
    }
    if (p == NULL) return;

    if (sebelum == NULL) daftarKonser = p->next;    // yang dihapus elemen pertama
    else sebelum->next = p->next;

    while (p->anak != NULL) {
        Kategori *hapus = p->anak;
        p->anak = hapus->next;
        delete hapus;
    }
    delete p;
}
