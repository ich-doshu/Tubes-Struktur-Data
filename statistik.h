/*
 * ============================================================================
 *  File    : statistik.h
 *  Modul   : Pengolahan Statistik
 *  Struktur: ARRAY DINAMIS dan POINTER (data disalin dari BST dan MLL)
 * ----------------------------------------------------------------------------
 *  Berisi pengolahan statistik dasar: counting, sum, average, min, max,
 *  persentase, dan pengurutan (ranking).
 * ============================================================================
 */
#ifndef STATISTIK_H
#define STATISTIK_H

#include "antrian.h"
#include "konser.h"
#include "pesanan.h"
#include "riwayat.h"

/* Ringkasan umum: jumlah data (counting), total & rata-rata penjualan,
 * serta pesanan bernilai terbesar dan terkecil (min-max). */
void statistikUmum(const ListKonser &L, Pesanan *root, const Queue &Q, const Stack &S);

/* Rekap tiap konser: tiket terjual, sisa, okupansi (%), pendapatan,
 * serta konser terlaris dan tersepi. */
void rekapPerKonser(const ListKonser &L, Pesanan *root);

/* Peringkat pesanan berdasarkan total bayar (diurutkan dengan selection
 * sort pada array). 'banyak' = jumlah peringkat teratas yang ditampilkan. */
void peringkatPesanan(Pesanan *root, int banyak);

/* Statistik harga kategori tiket: termahal, termurah, dan rata-rata. */
void statistikHarga(const ListKonser &L);

#endif
