
#include "pelanggan.h"
#include "produk.h"
#include "service.h"

using namespace std;

void createListPembelian(ListPembelian &L) {
    L.first = NULL;
}

adrPembelian createElmPembelian(infotypePembelian x) {
    adrPembelian p = new elmPembelian;

    p->info = x;
    p->next = NULL;

    return p;
}

void insertPembelian(ListPembelian &L, infotypePembelian x) {
    adrPembelian baru = createElmPembelian(x);

    baru->next = L.first;
    L.first = baru;
}

void tampilPembelian(ListPembelian L, BSTProduk T) {
    adrPembelian p = L.first;
    adrProduk produk;

    int no = 1;
    int total = 0;

    if (p == NULL) {
        cout << "Belum ada produk yang dibeli.\n";
    } else {
        while (p != NULL) {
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

            total += p->info.hargaBeli * p->info.jumlah;

            p = p->next;
            no++;
        }

        cout << "\nTotal pembelian: Rp "
             << formatRupiah(total) << endl;
    }
}

void deleteAllPembelian(ListPembelian &L) {
    adrPembelian p;

    while (L.first != NULL) {
        p = L.first;
        L.first = p->next;

        delete p;
    }
}

void createList(ListPelanggan &L) {
    L.first = NULL;
}

adrPelanggan createElmPelanggan(infotypePelanggan x) {
    adrPelanggan p = new elmPelanggan;

    p->info.kode = x.kode;
    p->info.nama = x.nama;

    p->info.aktif = true;

    p->next = NULL;

    createListPembelian(p->pembelian);
    createListService(p->service);

    return p;
}

bool isEmptyPelanggan(ListPelanggan L) {
    return L.first == NULL;
}

adrPelanggan searchPelangganSemua(ListPelanggan L, string kode) {
    adrPelanggan p = L.first;

    while (p != NULL && p->info.kode != kode) {
        p = p->next;
    }

    return p;
}

adrPelanggan searchPelanggan(ListPelanggan L, string kode) {
    adrPelanggan p = searchPelangganSemua(L, kode);

    if (p != NULL && p->info.aktif == true) {
        return p;
    }

    return NULL;
}

void insertPelanggan(
    ListPelanggan &L,
    infotypePelanggan x,
    bool &berhasil
) {
    adrPelanggan baru;
    adrPelanggan last;

    if (searchPelangganSemua(L, x.kode) != NULL) {
        berhasil = false;
        return;
    }

    baru = createElmPelanggan(x);

    if (L.first == NULL) {
        L.first = baru;
    } else {
        last = L.first;

        while (last->next != NULL) {
            last = last->next;
        }

        last->next = baru;
    }

    berhasil = true;
}

void deletePelanggan(
    ListPelanggan &L,
    BSTProduk &T,
    string kode,
    bool &berhasil
) {
    (void)T;

    adrPelanggan p = searchPelanggan(L, kode);

    if (p == NULL) {
        berhasil = false;
        return;
    }

    p->info.aktif = false;
    berhasil = true;
}

void tampilPelanggan(ListPelanggan L) {
    adrPelanggan p = L.first;
    bool ada = false;

    while (p != NULL) {
        if (p->info.aktif == true) {
            cout << p->info.kode
                 << " | "
                 << p->info.nama
                 << endl;

            ada = true;
        }

        p = p->next;
    }

    if (!ada) {
        cout << "Data pelanggan aktif masih kosong.\n";
    }
}
