/*
 * ============================================================================
 *  SISTEM TICKETING KONSER
 *  Tugas Besar Algoritma dan Struktur Data
 * ----------------------------------------------------------------------------
 *  File    : main.cpp
 *  Isi     : program utama, menu, dan logika transaksi yang menghubungkan
 *            keempat struktur data.
 *
 *  Struktur data yang diterapkan:
 *    1. Multiple Linked List -> konser (induk) dan kategori tiket (anak)
 *    2. Queue                -> antrian pembelian tiket
 *    3. Binary Search Tree   -> pesanan tiket (kunci: kode pesanan)
 *    4. Stack                -> riwayat transaksi dan fitur undo
 *    +  Array dan Pointer    -> statistik, peringkat, dan level order BST
 *
 *  Alur utama:
 *    Admin menambah konser + kategori  ->  pembeli masuk antrian (enqueue)
 *    ->  antrian diproses (dequeue)    ->  pesanan disimpan ke BST
 *    ->  transaksi dicatat di stack (bisa di-undo)  ->  statistik
 *
 *  Kompilasi:
 *    g++ -std=c++11 -Wall -o ticketing main.cpp util.cpp konser.cpp
 *        pesanan.cpp antrian.cpp riwayat.cpp statistik.cpp
 * ============================================================================
 */
#include <iostream>

#include "antrian.h"
#include "konser.h"
#include "pesanan.h"
#include "riwayat.h"
#include "statistik.h"
#include "util.h"
using namespace std;

/* Batas jumlah tiket dalam satu kali pembelian (aturan bisnis). */
const int MAKS_TIKET_PER_PESANAN = 4;

/* Seluruh data sistem dikumpulkan dalam satu struct agar mudah dikirim
 * antar fungsi (by reference). */
struct Sistem {
    ListKonser konser;      // Multiple Linked List
    Pesanan *pesanan;       // root Binary Search Tree
    Queue antrian;          // Queue
    Stack riwayat;          // Stack
    int nomorPesanan;       // penghitung untuk membuat kode pesanan
};

/* ========================================================================== */
/*                           LOGIKA TRANSAKSI                                 */
/* ========================================================================== */

/* ---------------------------------------------------------------------------
 * buatKodePesanan
 * Kode dibuat dengan rumus 1000 + (n x 5563) mod 9000, bukan nomor urut.
 * Alasannya: kunci yang berurutan (1, 2, 3, ...) membuat BST miring seperti
 * linked list sehingga pencarian menjadi O(n). Dengan rumus ini kode tersebar
 * pada 1000-9999 (6563, 3126, 8689, 5252, ...) sehingga pohon lebih seimbang.
 * Karena 5563 dan 9000 tidak punya faktor persekutuan, 9000 kode pertama
 * dijamin tidak kembar.
 * ------------------------------------------------------------------------- */
int buatKodePesanan(Sistem &S) {
    int kode;
    do {
        S.nomorPesanan++;
        kode = 1000 + (int)(((long long)S.nomorPesanan * 5563) % 9000);
    } while (cariPesanan(S.pesanan, kode) != nullptr);   // jaga-jaga jika kembar
    return kode;
}

/* ---------------------------------------------------------------------------
 * prosesAntrianTerdepan
 * Menghubungkan Queue -> MLL -> BST -> Stack:
 *  1. DEQUEUE permintaan terdepan.
 *  2. Validasi ke MLL: konser ada? kategori ada? sisa kuota cukup?
 *  3. Jika valid: kurangi kuota, SISIP pesanan ke BST, PUSH ke stack riwayat.
 *  4. Jika tidak valid: permintaan ditolak (tetap keluar dari antrian).
 * Mengembalikan false hanya jika antrian kosong.
 * ------------------------------------------------------------------------- */
bool prosesAntrianTerdepan(Sistem &S) {
    DataPermintaan minta;
    if (!dequeue(S.antrian, minta)) return false;

    cout << "\n> Memproses antrian no. " << minta.noAntrian << " - " << minta.namaPembeli
         << " (" << minta.jumlah << " tiket " << minta.kategori << ", konser ID "
         << minta.idKonser << ")\n";

    Konser *konser = cariKonserById(S.konser, minta.idKonser);
    if (konser == nullptr) {
        cout << "  ! DITOLAK: konser sudah tidak tersedia.\n";
        return true;
    }
    Kategori *kategori = cariKategori(konser, minta.kategori);
    if (kategori == nullptr) {
        cout << "  ! DITOLAK: kategori tiket sudah tidak tersedia.\n";
        return true;
    }
    int sisa = kategori->kuota - kategori->terjual;
    if (sisa < minta.jumlah) {
        cout << "  ! DITOLAK: sisa tiket tidak cukup (tersisa " << sisa << ").\n";
        return true;
    }

    // Susun data pesanan
    DataPesanan data;
    data.kode = buatKodePesanan(S);
    data.namaPembeli = minta.namaPembeli;
    data.idKonser = konser->id;
    data.namaKonser = konser->nama;
    data.kategori = kategori->nama;
    data.jumlah = minta.jumlah;
    data.hargaSatuan = kategori->harga;
    data.total = kategori->harga * minta.jumlah;

    bool berhasil = false;
    S.pesanan = sisipPesanan(S.pesanan, data, berhasil);    // simpan ke BST
    if (!berhasil) {
        cout << "  ! GAGAL: kode pesanan bentrok.\n";
        return true;
    }
    kategori->terjual += minta.jumlah;                       // perbarui kuota (MLL)
    push(S.riwayat, AKSI_BELI, data);                        // catat ke stack

    cout << "  BERHASIL. Tiket diterbitkan:\n";
    cetakTiket(data);
    return true;
}

/* ---------------------------------------------------------------------------
 * batalkanPesanan
 * Menghapus pesanan dari BST, mengembalikan kuota ke kategori pada MLL, dan
 * mencatat pembatalan ke stack (agar pembatalan pun bisa di-undo).
 * ------------------------------------------------------------------------- */
bool batalkanPesanan(Sistem &S, int kode) {
    Pesanan *node = cariPesanan(S.pesanan, kode);
    if (node == nullptr) return false;

    DataPesanan salinan = node->info;   // disalin dulu sebelum node dihapus

    Kategori *kategori = cariKategori(cariKonserById(S.konser, salinan.idKonser), salinan.kategori);
    if (kategori != nullptr) {
        kategori->terjual -= salinan.jumlah;
        if (kategori->terjual < 0) kategori->terjual = 0;
    }

    bool terhapus = false;
    S.pesanan = hapusPesanan(S.pesanan, kode, terhapus);
    push(S.riwayat, AKSI_BATAL, salinan);
    return terhapus;
}

/* ---------------------------------------------------------------------------
 * undoTransaksi
 * POP transaksi terakhir dari stack lalu melakukan kebalikannya:
 *  - Undo PEMBELIAN  : pesanan dihapus dari BST, kuota dikembalikan.
 *  - Undo PEMBATALAN : pesanan dimasukkan kembali ke BST, kuota dikurangi.
 * ------------------------------------------------------------------------- */
void undoTransaksi(Sistem &S) {
    DataAksi aksi;
    if (!pop(S.riwayat, aksi)) {
        cout << "  ! Tidak ada transaksi yang bisa di-undo.\n";
        return;
    }
    const DataPesanan &d = aksi.pesanan;
    cout << "Undo " << teksJenisAksi(aksi.jenis) << " kode " << d.kode << " (" << d.namaPembeli << ")\n";

    Kategori *kategori = cariKategori(cariKonserById(S.konser, d.idKonser), d.kategori);

    if (aksi.jenis == AKSI_BELI) {
        Pesanan *node = cariPesanan(S.pesanan, d.kode);
        if (node == nullptr) {
            cout << "  ! Pesanan sudah tidak ada, tidak ada yang diubah.\n";
            return;
        }
        // Pakai jumlah TERKINI pada BST (bisa saja sudah diubah lewat menu ubah)
        if (kategori != nullptr) {
            kategori->terjual -= node->info.jumlah;
            if (kategori->terjual < 0) kategori->terjual = 0;
        }
        bool terhapus = false;
        S.pesanan = hapusPesanan(S.pesanan, d.kode, terhapus);
        cout << "  Pembelian dibatalkan, kuota tiket dikembalikan.\n";
    } else {
        if (kategori == nullptr) {
            cout << "  ! Gagal: konser/kategori pesanan ini sudah dihapus.\n";
            return;
        }
        if (kategori->kuota - kategori->terjual < d.jumlah) {
            cout << "  ! Gagal: sisa kuota tidak cukup untuk mengembalikan pesanan.\n";
            return;
        }
        bool berhasil = false;
        S.pesanan = sisipPesanan(S.pesanan, d, berhasil);
        if (!berhasil) {
            cout << "  ! Gagal: kode pesanan sudah dipakai.\n";
            return;
        }
        kategori->terjual += d.jumlah;
        cout << "  Pesanan dikembalikan (aktif lagi).\n";
    }
}

/* ---------------------------------------------------------------------------
 * muatDataContoh
 * Mengisi data awal agar semua fitur bisa langsung didemokan: 3 konser,
 * 7 kategori, 6 pesanan yang sudah diproses, dan 3 pembeli yang masih antri.
 * ------------------------------------------------------------------------- */
void muatDataContoh(Sistem &S) {
    Konser *k1 = tambahKonser(S.konser, "Senandung Nusantara Fest", "Lentera Senja",
                              "14-02-2027", "Stadion Satria Purwokerto");
    tambahKategori(k1, "VIP", 1500000, 50);
    tambahKategori(k1, "Festival", 750000, 200);
    tambahKategori(k1, "Tribun", 350000, 300);

    Konser *k2 = tambahKonser(S.konser, "Malam Akustik Kota Lama", "Rana dan Kawan",
                              "20-03-2027", "Gedung Kesenian Semarang");
    tambahKategori(k2, "VIP", 900000, 30);
    tambahKategori(k2, "Reguler", 400000, 120);

    Konser *k3 = tambahKonser(S.konser, "Rock Kemerdekaan", "Garuda Bising",
                              "17-08-2027", "Lapangan Banteng Jakarta");
    tambahKategori(k3, "Festival", 500000, 500);
    tambahKategori(k3, "Tribun", 250000, 400);

    // Enam pembeli pertama langsung diproses menjadi pesanan
    enqueue(S.antrian, "Andi Pratama", 1, "VIP", 2);
    enqueue(S.antrian, "Siti Rahma", 1, "Festival", 4);
    enqueue(S.antrian, "Budi Santoso", 2, "Reguler", 3);
    enqueue(S.antrian, "Dewi Lestari", 3, "Festival", 1);
    enqueue(S.antrian, "Rizky Maulana", 2, "VIP", 2);
    enqueue(S.antrian, "Putri Ayu", 3, "Tribun", 4);
    while (prosesAntrianTerdepan(S)) {
        // proses sampai antrian habis
    }

    // Tiga pembeli berikutnya dibiarkan menunggu di antrian
    enqueue(S.antrian, "Fajar Nugroho", 1, "Tribun", 2);
    enqueue(S.antrian, "Maya Sari", 3, "Festival", 3);
    enqueue(S.antrian, "Yoga Saputra", 2, "Reguler", 1);

    cout << "\nData contoh berhasil dimuat.\n";
}

/* ========================================================================== */
/*                     MENU 1 - KONSER & KATEGORI (MLL)                       */
/* ========================================================================== */

/* Meminta ID konser lalu mengembalikan pointernya (NULL jika tidak ada). */
Konser *pilihKonser(Sistem &S) {
    if (S.konser.first == nullptr) {
        cout << "  ! Belum ada data konser.\n";
        return nullptr;
    }
    tampilSemuaKonser(S.konser);
    int id = bacaInt("Masukkan ID konser: ", 1, 999999);
    Konser *konser = cariKonserById(S.konser, id);
    if (konser == nullptr) cout << "  ! Konser dengan ID " << id << " tidak ditemukan.\n";
    return konser;
}

void aksiTambahKonser(Sistem &S) {
    judul("TAMBAH KONSER");
    string nama = bacaTeks("Nama konser      : ");
    string artis = bacaTeks("Artis            : ");
    string tanggal = bacaTeks("Tanggal (DD-MM-YYYY): ");
    string lokasi = bacaTeks("Lokasi           : ");
    Konser *baru = tambahKonser(S.konser, nama, artis, tanggal, lokasi);
    cout << "Konser berhasil ditambahkan dengan ID " << baru->id << ".\n";

    // Langsung menawarkan pengisian kategori (list anak)
    int banyak = bacaInt("Jumlah kategori tiket yang ingin ditambahkan (0-10): ", 0, 10);
    for (int i = 1; i <= banyak; i++) {
        cout << "- Kategori ke-" << i << "\n";
        string namaKat = bacaTeks("  Nama kategori : ");
        long long harga = bacaLong("  Harga (Rp)    : ", 1, 100000000);
        int kuota = bacaInt("  Kuota         : ", 1, 1000000);
        if (tambahKategori(baru, namaKat, harga, kuota) == nullptr) {
            cout << "  ! Nama kategori sudah ada, dilewati.\n";
        }
    }
    tampilDetailKonser(baru);
}

void aksiCariKonser(Sistem &S) {
    judul("CARI KONSER");
    cout << "1. Berdasarkan ID\n2. Berdasarkan kata kunci (nama/artis/lokasi)\n";
    int pilih = bacaInt("Pilih: ", 1, 2);
    if (pilih == 1) {
        int id = bacaInt("ID konser: ", 1, 999999);
        Konser *konser = cariKonserById(S.konser, id);
        if (konser == nullptr) cout << "  ! Konser tidak ditemukan.\n";
        else tampilDetailKonser(konser);
    } else {
        string kunci = bacaTeks("Kata kunci: ");
        int jumlah = cariKonserByKataKunci(S.konser, kunci);
        if (jumlah == 0) cout << "  ! Tidak ada konser yang cocok.\n";
        else cout << "Ditemukan " << jumlah << " konser.\n";
    }
}

void aksiUbahKonser(Sistem &S) {
    judul("UBAH DATA KONSER");
    Konser *konser = pilihKonser(S);
    if (konser == nullptr) return;
    cout << "(Kosongkan lalu tekan Enter jika tidak ingin mengubah)\n";
    string teks;
    teks = bacaTeksOpsional("Nama baru    [" + konser->nama + "]: ");
    if (!teks.empty()) konser->nama = teks;
    teks = bacaTeksOpsional("Artis baru   [" + konser->artis + "]: ");
    if (!teks.empty()) konser->artis = teks;
    teks = bacaTeksOpsional("Tanggal baru [" + konser->tanggal + "]: ");
    if (!teks.empty()) konser->tanggal = teks;
    teks = bacaTeksOpsional("Lokasi baru  [" + konser->lokasi + "]: ");
    if (!teks.empty()) konser->lokasi = teks;
    cout << "Data konser diperbarui.\n";
    tampilDetailKonser(konser);
}

void aksiHapusKonser(Sistem &S) {
    judul("HAPUS KONSER");
    Konser *konser = pilihKonser(S);
    if (konser == nullptr) return;
    // Konser yang tiketnya sudah terjual tidak boleh dihapus agar data
    // pesanan pada BST tidak kehilangan induknya.
    if (totalTerjualKonser(konser) > 0) {
        cout << "  ! Konser tidak bisa dihapus karena sudah ada " << totalTerjualKonser(konser)
             << " tiket terjual. Batalkan pesanannya terlebih dahulu.\n";
        return;
    }
    string nama = konser->nama;
    if (bacaInt("Yakin hapus \"" + nama + "\" beserta kategorinya? (1=Ya, 0=Tidak): ", 0, 1) == 1) {
        hapusKonser(S.konser, konser->id);
        cout << "Konser \"" << nama << "\" dihapus.\n";
    } else {
        cout << "Penghapusan dibatalkan.\n";
    }
}

void aksiTambahKategori(Sistem &S) {
    judul("TAMBAH KATEGORI TIKET");
    Konser *konser = pilihKonser(S);
    if (konser == nullptr) return;
    string nama = bacaTeks("Nama kategori : ");
    long long harga = bacaLong("Harga (Rp)    : ", 1, 100000000);
    int kuota = bacaInt("Kuota         : ", 1, 1000000);
    if (tambahKategori(konser, nama, harga, kuota) == nullptr) {
        cout << "  ! Kategori \"" << nama << "\" sudah ada pada konser ini.\n";
    } else {
        cout << "Kategori ditambahkan.\n";
        tampilDetailKonser(konser);
    }
}

void aksiUbahKategori(Sistem &S) {
    judul("UBAH KATEGORI TIKET");
    Konser *konser = pilihKonser(S);
    if (konser == nullptr) return;
    tampilDetailKonser(konser);
    string nama = bacaTeks("Nama kategori yang diubah: ");
    Kategori *kategori = cariKategori(konser, nama);
    if (kategori == nullptr) {
        cout << "  ! Kategori tidak ditemukan.\n";
        return;
    }
    long long harga = bacaLong("Harga baru (0 = tidak diubah): ", 0, 100000000);
    if (harga > 0) kategori->harga = harga;

    int kuota = bacaInt("Kuota baru (0 = tidak diubah): ", 0, 1000000);
    if (kuota > 0) {
        // Kuota tidak boleh lebih kecil dari tiket yang sudah terjual
        if (kuota < kategori->terjual) {
            cout << "  ! Kuota tidak boleh kurang dari tiket terjual (" << kategori->terjual
                 << "). Kuota tidak diubah.\n";
        } else {
            kategori->kuota = kuota;
        }
    }
    cout << "Kategori diperbarui (harga baru hanya berlaku untuk pembelian berikutnya).\n";
    tampilDetailKonser(konser);
}

void aksiHapusKategori(Sistem &S) {
    judul("HAPUS KATEGORI TIKET");
    Konser *konser = pilihKonser(S);
    if (konser == nullptr) return;
    tampilDetailKonser(konser);
    string nama = bacaTeks("Nama kategori yang dihapus: ");
    Kategori *kategori = cariKategori(konser, nama);
    if (kategori == nullptr) {
        cout << "  ! Kategori tidak ditemukan.\n";
        return;
    }
    if (kategori->terjual > 0) {
        cout << "  ! Kategori tidak bisa dihapus karena sudah ada tiket terjual.\n";
        return;
    }
    hapusKategori(konser, nama);
    cout << "Kategori dihapus.\n";
    tampilDetailKonser(konser);
}

void menuKonser(Sistem &S) {
    while (true) {
        judul("KELOLA KONSER & KATEGORI TIKET  [Multiple Linked List]");
        cout << "1. Tambah konser\n"
             << "2. Tampilkan semua konser\n"
             << "3. Lihat detail konser + kategori tiket\n"
             << "4. Cari konser\n"
             << "5. Ubah data konser\n"
             << "6. Hapus konser\n"
             << "7. Tambah kategori tiket\n"
             << "8. Ubah kategori tiket\n"
             << "9. Hapus kategori tiket\n"
             << "0. Kembali\n";
        int pilih = bacaInt("Pilih menu: ", 0, 9);
        if (pilih == 0) return;
        switch (pilih) {
            case 1: aksiTambahKonser(S); break;
            case 2: judul("DAFTAR KONSER"); tampilSemuaKonser(S.konser); break;
            case 3: {
                judul("DETAIL KONSER");
                Konser *konser = pilihKonser(S);
                if (konser != nullptr) tampilDetailKonser(konser);
                break;
            }
            case 4: aksiCariKonser(S); break;
            case 5: aksiUbahKonser(S); break;
            case 6: aksiHapusKonser(S); break;
            case 7: aksiTambahKategori(S); break;
            case 8: aksiUbahKategori(S); break;
            case 9: aksiHapusKategori(S); break;
        }
        jeda();
    }
}

/* ========================================================================== */
/*                     MENU 2 - ANTRIAN PEMBELIAN (QUEUE)                     */
/* ========================================================================== */

void aksiMasukAntrian(Sistem &S) {
    judul("MASUK ANTRIAN PEMBELIAN");
    Konser *konser = pilihKonser(S);
    if (konser == nullptr) return;
    if (konser->firstKategori == nullptr) {
        cout << "  ! Konser ini belum memiliki kategori tiket.\n";
        return;
    }
    tampilDetailKonser(konser);
    string nama = bacaTeks("Nama pembeli   : ");
    string namaKat = bacaTeks("Kategori tiket : ");
    Kategori *kategori = cariKategori(konser, namaKat);
    if (kategori == nullptr) {
        cout << "  ! Kategori tidak ditemukan.\n";
        return;
    }
    int jumlah = bacaInt("Jumlah tiket (maks " + to_string(MAKS_TIKET_PER_PESANAN) + "): ",
                         1, MAKS_TIKET_PER_PESANAN);
    int nomor = enqueue(S.antrian, nama, konser->id, kategori->nama, jumlah);
    cout << nama << " masuk antrian dengan nomor " << nomor << ". Posisi saat ini: "
         << S.antrian.jumlah << ".\n";
    cout << "(Ketersediaan tiket dicek ketika antrian diproses)\n";
}

void menuAntrian(Sistem &S) {
    while (true) {
        judul("ANTRIAN PEMBELIAN TIKET  [Queue - FIFO]");
        cout << "Jumlah antrian saat ini: " << S.antrian.jumlah << "\n";
        cout << "1. Tambah pembeli ke antrian (enqueue)\n"
             << "2. Lihat seluruh antrian\n"
             << "3. Lihat antrian terdepan (peek)\n"
             << "4. Proses antrian terdepan (dequeue)\n"
             << "5. Proses semua antrian\n"
             << "0. Kembali\n";
        int pilih = bacaInt("Pilih menu: ", 0, 5);
        if (pilih == 0) return;
        switch (pilih) {
            case 1: aksiMasukAntrian(S); break;
            case 2: judul("DAFTAR ANTRIAN"); tampilQueue(S.antrian); break;
            case 3: {
                DataPermintaan depan;
                if (lihatDepan(S.antrian, depan)) {
                    cout << "Antrian terdepan: no. " << depan.noAntrian << " - " << depan.namaPembeli
                         << ", " << depan.jumlah << " tiket " << depan.kategori << " (konser ID "
                         << depan.idKonser << ")\n";
                } else {
                    cout << "  (Antrian kosong)\n";
                }
                break;
            }
            case 4:
                if (!prosesAntrianTerdepan(S)) cout << "  (Antrian kosong)\n";
                break;
            case 5: {
                int diproses = 0;
                while (prosesAntrianTerdepan(S)) diproses++;
                cout << "\n" << diproses << " antrian selesai diproses.\n";
                break;
            }
        }
        jeda();
    }
}

/* ========================================================================== */
/*                      MENU 3 - DATA PESANAN (BST)                           */
/* ========================================================================== */

/* Menampilkan pesanan dengan salah satu cara traversal.
 * mode: 1 = in-order, 2 = pre-order, 3 = post-order, 4 = level order. */
void tampilPesanan(Sistem &S, int mode) {
    const string namaMode[] = {"", "IN-ORDER (urut kode pesanan)", "PRE-ORDER", "POST-ORDER", "LEVEL ORDER"};
    judul("DATA PESANAN - " + namaMode[mode]);
    if (S.pesanan == nullptr) {
        cout << "  (Belum ada pesanan)\n";
        return;
    }
    cetakKepalaTabelPesanan();
    if (mode == 1) tampilInorder(S.pesanan);
    else if (mode == 2) tampilPreorder(S.pesanan);
    else if (mode == 3) tampilPostorder(S.pesanan);
    else tampilLevelOrder(S.pesanan);
    garis();
    cout << "Total pesanan: " << hitungPesanan(S.pesanan) << "\n";
}

void aksiUbahPesanan(Sistem &S) {
    judul("UBAH PESANAN");
    int kode = bacaInt("Kode pesanan: ", 1000, 9999);
    Pesanan *node = cariPesanan(S.pesanan, kode);
    if (node == nullptr) {
        cout << "  ! Pesanan tidak ditemukan.\n";
        return;
    }
    cetakTiket(node->info);

    string nama = bacaTeksOpsional("Nama pembeli baru (kosong = tidak diubah): ");
    if (!nama.empty()) node->info.namaPembeli = nama;

    int jumlahBaru = bacaInt("Jumlah tiket baru (0 = tidak diubah, maks " +
                             to_string(MAKS_TIKET_PER_PESANAN) + "): ", 0, MAKS_TIKET_PER_PESANAN);
    if (jumlahBaru > 0 && jumlahBaru != node->info.jumlah) {
        Kategori *kategori = cariKategori(cariKonserById(S.konser, node->info.idKonser),
                                          node->info.kategori);
        int selisih = jumlahBaru - node->info.jumlah;    // positif = menambah tiket
        if (kategori == nullptr) {
            cout << "  ! Kategori tiket sudah tidak ada, jumlah tidak diubah.\n";
        } else if (selisih > kategori->kuota - kategori->terjual) {
            cout << "  ! Sisa kuota tidak cukup, jumlah tidak diubah.\n";
        } else {
            kategori->terjual += selisih;                 // sesuaikan kuota di MLL
            node->info.jumlah = jumlahBaru;
            node->info.total = node->info.hargaSatuan * jumlahBaru;
        }
    }
    cout << "Data pesanan terkini:\n";
    cetakTiket(node->info);
}

void menuPesanan(Sistem &S) {
    while (true) {
        judul("DATA PESANAN TIKET  [Binary Search Tree]");
        cout << "Jumlah pesanan: " << hitungPesanan(S.pesanan) << " | Tinggi pohon: "
             << tinggiPohon(S.pesanan) << "\n";
        cout << "1. Tampilkan pesanan (in-order)\n"
             << "2. Tampilkan pesanan (pre-order)\n"
             << "3. Tampilkan pesanan (post-order)\n"
             << "4. Tampilkan pesanan (level order)\n"
             << "5. Tampilkan bentuk pohon\n"
             << "6. Cari pesanan berdasarkan kode\n"
             << "7. Cari pesanan berdasarkan nama pembeli\n"
             << "8. Ubah pesanan\n"
             << "9. Batalkan (hapus) pesanan\n"
             << "0. Kembali\n";
        cout << "(Pesanan baru dibuat lewat menu Antrian Pembelian)\n";
        int pilih = bacaInt("Pilih menu: ", 0, 9);
        if (pilih == 0) return;
        switch (pilih) {
            case 1: case 2: case 3: case 4:
                tampilPesanan(S, pilih);
                break;
            case 5:
                judul("BENTUK POHON BST (kanan = atas, kiri = bawah)");
                if (S.pesanan == nullptr) cout << "  (Pohon kosong)\n";
                else tampilStruktur(S.pesanan);
                break;
            case 6: {
                judul("CARI PESANAN - KODE");
                int kode = bacaInt("Kode pesanan: ", 1000, 9999);
                Pesanan *node = cariPesanan(S.pesanan, kode);
                if (node == nullptr) cout << "  ! Pesanan tidak ditemukan.\n";
                else cetakTiket(node->info);
                break;
            }
            case 7: {
                judul("CARI PESANAN - NAMA PEMBELI");
                string kunci = bacaTeks("Nama pembeli (boleh sebagian): ");
                cetakKepalaTabelPesanan();
                int jumlah = cariPesananByNama(S.pesanan, kunci);
                garis();
                cout << "Ditemukan " << jumlah << " pesanan.\n";
                break;
            }
            case 8: aksiUbahPesanan(S); break;
            case 9: {
                judul("BATALKAN PESANAN");
                int kode = bacaInt("Kode pesanan: ", 1000, 9999);
                Pesanan *node = cariPesanan(S.pesanan, kode);
                if (node == nullptr) {
                    cout << "  ! Pesanan tidak ditemukan.\n";
                    break;
                }
                cetakTiket(node->info);
                if (bacaInt("Yakin batalkan pesanan ini? (1=Ya, 0=Tidak): ", 0, 1) == 1) {
                    batalkanPesanan(S, kode);
                    cout << "Pesanan dibatalkan, kuota tiket dikembalikan.\n";
                } else {
                    cout << "Pembatalan tidak jadi dilakukan.\n";
                }
                break;
            }
        }
        jeda();
    }
}

/* ========================================================================== */
/*                     MENU 4 - RIWAYAT & UNDO (STACK)                        */
/* ========================================================================== */

void menuRiwayat(Sistem &S) {
    while (true) {
        judul("RIWAYAT TRANSAKSI & UNDO  [Stack - LIFO]");
        cout << "Jumlah catatan: " << S.riwayat.jumlah << "\n";
        cout << "1. Lihat seluruh riwayat\n"
             << "2. Lihat transaksi terakhir (peek)\n"
             << "3. Undo transaksi terakhir (pop)\n"
             << "0. Kembali\n";
        int pilih = bacaInt("Pilih menu: ", 0, 3);
        if (pilih == 0) return;
        switch (pilih) {
            case 1: judul("RIWAYAT TRANSAKSI"); tampilStack(S.riwayat); break;
            case 2: {
                DataAksi aksi;
                if (lihatPuncak(S.riwayat, aksi)) {
                    cout << "Transaksi terakhir: " << teksJenisAksi(aksi.jenis) << "\n";
                    cetakTiket(aksi.pesanan);
                } else {
                    cout << "  (Riwayat transaksi kosong)\n";
                }
                break;
            }
            case 3: undoTransaksi(S); break;
        }
        jeda();
    }
}

/* ========================================================================== */
/*                          MENU 5 - STATISTIK                                */
/* ========================================================================== */

void menuStatistik(Sistem &S) {
    while (true) {
        judul("STATISTIK  [Array & Pointer]");
        cout << "1. Ringkasan umum (counting, total, rata-rata, min-max)\n"
             << "2. Rekap penjualan per konser (terlaris/tersepi)\n"
             << "3. Peringkat pesanan berdasarkan total bayar\n"
             << "4. Statistik harga tiket (termahal/termurah/rata-rata)\n"
             << "0. Kembali\n";
        int pilih = bacaInt("Pilih menu: ", 0, 4);
        if (pilih == 0) return;
        switch (pilih) {
            case 1:
                judul("RINGKASAN UMUM");
                statistikUmum(S.konser, S.pesanan, S.antrian, S.riwayat);
                break;
            case 2:
                judul("REKAP PENJUALAN PER KONSER");
                rekapPerKonser(S.konser, S.pesanan);
                break;
            case 3:
                judul("PERINGKAT PESANAN");
                peringkatPesanan(S.pesanan, 5);
                break;
            case 4:
                judul("STATISTIK HARGA TIKET");
                statistikHarga(S.konser);
                break;
        }
        jeda();
    }
}

/* ========================================================================== */
/*                             PROGRAM UTAMA                                  */
/* ========================================================================== */

int main() {
    // Inisialisasi semua struktur data dalam keadaan kosong
    Sistem S;
    buatListKonser(S.konser);
    S.pesanan = nullptr;
    buatQueue(S.antrian);
    buatStack(S.riwayat);
    S.nomorPesanan = 0;

    judul("SISTEM TICKETING KONSER - Tugas Besar Struktur Data");
    if (bacaInt("Muat data contoh untuk demo? (1=Ya, 0=Tidak): ", 0, 1) == 1) {
        muatDataContoh(S);
    }

    bool jalan = true;
    while (jalan) {
        judul("MENU UTAMA - SISTEM TICKETING KONSER");
        cout << "Konser: " << hitungKonser(S.konser) << " | Antrian: " << S.antrian.jumlah
             << " | Pesanan: " << hitungPesanan(S.pesanan) << " | Riwayat: " << S.riwayat.jumlah << "\n";
        garis();
        cout << "1. Kelola Konser & Kategori Tiket  (Multiple Linked List)\n"
             << "2. Antrian Pembelian Tiket         (Queue)\n"
             << "3. Data Pesanan Tiket              (Binary Search Tree)\n"
             << "4. Riwayat Transaksi & Undo        (Stack)\n"
             << "5. Statistik                       (Array & Pointer)\n"
             << "0. Keluar\n";
        switch (bacaInt("Pilih menu: ", 0, 5)) {
            case 1: menuKonser(S); break;
            case 2: menuAntrian(S); break;
            case 3: menuPesanan(S); break;
            case 4: menuRiwayat(S); break;
            case 5: menuStatistik(S); break;
            case 0: jalan = false; break;
        }
    }

    // Bebaskan seluruh memori dinamis sebelum program selesai
    hapusSemuaKonser(S.konser);
    hapusSemuaPesanan(S.pesanan);
    hapusSemuaAntrian(S.antrian);
    hapusSemuaRiwayat(S.riwayat);

    cout << "\nTerima kasih. Program selesai.\n";
    return 0;
}
