#include <iostream>
#include <iomanip>
#include "sipus.h"

void inisialisasi(DaftarAnggota& a, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    if (kapasitasAwal > KAPASITAS_AWAL) kapasitasAwal = KAPASITAS_AWAL;
    a.data = new Anggota[kapasitasAwal];
    a.n = 0;
    a.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarAnggota& a) {
    delete[] a.data;
    a.data = nullptr;
    a.n = 0;
    a.kapasitas = 0;
}

static void perbesar(DaftarAnggota& a) {
    int kapasitasBaru = a.kapasitas * 2;
    Anggota* baru = new Anggota[kapasitasBaru];
    for (int i = 0; i < a.n; i++) baru[i] = a.data[i];
    delete[] a.data;
    a.data = baru;
    a.kapasitas = kapasitasBaru;
}

Anggota* cariAnggota(DaftarAnggota& a, const string& id) {
    for (int i = 0; i < a.n; i++) {
        if (a.data[i].id == id) return &a.data[i];
    }
    return nullptr;
}

const Anggota* cariAnggota(const DaftarAnggota& a, const string& id) {
    for (int i = 0; i < a.n; i++) {
        if (a.data[i].id == id) return &a.data[i];
    }
    return nullptr;
}

bool tambahAnggota(DaftarAnggota& a, const Anggota& ang) {
    if (!idAnggotaValid(ang.id)) {
        cout << "!! ID anggota harus berformat AG-xxx (3 angka).\n";
        return false;
    }
    if (ang.nama.empty() || ang.prodi.empty()) {
        cout << "!! Nama dan program studi tidak boleh kosong.\n";
        return false;
    }
    if (ang.sedangPinjam < 0 || ang.sedangPinjam > MAKS_PINJAM) {
        cout << "!! Jumlah pinjaman di luar jangkauan.\n";
        return false;
    }
    if (cariAnggota(a, ang.id) != nullptr) {
        cout << "!! ID anggota " << ang.id << " sudah dipakai.\n";
        return false;
    }
    if (a.n == a.kapasitas) perbesar(a);
    a.data[a.n] = ang;
    a.n++;
    return true;
}

bool ubahAnggota(DaftarAnggota& a, const string& id,
                 const string& namaBaru, const string& prodiBaru) {
    Anggota* ang = cariAnggota(a, id);
    if (ang == nullptr) return false;
    if (namaBaru.empty() || prodiBaru.empty()) return false;
    ang->nama = namaBaru;
    ang->prodi = prodiBaru;
    return true;
}

void tampilAnggota(const DaftarAnggota& a) {
    if (a.n == 0) {
        cout << ">> Belum ada data anggota.\n";
        return;
    }
    cout << left << setw(8) << "ID" << setw(26) << "Nama" << setw(24) << "Program Studi"
         << right << setw(10) << "Dipinjam" << "\n" << string(68, '-') << "\n";
    for (int i = 0; i < a.n; i++) {
        const Anggota& g = a.data[i];
        cout << left << setw(8) << g.id << setw(26) << potong(g.nama, 25)
             << setw(24) << potong(g.prodi, 23)
             << right << setw(10) << g.sedangPinjam << "\n";
    }
    cout << ">> Total " << a.n << " anggota (kapasitas array: " << a.kapasitas << ")\n";
}

static void menuTambah(DaftarAnggota& a) {
    Anggota g;
    g.id = bacaIdAnggota("ID anggota (AG-xxx) : ");
    g.nama = bacaTeks("Nama                : ");
    g.prodi = bacaTeks("Program studi       : ");
    g.sedangPinjam = 0;
    int kapasitasSebelum = a.kapasitas;
    if (tambahAnggota(a, g)) {
        cout << ">> Anggota berhasil ditambahkan.\n";
        if (a.kapasitas != kapasitasSebelum)
            cout << ">> Kapasitas array membesar: " << kapasitasSebelum << " -> " << a.kapasitas << "\n";
    }
}

static void menuUbah(DaftarAnggota& a) {
    string id = bacaIdAnggota("ID anggota yang diubah: ");
    if (cariAnggota(a, id) == nullptr) {
        cout << "!! Anggota " << id << " tidak ditemukan.\n";
        return;
    }
    string nama = bacaTeks("Nama baru          : ");
    string prodi = bacaTeks("Program studi baru : ");
    if (ubahAnggota(a, id, nama, prodi)) cout << ">> Data anggota diperbarui.\n";
}

void menuAnggota(DaftarAnggota& a) {
    int pilihan;
    do {
        cout << "\n--- Kelola Anggota ---\n"
             << "1. Tambah anggota\n2. Ubah anggota\n3. Tampilkan anggota\n0. Kembali\n";
        pilihan = bacaInt("Pilihan: ", 0, 3);
        switch (pilihan) {
            case 1: menuTambah(a); break;
            case 2: menuUbah(a); break;
            case 3: tampilAnggota(a); break;
            default: break;
        }
    } while (pilihan != 0);
}
