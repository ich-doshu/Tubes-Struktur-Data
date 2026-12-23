/*
 * QUEUE - antrian pembeli (FIFO)
 *
 *   keluar <- [depan] -> [..] -> [belakang] <- masuk
 */
#ifndef ANTRIAN_H
#define ANTRIAN_H

#include <string>
using namespace std;

struct Antrian {
    string pembeli;
    int idKonser;
    string kategori;
    int jumlah;
    Antrian *next;
};

extern Antrian *depan;      // yang dilayani lebih dulu
extern Antrian *belakang;   // yang terakhir masuk

void enqueue(string pembeli, int idKonser, string kategori, int jumlah);
void dequeue();
void tampilAntrian();

#endif
