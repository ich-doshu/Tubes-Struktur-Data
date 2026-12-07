/*
 * ============================================================================
 *  File    : pesanan.h
 *  Modul   : Data Pesanan Tiket
 *  Struktur: BINARY SEARCH TREE (BST), kunci = kode pesanan
 * ----------------------------------------------------------------------------
 *  Konsep:
 *    Setiap pesanan tiket yang berhasil disimpan sebagai node BST.
 *    Aturan BST: kode di subpohon kiri < kode node < kode di subpohon kanan,
 *    sehingga pencarian berdasarkan kode pesanan rata-rata hanya O(log n).
 *
 *                 [5500]
 *                /      \
 *           [2800]      [8200]
 *           /    \           \
 *       [1900]  [4100]      [9100]
 * ============================================================================
 */
#ifndef PESANAN_H
#define PESANAN_H

#include <string>
using namespace std;

/* Isi (info) satu pesanan. Dipisahkan dari node agar mudah disalin ke
 * struktur lain (Stack riwayat dan array statistik). */
struct DataPesanan {
    int kode;               // kode pesanan (unik) -> KUNCI BST
    string namaPembeli;     // nama pembeli
    int idKonser;           // ID konser yang dibeli
    string namaKonser;      // nama konser (disalin agar mudah ditampilkan)
    string kategori;        // nama kategori tiket
    int jumlah;             // jumlah tiket
    long long hargaSatuan;  // harga per tiket saat transaksi
    long long total;        // jumlah x hargaSatuan
};

/* Node BST. */
struct Pesanan {
    DataPesanan info;
    Pesanan *left;      // subpohon kiri  (kode lebih kecil)
    Pesanan *right;     // subpohon kanan (kode lebih besar)
};

/* ============================ OPERASI DASAR ============================== */

/* CREATE: menyisipkan pesanan ke BST. 'berhasil' bernilai false jika kode
 * sudah ada (kode duplikat ditolak). Mengembalikan root yang baru. */
Pesanan *sisipPesanan(Pesanan *root, const DataPesanan &data, bool &berhasil);

/* SEARCH: mencari pesanan berdasarkan kode (memanfaatkan sifat BST). */
Pesanan *cariPesanan(Pesanan *root, int kode);

/* SEARCH: menampilkan semua pesanan yang nama pembelinya mengandung kata
 * kunci (harus menelusuri seluruh pohon). Mengembalikan jumlah yang cocok. */
int cariPesananByNama(Pesanan *root, const string &kataKunci);

/* DELETE: menghapus pesanan berdasarkan kode. 'berhasil' bernilai true jika
 * node ditemukan dan dihapus. Mengembalikan root yang baru. */
Pesanan *hapusPesanan(Pesanan *root, int kode, bool &berhasil);

/* Menghapus seluruh node (post-order), dipanggil saat program selesai. */
void hapusSemuaPesanan(Pesanan *&root);

/* ============================== TRAVERSAL ================================ */

void cetakKepalaTabelPesanan();                 // kepala tabel
void cetakBarisPesanan(const DataPesanan &d);   // satu baris tabel
void cetakTiket(const DataPesanan &d);          // tampilan e-tiket satu pesanan

void tampilInorder(Pesanan *root);      // kiri - akar - kanan (urut kode naik)
void tampilPreorder(Pesanan *root);     // akar - kiri - kanan
void tampilPostorder(Pesanan *root);    // kiri - kanan - akar
void tampilLevelOrder(Pesanan *root);   // per tingkat, dari akar ke bawah
void tampilStruktur(Pesanan *root, int kedalaman = 0);  // gambar pohon miring

/* ========================= FUNGSI PENGHITUNG ============================= */

int hitungPesanan(Pesanan *root);       // jumlah node
int tinggiPohon(Pesanan *root);         // tinggi pohon (pohon kosong = 0)
Pesanan *nodeMinimum(Pesanan *root);    // node dengan kode terkecil
Pesanan *nodeMaksimum(Pesanan *root);   // node dengan kode terbesar

/* Menjumlahkan tiket dan pendapatan dari pesanan milik satu konser. */
void rekapPesananKonser(Pesanan *root, int idKonser, int &jumlahPesanan,
                        int &jumlahTiket, long long &pendapatan);

/* Menyalin seluruh isi BST ke ARRAY DINAMIS (urut in-order).
 * Mengembalikan pointer ke array; jumlah elemen diisi ke 'n'.
 * Pemanggil wajib membebaskan memori dengan delete[]. */
DataPesanan *bstKeArray(Pesanan *root, int &n);

#endif
