/*
 * MULTIPLE LINKED LIST - konser (induk) dan kategori tiket (anak)
 *
 *   daftarKonser -> [Konser 1] -> [Konser 2] -> NULL
 *                       |             |
 *                     anak          anak
 *                       v             v
 *                    [VIP]        [Festival]
 *                       v             v
 *                   [Tribun]        NULL
 */
#ifndef KONSER_H
#define KONSER_H

#include <string>
using namespace std;

// Elemen ANAK: kategori tiket milik sebuah konser
struct Kategori {
    string nama;
    int harga;
    int kuota;
    int terjual;
    Kategori *next;
};

// Elemen INDUK: konser. Tiap konser punya list kategori sendiri.
struct Konser {
    int id;
    string nama;
    string artis;
    string tanggal;
    Kategori *anak;     // menunjuk kategori pertama
    Konser *next;       // menunjuk konser berikutnya
};

extern Konser *daftarKonser;    // elemen pertama list konser

Konser *tambahKonser(string nama, string artis, string tanggal);
void tambahKategori(Konser *konser, string nama, int harga, int kuota);
Konser *cariKonser(int id);
Kategori *cariKategori(Konser *konser, string nama);
Kategori *kategoriKe(Konser *konser, int nomor);
int tiketTerjual(Konser *konser);
void tampilSatuKonser(Konser *k);
void tampilKonser();
void hapusKonser(int id);

#endif
