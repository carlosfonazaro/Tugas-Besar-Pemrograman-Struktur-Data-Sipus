#include <iostream>
#include <fstream>
#include "sipus.h"

bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& namaBerkas) {
    ofstream f(namaBerkas.c_str());
    if (!f) return false;

    f << "#BUKU\n";
    for (int i = 0; i < b.n; i++) {
        const Buku& x = b.data[i];
        f << x.kode << '|' << x.judul << '|' << x.penulis << '|' << x.kategori << '|'
          << x.tahun << '|' << x.stok << '|' << x.totalDipinjam << '\n';
    }
    f << "#ANGGOTA\n";
    for (int i = 0; i < a.n; i++) {
        const Anggota& x = a.data[i];
        f << x.id << '|' << x.nama << '|' << x.prodi << '|' << x.sedangPinjam << '\n';
    }
    f << "#TRANSAKSI\n";
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        f << x.nomor << '|' << x.idAnggota << '|' << x.kodeBuku << '|'
          << x.tglPinjam.hari << '|' << x.tglPinjam.bulan << '|' << x.tglPinjam.tahun << '|'
          << x.tglKembali.hari << '|' << x.tglKembali.bulan << '|' << x.tglKembali.tahun << '|'
          << (x.selesai ? 1 : 0) << '|' << x.denda << '\n';
    }
    f.flush();
    return f.good();
}

static int pisah(const string& baris, string bagian[], int maks) {
    int jumlah = 0;
    size_t awal = 0;
    while (jumlah < maks) {
        size_t pos = baris.find('|', awal);
        if (pos == string::npos) {
            bagian[jumlah++] = baris.substr(awal);
            break;
        }
        bagian[jumlah++] = baris.substr(awal, pos - awal);
        awal = pos + 1;
    }
    return jumlah;
}

static bool bacaBuku(const string& baris, Buku& x) {
    string p[8];
    if (pisah(baris, p, 8) != 7) return false;
    x.kode = p[0];
    x.judul = p[1];
    x.penulis = p[2];
    return parseInt(p[3], x.kategori) && parseInt(p[4], x.tahun)
        && parseInt(p[5], x.stok) && parseInt(p[6], x.totalDipinjam);
}

static bool bacaAnggota(const string& baris, Anggota& x) {
    string p[5];
    if (pisah(baris, p, 5) != 4) return false;
    x.id = p[0];
    x.nama = p[1];
    x.prodi = p[2];
    return parseInt(p[3], x.sedangPinjam);
}

static bool bacaTransaksi(const string& baris, Transaksi& x) {
    string p[12];
    if (pisah(baris, p, 12) != 11) return false;
    int selesai = 0;
    x.idAnggota = p[1];
    x.kodeBuku = p[2];
    if (!(parseInt(p[0], x.nomor)
          && parseInt(p[3], x.tglPinjam.hari) && parseInt(p[4], x.tglPinjam.bulan)
          && parseInt(p[5], x.tglPinjam.tahun)
          && parseInt(p[6], x.tglKembali.hari) && parseInt(p[7], x.tglKembali.bulan)
          && parseInt(p[8], x.tglKembali.tahun)
          && parseInt(p[9], selesai) && parseInt(p[10], x.denda)))
        return false;
    x.selesai = (selesai == 1);
    return tanggalValid(x.tglPinjam);
}

bool muatData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t, const string& namaBerkas) {
    ifstream f(namaBerkas.c_str());
    if (!f) return false;

    int bagian = 0;
    int rusak = 0;
    string baris;
    while (getline(f, baris)) {
        baris = rapikan(baris);
        if (baris.empty()) continue;
        if (baris == "#BUKU")      { bagian = 1; continue; }
        if (baris == "#ANGGOTA")   { bagian = 2; continue; }
        if (baris == "#TRANSAKSI") { bagian = 3; continue; }

        bool ok = false;
        if (bagian == 1) {
            Buku x;
            ok = bacaBuku(baris, x) && tambahBuku(b, x);
        } else if (bagian == 2) {
            Anggota x;
            ok = bacaAnggota(baris, x) && tambahAnggota(a, x);
        } else if (bagian == 3) {
            Transaksi x;
            ok = bacaTransaksi(baris, x);
            if (ok) tambahTransaksi(t, x);
        }
        if (!ok) rusak++;
    }
    if (rusak > 0) cout << "!! " << rusak << " baris pada berkas data rusak dan dilewati.\n";
    return true;
}
