
#include <iostream>
#include <string>
#include <cctype>
#include "produk.h"
#include "pelanggan.h"
#include "relasi.h"
#include "service.h"

using namespace std;


// ==================================================
//             NORMALISASI HURUF KODE
// ==================================================

// Mengubah kode menjadi huruf kapital
// agar input besar dan kecil dianggap sama.
string normalisasiKode(string kode) {

    for (int i = 0; i < (int)kode.length(); i++) {
        kode[i] = toupper((unsigned char)kode[i]);
    }

    return kode;
}


// ==================================================
//                    DATA AWAL
// ==================================================

// DATA PRODUK AWAL

void isiDataProduk(BSTProduk &T) {
    bool ok;

    infotypeProduk d[5] = {
        {"P003", "RAM 16GB", "Komponen", 0, 650000, 20},
        {"P001", "Keyboard Mechanical", "Aksesoris", 0, 450000, 15},
        {"P005", "Monitor 24 Inch", "Display", 0, 1500000, 8},
        {"P002", "Mouse Gaming", "Aksesoris", 0, 250000, 25},
        {"P004", "SSD 1TB", "Komponen", 0, 1200000, 12}
    };

    for (int i = 0; i < 5; i++) {
        insertProduk(T, d[i], ok);
    }
}


// DATA PELANGGAN AWAL

void isiDataPelanggan(ListPelanggan &L) {
    bool ok;

    infotypePelanggan d[3] = {
        {"C001", "Andi"},
        {"C002", "Budi"},
        {"C003", "Caca"}
    };

    for (int i = 0; i < 3; i++) {
        insertPelanggan(L, d[i], ok);
    }
}


// DATA PEMBELIAN AWAL

void isiDataPembelian(ListPelanggan &L, BSTProduk &T) {

    struct DataPembelian {
        string kodePelanggan;
        string kodeProduk;
        int jumlah;
    };

    DataPembelian data[6] = {
        {"C001", "P001", 1},
        {"C001", "P002", 2},
        {"C002", "P005", 1},
        {"C002", "P004", 1},
        {"C003", "P003", 2},
        {"C003", "P002", 1}
    };

    adrPelanggan pelanggan;
    adrProduk produk;
    infotypePembelian beli;

    for (int i = 0; i < 6; i++) {

        pelanggan = searchPelanggan(
            L, data[i].kodePelanggan
        );

        produk = searchProduk(
            T, data[i].kodeProduk
        );

        if (pelanggan != NULL && produk != NULL) {

            if (data[i].jumlah > 0 &&
                produk->info.stok >= data[i].jumlah) {

                beli.kodeProduk = produk->info.kode;
                beli.jumlah = data[i].jumlah;
                beli.hargaBeli = produk->info.harga;

                insertPembelian(
                    pelanggan->pembelian, beli
                );

                produk->info.stok -= data[i].jumlah;
                produk->info.transaksi++;
            }
        }
    }
}


// ==================================================
//                    MENU PRODUK
// ==================================================

// TAMBAH PRODUK

void menuTambahProduk(BSTProduk &T) {
    infotypeProduk x;
    bool ok;

    cout << "\n=== TAMBAH PRODUK ===\n";

    cout << "Kode produk  : ";
    getline(cin, x.kode);

    x.kode = normalisasiKode(x.kode);

    cout << "Nama produk  : ";
    getline(cin, x.nama);

    cout << "Jenis produk : ";
    getline(cin, x.jenis);

    x.transaksi = 0;

    cout << "Harga        : ";
    cin >> x.harga;

    cout << "Stok         : ";
    cin >> x.stok;
    cin.ignore(1000, '\n');

    if (x.harga < 0 || x.stok < 0) {
        cout << "Harga atau stok tidak valid.\n";
        return;
    }

    insertProduk(T, x, ok);

    if (ok) {
        cout << "Produk berhasil ditambahkan.\n";
    } else {
        cout << "Kode produk sudah digunakan.\n";
    }
}


// CARI PRODUK

void menuCariProduk(BSTProduk T) {
    string kode;
    adrProduk p;

    cout << "Kode produk : ";
    getline(cin, kode);

    kode = normalisasiKode(kode);

    p = searchProduk(T, kode);

    if (p != NULL) {
        tampilProduk(p);
    } else {
        cout << "Produk tidak ditemukan.\n";
    }
}


// HAPUS PRODUK

void menuHapusProduk(BSTProduk &T) {
    string kode;
    adrProduk p;
    bool ok;

    cout << "Kode produk : ";
    getline(cin, kode);

    kode = normalisasiKode(kode);

    p = searchProduk(T, kode);

    if (p == NULL) {
        cout << "Produk tidak ditemukan.\n";
    } else if (p->info.transaksi > 0) {
        cout << "Produk memiliki riwayat pembelian.\n";
    } else {
        deleteProduk(T, kode, ok);

        if (ok) {
            cout << "Produk berhasil dihapus.\n";
        }
    }
}


// TAMPIL PRODUK

void menuTampilProduk(BSTProduk T) {
    int pilih;

    if (isEmpty(T)) {
        cout << "Data produk masih kosong.\n";
        return;
    }

    cout << "1. InOrder\n";
    cout << "2. PreOrder\n";
    cout << "3. PostOrder\n";
    cout << "Pilih : ";

    cin >> pilih;
    cin.ignore(1000, '\n');

    if (pilih == 1) {
        inOrder(T.root);
    } else if (pilih == 2) {
        preOrder(T.root);
    } else if (pilih == 3) {
        postOrder(T.root);
    } else {
        cout << "Pilihan tidak valid.\n";
    }
}


// MENU KELOLA PRODUK

void menuProduk(BSTProduk &T) {
    int pilih;

    do {
        cout << "\n=== KELOLA PRODUK ===\n";
        cout << "1. Tambah Produk\n";
        cout << "2. Cari Produk\n";
        cout << "3. Hapus Produk\n";
        cout << "4. Tampilkan Produk\n";
        cout << "0. Kembali\n";
        cout << "Pilih : ";

        cin >> pilih;
        cin.ignore(1000, '\n');

        if (pilih == 1) {
            menuTambahProduk(T);
        } else if (pilih == 2) {
            menuCariProduk(T);
        } else if (pilih == 3) {
            menuHapusProduk(T);
        } else if (pilih == 4) {
            menuTampilProduk(T);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilih != 0);
}


// ==================================================
//                   MENU PELANGGAN
// ==================================================


// MENCATAT PEMBELIAN

void catatPembelian(adrPelanggan p, BSTProduk &T) {
    infotypePembelian beli;
    adrProduk produk;

    string kodeProduk;
    int jumlah;
    char lagi;

    if (isEmpty(T)) {
        cout << "Data produk masih kosong.\n";
        return;
    }

    do {
        cout << "\n=== DAFTAR PRODUK ===\n";
        inOrder(T.root);

        cout << "\nKode produk yang dibeli : ";
        getline(cin, kodeProduk);

        kodeProduk = normalisasiKode(kodeProduk);

        produk = searchProduk(T, kodeProduk);

        if (produk == NULL) {
            cout << "Produk tidak ditemukan.\n";
        } else {

            cout << "Nama produk  : "
                 << produk->info.nama << endl;

            cout << "Jenis produk : "
                 << produk->info.jenis << endl;

            cout << "Harga        : Rp "
                 << formatRupiah(produk->info.harga) << endl;

            cout << "Stok         : "
                 << produk->info.stok << endl;

            cout << "Jumlah beli  : ";
            cin >> jumlah;
            cin.ignore(1000, '\n');

            if (jumlah <= 0) {
                cout << "Jumlah pembelian tidak valid.\n";
            } else if (jumlah > produk->info.stok) {
                cout << "Stok tidak mencukupi.\n";
            } else {

                beli.kodeProduk = produk->info.kode;
                beli.jumlah = jumlah;
                beli.hargaBeli = produk->info.harga;

                insertPembelian(p->pembelian, beli);

                produk->info.stok -= jumlah;
                produk->info.transaksi++;

                cout << "\nPembelian berhasil dicatat.\n";

                cout << "Subtotal : Rp "
                     << formatRupiah(beli.hargaBeli * jumlah)
                     << endl;
            }
        }

        cout << "\nTambah produk lagi? (y/n) : ";
        cin >> lagi;
        cin.ignore(1000, '\n');

    } while (lagi == 'y' || lagi == 'Y');
}


// TAMBAH PELANGGAN / PEMBELIAN PELANGGAN LAMA

void menuTambahPelanggan(ListPelanggan &L, BSTProduk &T) {
    infotypePelanggan x;
    adrPelanggan p;
    bool ok;

    cout << "\n=== TAMBAH PELANGGAN ===\n";

    cout << "Kode pelanggan : ";
    getline(cin, x.kode);

    x.kode = normalisasiKode(x.kode);

    p = searchPelanggan(L, x.kode);

    if (p != NULL) {

        cout << "\nPelanggan sudah terdaftar.\n";

        cout << "Kode pelanggan : "
             << p->info.kode << endl;

        cout << "Nama pelanggan : "
             << p->info.nama << endl;

        cout << "\nMelanjutkan pembelian pelanggan lama...\n";

        catatPembelian(p, T);

    } else {

        cout << "Nama pelanggan : ";
        getline(cin, x.nama);

        insertPelanggan(L, x, ok);

        if (ok) {
            cout << "\nPelanggan berhasil ditambahkan.\n";

            p = searchPelanggan(L, x.kode);

            catatPembelian(p, T);

        } else {
            cout << "Pelanggan gagal ditambahkan.\n";
        }
    }
}


// CARI PELANGGAN

void menuCariPelanggan(ListPelanggan L) {
    string kode;
    adrPelanggan p;

    cout << "Kode pelanggan : ";
    getline(cin, kode);

    kode = normalisasiKode(kode);

    p = searchPelanggan(L, kode);

    if (p != NULL) {
        cout << "\nPelanggan ditemukan.\n";

        cout << "Kode : "
             << p->info.kode << endl;

        cout << "Nama : "
             << p->info.nama << endl;
    } else {
        cout << "Pelanggan tidak ditemukan.\n";
    }
}


// HAPUS PELANGGAN

void menuHapusPelanggan(ListPelanggan &L, BSTProduk &T) {
    string kode;
    bool ok;

    cout << "Kode pelanggan : ";
    getline(cin, kode);

    kode = normalisasiKode(kode);

    deletePelanggan(L, T, kode, ok);

    if (ok) {
        cout << "Pelanggan berhasil dihapus.\n";
        cout << "Stok produk berhasil dikembalikan.\n";
    } else {
        cout << "Pelanggan tidak ditemukan.\n";
    }
}


// REKAP PELANGGAN

void rekapPelanggan(ListPelanggan L, BSTProduk T) {
    adrPelanggan p = L.first;
    bool adaPembelian = false;

    cout << "\n========== REKAP PELANGGAN ==========\n";

    while (p != NULL) {

        if (p->pembelian.first != NULL) {

            adaPembelian = true;

            cout << "\nKode pelanggan : "
                 << p->info.kode << endl;

            cout << "Nama pelanggan : "
                 << p->info.nama << endl;

            cout << "\nProduk yang dibeli:\n";

            tampilPembelian(p->pembelian, T);

            cout << "------------------------------------\n";
        }

        p = p->next;
    }

    if (!adaPembelian) {
        cout << "Belum ada pelanggan yang melakukan pembelian.\n";
    }
}


// MENU KELOLA PELANGGAN

void menuPelanggan(ListPelanggan &L, BSTProduk &T) {
    int pilih;

    do {
        cout << "\n=== KELOLA PELANGGAN ===\n";
        cout << "1. Tambah Pelanggan\n";
        cout << "2. Cari Pelanggan\n";
        cout << "3. Hapus Pelanggan\n";
        cout << "4. Rekap Pelanggan\n";
        cout << "0. Kembali\n";
        cout << "Pilih : ";

        cin >> pilih;
        cin.ignore(1000, '\n');

        if (pilih == 1) {
            menuTambahPelanggan(L, T);
        } else if (pilih == 2) {
            menuCariPelanggan(L);
        } else if (pilih == 3) {
            menuHapusPelanggan(L, T);
        } else if (pilih == 4) {
            rekapPelanggan(L, T);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilih != 0);
}


// ==================================================
//                   MENU PEMBELIAN
// ==================================================


// CARI PEMBELIAN

void menuCariPembelian(ListPelanggan L, BSTProduk T) {
    string kodePelanggan, kodeProduk;

    adrPelanggan p;
    int ditemukan = 0;

    cout << "Kode pelanggan : ";
    getline(cin, kodePelanggan);

    kodePelanggan = normalisasiKode(kodePelanggan);

    p = searchPelanggan(L, kodePelanggan);

    if (p == NULL) {
        cout << "Pelanggan tidak ditemukan.\n";
    } else {

        cout << "Kode produk : ";
        getline(cin, kodeProduk);

        kodeProduk = normalisasiKode(kodeProduk);

        tampilPembelianProduk(
            p->pembelian,
            T,
            kodeProduk,
            ditemukan
        );

        if (ditemukan == 0) {
            cout << "Pembelian tidak ditemukan.\n";
        }
    }
}


// HAPUS PEMBELIAN

void menuHapusPembelian(ListPelanggan &L, BSTProduk &T) {
    string kodePelanggan, kodeProduk;

    adrPelanggan p;
    bool ok;

    cout << "Kode pelanggan : ";
    getline(cin, kodePelanggan);

    kodePelanggan = normalisasiKode(kodePelanggan);

    p = searchPelanggan(L, kodePelanggan);

    if (p == NULL) {
        cout << "Pelanggan tidak ditemukan.\n";
        return;
    }

    if (p->pembelian.first == NULL) {
        cout << "Pelanggan belum memiliki pembelian.\n";
        return;
    }

    cout << "\nPembelian milik "
         << p->info.nama << ":\n";

    tampilPembelian(p->pembelian, T);

    cout << "\nKode produk yang dihapus : ";
    getline(cin, kodeProduk);

    kodeProduk = normalisasiKode(kodeProduk);

    deletePembelian(
        p->pembelian,
        T,
        kodeProduk,
        ok
    );

    if (ok) {
        cout << "Pembelian berhasil dihapus.\n";
        cout << "Stok produk berhasil dikembalikan.\n";
    } else {
        cout << "Pembelian tidak ditemukan.\n";
    }
}


// MENU KELOLA PEMBELIAN

void menuPembelian(ListPelanggan &L, BSTProduk &T) {
    int pilih;

    do {
        cout << "\n=== KELOLA PEMBELIAN ===\n";
        cout << "1. Cari Pembelian\n";
        cout << "2. Hapus Pembelian\n";
        cout << "0. Kembali\n";
        cout << "Pilih : ";

        cin >> pilih;
        cin.ignore(1000, '\n');

        if (pilih == 1) {
            menuCariPembelian(L, T);
        } else if (pilih == 2) {
            menuHapusPembelian(L, T);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilih != 0);
}


// ==================================================
//                     MENU SERVICE
// ==================================================


// TAMBAH SERVICE

void menuTambahService(ListPelanggan &L) {
    int jenisPelanggan;

    string kodePel;

    adrPelanggan p = NULL;

    infotypePelanggan pelBaru;
    infotypeService x;

    bool ok;

    cout << "\n=== TAMBAH DATA SERVICE ===\n";
    cout << "1. Pelanggan Baru\n";
    cout << "2. Pelanggan Lama\n";
    cout << "Pilih : ";

    cin >> jenisPelanggan;
    cin.ignore(1000, '\n');

    if (jenisPelanggan == 1) {

        cout << "Kode pelanggan baru : ";
        getline(cin, pelBaru.kode);

        pelBaru.kode = normalisasiKode(pelBaru.kode);

        cout << "Nama pelanggan baru : ";
        getline(cin, pelBaru.nama);

        insertPelanggan(L, pelBaru, ok);

        if (!ok) {
            cout << "Kode pelanggan sudah terdaftar.\n";
            return;
        }

        p = searchPelanggan(L, pelBaru.kode);

    } else if (jenisPelanggan == 2) {

        cout << "Kode pelanggan : ";
        getline(cin, kodePel);

        kodePel = normalisasiKode(kodePel);

        p = searchPelanggan(L, kodePel);

        if (p == NULL) {
            cout << "Pelanggan tidak ditemukan.\n";
            return;
        }

        cout << "Nama pelanggan : "
             << p->info.nama << endl;

    } else {
        cout << "Pilihan tidak valid.\n";
        return;
    }

    cout << "\nKode service : ";
    getline(cin, x.kode);

    x.kode = normalisasiKode(x.kode);

    cout << "Perangkat    : ";
    getline(cin, x.perangkat);

    cout << "Keluhan      : ";
    getline(cin, x.keluhan);

    cout << "Biaya        : ";
    cin >> x.biaya;
    cin.ignore(1000, '\n');

    if (x.biaya < 0) {
        cout << "Biaya tidak valid.\n";
        return;
    }

    x.status = "Diterima";

    insertService(p->service, x, ok);

    if (ok) {
        cout << "Data service berhasil ditambahkan.\n";
    } else {
        cout << "Kode service sudah ada.\n";
    }
}


// TAMPIL SERVICE PELANGGAN

void menuTampilServicePelanggan(ListPelanggan L) {
    string kodePel;

    adrPelanggan p;

    cout << "Kode pelanggan : ";
    getline(cin, kodePel);

    kodePel = normalisasiKode(kodePel);

    p = searchPelanggan(L, kodePel);

    if (p == NULL) {
        cout << "Pelanggan tidak ditemukan.\n";
    } else {

        cout << "\nService milik "
             << p->info.nama << ":\n";

        tampilService(p->service);
    }
}


// TAMPIL SEMUA SERVICE

void menuTampilSemuaService(ListPelanggan L) {
    adrPelanggan p = L.first;
    bool ada = false;

    cout << "\n=== DAFTAR SEMUA SERVICE ===\n";

    while (p != NULL) {

        if (!isEmptyService(p->service)) {

            cout << "\nPelanggan : "
                 << p->info.kode << " - "
                 << p->info.nama << endl;

            tampilService(p->service);

            cout << "------------------------------------\n";

            ada = true;
        }

        p = p->next;
    }

    if (!ada) {
        cout << "Belum ada data service.\n";
    }
}


// UPDATE STATUS SERVICE

void menuUpdateStatusService(ListPelanggan &L) {
    string kodePel, kodeSrv, statusBaru;

    adrPelanggan p;

    int pilihStatus;
    bool ok;

    cout << "Kode pelanggan : ";
    getline(cin, kodePel);

    kodePel = normalisasiKode(kodePel);

    p = searchPelanggan(L, kodePel);

    if (p == NULL) {
        cout << "Pelanggan tidak ditemukan.\n";
        return;
    }

    if (isEmptyService(p->service)) {
        cout << "Belum ada data service.\n";
        return;
    }

    cout << "\nService milik "
         << p->info.nama << ":\n";

    tampilService(p->service);

    cout << "\nKode service yang diubah : ";
    getline(cin, kodeSrv);

    kodeSrv = normalisasiKode(kodeSrv);

    cout << "\nStatus baru:\n";
    cout << "1. Diterima\n";
    cout << "2. Diproses\n";
    cout << "3. Selesai\n";
    cout << "Pilih : ";

    cin >> pilihStatus;
    cin.ignore(1000, '\n');

    if (pilihStatus == 1) {
        statusBaru = "Diterima";
    } else if (pilihStatus == 2) {
        statusBaru = "Diproses";
    } else if (pilihStatus == 3) {
        statusBaru = "Selesai";
    } else {
        cout << "Pilihan tidak valid.\n";
        return;
    }

    updateStatusService(
        p->service,
        kodeSrv,
        statusBaru,
        ok
    );

    if (ok) {
        cout << "Status service berhasil diperbarui.\n";
    } else {
        cout << "Kode service tidak ditemukan.\n";
    }
}


// HAPUS SERVICE

void menuHapusService(ListPelanggan &L) {
    string kodePel, kodeSrv;

    adrPelanggan p;
    bool ok;

    cout << "Kode pelanggan : ";
    getline(cin, kodePel);

    kodePel = normalisasiKode(kodePel);

    p = searchPelanggan(L, kodePel);

    if (p == NULL) {
        cout << "Pelanggan tidak ditemukan.\n";
        return;
    }

    if (isEmptyService(p->service)) {
        cout << "Belum ada data service.\n";
        return;
    }

    cout << "\nService milik "
         << p->info.nama << ":\n";

    tampilService(p->service);

    cout << "\nKode service yang dihapus : ";
    getline(cin, kodeSrv);

    kodeSrv = normalisasiKode(kodeSrv);

    deleteService(p->service, kodeSrv, ok);

    if (ok) {
        cout << "Service berhasil dihapus.\n";
    } else {
        cout << "Kode service tidak ditemukan.\n";
    }
}


// MENU KELOLA SERVICE

void menuService(ListPelanggan &L) {
    int pilih;

    do {
        cout << "\n=== KELOLA SERVICE ===\n";
        cout << "1. Tambah Service\n";
        cout << "2. Tampilkan Service Pelanggan\n";
        cout << "3. Tampilkan Semua Service\n";
        cout << "4. Update Status Service\n";
        cout << "5. Hapus Service\n";
        cout << "0. Kembali\n";
        cout << "Pilih : ";

        cin >> pilih;
        cin.ignore(1000, '\n');

        if (pilih == 1) {
            menuTambahService(L);
        } else if (pilih == 2) {
            menuTampilServicePelanggan(L);
        } else if (pilih == 3) {
            menuTampilSemuaService(L);
        } else if (pilih == 4) {
            menuUpdateStatusService(L);
        } else if (pilih == 5) {
            menuHapusService(L);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilih != 0);
}


// ==================================================
//                    PROGRAM UTAMA
// ==================================================

int main() {

    BSTProduk T;
    ListPelanggan L;

    int pilih;

    // Membuat ADT kosong
    createTree(T);
    createList(L);

    // Memasukkan data awal
    isiDataProduk(T);
    isiDataPelanggan(L);
    isiDataPembelian(L, T);


    // MENU UTAMA

    do {

        cout << "\n===== TOKO KOMPUTER COMPZONE =====\n";
        cout << "1. Kelola Produk\n";
        cout << "2. Kelola Pelanggan\n";
        cout << "3. Kelola Pembelian\n";
        cout << "4. Kelola Service\n";
        cout << "0. Keluar\n";

        cout << "Pilih menu : ";

        cin >> pilih;
        cin.ignore(1000, '\n');

        if (pilih == 1) {
            menuProduk(T);

        } else if (pilih == 2) {
            menuPelanggan(L, T);

        } else if (pilih == 3) {
            menuPembelian(L, T);

        } else if (pilih == 4) {
            menuService(L);

        } else if (pilih != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilih != 0);


    // MEMBERSIHKAN MEMORI

    while (L.first != NULL) {

        adrPelanggan p = L.first;

        L.first = p->next;

        deleteAllPembelian(p->pembelian);
        deleteAllService(p->service);

        delete p;
    }

    cout << "\nProgram selesai.\n";

    return 0;
}
