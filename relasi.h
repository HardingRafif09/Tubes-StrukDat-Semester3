#ifndef RELASI_H
#define RELASI_H

#include <iostream>
#include <string>
#include "produk.h"
#include "pelanggan.h"

using namespace std;

adrPembelian searchPembelian(ListPembelian L, string kodeProduk);

void tampilPembelianProduk(ListPembelian L, BSTProduk T, string kodeProduk, int &ditemukan);

void deletePembelian(ListPembelian &L, BSTProduk &T, string kodeProduk, bool &berhasil);

void deletePembelianPosisi(
    ListPembelian &L,
    BSTProduk &T,
    int posisi,
    bool &berhasil
);

#endif