#include "statistik.h"
#include "konser.h"
#include "pesanan.h"
#include <iostream>
using namespace std;

// Menelusuri seluruh BST untuk menghitung jumlah, total, terbesar, terkecil
void hitungPesanan(Pesanan *p, int &jumlah, int &tiket, long long &total,
                   Pesanan *&terbesar, Pesanan *&terkecil) {
    if (p == NULL) return;
    hitungPesanan(p->kiri, jumlah, tiket, total, terbesar, terkecil);
    jumlah++;
    tiket += p->jumlah;
    total += p->total;
    if (terbesar == NULL || p->total > terbesar->total) terbesar = p;
    if (terkecil == NULL || p->total < terkecil->total) terkecil = p;
    hitungPesanan(p->kanan, jumlah, tiket, total, terbesar, terkecil);
}

void tampilStatistik() {
    // Dari MLL: jumlah konser dan konser terlaris
    int jumlahKonser = 0;
    Konser *terlaris = daftarKonser;
    for (Konser *k = daftarKonser; k != NULL; k = k->next) {
        jumlahKonser++;
        if (tiketTerjual(k) > tiketTerjual(terlaris)) terlaris = k;
    }

    // Dari BST: statistik pesanan
    int jumlah = 0, tiket = 0;
    long long total = 0;
    Pesanan *terbesar = NULL, *terkecil = NULL;
    hitungPesanan(root, jumlah, tiket, total, terbesar, terkecil);

    cout << "Jumlah konser        : " << jumlahKonser << "\n";
    cout << "Jumlah pesanan       : " << jumlah << "\n";
    cout << "Total tiket terjual  : " << tiket << "\n";
    cout << "Total pendapatan     : Rp " << total << "\n";
    if (jumlah == 0) return;
    cout << "Rata-rata per pesanan: Rp " << total / jumlah << "\n";
    cout << "Pesanan terbesar     : kode " << terbesar->kode << " - " << terbesar->pembeli
         << " (Rp " << terbesar->total << ")\n";
    cout << "Pesanan terkecil     : kode " << terkecil->kode << " - " << terkecil->pembeli
         << " (Rp " << terkecil->total << ")\n";
    cout << "Konser terlaris      : " << terlaris->nama << " (" << tiketTerjual(terlaris) << " tiket)\n";
}
