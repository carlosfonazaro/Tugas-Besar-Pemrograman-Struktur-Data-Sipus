#!/bin/bash
SRC="util.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp"
g++ -std=c++17 -Wall -Wextra -o sipus main.cpp $SRC && \
g++ -std=c++17 -Wall -Wextra -o uji uji.cpp $SRC && \
echo "Build selesai: ./sipus (program) dan ./uji (pengujian)"
