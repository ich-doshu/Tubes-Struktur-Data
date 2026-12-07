/*
 * ============================================================================
 *  File    : riwayat.h
 *  Modul   : Riwayat Transaksi dan Undo
 *  Struktur: STACK (LIFO - Last In First Out) berbasis linked list
 * ----------------------------------------------------------------------------
 *  Konsep:
 *    Setiap transaksi (pembelian atau pembatalan) dicatat dengan PUSH ke
 *    puncak stack. Fitur UNDO melakukan POP: transaksi yang PALING AKHIR
 *    dicatat adalah yang pertama dibatalkan.
 *
 *        PUSH / POP
 *            |
 *         [top] -> transaksi terbaru
 *         [   ]
 *         [   ] -> transaksi terlama
 * ============================================================================
 */
#ifndef RIWAYAT_H
#define RIWAYAT_H

#include "pesanan.h"

/* Jenis transaksi yang dicatat. */
enum JenisAksi {
    AKSI_BELI,      // pembelian tiket berhasil (pesanan masuk ke BST)
    AKSI_BATAL      // pembatalan pesanan (pesanan dihapus dari BST)
};

/* Isi satu catatan riwayat: jenis aksi + salinan data pesanan terkait. */
struct DataAksi {
    JenisAksi jenis;
    DataPesanan pesanan;
};

/* Node stack. */
struct NodeAksi {
    DataAksi info;
    NodeAksi *next;     // menunjuk elemen di bawahnya
};

struct Stack {
    NodeAksi *top;      // puncak stack (transaksi terbaru)
    int jumlah;         // banyak elemen
};

void buatStack(Stack &S);                               // menyiapkan stack kosong
bool stackKosong(const Stack &S);                       // true jika kosong
void push(Stack &S, JenisAksi jenis, const DataPesanan &pesanan);   // PUSH
bool pop(Stack &S, DataAksi &hasil);                    // POP (false jika kosong)
bool lihatPuncak(const Stack &S, DataAksi &hasil);      // PEEK
void tampilStack(const Stack &S);                       // dari puncak ke dasar
void hapusSemuaRiwayat(Stack &S);                       // mengosongkan stack

/* Mengubah jenis aksi menjadi teks untuk ditampilkan. */
string teksJenisAksi(JenisAksi jenis);

#endif
