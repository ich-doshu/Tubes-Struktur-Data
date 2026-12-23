#include "antrian.h"
#include <iomanip>
#include <iostream>
using namespace std;

Antrian *depan = NULL;
Antrian *belakang = NULL;

void enqueue(string pembeli, int idKonser, string kategori, int jumlah) {
    Antrian *baru = new Antrian;
    baru->pembeli = pembeli;
    baru->idKonser = idKonser;
    baru->kategori = kategori;
    baru->jumlah = jumlah;
    baru->next = NULL;

    if (depan == NULL) depan = baru;
    else belakang->next = baru;
    belakang = baru;
}

void dequeue() {
    if (depan == NULL) return;
    Antrian *hapus = depan;
    depan = depan->next;
    if (depan == NULL) belakang = NULL;
    delete hapus;
}

void tampilAntrian() {
    if (depan == NULL) cout << "Antrian kosong.\n";
    int nomor = 1;
    for (Antrian *p = depan; p != NULL; p = p->next) {
        cout << nomor++ << ". " << left << setw(16) << p->pembeli << " konser ID " << p->idKonser
             << ", " << p->jumlah << " tiket " << p->kategori << "\n";
    }
}
