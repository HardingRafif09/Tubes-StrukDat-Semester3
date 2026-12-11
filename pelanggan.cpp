
#include "pelanggan.h"
#include "produk.h"
#include "service.h"

using namespace std;


// ==================================================
//              CHILD LIST PEMBELIAN
// ==================================================

// Membuat list pembelian kosong
void createListPembelian(ListPembelian &L) {
    L.first = NULL;
}


// Membuat elemen pembelian baru
adrPembelian createElmPembelian(infotypePembelian x) {
    adrPembelian p = new elmPembelian;

    p->info = x;
    p->next = NULL;

    return p;
}


// Insert First Pembelian
void insertPembelian(ListPembelian &L, infotypePembelian x) {
    adrPembelian baru = createElmPembelian(x);

    baru->next = L.first;
    L.first = baru;
}


// Menampilkan seluruh pembelian pelanggan
void tampilPembelian(ListPembelian L, BSTProduk T) {
    adrPembelian p = L.first;
    adrProduk produk;

    int no = 1;
    int total = 0;

    if (p == NULL) {
        cout << "Belum ada produk yang dibeli.\n";
    } else {

        while (p != NULL) {

            // Mencari informasi produk pada BST
            produk = searchProduk(T, p->info.kodeProduk);

            cout << no << ". ";

            if (produk != NULL) {
                cout << produk->info.nama
                     << " | Jenis: "
                     << produk->info.jenis;
            } else {
                cout << "Kode produk: "
                     << p->info.kodeProduk;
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

            // Menghitung total pembelian
            total += p->info.hargaBeli * p->info.jumlah;

            p = p->next;
            no++;
        }

        cout << "\nTotal pembelian: Rp "
             << formatRupiah(total) << endl;
    }
}


// Menghapus seluruh pembelian
void deleteAllPembelian(ListPembelian &L) {
    adrPembelian p;

    while (L.first != NULL) {
        p = L.first;
        L.first = p->next;

        delete p;
    }
}


// ==================================================
//                 PARENT LIST PELANGGAN
// ==================================================


// Membuat list pelanggan kosong
void createList(ListPelanggan &L) {
    L.first = NULL;
}


// Membuat elemen pelanggan baru
adrPelanggan createElmPelanggan(infotypePelanggan x) {
    adrPelanggan p = new elmPelanggan;

    p->info = x;
    p->next = NULL;

    // Menginisialisasi Child List Pembelian
    createListPembelian(p->pembelian);

    // Menginisialisasi Child List Service
    createListService(p->service);

    return p;
}


// Memeriksa apakah list pelanggan kosong
bool isEmptyPelanggan(ListPelanggan L) {
    return L.first == NULL;
}


// Mencari pelanggan berdasarkan kode
adrPelanggan searchPelanggan(ListPelanggan L, string kode) {
    adrPelanggan p = L.first;

    while (p != NULL && p->info.kode != kode) {
        p = p->next;
    }

    return p;
}


// Insert Last Pelanggan
void insertPelanggan(
    ListPelanggan &L,
    infotypePelanggan x,
    bool &berhasil
) {
    adrPelanggan baru;
    adrPelanggan last;

    // Memeriksa kode pelanggan duplikat
    if (searchPelanggan(L, x.kode) != NULL) {
        berhasil = false;
    } else {

        baru = createElmPelanggan(x);

        // Jika list masih kosong
        if (L.first == NULL) {
            L.first = baru;
        } else {

            // Mencari elemen terakhir
            last = L.first;

            while (last->next != NULL) {
                last = last->next;
            }

            // Menambahkan pelanggan di akhir list
            last->next = baru;
        }

        berhasil = true;
    }
}


// ==================================================
//                  DELETE PELANGGAN
// ==================================================

// Menghapus pelanggan beserta seluruh pembelian
// dan service miliknya.
// Stok produk yang pernah dibeli dikembalikan.

void deletePelanggan(
    ListPelanggan &L,
    BSTProduk &T,
    string kode,
    bool &berhasil
) {
    adrPelanggan p = L.first;
    adrPelanggan prev = NULL;

    adrPembelian b;
    adrProduk produk;

    // Mencari pelanggan berdasarkan kode
    while (p != NULL && p->info.kode != kode) {
        prev = p;
        p = p->next;
    }

    // Jika pelanggan tidak ditemukan
    if (p == NULL) {
        berhasil = false;
    } else {

        // Menghapus pelanggan pertama
        if (prev == NULL) {
            L.first = p->next;
        }

        // Menghapus pelanggan tengah atau akhir
        else {
            prev->next = p->next;
        }

        // Mengakses seluruh pembelian pelanggan
        b = p->pembelian.first;

        while (b != NULL) {

            // Mencari produk pada BST
            produk = searchProduk(T, b->info.kodeProduk);

            if (produk != NULL) {

                // Mengembalikan stok produk
                produk->info.stok += b->info.jumlah;

                // Mengurangi jumlah transaksi produk
                if (produk->info.transaksi > 0) {
                    produk->info.transaksi--;
                }
            }

            b = b->next;
        }

        // Menghapus seluruh Child List Pembelian
        deleteAllPembelian(p->pembelian);

        // Menghapus seluruh Child List Service
        deleteAllService(p->service);

        // Menghapus elemen pelanggan
        delete p;

        berhasil = true;
    }
}


// ==================================================
//                TAMPIL PELANGGAN
// ==================================================

void tampilPelanggan(ListPelanggan L) {
    adrPelanggan p = L.first;

    if (p == NULL) {
        cout << "Data pelanggan masih kosong.\n";
    } else {

        while (p != NULL) {

            cout << p->info.kode
                 << " | "
                 << p->info.nama
                 << endl;

            p = p->next;
        }
    }
}
