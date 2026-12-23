#include "riwayat.h"
#include <iostream>
using namespace std;

Riwayat *top = NULL;

void push(int kode, string pembeli) {
    Riwayat *baru = new Riwayat;
    baru->kode = kode;
    baru->pembeli = pembeli;
    baru->next = top;
    top = baru;
}

void pop() {
    if (top == NULL) return;
    Riwayat *hapus = top;
    top = top->next;
    delete hapus;
}

void tampilRiwayat() {
    if (top == NULL) cout << "Riwayat kosong.\n";
    int nomor = 1;
    for (Riwayat *p = top; p != NULL; p = p->next) {
        cout << nomor++ << ". Pembelian kode " << p->kode << " - " << p->pembeli << "\n";
    }
}
