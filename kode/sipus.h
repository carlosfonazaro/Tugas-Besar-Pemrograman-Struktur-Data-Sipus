#ifndef SIPUS_H
#define SIPUS_H
#include <string>
using namespace std;

const int JML_KATEGORI   = 5;
const int JML_BULAN      = 12;
const int MAKS_PINJAM    = 3;
const int DENDA_HARIAN   = 1000;
const int LAMA_PINJAM    = 7;
const int KAPASITAS_AWAL = 4;

extern const string NAMA_KATEGORI[JML_KATEGORI];
extern const string NAMA_BULAN[JML_BULAN];

enum KriteriaUrut { URUT_KODE = 1, URUT_JUDUL = 2, URUT_DIPINJAM = 3 };

struct Tanggal {
    int hari, bulan, tahun;
};

struct Buku {
    string kode;
    string judul;
    string penulis;
    int    kategori;
    int    tahun;
    int    stok;
    int    totalDipinjam;
};

struct Anggota {
    string id;
    string nama;
    string prodi;
    int    sedangPinjam;
};

struct Transaksi {
    int     nomor;
    string  idAnggota;
    string  kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;
    bool    selesai;
    int     denda;
};

struct DaftarBuku {
    Buku* data; int n, kapasitas;
};
struct DaftarAnggota {
    Anggota* data; int n, kapasitas;
};
struct DaftarTransaksi {
    Transaksi* data; int n, kapasitas;
};

string keHurufKecil(const string& s);
string keHurufBesar(const string& s);
string rapikan(const string& s);
string potong(const string& s, size_t maks);
string formatRupiah(int nilai);
bool   parseInt(const string& s, int& hasil);
bool   kodeBukuValid(const string& kode);
bool   idAnggotaValid(const string& id);
bool   inputHabis();
string bacaBaris(const string& prompt);
string bacaTeks(const string& prompt);
int    bacaInt(const string& prompt, int minimum, int maksimum);
string bacaKodeBuku(const string& prompt);
string bacaIdAnggota(const string& prompt);
bool   bacaTanggal(const string& prompt, Tanggal& hasil);

void   inisialisasi(DaftarBuku& d, int kapasitasAwal);
void   bebaskan(DaftarBuku& d);
bool   tambahBuku(DaftarBuku& d, const Buku& b);
bool   hapusBuku(DaftarBuku& d, const string& kode);
Buku*  cariKode(DaftarBuku& d, const string& kode);
const Buku* cariKode(const DaftarBuku& d, const string& kode);
bool   judulMengandung(const string& judul, const string& kata);
void   cariJudul(const DaftarBuku& d, const string& kata);
void   tampilBuku(const DaftarBuku& d);
void   urutkanKode(DaftarBuku& d);
long long urutSederhana(DaftarBuku& d, int kriteria);
long long urutMerge(DaftarBuku& d, int kriteria);
int    binarySearchKode(const Buku arr[], int kiri,
                        int kanan, const string& kode);
void   menuBuku(DaftarBuku& d, const DaftarTransaksi& t);
void   menuCari(DaftarBuku& d);

void     inisialisasi(DaftarAnggota& a, int kapasitasAwal);
void     bebaskan(DaftarAnggota& a);
bool     tambahAnggota(DaftarAnggota& a, const Anggota& ang);
bool     ubahAnggota(DaftarAnggota& a, const string& id,
                     const string& namaBaru, const string& prodiBaru);
Anggota* cariAnggota(DaftarAnggota& a, const string& id);
const Anggota* cariAnggota(const DaftarAnggota& a, const string& id);
void     tampilAnggota(const DaftarAnggota& a);
void     menuAnggota(DaftarAnggota& a);

void   inisialisasi(DaftarTransaksi& t, int kapasitasAwal);
void   bebaskan(DaftarTransaksi& t);
void   tambahTransaksi(DaftarTransaksi& t, const Transaksi& tr);
Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor);
bool   bukuMasihDipinjam(const DaftarTransaksi& t, const string& kodeBuku);
bool   pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                  DaftarAnggota& a, const string& idAg,
                  const string& kodeBk, const Tanggal& tgl);
bool   kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                      DaftarAnggota& a, int nomor,
                      const Tanggal& tgl);
bool   tanggalValid(const Tanggal& tgl);
Tanggal tambahHari(const Tanggal& tgl, int jumlah);
string formatTanggal(const Tanggal& tgl);
int    selisihHari(const Tanggal& awal,
                   const Tanggal& akhir);
void   hitungDenda(const Tanggal& pinjam, const Tanggal& kembali,
                   int& hariTerlambat, int& denda);
int    totalDendaRekursif(const Transaksi arr[], int n);
int    totalDendaAnggota(const Transaksi arr[], int n, const string& idAg);
int    riwayatRekursif(const Transaksi arr[], int idx, int n, const string& idAg);
void   menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a);
void   menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a);
void   menuRiwayat(const DaftarTransaksi& t, const DaftarAnggota& a);

void   isiRekap(const DaftarTransaksi& t,
                const DaftarBuku& b, int rekap[][JML_BULAN]);
void   isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
                int rekap[][JML_BULAN], int tahun);
void   tampilRekap(const int rekap[][JML_BULAN],
                   const string namaKategori[]);
void   menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b);

bool   simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                  const DaftarTransaksi& t, const string& namaBerkas);
bool   muatData(DaftarBuku& b, DaftarAnggota& a,
                DaftarTransaksi& t, const string& namaBerkas);

#endif
