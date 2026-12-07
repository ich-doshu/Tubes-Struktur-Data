/*
 * ============================================================================
 *  File    : util.h
 *  Modul   : Utilitas (fungsi bantu umum)
 *  Proyek  : Sistem Ticketing Konser - Tugas Besar Algoritma dan Struktur Data
 * ----------------------------------------------------------------------------
 *  Berisi deklarasi fungsi-fungsi bantu yang dipakai oleh semua modul:
 *  pembacaan input yang aman (tervalidasi), pemformatan teks, dan tampilan.
 * ============================================================================
 */
#ifndef UTIL_H
#define UTIL_H

#include <string>
using namespace std;

/* Menghapus spasi/tab/enter di awal dan akhir teks. */
string trim(const string &teks);

/* Mengubah seluruh huruf menjadi huruf kecil (untuk pencarian tanpa
 * membedakan huruf besar/kecil). */
string keHurufKecil(const string &teks);

/* Mengembalikan true jika 'kataKunci' terkandung di dalam 'teks'
 * (tidak membedakan huruf besar/kecil). */
bool mengandung(const string &teks, const string &kataKunci);

/* Membaca satu baris teks yang TIDAK boleh kosong. Akan terus meminta ulang
 * sampai pengguna mengisi sesuatu. */
string bacaTeks(const string &prompt);

/* Membaca satu baris teks yang BOLEH kosong (dipakai pada menu ubah data:
 * kosong berarti "tidak diubah"). */
string bacaTeksOpsional(const string &prompt);

/* Membaca bilangan bulat pada rentang [minimum, maksimum]. Input yang bukan
 * angka atau di luar rentang akan ditolak dan diminta ulang. */
int bacaInt(const string &prompt, int minimum, int maksimum);

/* Sama seperti bacaInt tetapi untuk bilangan besar (harga dalam rupiah). */
long long bacaLong(const string &prompt, long long minimum, long long maksimum);

/* Mengubah angka menjadi format rupiah, contoh: 1500000 -> "Rp 1.500.000". */
string formatRupiah(long long nilai);

/* Mencetak garis pemisah sepanjang 'panjang' karakter. */
void garis(int panjang = 78, char karakter = '-');

/* Mencetak judul menu/bagian dengan bingkai garis. */
void judul(const string &teks);

/* Menahan layar sampai pengguna menekan Enter. */
void jeda();

#endif
