#include <iostream>
#include <cstdio>
#include "sipus.h"

int lulus = 0, gagal = 0;
void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

static bool sama(const Tanggal& t, int h, int b, int th) {
    return t.hari == h && t.bulan == b && t.tahun == th;
}

int main() {

    DaftarBuku d;
    inisialisasi(d, 2);
    tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
    tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
    tambahBuku(d, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0});
    cek(d.n == 3 && d.kapasitas >= 3, "F1 array membesar");
    Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, ganda), "F1 kode ganda ditolak");
    cek(!tambahBuku(d, {"XX-999", "Salah", "Salah", 0, 2020, 1, 0}), "F1 format kode salah ditolak");
    cek(!tambahBuku(d, {"BK-009", "Stok", "Negatif", 0, 2020, -1, 0}), "F1 stok negatif ditolak");
    cek(!tambahBuku(d, {"BK-009", "Kategori", "Luar", 9, 2020, 1, 0}), "F1 kategori di luar jangkauan ditolak");
    cek(d.n == 3, "F1 data yang ditolak tidak masuk array");
    Buku* p = cariKode(d, "BK-001");
    cek(p != nullptr && p->judul == "Algoritma", "F1 cariKode menemukan buku");
    cek(cariKode(d, "BK-404") == nullptr, "F1 cariKode kode tidak ada -> nullptr");

    cek(judulMengandung("Struktur Data", "DATA"), "F5 cari judul tidak peka huruf besar/kecil");
    cek(!judulMengandung("Struktur Data", "jaringan"), "F5 cari judul tidak cocok");

    urutkanKode(d);
    cek(d.data[0].kode == "BK-001" && d.data[1].kode == "BK-002" && d.data[2].kode == "BK-003",
        "F6 urutkanKode (insertion sort manual)");
    int pos = binarySearchKode(d.data, 0, d.n - 1, "BK-003");
    cek(pos == 2, "F5 binary search rekursif ketemu");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-404") == -1, "F5 binary search kode tidak ada");
    cek(binarySearchKode(d.data, 0, -1, "BK-001") == -1, "F5 binary search array kosong");

    d.data[0].totalDipinjam = 5;
    d.data[1].totalDipinjam = 9;
    d.data[2].totalDipinjam = 2;
    urutSederhana(d, URUT_DIPINJAM);
    cek(d.data[0].kode == "BK-002" && d.data[2].kode == "BK-003", "F6 urut jumlah dipinjam (terbanyak dulu)");
    urutSederhana(d, URUT_JUDUL);
    cek(d.data[0].judul == "Algoritma" && d.data[2].judul == "Struktur Data", "F6 urut judul");

    DaftarBuku e;
    inisialisasi(e, 4);
    const char* kode[8] = {"BK-008", "BK-003", "BK-006", "BK-001", "BK-007", "BK-002", "BK-005", "BK-004"};
    for (int i = 0; i < 8; i++) tambahBuku(e, {kode[i], "Judul", "Penulis", 0, 2020, 1, 0});
    cek(e.n == 8 && e.kapasitas >= 8, "F1 array membesar dua kali (4 -> 8)");
    DaftarBuku f;
    inisialisasi(f, 4);
    for (int i = 0; i < 8; i++) tambahBuku(f, e.data[i]);
    long long bandingInsertion = urutSederhana(e, URUT_KODE);
    long long bandingMerge = urutMerge(f, URUT_KODE);
    bool sebanding = true;
    for (int i = 0; i < 8; i++)
        if (e.data[i].kode != f.data[i].kode) sebanding = false;
    cek(sebanding && f.data[0].kode == "BK-001" && f.data[7].kode == "BK-008", "F6 merge sort = insertion sort");
    cek(bandingInsertion > 0 && bandingMerge > 0 && bandingMerge <= bandingInsertion,
        "F6 merge sort tidak lebih banyak membandingkan");
    bebaskan(e);
    bebaskan(f);

    DaftarAnggota a;
    inisialisasi(a, 2);
    tambahAnggota(a, {"AG-001", "Carlos", "Teknologi Informasi", 0});
    tambahAnggota(a, {"AG-002", "Dewi", "Sistem Informasi", 0});
    tambahAnggota(a, {"AG-003", "Eko", "Teknik Komputer", 0});
    cek(a.n == 3 && a.kapasitas >= 3, "F2 array anggota membesar");
    cek(!tambahAnggota(a, {"AG-001", "Ganda", "Prodi", 0}), "F2 ID anggota ganda ditolak");
    cek(!tambahAnggota(a, {"A-1", "Salah", "Prodi", 0}), "F2 format ID salah ditolak");
    cek(ubahAnggota(a, "AG-002", "Dewi Lestari", "Informatika")
        && cariAnggota(a, "AG-002")->nama == "Dewi Lestari", "F2 ubah anggota");
    cek(!ubahAnggota(a, "AG-404", "X", "Y"), "F2 ubah anggota tidak ada ditolak");

    DaftarBuku b;
    inisialisasi(b, 4);
    tambahBuku(b, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
    tambahBuku(b, {"BK-002", "Basis Data", "Sari", 1, 2022, 5, 0});
    tambahBuku(b, {"BK-003", "Pemrograman C++", "Wati", 0, 2024, 5, 0});
    tambahBuku(b, {"BK-004", "Jaringan", "Rudi", 2, 2021, 5, 0});
    tambahBuku(b, {"BK-005", "Kalkulus", "Ani", 3, 2020, 5, 0});
    DaftarAnggota ag;
    inisialisasi(ag, 4);
    tambahAnggota(ag, {"AG-001", "Carlos", "Teknologi Informasi", 0});
    tambahAnggota(ag, {"AG-002", "Dewi", "Sistem Informasi", 0});
    DaftarTransaksi t;
    inisialisasi(t, 2);

    Tanggal p1 = {1, 11, 2026};
    cek(pinjamBuku(t, b, ag, "AG-001", "BK-002", p1), "F3 pinjam berhasil");
    cek(cariKode(b, "BK-002")->stok == 4 && cariAnggota(ag, "AG-001")->sedangPinjam == 1 && t.n == 1,
        "F3 stok, jumlah pinjaman, dan transaksi terbarui");
    pinjamBuku(t, b, ag, "AG-001", "BK-003", p1);
    pinjamBuku(t, b, ag, "AG-001", "BK-004", p1);
    cek(t.n == 3 && t.kapasitas >= 3, "F3 array transaksi membesar");
    cek(!pinjamBuku(t, b, ag, "AG-001", "BK-005", p1), "F3 pinjam buku ke-4 ditolak (batas 3)");
    cek(pinjamBuku(t, b, ag, "AG-002", "BK-001", p1) && cariKode(b, "BK-001")->stok == 0, "F3 pinjam stok terakhir");
    cek(!pinjamBuku(t, b, ag, "AG-002", "BK-001", p1), "F3 pinjam stok 0 ditolak");
    cek(!pinjamBuku(t, b, ag, "AG-099", "BK-002", p1), "F3 anggota tidak ada ditolak");
    cek(!pinjamBuku(t, b, ag, "AG-002", "BK-999", p1), "F3 buku tidak ada ditolak");
    cek(!pinjamBuku(t, b, ag, "AG-002", "BK-002", Tanggal{31, 2, 2026}), "F3 tanggal tidak valid ditolak");
    cek(t.n == 4, "F3 peminjaman yang ditolak tidak membuat transaksi");

    cek(kembalikanBuku(t, b, ag, 1, Tanggal{8, 11, 2026}) && t.data[0].denda == 0,
        "F4 kembali tepat waktu (hari ke-7), denda 0");
    cek(cariKode(b, "BK-002")->stok == 5 && cariAnggota(ag, "AG-001")->sedangPinjam == 2,
        "F4 stok dan jumlah pinjaman pulih");
    cek(kembalikanBuku(t, b, ag, 2, Tanggal{11, 11, 2026}) && t.data[1].denda == 3000,
        "F4 terlambat 3 hari, denda Rp3.000");
    cek(!kembalikanBuku(t, b, ag, 2, Tanggal{12, 11, 2026}), "F4 kembali dua kali ditolak");
    cek(!kembalikanBuku(t, b, ag, 99, Tanggal{12, 11, 2026}), "F4 nomor transaksi tidak ada ditolak");
    cek(!kembalikanBuku(t, b, ag, 3, Tanggal{31, 10, 2026}), "F4 tanggal kembali sebelum tanggal pinjam ditolak");
    int terlambat = -1, denda = -1;
    hitungDenda(Tanggal{1, 12, 2026}, Tanggal{20, 12, 2026}, terlambat, denda);
    cek(terlambat == 12 && denda == 12000, "F4 hitungDenda (parameter keluaran)");

    cek(selisihHari(Tanggal{28, 2, 2024}, Tanggal{1, 3, 2024}) == 2, "Tanggal: tahun kabisat 2024");
    cek(selisihHari(Tanggal{28, 2, 2023}, Tanggal{1, 3, 2023}) == 1, "Tanggal: bukan tahun kabisat");
    cek(selisihHari(Tanggal{31, 12, 2025}, Tanggal{1, 1, 2026}) == 1, "Tanggal: lintas tahun");
    cek(sama(tambahHari(Tanggal{3, 11, 2026}, 7), 10, 11, 2026), "Tanggal: batas kembali 3/11 + 7 hari");
    cek(sama(tambahHari(Tanggal{28, 12, 2026}, 7), 4, 1, 2027), "Tanggal: tambahHari lintas tahun");

    cek(totalDendaRekursif(t.data, t.n) == 3000, "F8 total denda rekursif");
    cek(totalDendaRekursif(t.data, 0) == 0, "F8 total denda array kosong = 0");
    cek(totalDendaAnggota(t.data, t.n, "AG-001") == 3000 && totalDendaAnggota(t.data, t.n, "AG-002") == 0,
        "F8 total denda per anggota");
    cek(riwayatRekursif(t.data, 0, t.n, "AG-001") == 3, "F8 riwayat rekursif anggota AG-001 (3 transaksi)");
    cek(bukuMasihDipinjam(t, "BK-004") && !bukuMasihDipinjam(t, "BK-002"),
        "Aturan: buku yang masih dipinjam terdeteksi (tidak boleh dihapus)");

    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap, 2026);

    cek(rekap[0][10] == 2 && rekap[1][10] == 1 && rekap[2][10] == 1 && rekap[3][10] == 0,
        "F7 rekap kategori x bulan benar");
    int totalRekap = 0;
    for (int k = 0; k < JML_KATEGORI; k++)
        for (int m = 0; m < JML_BULAN; m++) totalRekap += rekap[k][m];
    cek(totalRekap == 4, "F7 total seluruh sel rekap = jumlah transaksi");
    isiRekap(t, b, rekap, 2025);
    cek(rekap[0][10] == 0, "F7 rekap tahun lain kosong");
    isiRekap(t, b, rekap);
    cek(rekap[0][10] == 2, "F7 rekap semua tahun");

    const string berkasUji = "uji_data_sementara.txt";
    cek(simpanData(b, ag, t, berkasUji), "Berkas: simpanData berhasil");
    DaftarBuku b2; DaftarAnggota a2; DaftarTransaksi t2;
    inisialisasi(b2, 4); inisialisasi(a2, 4); inisialisasi(t2, 4);
    cek(muatData(b2, a2, t2, berkasUji), "Berkas: muatData berhasil");
    cek(b2.n == b.n && a2.n == ag.n && t2.n == t.n, "Berkas: jumlah record sama setelah dimuat");
    cek(t2.data[1].denda == 3000 && t2.data[1].selesai && !t2.data[2].selesai
        && cariKode(b2, "BK-002")->judul == "Basis Data", "Berkas: isi record sama setelah dimuat");
    cek(!muatData(b2, a2, t2, "berkas_yang_tidak_ada.txt"), "Berkas: berkas tidak ada ditolak");
    remove(berkasUji.c_str());
    bebaskan(b2); bebaskan(a2); bebaskan(t2);

    bebaskan(d); bebaskan(a); bebaskan(b); bebaskan(ag); bebaskan(t);
    cek(d.data == nullptr && t.data == nullptr, "memori dibebaskan");

    cout << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}
