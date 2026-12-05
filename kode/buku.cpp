#include <iostream>
#include <iomanip>
#include "sipus.h"

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    if (kapasitasAwal > KAPASITAS_AWAL) kapasitasAwal = KAPASITAS_AWAL;
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesar(DaftarBuku& d) {
    int kapasitasBaru = d.kapasitas * 2;
    Buku* baru = new Buku[kapasitasBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapasitasBaru;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!kodeBukuValid(b.kode)) {
        cout << "!! Kode buku harus berformat BK-xxx (3 angka).\n";
        return false;
    }
    if (b.judul.empty() || b.penulis.empty()) {
        cout << "!! Judul dan penulis tidak boleh kosong.\n";
        return false;
    }
    if (b.kategori < 0 || b.kategori >= JML_KATEGORI) {
        cout << "!! Kategori di luar jangkauan.\n";
        return false;
    }
    if (b.tahun < 1900 || b.tahun > 2100) {
        cout << "!! Tahun terbit harus antara 1900 dan 2100.\n";
        return false;
    }
    if (b.stok < 0) {
        cout << "!! Stok tidak boleh negatif.\n";
        return false;
    }
    if (cariKode(d, b.kode) != nullptr) {
        cout << "!! Kode buku " << b.kode << " sudah dipakai.\n";
        return false;
    }
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n] = b;
    d.n++;
    return true;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    int pos = -1;
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) { pos = i; break; }
    }
    if (pos == -1) return false;
    for (int i = pos; i < d.n - 1; i++) d.data[i] = d.data[i + 1];
    d.n--;
    return true;
}

Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) return &d.data[i];
    }
    return nullptr;
}

const Buku* cariKode(const DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) return &d.data[i];
    }
    return nullptr;
}

static void cetakHeaderBuku() {
    cout << left << setw(8) << "Kode" << setw(28) << "Judul" << setw(18) << "Penulis"
         << setw(13) << "Kategori" << setw(7) << "Tahun"
         << right << setw(6) << "Stok" << setw(10) << "Dipinjam" << "\n"
         << string(90, '-') << "\n";
}

static void cetakBarisBuku(const Buku& b) {
    cout << left << setw(8) << b.kode << setw(28) << potong(b.judul, 27)
         << setw(18) << potong(b.penulis, 17) << setw(13) << NAMA_KATEGORI[b.kategori]
         << setw(7) << b.tahun
         << right << setw(6) << b.stok << setw(10) << b.totalDipinjam << "\n";
}

void tampilBuku(const DaftarBuku& d) {
    if (d.n == 0) {
        cout << ">> Belum ada data buku.\n";
        return;
    }
    cetakHeaderBuku();
    for (int i = 0; i < d.n; i++) cetakBarisBuku(d.data[i]);
    cout << ">> Total " << d.n << " judul (kapasitas array: " << d.kapasitas << ")\n";
}

bool judulMengandung(const string& judul, const string& kata) {
    return keHurufKecil(judul).find(keHurufKecil(kata)) != string::npos;
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    int ditemukan = 0;
    for (int i = 0; i < d.n; i++) {
        if (judulMengandung(d.data[i].judul, kata)) {
            if (ditemukan == 0) cetakHeaderBuku();
            cetakBarisBuku(d.data[i]);
            ditemukan++;
        }
    }
    if (ditemukan == 0) cout << ">> Tidak ada judul yang mengandung \"" << kata << "\".\n";
    else cout << ">> Ditemukan " << ditemukan << " buku.\n";
}

int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) return -1;
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;
    if (kode < arr[tengah].kode)
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

static bool lebihAwal(const Buku& a, const Buku& b, int kriteria, long long& banding) {
    banding++;
    switch (kriteria) {
        case URUT_JUDUL:    return keHurufKecil(a.judul) < keHurufKecil(b.judul);
        case URUT_DIPINJAM: return a.totalDipinjam > b.totalDipinjam;
        default:            return a.kode < b.kode;
    }
}

static void tukar(Buku& a, Buku& b) {
    Buku sementara = a;
    a = b;
    b = sementara;
}

long long urutSederhana(DaftarBuku& d, int kriteria) {
    long long banding = 0;
    for (int i = 1; i < d.n; i++) {
        int j = i;
        while (j > 0 && lebihAwal(d.data[j], d.data[j - 1], kriteria, banding)) {
            tukar(d.data[j], d.data[j - 1]);
            j--;
        }
    }
    return banding;
}

void urutkanKode(DaftarBuku& d) {
    urutSederhana(d, URUT_KODE);
}

static void gabung(Buku arr[], Buku bantu[], int kiri, int tengah, int kanan,
                   int kriteria, long long& banding) {
    int i = kiri, j = tengah + 1, k = kiri;
    while (i <= tengah && j <= kanan) {
        if (lebihAwal(arr[j], arr[i], kriteria, banding)) bantu[k++] = arr[j++];
        else bantu[k++] = arr[i++];
    }
    while (i <= tengah) bantu[k++] = arr[i++];
    while (j <= kanan)  bantu[k++] = arr[j++];
    for (int x = kiri; x <= kanan; x++) arr[x] = bantu[x];
}

static void mergeSortRek(Buku arr[], Buku bantu[], int kiri, int kanan,
                         int kriteria, long long& banding) {
    if (kiri >= kanan) return;
    int tengah = (kiri + kanan) / 2;
    mergeSortRek(arr, bantu, kiri, tengah, kriteria, banding);
    mergeSortRek(arr, bantu, tengah + 1, kanan, kriteria, banding);
    gabung(arr, bantu, kiri, tengah, kanan, kriteria, banding);
}

long long urutMerge(DaftarBuku& d, int kriteria) {
    long long banding = 0;
    if (d.n < 2) return 0;
    Buku* bantu = new Buku[d.n];
    mergeSortRek(d.data, bantu, 0, d.n - 1, kriteria, banding);
    delete[] bantu;
    return banding;
}

static int bacaKategori() {
    cout << "Kategori:";
    for (int i = 0; i < JML_KATEGORI; i++) cout << "  " << (i + 1) << ". " << NAMA_KATEGORI[i];
    cout << "\n";
    return bacaInt("Pilih kategori (1-5): ", 1, JML_KATEGORI) - 1;
}

static void menuTambah(DaftarBuku& d) {
    Buku b;
    b.kode = bacaKodeBuku("Kode buku (BK-xxx) : ");
    b.judul = bacaTeks("Judul              : ");
    b.penulis = bacaTeks("Penulis            : ");
    b.kategori = bacaKategori();
    b.tahun = bacaInt("Tahun terbit       : ", 1900, 2100);
    b.stok = bacaInt("Stok               : ", 0, 10000);
    b.totalDipinjam = 0;
    int kapasitasSebelum = d.kapasitas;
    if (tambahBuku(d, b)) {
        cout << ">> Buku berhasil ditambahkan.\n";
        if (d.kapasitas != kapasitasSebelum)
            cout << ">> Kapasitas array membesar: " << kapasitasSebelum << " -> " << d.kapasitas << "\n";
    }
}

static void menuUbah(DaftarBuku& d) {
    string kode = bacaKodeBuku("Kode buku yang diubah: ");
    Buku* b = cariKode(d, kode);
    if (b == nullptr) {
        cout << "!! Buku " << kode << " tidak ditemukan.\n";
        return;
    }
    cout << "Data saat ini:\n";
    cetakHeaderBuku();
    cetakBarisBuku(*b);
    b->judul = bacaTeks("Judul baru   : ");
    b->penulis = bacaTeks("Penulis baru : ");
    b->kategori = bacaKategori();
    b->tahun = bacaInt("Tahun baru   : ", 1900, 2100);
    b->stok = bacaInt("Stok baru    : ", 0, 10000);
    cout << ">> Data buku diperbarui.\n";
}

static void menuHapus(DaftarBuku& d, const DaftarTransaksi& t) {
    string kode = bacaKodeBuku("Kode buku yang dihapus: ");
    if (cariKode(d, kode) == nullptr) {
        cout << "!! Buku " << kode << " tidak ditemukan.\n";
    } else if (bukuMasihDipinjam(t, kode)) {
        cout << "!! Buku masih dipinjam, tidak boleh dihapus.\n";
    } else if (hapusBuku(d, kode)) {
        cout << ">> Buku " << kode << " dihapus.\n";
    }
}

static void menuUrut(DaftarBuku& d) {
    if (d.n < 2) {
        cout << "!! Minimal ada 2 buku agar bisa diurutkan.\n";
        return;
    }
    cout << "Urutkan berdasarkan: 1. Kode  2. Judul  3. Jumlah dipinjam (terbanyak)\n";
    int kriteria = bacaInt("Pilihan: ", 1, 3);

    DaftarBuku salinan;
    salinan.data = new Buku[d.n];
    salinan.n = d.n;
    salinan.kapasitas = d.n;
    for (int i = 0; i < d.n; i++) salinan.data[i] = d.data[i];
    long long bandingSederhana = urutSederhana(salinan, kriteria);
    bebaskan(salinan);

    long long bandingMerge = urutMerge(d, kriteria);
    cout << ">> Berhasil diurutkan.\n"
         << "   Perbandingan insertion sort : " << bandingSederhana << "\n"
         << "   Perbandingan merge sort     : " << bandingMerge << "\n";
    tampilBuku(d);
}

void menuBuku(DaftarBuku& d, const DaftarTransaksi& t) {
    int pilihan;
    do {
        cout << "\n--- Kelola Buku ---\n"
             << "1. Tambah buku\n2. Ubah buku\n3. Hapus buku\n"
             << "4. Tampilkan buku\n5. Urutkan buku\n0. Kembali\n";
        pilihan = bacaInt("Pilihan: ", 0, 5);
        switch (pilihan) {
            case 1: menuTambah(d); break;
            case 2: menuUbah(d); break;
            case 3: menuHapus(d, t); break;
            case 4: tampilBuku(d); break;
            case 5: menuUrut(d); break;
            default: break;
        }
    } while (pilihan != 0);
}

void menuCari(DaftarBuku& d) {
    cout << "\n--- Cari Buku ---\n1. Berdasarkan potongan judul\n2. Berdasarkan kode\n";
    int pilihan = bacaInt("Pilihan: ", 1, 2);
    if (pilihan == 1) {
        string kata = bacaTeks("Kata kunci judul: ");
        cariJudul(d, kata);
    } else {
        string kode = keHurufBesar(bacaBaris("Kode buku: "));
        urutkanKode(d);
        int pos = binarySearchKode(d.data, 0, d.n - 1, kode);
        if (pos < 0) {
            cout << ">> Buku dengan kode " << kode << " tidak ditemukan.\n";
        } else {
            cetakHeaderBuku();
            cetakBarisBuku(d.data[pos]);
        }
    }
}
