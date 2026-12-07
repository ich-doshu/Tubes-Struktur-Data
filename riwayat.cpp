/*
 * ============================================================================
 *  File    : riwayat.cpp
 *  Modul   : Riwayat Transaksi dan Undo
 *  Struktur: STACK berbasis linked list (implementasi)
 * ============================================================================
 */
#include "riwayat.h"
#include "util.h"

#include <iomanip>
#include <iostream>
using namespace std;

void buatStack(Stack &S) {
    S.top = nullptr;
    S.jumlah = 0;
}

bool stackKosong(const Stack &S) {
    return S.top == nullptr;
}

/* push: node baru diletakkan di ATAS, lalu menjadi top yang baru. */
void push(Stack &S, JenisAksi jenis, const DataPesanan &pesanan) {
    NodeAksi *baru = new NodeAksi;
    baru->info.jenis = jenis;
    baru->info.pesanan = pesanan;
    baru->next = S.top;     // node baru menunjuk top lama
    S.top = baru;
    S.jumlah++;
}

/* pop: mengambil dan menghapus elemen di puncak. */
bool pop(Stack &S, DataAksi &hasil) {
    if (stackKosong(S)) return false;
    NodeAksi *hapus = S.top;
    hasil = hapus->info;
    S.top = hapus->next;    // top turun satu tingkat
    delete hapus;
    S.jumlah--;
    return true;
}

bool lihatPuncak(const Stack &S, DataAksi &hasil) {
    if (stackKosong(S)) return false;
    hasil = S.top->info;
    return true;
}

string teksJenisAksi(JenisAksi jenis) {
    return jenis == AKSI_BELI ? "PEMBELIAN" : "PEMBATALAN";
}

void tampilStack(const Stack &S) {
    if (stackKosong(S)) {
        cout << "  (Riwayat transaksi kosong)\n";
        return;
    }
    garis();
    cout << left << setw(5) << "No" << setw(13) << "Jenis" << setw(7) << "Kode"
         << setw(18) << "Pembeli" << setw(20) << "Konser" << setw(5) << "Jml" << "Total\n";
    garis();
    int no = 1;
    for (NodeAksi *p = S.top; p != nullptr; p = p->next) {
        const DataPesanan &d = p->info.pesanan;
        cout << left << setw(5) << no++ << setw(13) << teksJenisAksi(p->info.jenis)
             << setw(7) << d.kode << setw(18) << d.namaPembeli.substr(0, 16)
             << setw(20) << d.namaKonser.substr(0, 18) << setw(5) << d.jumlah
             << formatRupiah(d.total) << "\n";
    }
    garis();
    cout << "Jumlah catatan: " << S.jumlah << " (No 1 = transaksi terbaru / puncak stack)\n";
}

void hapusSemuaRiwayat(Stack &S) {
    DataAksi buang;
    while (pop(S, buang)) {
        // terus pop sampai kosong
    }
}
