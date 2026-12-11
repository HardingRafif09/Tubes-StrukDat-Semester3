#ifndef PELANGGAN_H
#define PELANGGAN_H

#include <iostream>
#include <string>
#include "produk.h"
#include "service.h"

using namespace std;

/* ================= PEMBELIAN (CHILD LIST) ================= */

struct infotypePembelian {
    string kodeProduk;
    int jumlah;
    int hargaBeli;
};

typedef struct elmPembelian *adrPembelian;

struct elmPembelian {
    infotypePembelian info;
    adrPembelian next;
};

struct ListPembelian {
    adrPembelian first;
};

/* ================= PELANGGAN (PARENT LIST) ================= */

struct infotypePelanggan {
    string kode;
    string nama;
};

typedef struct elmPelanggan *adrPelanggan;

struct elmPelanggan {
    infotypePelanggan info;
    ListPembelian pembelian;
    ListService service;
    adrPelanggan next;
};

struct ListPelanggan {
    adrPelanggan first;
};

/* ---------- Operasi Pembelian ---------- */
void createListPembelian(ListPembelian &L);
adrPembelian createElmPembelian(infotypePembelian x);
void insertPembelian(ListPembelian &L, infotypePembelian x);
void tampilPembelian(ListPembelian L, BSTProduk T);
void tampilPembelianProduk(ListPembelian L, BSTProduk T, string kodeProduk, int &totalJumlah);
void deletePembelian(ListPembelian &L, BSTProduk &T, string kodeProduk, bool &berhasil);
void deleteAllPembelian(ListPembelian &L);

/* ---------- Operasi Pelanggan ---------- */
void createList(ListPelanggan &L);
adrPelanggan createElmPelanggan(infotypePelanggan x);
bool isEmptyPelanggan(ListPelanggan L);
adrPelanggan searchPelanggan(ListPelanggan L, string kode);
void insertPelanggan(ListPelanggan &L, infotypePelanggan x, bool &berhasil);
void deletePelanggan(ListPelanggan &L, BSTProduk &T, string kode, bool &berhasil);
void tampilPelanggan(ListPelanggan L);

#endif