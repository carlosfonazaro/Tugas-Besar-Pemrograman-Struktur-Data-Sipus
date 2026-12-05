#include <iostream>
#include <sstream>
#include <cctype>
#include "sipus.h"

const string NAMA_KATEGORI[JML_KATEGORI] = {
    "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"
};
const string NAMA_BULAN[JML_BULAN] = {
    "Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
    "Jul", "Agu", "Sep", "Okt", "Nov", "Des"
};

static bool g_inputHabis = false;

bool inputHabis() {
    return g_inputHabis;
}

string keHurufKecil(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); i++)
        hasil[i] = (char)tolower((unsigned char)hasil[i]);
    return hasil;
}

string keHurufBesar(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); i++)
        hasil[i] = (char)toupper((unsigned char)hasil[i]);
    return hasil;
}

string rapikan(const string& s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r\n");
    return s.substr(awal, akhir - awal + 1);
}

string potong(const string& s, size_t maks) {
    if (s.size() <= maks) return s;
    return s.substr(0, maks - 2) + "..";
}

string formatRupiah(int nilai) {
    string digit = to_string(nilai);
    string hasil;
    int hitung = 0;
    for (int i = (int)digit.size() - 1; i >= 0; i--) {
        hasil.insert(hasil.begin(), digit[i]);
        hitung++;
        if (hitung % 3 == 0 && i > 0) hasil.insert(hasil.begin(), '.');
    }
    return "Rp" + hasil;
}

bool parseInt(const string& s, int& hasil) {
    if (s.empty() || s.size() > 9) return false;
    size_t i = (s[0] == '-') ? 1 : 0;
    if (i == s.size()) return false;
    for (size_t k = i; k < s.size(); k++)
        if (!isdigit((unsigned char)s[k])) return false;
    hasil = stoi(s);
    return true;
}

static bool formatKode(const string& s, const string& awalan) {
    if (s.size() != awalan.size() + 3) return false;
    if (s.compare(0, awalan.size(), awalan) != 0) return false;
    for (size_t i = awalan.size(); i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

bool kodeBukuValid(const string& kode)  { return formatKode(kode, "BK-"); }
bool idAnggotaValid(const string& id)   { return formatKode(id, "AG-"); }

string bacaBaris(const string& prompt) {
    cout << prompt;
    string baris;
    if (!getline(cin, baris)) {
        g_inputHabis = true;
        return "";
    }
    return rapikan(baris);
}

string bacaTeks(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt);
        if (g_inputHabis) return "";
        if (s.empty()) {
            cout << "!! Isian tidak boleh kosong.\n";
            continue;
        }

        for (size_t i = 0; i < s.size(); i++)
            if (s[i] == '|') s[i] = '/';
        return s;
    }
}

int bacaInt(const string& prompt, int minimum, int maksimum) {
    while (true) {
        string s = bacaBaris(prompt);
        if (g_inputHabis) return minimum;
        int nilai = 0;
        if (parseInt(s, nilai) && nilai >= minimum && nilai <= maksimum)
            return nilai;
        cout << "!! Masukan harus bilangan bulat antara "
             << minimum << " dan " << maksimum << ".\n";
    }
}

string bacaKodeBuku(const string& prompt) {
    while (true) {
        string s = keHurufBesar(bacaBaris(prompt));
        if (g_inputHabis) return "";
        if (kodeBukuValid(s)) return s;
        cout << "!! Kode buku harus berformat BK-xxx (3 angka), contoh: BK-001.\n";
    }
}

string bacaIdAnggota(const string& prompt) {
    while (true) {
        string s = keHurufBesar(bacaBaris(prompt));
        if (g_inputHabis) return "";
        if (idAnggotaValid(s)) return s;
        cout << "!! ID anggota harus berformat AG-xxx (3 angka), contoh: AG-001.\n";
    }
}

bool bacaTanggal(const string& prompt, Tanggal& hasil) {
    while (true) {
        string baris = bacaBaris(prompt);
        if (g_inputHabis) return false;
        istringstream iss(baris);
        Tanggal t = {0, 0, 0};
        string sisa;
        if ((iss >> t.hari >> t.bulan >> t.tahun) && !(iss >> sisa) && tanggalValid(t)) {
            hasil = t;
            return true;
        }
        cout << "!! Tulis: hari bulan tahun (contoh: 3 11 2026) dan harus tanggal yang valid.\n";
    }
}
