/*
 * ============================================================================
 *  File    : antrian.h
 *  Modul   : Antrian Pembelian Tiket
 *  Struktur: QUEUE (FIFO - First In First Out) berbasis linked list
 * ----------------------------------------------------------------------------
 *  Konsep:
 *    Pembeli yang ingin membeli tiket masuk ke antrian (enqueue di belakang).
 *    Petugas memproses pembeli dari depan (dequeue), sehingga yang datang
 *    lebih dulu dilayani lebih dulu - sama seperti "war tiket".
 *
 *    DEQUEUE <- [depan] -> [..] -> [..] -> [belakang] <- ENQUEUE
 * ============================================================================
 */
#ifndef ANTRIAN_H
#define ANTRIAN_H

#include <string>
using namespace std;

/* Isi satu permintaan pembelian. */
struct DataPermintaan {
    int noAntrian;          // nomor antrian (otomatis)
    string namaPembeli;     // nama pembeli
    int idKonser;           // konser yang ingin dibeli
    string kategori;        // kategori tiket yang diinginkan
    int jumlah;             // jumlah tiket
};

/* Node antrian. */
struct NodeAntrian {
    DataPermintaan info;
    NodeAntrian *next;
};

/* Queue dengan dua pointer agar enqueue dan dequeue sama-sama O(1). */
struct Queue {
    NodeAntrian *depan;     // elemen yang akan dilayani berikutnya
    NodeAntrian *belakang;  // elemen yang terakhir masuk
    int jumlah;             // banyak elemen dalam antrian
    int noBerikutnya;       // penghitung nomor antrian
};

void buatQueue(Queue &Q);                       // menyiapkan queue kosong
bool queueKosong(const Queue &Q);               // true jika tidak ada antrian

/* ENQUEUE: menambah permintaan di belakang. Mengembalikan nomor antrian. */
int enqueue(Queue &Q, const string &namaPembeli, int idKonser,
            const string &kategori, int jumlah);

/* DEQUEUE: mengambil permintaan terdepan ke 'hasil'.
 * Mengembalikan false jika antrian kosong. */
bool dequeue(Queue &Q, DataPermintaan &hasil);

/* PEEK: melihat permintaan terdepan tanpa mengeluarkannya. */
bool lihatDepan(const Queue &Q, DataPermintaan &hasil);

void tampilQueue(const Queue &Q);               // menampilkan seluruh antrian
void hapusSemuaAntrian(Queue &Q);               // mengosongkan queue

#endif
