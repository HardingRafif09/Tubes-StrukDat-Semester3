
#include "relasi.h"

// ================= SEARCH PEMBELIAN =================

adrPembelian searchPembelian(
    ListPembelian L,
    string kodeProduk
) {
    /*
       I.S. : L terdefinisi
       F.S. : Mengembalikan alamat pembelian pertama
              berkode produk kodeProduk, atau NULL.
    */

    adrPembelian p = L.first;

    while (p != NULL && p->info.kodeProduk != kodeProduk) {
        p = p->next;
    }

    return p;
}


// ================= TAMPIL PEMBELIAN PRODUK =================

void tampilPembelianProduk(
    ListPembelian L,
    BSTProduk T,
    string kodeProduk,
    int &ditemukan
) {
    /*
       I.S. : L dan T terdefinisi
       F.S. : Semua pembelian berkode produk kodeProduk
              ditampilkan dan jumlahnya dihitung.
    */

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


// ================= DELETE PEMBELIAN =================

void deletePembelian(
    ListPembelian &L,
    BSTProduk &T,
    string kodeProduk,
    bool &berhasil
) {
    /*
       I.S. : L dan T terdefinisi
       F.S. : Pembelian pertama berkode produk kodeProduk
              dihapus jika ditemukan.
              Stok dikembalikan dan transaksi dikurangi 1.
    */

    adrPembelian p = L.first;
    adrPembelian prev = NULL;
    adrProduk produk;

    // Mencari pembelian berdasarkan kode produk
    while (p != NULL && p->info.kodeProduk != kodeProduk) {
        prev = p;
        p = p->next;
    }

    // Jika pembelian tidak ditemukan
    if (p == NULL) {
        berhasil = false;
    } 
    
    else {

        // Menghapus elemen pertama
        if (prev == NULL) {
            L.first = p->next;
        } 
        
        // Menghapus elemen tengah atau akhir
        else {
            prev->next = p->next;
        }

        // Mencari produk di dalam BST
        produk = searchProduk(T, kodeProduk);

        // Mengembalikan stok dan mengurangi transaksi
        if (produk != NULL) {
            produk->info.stok += p->info.jumlah;
            produk->info.transaksi--;
        }

        // Menghapus elemen pembelian dari memori
        delete p;

        berhasil = true;
    }
}
