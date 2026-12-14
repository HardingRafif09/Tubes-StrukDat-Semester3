#include <iostream>
#include <string>
#include <cctype>
#include <iomanip>
#include "produk.h"
#include "pelanggan.h"
#include "relasi.h"
#include "service.h"

using namespace std;

string normalisasiKode(string kode) {
    for (int i = 0; i < (int)kode.length(); i++) {
        kode[i] = toupper((unsigned char)kode[i]);
    }

    return kode;
}

void tampilHeaderProduk() {
    cout << "\n========== DAFTAR PRODUK COMPZONE ==========\n\n";

    cout << left
         << setw(7) << "KODE"
         << setw(26) << "NAMA PRODUK"
         << setw(15) << "JENIS"
         << right
         << setw(12) << "TRANSAKSI"
         << setw(17) << "HARGA"
         << setw(7) << "STOK"
         << endl;

    cout << string(84, '-') << endl;
}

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

void isiDataPelanggan(ListPelanggan &L) {
    bool ok;

    infotypePelanggan d[3] = {
        {"C001", "Andi", true},
        {"C002", "Budi", true},
        {"C003", "Caca", true}
    };

    for (int i = 0; i < 3; i++) {
        insertPelanggan(L, d[i], ok);
    }
}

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

bool namaProdukSudahAda(BSTProduk T, const string &nama) {
    string namaDicari = normalisasiKode(nama);

    for (int i = 0; i <= 999; i++) {
        string kode = "P";
        kode += char('0' + (i / 100));
        kode += char('0' + ((i / 10) % 10));
        kode += char('0' + (i % 10));

        adrProduk p = searchProduk(T, kode);

        if (p != NULL &&
            normalisasiKode(p->info.nama) == namaDicari) {
            return true;
        }
    }

    return false;
}

void menuTambahProduk(BSTProduk &T) {
    infotypeProduk x;
    bool ok;
    bool valid;
    bool kodeTersedia = false;

    cout << "\n=== TAMBAH PRODUK ===\n";

    do {
        cout << "Kode produk  : ";
        getline(cin, x.kode);

        x.kode = normalisasiKode(x.kode);

        valid = (x.kode.length() == 4 &&
                 x.kode[0] == 'P' &&
                 isdigit((unsigned char)x.kode[1]) &&
                 isdigit((unsigned char)x.kode[2]) &&
                 isdigit((unsigned char)x.kode[3]));

        if (!valid) {
            cout << "Format kode produk salah! Contoh kode produk: P001\n";
        } else if (searchProduk(T, x.kode) != NULL) {
            cout << "Kode produk sudah digunakan! Contoh kode produk lain: P006\n";
        } else {
            kodeTersedia = true;
        }

    } while (!kodeTersedia);

    do {
        cout << "Nama produk  : ";
        getline(cin, x.nama);

        size_t awal = x.nama.find_first_not_of(" \t");

        if (awal == string::npos) {
            x.nama = "";
        } else {
            size_t akhir = x.nama.find_last_not_of(" \t");
            x.nama = x.nama.substr(awal, akhir - awal + 1);
        }

        valid = !x.nama.empty();
        bool adaHuruf = false;

        for (int i = 0; i < (int)x.nama.length(); i++) {
            unsigned char c = (unsigned char)x.nama[i];

            if (isalpha(c)) {
                adaHuruf = true;
            } else if (!isdigit(c) && c != ' ' &&
                       c != '-' && c != '\'') {
                valid = false;
            }
        }

        if (!valid || !adaHuruf) {
            cout << "Format nama produk salah! Contoh nama produk: Keyboard Mechanical\n";
            valid = false;
        } else if (namaProdukSudahAda(T, x.nama)) {
            cout << "Nama produk sudah digunakan! Contoh nama produk lain: Webcam\n";
            valid = false;
        }

    } while (!valid);

    do {
        cout << "Jenis produk : ";
        getline(cin, x.jenis);

        size_t awal = x.jenis.find_first_not_of(" \t");

        if (awal == string::npos) {
            x.jenis = "";
        } else {
            size_t akhir = x.jenis.find_last_not_of(" \t");
            x.jenis = x.jenis.substr(awal, akhir - awal + 1);
        }

        valid = !x.jenis.empty();
        bool adaHuruf = false;

        for (int i = 0; i < (int)x.jenis.length(); i++) {
            unsigned char c = (unsigned char)x.jenis[i];

            if (isalpha(c)) {
                adaHuruf = true;
            } else if (c != ' ' && c != '-') {
                valid = false;
            }
        }

        if (!valid || !adaHuruf) {
            cout << "Format jenis produk salah! Contoh jenis produk: Aksesoris\n";
            valid = false;
        }

    } while (!valid);

    x.transaksi = 0;

    while (true) {
        cout << "Harga        : ";

        if (cin >> x.harga) {
            if (x.harga >= 0) {
                break;
            }

            cout << "Harga tidak boleh negatif!\n";
        } else {
            cout << "Harga harus berupa angka!\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    while (true) {
        cout << "Stok         : ";

        if (cin >> x.stok) {
            if (x.stok >= 0) {
                break;
            }

            cout << "Stok tidak boleh negatif!\n";
        } else {
            cout << "Stok harus berupa angka!\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    cin.ignore(1000, '\n');

    insertProduk(T, x, ok);

    if (ok) {
        cout << "Produk berhasil ditambahkan.\n";
    } else {
        cout << "Produk gagal ditambahkan.\n";
    }
}

void menuCariProduk(BSTProduk T) {
    string kode;
    adrProduk p;

    cout << "Kode produk : ";
    getline(cin, kode);

    kode = normalisasiKode(kode);

    p = searchProduk(T, kode);

    if (p != NULL) {
        cout << "\n=== HASIL PENCARIAN PRODUK ===\n\n";

        cout << p->info.kode << " | "
             << p->info.nama << " | "
             << p->info.jenis << " | "
             << "Transaksi " << p->info.transaksi << " | "
             << "Rp " << formatRupiah(p->info.harga) << " | "
             << "Stok " << p->info.stok << endl;

    } else {
        cout << "\nProduk tidak ditemukan.\n";
    }
}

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

    if (pilih == 1 || pilih == 2 || pilih == 3) {

        tampilHeaderProduk();

        if (pilih == 1) {
            inOrder(T.root);
        } else if (pilih == 2) {
            preOrder(T.root);
        } else {
            postOrder(T.root);
        }

        cout << string(85, '-') << endl;

    } else {
        cout << "Pilihan tidak valid.\n";
    }
}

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
        tampilHeaderProduk();
        inOrder(T.root);
        cout << string(85, '-') << endl;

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

void menuTambahPelanggan(ListPelanggan &L, BSTProduk &T) {
    infotypePelanggan x;
    adrPelanggan p;
    bool ok;
    bool valid;

    cout << "\n=== TAMBAH PELANGGAN ===\n";

    do {
        cout << "Kode pelanggan: ";
        getline(cin, x.kode);

        x.kode = normalisasiKode(x.kode);

        valid = (x.kode.length() == 4 &&
                 x.kode[0] == 'C' &&
                 isdigit((unsigned char)x.kode[1]) &&
                 isdigit((unsigned char)x.kode[2]) &&
                 isdigit((unsigned char)x.kode[3]));

        if (!valid) {
            cout << "Format kode pelanggan salah! Contoh kode pelanggan: C001\n";
        }

    } while (!valid);

    p = searchPelangganSemua(L, x.kode);

    if (p != NULL) {
        cout << "\nPelanggan sudah pernah terdaftar.\n";
        cout << "Kode pelanggan : " << p->info.kode << endl;
        cout << "Nama pelanggan : " << p->info.nama << endl;

        if (!p->info.aktif) {
            p->info.aktif = true;
            cout << "Pelanggan berhasil diaktifkan kembali.\n";
        }

        cout << "\nMelanjutkan pembelian pelanggan...\n";
        catatPembelian(p, T);

    } else {
        do {
            cout << "Nama pelanggan: ";
            getline(cin, x.nama);

            size_t awal = x.nama.find_first_not_of(" \t");

            if (awal == string::npos) {
                x.nama = "";
            } else {
                size_t akhir = x.nama.find_last_not_of(" \t");
                x.nama = x.nama.substr(awal, akhir - awal + 1);
            }

            valid = !x.nama.empty();
            bool adaHuruf = false;

            for (int i = 0; i < (int)x.nama.length(); i++) {
                unsigned char c = (unsigned char)x.nama[i];

                if (isalpha(c)) {
                    adaHuruf = true;
                } else if (c != ' ' && c != '-' &&
                           c != '\'' && c != '.') {
                    valid = false;
                }
            }

            if (!valid || !adaHuruf) {
                cout << "Format nama pelanggan salah! Contoh nama pelanggan: Adit\n";
                valid = false;
            }

        } while (!valid);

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

void menuCariPelanggan(ListPelanggan L) {
    string kode;
    adrPelanggan p;

    cout << "Kode pelanggan : ";
    getline(cin, kode);

    kode = normalisasiKode(kode);

    p = searchPelangganSemua(L, kode);

    if (p != NULL) {
        cout << "\nPelanggan ditemukan.\n";

        cout << "Kode : " << p->info.kode << endl;
        cout << "Nama : " << p->info.nama << endl;

        if (p->info.aktif) {
            cout << "Status : Aktif\n";
        } else {
            cout << "Status : Diarsipkan\n";
        }
    } else {
        cout << "Pelanggan tidak ditemukan.\n";
    }
}

void menuHapusPelanggan(ListPelanggan &L, BSTProduk &T) {
    string kode;
    bool ok;

    cout << "Kode pelanggan : ";
    getline(cin, kode);

    kode = normalisasiKode(kode);

    deletePelanggan(L, T, kode, ok);

    if (ok) {
        cout << "Pelanggan berhasil diarsipkan.\n";
        cout << "Riwayat pembelian dan service tetap tersimpan.\n";
        cout << "Stok dan jumlah transaksi produk tidak berubah.\n";
    } else {
        cout << "Pelanggan tidak ditemukan atau sudah diarsipkan.\n";
    }
}

void rekapPelanggan(ListPelanggan L, BSTProduk T) {
    adrPelanggan p = L.first;
    bool adaPelanggan = false;

    cout << "\n========== REKAP PELANGGAN ==========\n";

    while (p != NULL) {
        if (p->info.aktif) {
            adaPelanggan = true;

            cout << "Kode pelanggan : "
                 << p->info.kode << endl;

            cout << "Nama pelanggan : "
                 << p->info.nama << endl;

            cout << "------------------------------------\n";
        }

        p = p->next;
    }

    if (!adaPelanggan) {
        cout << "Belum ada data pelanggan aktif.\n";
    }
}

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

void menuCariPembelian(ListPelanggan L, BSTProduk T) {
    string kodePelanggan;
    adrPelanggan p;

    cout << "Kode pelanggan : ";
    getline(cin, kodePelanggan);

    kodePelanggan = normalisasiKode(kodePelanggan);

    p = searchPelangganSemua(L, kodePelanggan);

    if (p == NULL) {
        cout << "Pelanggan tidak ditemukan.\n";
        return;
    }

    cout << "\n========== HASIL PENCARIAN PEMBELIAN ==========\n\n";

    cout << "Kode Pelanggan : "
         << p->info.kode << endl;

    cout << "Nama Pelanggan : "
         << p->info.nama << endl;

    if (p->info.aktif) {
        cout << "Status         : Aktif\n";
    } else {
        cout << "Status         : Diarsipkan\n";
    }

    if (p->pembelian.first == NULL) {
        cout << "\nPelanggan belum memiliki pembelian.\n";
        return;
    }

    cout << "\nDaftar Pembelian:\n";
    tampilPembelian(p->pembelian, T);
}

void menuRekapPembelian(ListPelanggan L, BSTProduk T) {
    adrPelanggan p = L.first;
    bool ada = false;

    cout << "\n========== REKAP PEMBELIAN COMPZONE ==========\n";

    while (p != NULL) {
        if (p->pembelian.first != NULL) {
            ada = true;

            cout << "\nKode Pelanggan : "
                 << p->info.kode << endl;

            cout << "Nama Pelanggan : "
                 << p->info.nama << endl;

            if (p->info.aktif) {
                cout << "Status         : Aktif\n";
            } else {
                cout << "Status         : Diarsipkan\n";
            }

            cout << "\nDaftar Pembelian:\n";
            tampilPembelian(p->pembelian, T);

            cout << "----------------------------------------------\n";
        }

        p = p->next;
    }

    if (!ada) {
        cout << "\nBelum ada data pembelian.\n";
    }
}

void menuHapusPembelian(ListPelanggan &L, BSTProduk &T) {
    string kodePelanggan;

    adrPelanggan p;
    bool ok;
    int nomor;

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

    cout << "\nNomor pembelian yang ingin dihapus: ";
    cin >> nomor;
    cin.ignore(1000, '\n');

    deletePembelianPosisi(
        p->pembelian,
        T,
        nomor,
        ok
    );

    if (ok) {
        cout << "Pembelian berhasil dihapus.\n";
        cout << "Stok produk berhasil dikembalikan.\n";
    } else {
        cout << "Nomor pembelian tidak valid.\n";
    }
}

void menuPembelian(ListPelanggan &L, BSTProduk &T) {
    int pilih;

    do {
        cout << "\n=== KELOLA PEMBELIAN ===\n";
        cout << "1. Cari Pembelian\n";
        cout << "2. Rekap Pembelian\n";
        cout << "3. Hapus Pembelian\n";
        cout << "0. Kembali\n";
        cout << "Pilih : ";

        cin >> pilih;
        cin.ignore(1000, '\n');

        if (pilih == 1) {
            menuCariPembelian(L, T);
        } else if (pilih == 2) {
            menuRekapPembelian(L, T);
        } else if (pilih == 3) {
            menuHapusPembelian(L, T);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilih != 0);
}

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

void menuTampilServicePelanggan(ListPelanggan L) {
    string kodePel;
    adrPelanggan p;

    cout << "Kode pelanggan : ";
    getline(cin, kodePel);

    kodePel = normalisasiKode(kodePel);
    p = searchPelangganSemua(L, kodePel);

    if (p == NULL) {
        cout << "Pelanggan tidak ditemukan.\n";
    } else {
        cout << "\nService milik " << p->info.nama << ":\n";

        if (p->info.aktif) {
            cout << "Status pelanggan: Aktif\n";
        } else {
            cout << "Status pelanggan: Diarsipkan\n";
        }

        tampilService(p->service);
    }
}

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

// PROGRAM UTAMA
int main() {

    BSTProduk T;
    ListPelanggan L;

    int pilih;

    createTree(T);
    createList(L);

    isiDataProduk(T);
    isiDataPelanggan(L);
    isiDataPembelian(L, T);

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