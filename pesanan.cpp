#include "pesanan.h"
#include <iomanip>
#include <iostream>
using namespace std;

Pesanan *root = NULL;
int nomorPesanan = 0;

// Membuat kode pesanan. Dibuat tersebar (bukan 1, 2, 3, ...) supaya pohon
// tidak miring ke satu sisi. Contoh hasil: 6563, 3126, 8689, 5252, ...
int kodeBaru() {
    nomorPesanan++;
    return 1000 + (nomorPesanan * 5563) % 9000;
}

// INSERT: kode kecil ke kiri, kode besar ke kanan
Pesanan *sisipPesanan(Pesanan *akar, Pesanan *baru) {
    if (akar == NULL) return baru;
    if (baru->kode < akar->kode) akar->kiri = sisipPesanan(akar->kiri, baru);
    else akar->kanan = sisipPesanan(akar->kanan, baru);
    return akar;
}

// SEARCH: setiap langkah membuang separuh pohon
Pesanan *cariPesanan(Pesanan *akar, int kode) {
    if (akar == NULL || akar->kode == kode) return akar;
    if (kode < akar->kode) return cariPesanan(akar->kiri, kode);
    return cariPesanan(akar->kanan, kode);
}

// DELETE: ada tiga kasus (tanpa anak, satu anak, dua anak)
Pesanan *hapusPesanan(Pesanan *akar, int kode) {
    if (akar == NULL) return NULL;

    if (kode < akar->kode) {
        akar->kiri = hapusPesanan(akar->kiri, kode);
    } else if (kode > akar->kode) {
        akar->kanan = hapusPesanan(akar->kanan, kode);
    } else if (akar->kiri == NULL) {            // tanpa anak / hanya anak kanan
        Pesanan *pengganti = akar->kanan;
        delete akar;
        return pengganti;
    } else if (akar->kanan == NULL) {           // hanya anak kiri
        Pesanan *pengganti = akar->kiri;
        delete akar;
        return pengganti;
    } else {                                    // dua anak
        Pesanan *kecil = akar->kanan;           // cari kode terkecil di kanan
        while (kecil->kiri != NULL) kecil = kecil->kiri;
        akar->kode = kecil->kode;               // salin isinya ke node ini
        akar->pembeli = kecil->pembeli;
        akar->idKonser = kecil->idKonser;
        akar->kategori = kecil->kategori;
        akar->jumlah = kecil->jumlah;
        akar->total = kecil->total;
        akar->kanan = hapusPesanan(akar->kanan, kecil->kode);   // lalu hapus aslinya
    }
    return akar;
}

void tampilSatuPesanan(Pesanan *p) {
    cout << left << setw(6) << p->kode << setw(16) << p->pembeli << "konser ID " << setw(3) << p->idKonser
         << setw(10) << p->kategori << setw(3) << p->jumlah << "tiket  Rp " << p->total << "\n";
}

void inorder(Pesanan *p) {      // kiri - akar - kanan (hasilnya urut kode)
    if (p == NULL) return;
    inorder(p->kiri);
    tampilSatuPesanan(p);
    inorder(p->kanan);
}

void preorder(Pesanan *p) {     // akar - kiri - kanan
    if (p == NULL) return;
    tampilSatuPesanan(p);
    preorder(p->kiri);
    preorder(p->kanan);
}

void postorder(Pesanan *p) {    // kiri - kanan - akar
    if (p == NULL) return;
    postorder(p->kiri);
    postorder(p->kanan);
    tampilSatuPesanan(p);
}

// Mencari pesanan berdasarkan nama pembeli (harus mengunjungi semua node)
int cariNamaPembeli(Pesanan *p, string nama) {
    if (p == NULL) return 0;
    int ketemu = cariNamaPembeli(p->kiri, nama);
    if (p->pembeli.find(nama) != string::npos) {
        tampilSatuPesanan(p);
        ketemu++;
    }
    return ketemu + cariNamaPembeli(p->kanan, nama);
}
