
#ifndef RELASI_H
#define RELASI_H

#include <iostream>
#include <string>
#include "produk.h"
#include "pelanggan.h"

using namespace std;

/* ===== ADT RELASI PEMBELIAN (MLL: Pelanggan -> Produk) =====
   Berisi operasi cari dan hapus pada list pembelian milik pelanggan.
   Satu elemen pembelian = satu transaksi.
   Pencarian menggunakan kode produk.
*/

// Mencari pembelian berdasarkan kode produk
adrPembelian searchPembelian(ListPembelian L, string kodeProduk);
/*
   I.S. : L terdefinisi
   F.S. : Mengembalikan alamat pembelian pertama berkode produk
          kodeProduk, atau NULL jika tidak ada.
*/

// Menampilkan pembelian berdasarkan kode produk
void tampilPembelianProduk(
    ListPembelian L,
    BSTProduk T,
    string kodeProduk,
    int &ditemukan
);
/*
   I.S. : L dan T terdefinisi
   F.S. : Semua pembelian berkode produk kodeProduk tercetak.
          ditemukan = banyak pembelian yang tercetak.
*/

// Menghapus pembelian dan mengembalikan stok produk
void deletePembelian(
    ListPembelian &L,
    BSTProduk &T,
    string kodeProduk,
    bool &berhasil
);
/*
   I.S. : L dan T terdefinisi
   F.S. : Jika ditemukan, pembelian pertama berkode produk
          kodeProduk dihapus.
          Stok produk bertambah sebesar jumlah pembelian.
          Transaksi produk berkurang 1.
          berhasil = true.

          Jika tidak ditemukan, data tidak berubah
          dan berhasil = false.
*/

#endif
