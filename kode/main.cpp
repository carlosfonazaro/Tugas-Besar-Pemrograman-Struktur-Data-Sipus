#include <iostream>
#include "sipus.h"

int main() {
    const string BERKAS_DATA = "sipus_data.txt";

    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, 4);
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);

    if (muatData(buku, anggota, transaksi, BERKAS_DATA))
        cout << ">> Data dimuat dari " << BERKAS_DATA << "\n";
    else
        cout << ">> Berkas " << BERKAS_DATA << " belum ada, mulai dengan data kosong.\n";

    int pilihan;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Kelola Buku      5. Kembalikan Buku\n"
             << "2. Kelola Anggota   6. Cari Buku\n"
             << "3. Daftar Buku      7. Laporan Bulanan\n"
             << "4. Pinjam Buku      8. Riwayat & Denda\n"
             << "9. Simpan Data      0. Keluar\n";
        pilihan = bacaInt("Pilihan: ", 0, 9);
        switch (pilihan) {
            case 1: menuBuku(buku, transaksi); break;
            case 2: menuAnggota(anggota); break;
            case 3: tampilBuku(buku); break;
            case 4: menuPinjam(transaksi, buku, anggota); break;
            case 5: menuKembali(transaksi, buku, anggota); break;
            case 6: menuCari(buku); break;
            case 7: menuLaporan(transaksi, buku); break;
            case 8: menuRiwayat(transaksi, anggota); break;
            case 9:
                if (simpanData(buku, anggota, transaksi, BERKAS_DATA))
                    cout << ">> Data disimpan ke " << BERKAS_DATA << "\n";
                else
                    cout << "!! Gagal menyimpan data.\n";
                break;
            default: break;
        }
    } while (pilihan != 0);

    if (simpanData(buku, anggota, transaksi, BERKAS_DATA))
        cout << ">> Data disimpan ke " << BERKAS_DATA << ". Sampai jumpa!\n";
    else
        cout << "!! Gagal menyimpan data.\n";

    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}
