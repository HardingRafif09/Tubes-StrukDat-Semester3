
#include "relasi.h"

/* ================= SEARCH PEMBELIAN ================= */

adrPembelian searchPembelian(
    ListPembelian L,
    string kodeProduk
) {
    adrPembelian p = L.first;

    while (p != NULL && p->info.kodeProduk != kodeProduk) {
        p = p->next;
    }

    return p;
}

/* ================= TAMPIL PEMBELIAN PRODUK ================= */

void tampilPembelianProduk(
    ListPembelian L,
    BSTProduk T,
    string kodeProduk,
    int &ditemukan
) {
    adrPembelian p = L.first;
    adrProduk produk = searchProduk(T, kodeProduk);

    ditemukan = 0;

    while (p != NULL) {
        if (p->info.kodeProduk == kodeProduk) {
            ditemukan++;

            cout << ditemukan << ". ";

            if (produk != NULL) {
                cout << produk->info.nama
                     << " | Jenis: "
                     << produk->info.jenis;
            } else {
                cout << "Kode produk: " << kodeProduk;
            }

            cout << endl;

            cout << "   Jumlah: "
                 << p->info.jumlah << endl;

            cout << "   Harga: Rp "
                 << formatRupiah(p->info.hargaBeli)
                 << endl;

            cout << "   Subtotal: Rp "
                 << formatRupiah(
                     p->info.hargaBeli * p->info.jumlah
                 ) << endl;
        }

        p = p->next;
    }
}

/* ================= DELETE PEMBELIAN ================= */

void deletePembelian(
    ListPembelian &L,
    BSTProduk &T,
    string kodeProduk,
    bool &berhasil
) {
    adrPembelian p = L.first;
    adrPembelian prev = NULL;
    adrProduk produk;

    // Mencari pembelian
    while (p != NULL && p->info.kodeProduk != kodeProduk) {
        prev = p;
        p = p->next;
    }

    if (p == NULL) {
        berhasil = false;
        return;
    }

    // Menghapus elemen pertama
    if (prev == NULL) {
        L.first = p->next;
    } else {
        // Menghapus elemen tengah atau akhir
        prev->next = p->next;
    }

    // Mengembalikan stok produk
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
