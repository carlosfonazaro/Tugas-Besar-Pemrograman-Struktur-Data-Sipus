#include <iostream>
#include <iomanip>
#include "sipus.h"

void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun) {

    for (int k = 0; k < JML_KATEGORI; k++)
        for (int bln = 0; bln < JML_BULAN; bln++)
            rekap[k][bln] = 0;

    for (int i = 0; i < t.n; i++) {
        const Transaksi& tr = t.data[i];
        if (tahun != 0 && tr.tglPinjam.tahun != tahun) continue;
        const Buku* bk = cariKode(b, tr.kodeBuku);
        if (bk == nullptr) continue;
        int bulan = tr.tglPinjam.bulan - 1;
        if (bk->kategori < 0 || bk->kategori >= JML_KATEGORI) continue;
        if (bulan < 0 || bulan >= JML_BULAN) continue;
        rekap[bk->kategori][bulan]++;
    }
}

void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b, int rekap[][JML_BULAN]) {
    isiRekap(t, b, rekap, 0);
}

void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]) {
    int totalKolom[JML_BULAN] = {0};
    int totalSemua = 0;
    int terbanyak = 0;
    int kategoriPopuler = 0;

    cout << left << setw(14) << "Kategori";
    for (int bln = 0; bln < JML_BULAN; bln++) cout << right << setw(5) << NAMA_BULAN[bln];
    cout << right << setw(7) << "Total" << "\n" << string(14 + 5 * JML_BULAN + 7, '-') << "\n";

    for (int k = 0; k < JML_KATEGORI; k++) {
        int totalBaris = 0;
        cout << left << setw(14) << namaKategori[k];
        for (int bln = 0; bln < JML_BULAN; bln++) {
            cout << right << setw(5) << rekap[k][bln];
            totalBaris += rekap[k][bln];
            totalKolom[bln] += rekap[k][bln];
        }
        cout << right << setw(7) << totalBaris << "\n";
        totalSemua += totalBaris;
        if (totalBaris > terbanyak) {
            terbanyak = totalBaris;
            kategoriPopuler = k;
        }
    }

    cout << string(14 + 5 * JML_BULAN + 7, '-') << "\n" << left << setw(14) << "Total";
    for (int bln = 0; bln < JML_BULAN; bln++) cout << right << setw(5) << totalKolom[bln];
    cout << right << setw(7) << totalSemua << "\n";

    if (totalSemua == 0)
        cout << ">> Belum ada peminjaman pada periode ini.\n";
    else
        cout << ">> Kategori terpopuler: " << namaKategori[kategoriPopuler]
             << " (" << terbanyak << " peminjaman)\n";
}

void menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b) {
    int tahun = bacaInt("Tahun laporan: ", 1900, 2100);
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap, tahun);
    cout << "\nREKAP PEMINJAMAN " << tahun << "\n";
    tampilRekap(rekap, NAMA_KATEGORI);
}
