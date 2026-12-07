/*
 * ============================================================================
 *  File    : antrian.cpp
 *  Modul   : Antrian Pembelian Tiket
 *  Struktur: QUEUE berbasis linked list (implementasi)
 * ============================================================================
 */
#include "antrian.h"
#include "util.h"

#include <iomanip>
#include <iostream>
using namespace std;

void buatQueue(Queue &Q) {
    Q.depan = nullptr;
    Q.belakang = nullptr;
    Q.jumlah = 0;
    Q.noBerikutnya = 1;
}

bool queueKosong(const Queue &Q) {
    return Q.depan == nullptr;
}

/* ---------------------------------------------------------------------------
 * enqueue: menyisipkan node baru di BELAKANG.
 * Jika antrian kosong, node baru menjadi depan sekaligus belakang.
 * ------------------------------------------------------------------------- */
int enqueue(Queue &Q, const string &namaPembeli, int idKonser,
            const string &kategori, int jumlah) {
    NodeAntrian *baru = new NodeAntrian;
    baru->info.noAntrian = Q.noBerikutnya++;
    baru->info.namaPembeli = namaPembeli;
    baru->info.idKonser = idKonser;
    baru->info.kategori = kategori;
    baru->info.jumlah = jumlah;
    baru->next = nullptr;

    if (queueKosong(Q)) {
        Q.depan = baru;
    } else {
        Q.belakang->next = baru;    // sambungkan di belakang elemen terakhir
    }
    Q.belakang = baru;
    Q.jumlah++;
    return baru->info.noAntrian;
}

/* ---------------------------------------------------------------------------
 * dequeue: mengeluarkan node di DEPAN.
 * Jika setelah dikeluarkan antrian menjadi kosong, pointer belakang juga
 * harus di-NULL-kan agar tidak menunjuk memori yang sudah dihapus.
 * ------------------------------------------------------------------------- */
bool dequeue(Queue &Q, DataPermintaan &hasil) {
    if (queueKosong(Q)) return false;
    NodeAntrian *hapus = Q.depan;
    hasil = hapus->info;
    Q.depan = hapus->next;
    if (Q.depan == nullptr) Q.belakang = nullptr;
    delete hapus;
    Q.jumlah--;
    return true;
}

bool lihatDepan(const Queue &Q, DataPermintaan &hasil) {
    if (queueKosong(Q)) return false;
    hasil = Q.depan->info;
    return true;
}

void tampilQueue(const Queue &Q) {
    if (queueKosong(Q)) {
        cout << "  (Antrian kosong)\n";
        return;
    }
    garis();
    cout << left << setw(8) << "Urutan" << setw(12) << "No.Antri" << setw(22) << "Pembeli"
         << setw(11) << "ID Konser" << setw(14) << "Kategori" << "Jumlah\n";
    garis();
    int urutan = 1;
    for (NodeAntrian *p = Q.depan; p != nullptr; p = p->next) {
        cout << left << setw(8) << urutan++ << setw(12) << p->info.noAntrian
             << setw(22) << p->info.namaPembeli.substr(0, 20)
             << setw(11) << p->info.idKonser
             << setw(14) << p->info.kategori.substr(0, 12)
             << p->info.jumlah << "\n";
    }
    garis();
    cout << "Jumlah antrian: " << Q.jumlah << " (urutan 1 dilayani lebih dulu)\n";
}

void hapusSemuaAntrian(Queue &Q) {
    DataPermintaan buang;
    while (dequeue(Q, buang)) {
        // terus keluarkan sampai kosong
    }
}
