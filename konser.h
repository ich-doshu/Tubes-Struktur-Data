/*
 * ============================================================================
 *  File    : konser.h
 *  Modul   : Data Konser dan Kategori Tiket
 *  Struktur: MULTIPLE LINKED LIST (MLL) relasi 1-N
 * ----------------------------------------------------------------------------
 *  Konsep:
 *    - List INDUK (parent) menyimpan data konser.
 *    - Setiap konser memiliki list ANAK (child) berisi kategori tiket
 *      (misalnya VIP, Festival, Tribun) lengkap dengan harga dan kuota.
 *
 *    ListKonser.first
 *         |
 *         v
 *    [Konser 1] --next--> [Konser 2] --next--> [Konser 3] --> NULL
 *         |                    |                    |
 *    firstKategori        firstKategori        firstKategori
 *         v                    v                    v
 *      [VIP]               [Festival]            [VIP]
 *         v                    v                    v
 *      [Festival]            NULL                [Tribun]
 *         v                                         v
 *       NULL                                      NULL
 * ============================================================================
 */
#ifndef KONSER_H
#define KONSER_H

#include <string>
using namespace std;

/* ------------------------- ELEMEN ANAK (child) --------------------------- */
struct Kategori {
    string nama;        // nama kategori tiket, unik di dalam satu konser
    long long harga;    // harga satu tiket (rupiah)
    int kuota;          // jumlah tiket yang disediakan
    int terjual;        // jumlah tiket yang sudah terjual
    Kategori *next;     // pointer ke kategori berikutnya pada konser yang sama
};

/* ------------------------- ELEMEN INDUK (parent) ------------------------- */
struct Konser {
    int id;                     // ID konser (unik, dibuat otomatis)
    string nama;                // nama acara konser
    string artis;               // artis / penampil utama
    string tanggal;             // tanggal pelaksanaan (DD-MM-YYYY)
    string lokasi;              // tempat pelaksanaan
    Kategori *firstKategori;    // pointer ke list anak (kategori tiket)
    Konser *next;               // pointer ke konser berikutnya
};

/* ------------------------------ LIST INDUK ------------------------------- */
struct ListKonser {
    Konser *first;      // elemen pertama list konser
    int idBerikutnya;   // penghitung untuk membuat ID konser otomatis
};

/* ====================== OPERASI LIST INDUK (KONSER) ====================== */

/* Menyiapkan list kosong. */
void buatListKonser(ListKonser &L);

/* CREATE: membuat node konser baru dan menyisipkannya di akhir list.
 * Mengembalikan pointer ke konser yang baru dibuat. */
Konser *tambahKonser(ListKonser &L, const string &nama, const string &artis,
                     const string &tanggal, const string &lokasi);

/* SEARCH: mencari konser berdasarkan ID. Mengembalikan NULL jika tidak ada. */
Konser *cariKonserById(const ListKonser &L, int id);

/* SEARCH: menampilkan semua konser yang nama/artis/lokasinya mengandung kata
 * kunci. Mengembalikan jumlah konser yang cocok. */
int cariKonserByKataKunci(const ListKonser &L, const string &kataKunci);

/* DELETE: menghapus konser beserta seluruh kategori tiketnya (list anak).
 * Mengembalikan false jika ID tidak ditemukan. */
bool hapusKonser(ListKonser &L, int id);

/* READ: menampilkan seluruh konser dalam bentuk tabel ringkas. */
void tampilSemuaKonser(const ListKonser &L);

/* READ: menampilkan satu konser lengkap dengan daftar kategori tiketnya. */
void tampilDetailKonser(const Konser *konser);

/* Menghapus seluruh isi list (dipanggil saat program selesai). */
void hapusSemuaKonser(ListKonser &L);

/* ===================== OPERASI LIST ANAK (KATEGORI) ====================== */

/* SEARCH: mencari kategori pada sebuah konser berdasarkan nama
 * (tidak membedakan huruf besar/kecil). */
Kategori *cariKategori(const Konser *konser, const string &nama);

/* CREATE: menambah kategori tiket di akhir list anak milik konser.
 * Mengembalikan NULL jika nama kategori sudah ada pada konser tersebut. */
Kategori *tambahKategori(Konser *konser, const string &nama, long long harga, int kuota);

/* DELETE: menghapus satu kategori dari konser.
 * Mengembalikan false jika kategori tidak ditemukan. */
bool hapusKategori(Konser *konser, const string &nama);

/* ========================= FUNGSI PENGHITUNG ============================= */

int hitungKonser(const ListKonser &L);           // jumlah seluruh konser
int hitungKategori(const Konser *konser);        // jumlah kategori pada 1 konser
int totalKuotaKonser(const Konser *konser);      // total kuota semua kategori
int totalTerjualKonser(const Konser *konser);    // total tiket terjual 1 konser

#endif
