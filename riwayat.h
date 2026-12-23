/*
 * STACK - riwayat pembelian (LIFO)
 *
 *   push / pop
 *       |
 *     [top]   <- pembelian terbaru
 *     [   ]
 *     [   ]   <- pembelian terlama
 */
#ifndef RIWAYAT_H
#define RIWAYAT_H

#include <string>
using namespace std;

struct Riwayat {
    int kode;
    string pembeli;
    Riwayat *next;
};

extern Riwayat *top;    // pembelian paling baru

void push(int kode, string pembeli);
void pop();
void tampilRiwayat();

#endif
