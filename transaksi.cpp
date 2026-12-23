#include "transaksi.h"
#include "antrian.h"
#include "konser.h"
#include "pesanan.h"
#include "riwayat.h"
#include <iostream>
using namespace std;

// Memproses antrian terdepan: Queue -> cek kuota di MLL -> simpan ke BST -> Stack
void prosesAntrian() {
    if (depan == NULL) {
        cout << "Antrian kosong.\n";
        return;
    }
    Kategori *kat = cariKategori(cariKonser(depan->idKonser), depan->kategori);

    if (kat == NULL) {
        cout << depan->pembeli << " DITOLAK: konser atau kategori sudah tidak ada.\n";
    } else if (kat->kuota - kat->terjual < depan->jumlah) {
        cout << depan->pembeli << " DITOLAK: sisa tiket tidak cukup.\n";
    } else {
        Pesanan *baru = new Pesanan;
        baru->kode = kodeBaru();
        baru->pembeli = depan->pembeli;
        baru->idKonser = depan->idKonser;
        baru->kategori = depan->kategori;
        baru->jumlah = depan->jumlah;
        baru->total = (long long)kat->harga * depan->jumlah;
        baru->kiri = NULL;
        baru->kanan = NULL;

        root = sisipPesanan(root, baru);
        kat->terjual += depan->jumlah;
        push(baru->kode, baru->pembeli);

        cout << depan->pembeli << " BERHASIL. Kode pesanan " << baru->kode
             << ", total Rp " << baru->total << "\n";
    }
    dequeue();
}

// Membatalkan pesanan: kuota dikembalikan, pesanan dihapus dari BST
bool batalkanPesanan(int kode) {
    Pesanan *p = cariPesanan(root, kode);
    if (p == NULL) return false;

    Kategori *kat = cariKategori(cariKonser(p->idKonser), p->kategori);
    if (kat != NULL) kat->terjual -= p->jumlah;
    root = hapusPesanan(root, kode);
    return true;
}

// Undo: membatalkan pembelian yang paling akhir (paling atas di stack)
void undo() {
    if (top == NULL) {
        cout << "Tidak ada pembelian yang bisa di-undo.\n";
        return;
    }
    if (batalkanPesanan(top->kode)) {
        cout << "Pembelian kode " << top->kode << " (" << top->pembeli << ") dibatalkan.\n";
    } else {
        cout << "Pesanan kode " << top->kode << " sudah dibatalkan sebelumnya.\n";
    }
    pop();
}
