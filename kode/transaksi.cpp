#include <iostream>
#include <iomanip>
#include <sstream>
#include "sipus.h"

void inisialisasi(DaftarTransaksi& t, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    if (kapasitasAwal > KAPASITAS_AWAL) kapasitasAwal = KAPASITAS_AWAL;
    t.data = new Transaksi[kapasitasAwal];
    t.n = 0;
    t.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& t) {
    delete[] t.data;
    t.data = nullptr;
    t.n = 0;
    t.kapasitas = 0;
}

static void perbesar(DaftarTransaksi& t) {
    int kapasitasBaru = t.kapasitas * 2;
    Transaksi* baru = new Transaksi[kapasitasBaru];
    for (int i = 0; i < t.n; i++) baru[i] = t.data[i];
    delete[] t.data;
    t.data = baru;
    t.kapasitas = kapasitasBaru;
}

void tambahTransaksi(DaftarTransaksi& t, const Transaksi& tr) {
    if (t.n == t.kapasitas) perbesar(t);
    t.data[t.n] = tr;
    t.n++;
}

Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor) {
    for (int i = 0; i < t.n; i++) {
        if (t.data[i].nomor == nomor) return &t.data[i];
    }
    return nullptr;
}

bool bukuMasihDipinjam(const DaftarTransaksi& t, const string& kodeBuku) {
    for (int i = 0; i < t.n; i++) {
        if (t.data[i].kodeBuku == kodeBuku && !t.data[i].selesai) return true;
    }
    return false;
}

static bool kabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
}

static int hariDalamBulan(int bulan, int tahun) {
    static const int hb[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan == 2 && kabisat(tahun)) return 29;
    return hb[bulan - 1];
}

bool tanggalValid(const Tanggal& tgl) {
    if (tgl.tahun < 1900 || tgl.tahun > 2100) return false;
    if (tgl.bulan < 1 || tgl.bulan > 12) return false;
    if (tgl.hari < 1 || tgl.hari > hariDalamBulan(tgl.bulan, tgl.tahun)) return false;
    return true;
}

static long hariKe(const Tanggal& tgl) {
    long total = 0;
    for (int th = 1; th < tgl.tahun; th++) total += kabisat(th) ? 366 : 365;
    for (int b = 1; b < tgl.bulan; b++) total += hariDalamBulan(b, tgl.tahun);
    return total + tgl.hari;
}

int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return (int)(hariKe(akhir) - hariKe(awal));
}

Tanggal tambahHari(const Tanggal& tgl, int jumlah) {
    Tanggal hasil = tgl;
    for (int i = 0; i < jumlah; i++) {
        hasil.hari++;
        if (hasil.hari > hariDalamBulan(hasil.bulan, hasil.tahun)) {
            hasil.hari = 1;
            hasil.bulan++;
            if (hasil.bulan > 12) {
                hasil.bulan = 1;
                hasil.tahun++;
            }
        }
    }
    return hasil;
}

string formatTanggal(const Tanggal& tgl) {
    ostringstream os;
    os << setfill('0') << setw(2) << tgl.hari << "/" << setw(2) << tgl.bulan
       << "/" << setw(4) << tgl.tahun;
    return os.str();
}

void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali,
                 int& hariTerlambat, int& denda) {
    int lama = selisihHari(pinjam, kembali);
    hariTerlambat = (lama > LAMA_PINJAM) ? lama - LAMA_PINJAM : 0;
    denda = hariTerlambat * DENDA_HARIAN;
}

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl) {
    if (!tanggalValid(tgl)) {
        cout << "!! Tanggal tidak valid.\n";
        return false;
    }
    Anggota* ang = cariAnggota(a, idAg);
    if (ang == nullptr) {
        cout << "!! Anggota " << idAg << " tidak ditemukan.\n";
        return false;
    }
    Buku* bk = cariKode(b, kodeBk);
    if (bk == nullptr) {
        cout << "!! Buku " << kodeBk << " tidak ditemukan.\n";
        return false;
    }
    if (ang->sedangPinjam >= MAKS_PINJAM) {
        cout << "!! Peminjaman ditolak: batas " << MAKS_PINJAM << " buku sudah tercapai.\n";
        return false;
    }
    if (bk->stok <= 0) {
        cout << "!! Peminjaman ditolak: stok buku " << kodeBk << " habis.\n";
        return false;
    }

    Transaksi tr;
    tr.nomor = t.n + 1;
    tr.idAnggota = idAg;
    tr.kodeBuku = kodeBk;
    tr.tglPinjam = tgl;
    tr.tglKembali = Tanggal{0, 0, 0};
    tr.selesai = false;
    tr.denda = 0;
    tambahTransaksi(t, tr);

    bk->stok--;
    bk->totalDipinjam++;
    ang->sedangPinjam++;

    cout << ">> Berhasil. Nomor transaksi: " << tr.nomor << "\n"
         << ">> Batas kembali: " << formatTanggal(tambahHari(tgl, LAMA_PINJAM))
         << " (" << LAMA_PINJAM << " hari)\n";
    return true;
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl) {
    if (!tanggalValid(tgl)) {
        cout << "!! Tanggal tidak valid.\n";
        return false;
    }
    Transaksi* tr = cariTransaksi(t, nomor);
    if (tr == nullptr) {
        cout << "!! Transaksi nomor " << nomor << " tidak ditemukan.\n";
        return false;
    }
    if (tr->selesai) {
        cout << "!! Transaksi nomor " << nomor << " sudah selesai (buku sudah dikembalikan).\n";
        return false;
    }
    if (selisihHari(tr->tglPinjam, tgl) < 0) {
        cout << "!! Tanggal kembali tidak boleh sebelum tanggal pinjam.\n";
        return false;
    }

    int terlambat = 0, denda = 0;
    hitungDenda(tr->tglPinjam, tgl, terlambat, denda);
    tr->tglKembali = tgl;
    tr->selesai = true;
    tr->denda = denda;

    Buku* bk = cariKode(b, tr->kodeBuku);
    if (bk != nullptr) bk->stok++;
    Anggota* ang = cariAnggota(a, tr->idAnggota);
    if (ang != nullptr && ang->sedangPinjam > 0) ang->sedangPinjam--;

    cout << ">> Buku " << tr->kodeBuku << " dikembalikan.\n";
    if (terlambat > 0)
        cout << ">> Terlambat " << terlambat << " hari. Denda: " << formatRupiah(denda) << "\n";
    else
        cout << ">> Tepat waktu. Tidak ada denda.\n";
    return true;
}

int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) return 0;
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

int totalDendaAnggota(const Transaksi arr[], int n, const string& idAg) {
    if (n <= 0) return 0;
    int ini = (arr[n - 1].idAnggota == idAg) ? arr[n - 1].denda : 0;
    return ini + totalDendaAnggota(arr, n - 1, idAg);
}

int riwayatRekursif(const Transaksi arr[], int idx, int n, const string& idAg) {
    if (idx >= n) return 0;
    int cocok = 0;
    if (arr[idx].idAnggota == idAg) {
        const Transaksi& tr = arr[idx];
        cout << left << setw(6) << tr.nomor << setw(9) << tr.kodeBuku
             << setw(12) << formatTanggal(tr.tglPinjam)
             << setw(12) << (tr.selesai ? formatTanggal(tr.tglKembali) : string("-"))
             << setw(11) << (tr.selesai ? "Selesai" : "Dipinjam")
             << right << setw(10) << formatRupiah(tr.denda) << "\n";
        cocok = 1;
    }
    return cocok + riwayatRekursif(arr, idx + 1, n, idAg);
}

void menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    string idAg = bacaIdAnggota("ID anggota : ");
    string kodeBk = bacaKodeBuku("Kode buku  : ");
    Tanggal tgl = {0, 0, 0};
    if (!bacaTanggal("Tanggal    : ", tgl)) return;
    pinjamBuku(t, b, a, idAg, kodeBk, tgl);
}

static void tampilPinjamanAktif(const DaftarTransaksi& t) {
    int aktif = 0;
    for (int i = 0; i < t.n; i++) {
        const Transaksi& tr = t.data[i];
        if (tr.selesai) continue;
        if (aktif == 0)
            cout << left << setw(6) << "No" << setw(9) << "Buku" << setw(9) << "Anggota"
                 << setw(12) << "Dipinjam" << setw(12) << "Batas" << "\n" << string(48, '-') << "\n";
        cout << left << setw(6) << tr.nomor << setw(9) << tr.kodeBuku << setw(9) << tr.idAnggota
             << setw(12) << formatTanggal(tr.tglPinjam)
             << setw(12) << formatTanggal(tambahHari(tr.tglPinjam, LAMA_PINJAM)) << "\n";
        aktif++;
    }
    if (aktif == 0) cout << ">> Tidak ada buku yang sedang dipinjam.\n";
}

void menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    cout << "Peminjaman yang masih aktif:\n";
    tampilPinjamanAktif(t);
    if (t.n == 0) return;
    int nomor = bacaInt("Nomor transaksi: ", 1, 1000000);
    Tanggal tgl = {0, 0, 0};
    if (!bacaTanggal("Tanggal kembali (hari bulan tahun): ", tgl)) return;
    kembalikanBuku(t, b, a, nomor, tgl);
}

void menuRiwayat(const DaftarTransaksi& t, const DaftarAnggota& a) {
    string idAg = bacaIdAnggota("ID anggota: ");
    const Anggota* ang = cariAnggota(a, idAg);
    if (ang == nullptr) {
        cout << "!! Anggota " << idAg << " tidak ditemukan.\n";
        return;
    }
    cout << "Anggota: " << ang->nama << " (" << ang->prodi << ")\n";
    cout << left << setw(6) << "No" << setw(9) << "Buku" << setw(12) << "Dipinjam"
         << setw(12) << "Kembali" << setw(11) << "Status" << right << setw(10) << "Denda" << "\n"
         << string(60, '-') << "\n";
    int jumlah = riwayatRekursif(t.data, 0, t.n, idAg);
    if (jumlah == 0) cout << ">> Anggota ini belum pernah meminjam.\n";
    cout << ">> Total denda anggota ini      : "
         << formatRupiah(totalDendaAnggota(t.data, t.n, idAg)) << "\n"
         << ">> Total denda seluruh transaksi: "
         << formatRupiah(totalDendaRekursif(t.data, t.n)) << "\n";
}
