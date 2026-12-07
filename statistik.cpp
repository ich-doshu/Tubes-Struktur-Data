/*
 * ============================================================================
 *  File    : statistik.cpp
 *  Modul   : Pengolahan Statistik (implementasi)
 *  Struktur: ARRAY DINAMIS dan POINTER
 * ============================================================================
 */
#include "statistik.h"
#include "util.h"

#include <iomanip>
#include <iostream>
using namespace std;

/* ---------------------------------------------------------------------------
 * statistikUmum
 * Isi BST disalin ke array dinamis, lalu array ditelusuri memakai POINTER
 * (aritmetika pointer: p++ berpindah ke elemen berikutnya) untuk menghitung
 * total, rata-rata, nilai minimum, dan nilai maksimum.
 * ------------------------------------------------------------------------- */
void statistikUmum(const ListKonser &L, Pesanan *root, const Queue &Q, const Stack &S) {
    // --- Counting data master ---
    int jumlahKategori = 0, totalKuota = 0;
    for (Konser *k = L.first; k != nullptr; k = k->next) {
        jumlahKategori += hitungKategori(k);
        totalKuota += totalKuotaKonser(k);
    }

    cout << "Jumlah konser terdaftar    : " << hitungKonser(L) << "\n";
    cout << "Jumlah kategori tiket      : " << jumlahKategori << "\n";
    cout << "Total kuota tiket          : " << totalKuota << "\n";
    cout << "Jumlah antrian menunggu    : " << Q.jumlah << "\n";
    cout << "Jumlah catatan riwayat     : " << S.jumlah << "\n";

    // --- Statistik pesanan (dari array) ---
    int n = 0;
    DataPesanan *arr = bstKeArray(root, n);
    cout << "Jumlah pesanan             : " << n << "\n";
    if (n == 0) {
        cout << "  (Belum ada pesanan, statistik penjualan belum tersedia)\n";
        return;
    }

    int totalTiket = 0;
    long long totalPendapatan = 0;
    DataPesanan *terbesar = arr;    // pointer ke elemen dengan total terbesar
    DataPesanan *terkecil = arr;    // pointer ke elemen dengan total terkecil

    for (DataPesanan *p = arr; p < arr + n; p++) {      // aritmetika pointer
        totalTiket += p->jumlah;
        totalPendapatan += p->total;
        if (p->total > terbesar->total) terbesar = p;
        if (p->total < terkecil->total) terkecil = p;
    }

    cout << "Total tiket terjual        : " << totalTiket << "\n";
    cout << "Total pendapatan           : " << formatRupiah(totalPendapatan) << "\n";
    cout << "Rata-rata nilai pesanan    : " << formatRupiah(totalPendapatan / n) << "\n";
    cout << fixed << setprecision(2);
    cout << "Rata-rata tiket per pesanan: " << (double)totalTiket / n << "\n";
    if (totalKuota > 0) {
        cout << "Okupansi keseluruhan       : " << 100.0 * totalTiket / totalKuota << " %\n";
    }
    cout << "Pesanan nilai TERBESAR     : kode " << terbesar->kode << " - " << terbesar->namaPembeli
         << " (" << formatRupiah(terbesar->total) << ")\n";
    cout << "Pesanan nilai TERKECIL     : kode " << terkecil->kode << " - " << terkecil->namaPembeli
         << " (" << formatRupiah(terkecil->total) << ")\n";
    cout << "Kode pesanan terkecil/terbesar (BST): " << nodeMinimum(root)->info.kode << " / "
         << nodeMaksimum(root)->info.kode << "\n";
    cout << "Tinggi pohon BST           : " << tinggiPohon(root) << "\n";

    delete[] arr;   // array dinamis wajib dibebaskan
}

/* ---------------------------------------------------------------------------
 * rekapPerKonser
 * Menelusuri list induk MLL; untuk tiap konser, pendapatan dihitung dari
 * pesanan pada BST supaya tetap akurat walaupun harga kategori pernah diubah.
 * ------------------------------------------------------------------------- */
void rekapPerKonser(const ListKonser &L, Pesanan *root) {
    if (L.first == nullptr) {
        cout << "  (Belum ada data konser)\n";
        return;
    }
    garis();
    cout << left << setw(4) << "ID" << setw(26) << "Nama Konser" << setw(9) << "Terjual"
         << setw(7) << "Sisa" << setw(11) << "Okupansi" << "Pendapatan\n";
    garis();

    Konser *terlaris = L.first;     // konser dengan tiket terjual terbanyak
    Konser *tersepi = L.first;      // konser dengan tiket terjual paling sedikit
    cout << fixed << setprecision(1);

    for (Konser *k = L.first; k != nullptr; k = k->next) {
        int kuota = totalKuotaKonser(k);
        int terjual = totalTerjualKonser(k);
        int jmlPesanan = 0, jmlTiket = 0;
        long long pendapatan = 0;
        rekapPesananKonser(root, k->id, jmlPesanan, jmlTiket, pendapatan);
        double okupansi = kuota > 0 ? 100.0 * terjual / kuota : 0.0;

        cout << left << setw(4) << k->id << setw(26) << k->nama.substr(0, 24)
             << setw(9) << terjual << setw(7) << (kuota - terjual);
        cout << right << setw(6) << okupansi << " %   " << left << formatRupiah(pendapatan) << "\n";

        if (terjual > totalTerjualKonser(terlaris)) terlaris = k;
        if (terjual < totalTerjualKonser(tersepi)) tersepi = k;
    }
    garis();
    cout << "Konser TERLARIS : " << terlaris->nama << " (" << totalTerjualKonser(terlaris) << " tiket)\n";
    cout << "Konser TERSEPI  : " << tersepi->nama << " (" << totalTerjualKonser(tersepi) << " tiket)\n";
}

/* ---------------------------------------------------------------------------
 * peringkatPesanan
 * BST hanya terurut berdasarkan kode. Untuk mengurutkan berdasarkan total
 * bayar, data disalin ke array lalu diurutkan dengan SELECTION SORT menurun.
 * ------------------------------------------------------------------------- */
void peringkatPesanan(Pesanan *root, int banyak) {
    int n = 0;
    DataPesanan *arr = bstKeArray(root, n);
    if (n == 0) {
        cout << "  (Belum ada pesanan)\n";
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        int idxMaks = i;                         // cari total terbesar di sisa array
        for (int j = i + 1; j < n; j++) {
            if (arr[j].total > arr[idxMaks].total) idxMaks = j;
        }
        if (idxMaks != i) {                      // tukar ke posisi i
            DataPesanan sementara = arr[i];
            arr[i] = arr[idxMaks];
            arr[idxMaks] = sementara;
        }
    }

    if (banyak > n) banyak = n;
    cout << "Peringkat " << banyak << " pesanan dengan total bayar tertinggi:\n";
    cetakKepalaTabelPesanan();
    for (int i = 0; i < banyak; i++) cetakBarisPesanan(arr[i]);
    garis();

    delete[] arr;
}

/* statistikHarga: min, max, dan rata-rata harga dari seluruh list anak MLL. */
void statistikHarga(const ListKonser &L) {
    Kategori *termahal = nullptr, *termurah = nullptr;
    Konser *konserMahal = nullptr, *konserMurah = nullptr;
    long long jumlahHarga = 0;
    int banyak = 0;

    for (Konser *k = L.first; k != nullptr; k = k->next) {              // list induk
        for (Kategori *c = k->firstKategori; c != nullptr; c = c->next) {   // list anak
            if (termahal == nullptr || c->harga > termahal->harga) {
                termahal = c;
                konserMahal = k;
            }
            if (termurah == nullptr || c->harga < termurah->harga) {
                termurah = c;
                konserMurah = k;
            }
            jumlahHarga += c->harga;
            banyak++;
        }
    }

    if (banyak == 0) {
        cout << "  (Belum ada kategori tiket)\n";
        return;
    }
    cout << "Jumlah kategori tiket : " << banyak << "\n";
    cout << "Tiket TERMAHAL        : " << termahal->nama << " - " << konserMahal->nama << " ("
         << formatRupiah(termahal->harga) << ")\n";
    cout << "Tiket TERMURAH        : " << termurah->nama << " - " << konserMurah->nama << " ("
         << formatRupiah(termurah->harga) << ")\n";
    cout << "Rata-rata harga tiket : " << formatRupiah(jumlahHarga / banyak) << "\n";
}
