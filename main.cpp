/*
 * ============================================================================
 *  SISTEM TICKETING KONSER
 *  Tugas Besar Algoritma dan Struktur Data
 * ----------------------------------------------------------------------------
 *  Struktur data yang dipakai:
 *    1. Multiple Linked List : konser (induk) dan kategori tiket (anak)
 *    2. Queue                : antrian pembeli
 *    3. Binary Search Tree   : pesanan tiket (kunci = kode pesanan)
 *    4. Stack                : riwayat pembelian (untuk undo)
 *
 *  Alur program:
 *    tambah konser -> pembeli masuk antrian -> antrian diproses
 *    -> pesanan disimpan di BST -> pembelian dicatat di stack
 *
 *  Kompilasi : g++ -o ticketing *.cpp
 * ============================================================================
 */
#include <iostream>

#include "antrian.h"
#include "konser.h"
#include "pesanan.h"
#include "riwayat.h"
#include "statistik.h"
#include "transaksi.h"
#include "util.h"
using namespace std;

// Meminta ID konser. Mengembalikan NULL jika tidak ditemukan.
Konser *pilihKonser() {
    tampilKonser();
    if (daftarKonser == NULL) return NULL;
    Konser *k = cariKonser(inputAngka("ID konser: ", 1, 9999));
    if (k == NULL) cout << "Konser tidak ditemukan.\n";
    return k;
}

void menuKonser() {
    while (true) {
        cout << "\n--- KONSER & KATEGORI (Multiple Linked List) ---\n"
             << "1. Tambah konser\n2. Tambah kategori tiket\n3. Tampilkan semua konser\n"
             << "4. Cari konser\n5. Ubah konser\n6. Hapus konser\n7. Hapus kategori tiket\n0. Kembali\n";
        int pilih = inputAngka("Pilih: ", 0, 7);
        if (pilih == 0) return;

        if (pilih == 1) {
            string nama = inputTeks("Nama konser : ");
            string artis = inputTeks("Artis       : ");
            string tanggal = inputTeks("Tanggal     : ");
            Konser *k = tambahKonser(nama, artis, tanggal);
            cout << "Konser ditambahkan dengan ID " << k->id << ".\n";
        } else if (pilih == 3) {
            tampilKonser();
        } else if (pilih == 4) {
            string kata = inputTeks("Nama konser atau artis: ");
            int ketemu = 0;
            for (Konser *k = daftarKonser; k != NULL; k = k->next) {
                if (k->nama.find(kata) != string::npos || k->artis.find(kata) != string::npos) {
                    tampilSatuKonser(k);
                    ketemu++;
                }
            }
            cout << ketemu << " konser ditemukan.\n";
        } else {
            // Pilihan 2, 5, 6, 7 perlu memilih konser dulu
            Konser *k = pilihKonser();
            if (k == NULL) continue;

            if (pilih == 2) {
                string nama = inputTeks("Nama kategori: ");
                if (cariKategori(k, nama) != NULL) {
                    cout << "Kategori itu sudah ada.\n";
                } else {
                    int harga = inputAngka("Harga        : ", 1, 100000000);
                    int kuota = inputAngka("Kuota        : ", 1, 1000000);
                    tambahKategori(k, nama, harga, kuota);
                    cout << "Kategori ditambahkan.\n";
                }
            } else if (pilih == 5) {
                k->nama = inputTeks("Nama baru   : ");
                k->artis = inputTeks("Artis baru  : ");
                k->tanggal = inputTeks("Tanggal baru: ");
                cout << "Data konser diubah.\n";
            } else if (pilih == 6) {
                if (tiketTerjual(k) > 0) {
                    cout << "Tidak bisa dihapus, sudah ada tiket terjual.\n";
                } else {
                    hapusKonser(k->id);
                    cout << "Konser dihapus.\n";
                }
            } else if (pilih == 7) {
                Kategori *kat = kategoriKe(k, inputAngka("Nomor kategori: ", 1, 100));
                if (kat == NULL) {
                    cout << "Kategori tidak ditemukan.\n";
                } else if (kat->terjual > 0) {
                    cout << "Tidak bisa dihapus, sudah ada tiket terjual.\n";
                } else {
                    // lepaskan kategori dari list anak
                    if (k->anak == kat) {
                        k->anak = kat->next;
                    } else {
                        Kategori *sebelum = k->anak;
                        while (sebelum->next != kat) sebelum = sebelum->next;
                        sebelum->next = kat->next;
                    }
                    delete kat;
                    cout << "Kategori dihapus.\n";
                }
            }
        }
    }
}

void menuAntrian() {
    while (true) {
        cout << "\n--- ANTRIAN PEMBELI (Queue) ---\n"
             << "1. Tambah pembeli ke antrian\n2. Lihat antrian\n3. Proses antrian terdepan\n"
             << "4. Proses semua antrian\n0. Kembali\n";
        int pilih = inputAngka("Pilih: ", 0, 4);
        if (pilih == 0) return;

        if (pilih == 1) {
            Konser *k = pilihKonser();
            if (k == NULL) continue;
            Kategori *kat = kategoriKe(k, inputAngka("Nomor kategori: ", 1, 100));
            if (kat == NULL) {
                cout << "Kategori tidak ditemukan.\n";
                continue;
            }
            string pembeli = inputTeks("Nama pembeli  : ");
            int jumlah = inputAngka("Jumlah tiket (maks 4): ", 1, 4);
            enqueue(pembeli, k->id, kat->nama, jumlah);
            cout << pembeli << " masuk antrian.\n";
        } else if (pilih == 2) {
            tampilAntrian();
        } else if (pilih == 3) {
            prosesAntrian();
        } else {
            if (depan == NULL) cout << "Antrian kosong.\n";
            while (depan != NULL) prosesAntrian();
        }
    }
}

void menuPesanan() {
    while (true) {
        cout << "\n--- PESANAN TIKET (Binary Search Tree) ---\n"
             << "1. Tampil in-order\n2. Tampil pre-order\n3. Tampil post-order\n"
             << "4. Cari berdasarkan kode\n5. Cari berdasarkan nama pembeli\n"
             << "6. Ubah nama pembeli\n7. Batalkan pesanan\n0. Kembali\n";
        int pilih = inputAngka("Pilih: ", 0, 7);
        if (pilih == 0) return;

        if (pilih <= 3) {
            if (root == NULL) cout << "Belum ada pesanan.\n";
            if (pilih == 1) inorder(root);
            if (pilih == 2) preorder(root);
            if (pilih == 3) postorder(root);
        } else if (pilih == 5) {
            int ketemu = cariNamaPembeli(root, inputTeks("Nama pembeli: "));
            cout << ketemu << " pesanan ditemukan.\n";
        } else {
            // Pilihan 4, 6, 7 memakai pencarian kode di BST
            int kode = inputAngka("Kode pesanan: ", 1000, 9999);
            Pesanan *p = cariPesanan(root, kode);
            if (p == NULL) {
                cout << "Pesanan tidak ditemukan.\n";
            } else if (pilih == 4) {
                tampilSatuPesanan(p);
            } else if (pilih == 6) {
                p->pembeli = inputTeks("Nama pembeli baru: ");
                cout << "Nama pembeli diubah.\n";
            } else {
                batalkanPesanan(kode);
                cout << "Pesanan dibatalkan, kuota tiket dikembalikan.\n";
            }
        }
    }
}

void menuRiwayat() {
    while (true) {
        cout << "\n--- RIWAYAT PEMBELIAN (Stack) ---\n"
             << "1. Lihat riwayat\n2. Undo pembelian terakhir\n0. Kembali\n";
        int pilih = inputAngka("Pilih: ", 0, 2);
        if (pilih == 0) return;
        if (pilih == 1) tampilRiwayat();
        else undo();
    }
}

void dataContoh() {
    Konser *k = tambahKonser("Senandung Nusantara", "Lentera Senja", "14-02-2027");
    tambahKategori(k, "VIP", 1500000, 50);
    tambahKategori(k, "Festival", 750000, 200);
    tambahKategori(k, "Tribun", 350000, 300);

    k = tambahKonser("Malam Akustik", "Rana dan Kawan", "20-03-2027");
    tambahKategori(k, "VIP", 900000, 30);
    tambahKategori(k, "Reguler", 400000, 120);

    k = tambahKonser("Rock Kemerdekaan", "Garuda Bising", "17-08-2027");
    tambahKategori(k, "Festival", 500000, 500);
    tambahKategori(k, "Tribun", 250000, 400);

    // enam pembeli langsung diproses menjadi pesanan
    enqueue("Andi", 1, "VIP", 2);
    enqueue("Siti", 1, "Festival", 4);
    enqueue("Budi", 2, "Reguler", 3);
    enqueue("Dewi", 3, "Festival", 1);
    enqueue("Rizky", 2, "VIP", 2);
    enqueue("Putri", 3, "Tribun", 4);
    while (depan != NULL) prosesAntrian();

    // tiga pembeli berikutnya masih menunggu
    enqueue("Fajar", 1, "Tribun", 2);
    enqueue("Maya", 3, "Festival", 3);
    enqueue("Yoga", 2, "Reguler", 1);
}

int main() {
    cout << "=== SISTEM TICKETING KONSER ===\n";
    if (inputAngka("Muat data contoh? (1 = ya, 0 = tidak): ", 0, 1) == 1) dataContoh();

    while (true) {
        cout << "\n=== MENU UTAMA ===\n"
             << "1. Konser & Kategori (Multiple Linked List)\n"
             << "2. Antrian Pembeli   (Queue)\n"
             << "3. Pesanan Tiket     (Binary Search Tree)\n"
             << "4. Riwayat & Undo    (Stack)\n"
             << "5. Statistik\n"
             << "0. Keluar\n";
        int pilih = inputAngka("Pilih: ", 0, 5);
        if (pilih == 1) menuKonser();
        else if (pilih == 2) menuAntrian();
        else if (pilih == 3) menuPesanan();
        else if (pilih == 4) menuRiwayat();
        else if (pilih == 5) tampilStatistik();
        else break;
    }

    cout << "Terima kasih.\n";
    return 0;
}
