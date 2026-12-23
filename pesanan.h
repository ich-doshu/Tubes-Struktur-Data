/*
 * BINARY SEARCH TREE - pesanan tiket (kunci = kode pesanan)
 *
 *              [6563]
 *             /      \
 *        [3126]      [8689]        kiri  : kode lebih kecil
 *        /    \                    kanan : kode lebih besar
 *    [1815]  [5252]
 */
#ifndef PESANAN_H
#define PESANAN_H

#include <string>
using namespace std;

struct Pesanan {
    int kode;           // kunci BST
    string pembeli;
    int idKonser;
    string kategori;
    int jumlah;
    long long total;
    Pesanan *kiri;      // kode lebih kecil
    Pesanan *kanan;     // kode lebih besar
};

extern Pesanan *root;   // akar pohon

int kodeBaru();
Pesanan *sisipPesanan(Pesanan *akar, Pesanan *baru);
Pesanan *cariPesanan(Pesanan *akar, int kode);
Pesanan *hapusPesanan(Pesanan *akar, int kode);
void tampilSatuPesanan(Pesanan *p);
void inorder(Pesanan *p);
void preorder(Pesanan *p);
void postorder(Pesanan *p);
int cariNamaPembeli(Pesanan *p, string nama);

#endif
