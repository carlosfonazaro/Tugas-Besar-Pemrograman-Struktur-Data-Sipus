# Tugas-Besar-Pemrograman-Struktur-Data-Sipus

SiPus - Sistem Peminjaman Perpustakaan Mini
Tugas Besar Pemrograman dan Struktur Data (C++17)

Kelompok   : [12]
Anggota 1  : [Carlos Fonazaro Marunduri / 260530911058]   (Mahasiswa A - Modul Data)
Anggota 2  : [Moh Ilham Jaya Kusuma / 260530911054]   (Mahasiswa B - Modul Transaksi)
Kelas      : [Pemrograman & Struktur Data]
Repositori : [https://github.com/carlosfonazaro/Tugas-Besar-Pemrograman-Struktur-Data-Sipus.git]

BERKAS
  sipus.h        konstanta, struct, prototipe fungsi
  util.cpp       masukan tervalidasi, konversi huruf, format rupiah   (bersama)
  buku.cpp       F1, F5, F6 + merge sort                              (Mahasiswa A)
  anggota.cpp    F2                                                   (Mahasiswa B)
  transaksi.cpp  F3, F4, F8, perhitungan tanggal dan denda            (Mahasiswa B)
  laporan.cpp    F7 rekap kategori x bulan                            (Mahasiswa B)
  berkas.cpp     simpan/muat data memakai <fstream> (fitur tambahan)  (bersama)
  main.cpp       program utama berbasis menu                          (bersama)
  uji.cpp        61 kasus uji otomatis, pola cek()                    (silang)
  skenario_demo.txt  masukan siap pakai yang menjalankan seluruh menu

KOMPILASI (tanpa error dan tanpa warning)
  Program utama:
    g++ -std=c++17 -Wall -Wextra -o sipus main.cpp util.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp

  Program pengujian:
    g++ -std=c++17 -Wall -Wextra -o uji uji.cpp util.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp

MENJALANKAN
  ./sipus                          (interaktif)
  ./sipus < skenario_demo.txt      (otomatis, seluruh menu)
  ./uji                            (pengujian; keluar dengan kode 0 jika semua lulus)

  Data otomatis dimuat dari dan disimpan ke sipus_data.txt (menu 9 atau saat keluar).
  Hapus berkas itu untuk memulai dari data kosong.

PENGUJIAN MEMORI (AddressSanitizer)
  g++ -std=c++17 -Wall -Wextra -g -fsanitize=address -o uji_asan uji.cpp util.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp
  ./uji_asan

  g++ -std=c++17 -Wall -Wextra -g -fsanitize=address -o sipus_asan main.cpp util.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp
  rm -f sipus_data.txt
  ./sipus_asan < skenario_demo.txt

  Alternatif Valgrind:
  valgrind --leak-check=full ./uji
