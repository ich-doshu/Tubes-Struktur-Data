/*
 * transaksi yang menghubungkan keempat struktur data
 */
#ifndef TRANSAKSI_H
#define TRANSAKSI_H

void prosesAntrian();
bool batalkanPesanan(int kode);
void undo();

#endif
