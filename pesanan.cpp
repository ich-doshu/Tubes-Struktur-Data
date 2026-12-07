/*
 * ============================================================================
 *  File    : pesanan.cpp
 *  Modul   : Data Pesanan Tiket
 *  Struktur: BINARY SEARCH TREE (implementasi)
 * ============================================================================
 */
#include "pesanan.h"
#include "util.h"

#include <iomanip>
#include <iostream>
using namespace std;

/* ============================ OPERASI DASAR ============================== */

/* ---------------------------------------------------------------------------
 * sisipPesanan (insert BST, rekursif)
 * - Pohon/subpohon kosong  -> buat node baru di posisi ini.
 * - kode < kode akar       -> sisipkan ke subpohon kiri.
 * - kode > kode akar       -> sisipkan ke subpohon kanan.
 * - kode sama              -> ditolak (kunci harus unik).
 * ------------------------------------------------------------------------- */
Pesanan *sisipPesanan(Pesanan *root, const DataPesanan &data, bool &berhasil) {
    if (root == nullptr) {
        Pesanan *baru = new Pesanan;
        baru->info = data;
        baru->left = nullptr;
        baru->right = nullptr;
        berhasil = true;
        return baru;
    }
    if (data.kode < root->info.kode) {
        root->left = sisipPesanan(root->left, data, berhasil);
    } else if (data.kode > root->info.kode) {
        root->right = sisipPesanan(root->right, data, berhasil);
    } else {
        berhasil = false;       // kode duplikat
    }
    return root;
}

/* ---------------------------------------------------------------------------
 * cariPesanan (search BST, iteratif)
 * Setiap langkah membuang separuh pohon: ke kiri jika kode lebih kecil,
 * ke kanan jika lebih besar.
 * ------------------------------------------------------------------------- */
Pesanan *cariPesanan(Pesanan *root, int kode) {
    Pesanan *p = root;
    while (p != nullptr && p->info.kode != kode) {
        if (kode < p->info.kode) p = p->left;
        else p = p->right;
    }
    return p;   // NULL jika tidak ditemukan
}

/* cariPesananByNama: nama bukan kunci BST, jadi seluruh node harus dikunjungi
 * (in-order agar hasil tetap urut kode). */
int cariPesananByNama(Pesanan *root, const string &kataKunci) {
    if (root == nullptr) return 0;
    int jumlah = cariPesananByNama(root->left, kataKunci);
    if (mengandung(root->info.namaPembeli, kataKunci)) {
        cetakBarisPesanan(root->info);
        jumlah++;
    }
    jumlah += cariPesananByNama(root->right, kataKunci);
    return jumlah;
}

/* ---------------------------------------------------------------------------
 * hapusPesanan (delete BST, rekursif) - tiga kasus:
 *  1. Node daun (tanpa anak)   -> langsung dihapus.
 *  2. Node dengan satu anak    -> anaknya naik menggantikan node.
 *  3. Node dengan dua anak     -> isi node diganti dengan SUCCESSOR in-order
 *     (node terkecil di subpohon kanan), lalu successor itu yang dihapus.
 * ------------------------------------------------------------------------- */
Pesanan *hapusPesanan(Pesanan *root, int kode, bool &berhasil) {
    if (root == nullptr) return nullptr;        // tidak ditemukan

    if (kode < root->info.kode) {
        root->left = hapusPesanan(root->left, kode, berhasil);
    } else if (kode > root->info.kode) {
        root->right = hapusPesanan(root->right, kode, berhasil);
    } else {
        berhasil = true;
        if (root->left == nullptr) {            // kasus 1 dan 2 (tanpa anak kiri)
            Pesanan *pengganti = root->right;
            delete root;
            return pengganti;
        }
        if (root->right == nullptr) {           // kasus 2 (tanpa anak kanan)
            Pesanan *pengganti = root->left;
            delete root;
            return pengganti;
        }
        // kasus 3: dua anak
        Pesanan *successor = nodeMinimum(root->right);
        root->info = successor->info;           // salin isi successor
        bool abaikan = false;
        root->right = hapusPesanan(root->right, successor->info.kode, abaikan);
    }
    return root;
}

/* hapusSemuaPesanan: post-order, anak dihapus dulu baru induknya. */
void hapusSemuaPesanan(Pesanan *&root) {
    if (root == nullptr) return;
    hapusSemuaPesanan(root->left);
    hapusSemuaPesanan(root->right);
    delete root;
    root = nullptr;
}

/* ============================== TAMPILAN ================================= */

void cetakKepalaTabelPesanan() {
    garis();
    cout << left << setw(6) << "Kode" << setw(18) << "Pembeli" << setw(22) << "Konser"
         << setw(11) << "Kategori" << setw(5) << "Jml" << "Total\n";
    garis();
}

void cetakBarisPesanan(const DataPesanan &d) {
    cout << left << setw(6) << d.kode
         << setw(18) << d.namaPembeli.substr(0, 16)
         << setw(22) << d.namaKonser.substr(0, 20)
         << setw(11) << d.kategori.substr(0, 9)
         << setw(5) << d.jumlah
         << formatRupiah(d.total) << "\n";
}

void cetakTiket(const DataPesanan &d) {
    cout << "  +------------------------------------------------+\n";
    cout << "  |                 E-TIKET KONSER                 |\n";
    cout << "  +------------------------------------------------+\n";
    cout << "    Kode Pesanan : " << d.kode << "\n";
    cout << "    Pembeli      : " << d.namaPembeli << "\n";
    cout << "    Konser       : " << d.namaKonser << " (ID " << d.idKonser << ")\n";
    cout << "    Kategori     : " << d.kategori << "\n";
    cout << "    Jumlah       : " << d.jumlah << " tiket x " << formatRupiah(d.hargaSatuan) << "\n";
    cout << "    Total Bayar  : " << formatRupiah(d.total) << "\n";
    cout << "  +------------------------------------------------+\n";
}

/* ============================== TRAVERSAL ================================ */

/* In-order: Kiri -> Akar -> Kanan. Pada BST hasilnya urut kode menaik. */
void tampilInorder(Pesanan *root) {
    if (root == nullptr) return;
    tampilInorder(root->left);
    cetakBarisPesanan(root->info);
    tampilInorder(root->right);
}

/* Pre-order: Akar -> Kiri -> Kanan. */
void tampilPreorder(Pesanan *root) {
    if (root == nullptr) return;
    cetakBarisPesanan(root->info);
    tampilPreorder(root->left);
    tampilPreorder(root->right);
}

/* Post-order: Kiri -> Kanan -> Akar. */
void tampilPostorder(Pesanan *root) {
    if (root == nullptr) return;
    tampilPostorder(root->left);
    tampilPostorder(root->right);
    cetakBarisPesanan(root->info);
}

/* ---------------------------------------------------------------------------
 * tampilLevelOrder (BFS)
 * Memakai ARRAY POINTER dinamis sebagai antrean bantu: indeks 'depan' untuk
 * mengambil, indeks 'belakang' untuk menambah. Ukuran array = jumlah node,
 * karena setiap node masuk antrean tepat satu kali.
 * ------------------------------------------------------------------------- */
void tampilLevelOrder(Pesanan *root) {
    if (root == nullptr) return;
    int n = hitungPesanan(root);
    Pesanan **antre = new Pesanan *[n];     // array of pointer ke node
    int depan = 0, belakang = 0;
    antre[belakang++] = root;
    int level = 0;

    while (depan < belakang) {
        int jumlahDiLevel = belakang - depan;   // banyak node pada level ini
        cout << "[Level " << level << "]\n";
        for (int i = 0; i < jumlahDiLevel; i++) {
            Pesanan *p = antre[depan++];
            cetakBarisPesanan(p->info);
            if (p->left != nullptr) antre[belakang++] = p->left;
            if (p->right != nullptr) antre[belakang++] = p->right;
        }
        level++;
    }
    delete[] antre;                          // bebaskan array bantu
}

/* tampilStruktur: mencetak pohon diputar 90 derajat (kanan di atas, kiri di
 * bawah) dengan indentasi sesuai kedalaman, untuk melihat bentuk BST. */
void tampilStruktur(Pesanan *root, int kedalaman) {
    if (root == nullptr) return;
    tampilStruktur(root->right, kedalaman + 1);
    cout << string(kedalaman * 6, ' ') << "[" << root->info.kode << "]\n";
    tampilStruktur(root->left, kedalaman + 1);
}

/* ========================= FUNGSI PENGHITUNG ============================= */

int hitungPesanan(Pesanan *root) {
    if (root == nullptr) return 0;
    return 1 + hitungPesanan(root->left) + hitungPesanan(root->right);
}

int tinggiPohon(Pesanan *root) {
    if (root == nullptr) return 0;
    int kiri = tinggiPohon(root->left);
    int kanan = tinggiPohon(root->right);
    return 1 + (kiri > kanan ? kiri : kanan);
}

/* Kode terkecil selalu berada di ujung paling kiri pohon. */
Pesanan *nodeMinimum(Pesanan *root) {
    if (root == nullptr) return nullptr;
    while (root->left != nullptr) root = root->left;
    return root;
}

/* Kode terbesar selalu berada di ujung paling kanan pohon. */
Pesanan *nodeMaksimum(Pesanan *root) {
    if (root == nullptr) return nullptr;
    while (root->right != nullptr) root = root->right;
    return root;
}

void rekapPesananKonser(Pesanan *root, int idKonser, int &jumlahPesanan,
                        int &jumlahTiket, long long &pendapatan) {
    if (root == nullptr) return;
    rekapPesananKonser(root->left, idKonser, jumlahPesanan, jumlahTiket, pendapatan);
    if (root->info.idKonser == idKonser) {
        jumlahPesanan++;
        jumlahTiket += root->info.jumlah;
        pendapatan += root->info.total;
    }
    rekapPesananKonser(root->right, idKonser, jumlahPesanan, jumlahTiket, pendapatan);
}

/* Fungsi bantu bstKeArray: mengisi array secara in-order.
 * 'indeks' dikirim by reference agar terus bertambah antar pemanggilan. */
static void isiArray(Pesanan *root, DataPesanan *arr, int &indeks) {
    if (root == nullptr) return;
    isiArray(root->left, arr, indeks);
    arr[indeks++] = root->info;
    isiArray(root->right, arr, indeks);
}

DataPesanan *bstKeArray(Pesanan *root, int &n) {
    n = hitungPesanan(root);
    if (n == 0) return nullptr;
    DataPesanan *arr = new DataPesanan[n];   // array dinamis sebesar jumlah node
    int indeks = 0;
    isiArray(root, arr, indeks);
    return arr;
}
