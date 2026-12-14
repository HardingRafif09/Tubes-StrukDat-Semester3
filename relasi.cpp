#include "relasi.h"

adrPembelian searchPembelian(ListPembelian L, string kodeProduk) {
    adrPembelian p = L.first;

    while (p != NULL && p->info.kodeProduk != kodeProduk) {
        p = p->next;
    }

    return p;
}

void tampilPembelianProduk(ListPembelian L, BSTProduk T, string kodeProduk, int &ditemukan) {
    adrPembelian p = L.first;
    adrProduk produk = searchProduk(T, kodeProduk);

    ditemukan = 0;

    while (p != NULL) {
        if (p->info.kodeProduk == kodeProduk) {
            ditemukan++;

            cout << ditemukan << ". ";

            if (produk != NULL) {
                cout << produk->info.nama
                     << " | Jenis: " << produk->info.jenis;
            } else {
                cout << "Kode produk: " << kodeProduk;
            }

            cout << endl;
            cout << "   Jumlah: " << p->info.jumlah << endl;
            cout << "   Harga: Rp " << formatRupiah(p->info.hargaBeli) << endl;
            cout << "   Subtotal: Rp "
                 << formatRupiah(p->info.hargaBeli * p->info.jumlah) << endl;
        }

        p = p->next;
    }
}

void deletePembelian(ListPembelian &L, BSTProduk &T, string kodeProduk, bool &berhasil) {
    adrPembelian p = L.first;
    adrPembelian prev = NULL;
    adrProduk produk;

    while (p != NULL && p->info.kodeProduk != kodeProduk) {
        prev = p;
        p = p->next;
    }

    if (p == NULL) {
        berhasil = false;
    } else {
        if (prev == NULL) {
            L.first = p->next;
        } else {
            prev->next = p->next;
        }

        produk = searchProduk(T, kodeProduk);

        if (produk != NULL) {
            produk->info.stok += p->info.jumlah;

            if (produk->info.transaksi > 0) {
                produk->info.transaksi--;
            }
        }

        delete p;
        berhasil = true;
    }
}

void deletePembelianPosisi(
    ListPembelian &L,
    BSTProduk &T,
    int posisi,
    bool &berhasil
) {
    adrPembelian p = L.first;
    adrPembelian prev = NULL;
    adrProduk produk;
    int nomor = 1;

    if (posisi <= 0) {
        berhasil = false;
        return;
    }

    while (p != NULL && nomor < posisi) {
        prev = p;
        p = p->next;
        nomor++;
    }

    if (p == NULL) {
        berhasil = false;
        return;
    }

    if (prev == NULL) {
        L.first = p->next;
    } else {
        prev->next = p->next;
    }

    produk = searchProduk(T, p->info.kodeProduk);

    if (produk != NULL) {
        produk->info.stok += p->info.jumlah;

        if (produk->info.transaksi > 0) {
            produk->info.transaksi--;
        }
    }

    delete p;
    berhasil = true;
}