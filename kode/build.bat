@echo off
set SRC=util.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp
g++ -std=c++17 -Wall -Wextra -o sipus.exe main.cpp %SRC%
if errorlevel 1 goto gagal
g++ -std=c++17 -Wall -Wextra -o uji.exe uji.cpp %SRC%
if errorlevel 1 goto gagal
echo Build selesai: sipus.exe (program) dan uji.exe (pengujian)
goto selesai
:gagal
echo Build GAGAL
:selesai
