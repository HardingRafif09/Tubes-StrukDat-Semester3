#include "service.h"
#include "produk.h"   // dipakai untuk formatRupiah (titik ribuan)

void createListService(ListService &L) {
    L.first = NULL;
}

adrService createElmService(infotypeService x) {
    adrService p = new elmService;
    p->info = x;
    p->next = NULL;
    return p;
}

bool isEmptyService(ListService L) {
    return L.first == NULL;
}

adrService searchService(ListService L, string kode) {
    adrService p = L.first;
    while (p != NULL && p->info.kode != kode) {
        p = p->next;
    }
    return p;
}

void insertService(ListService &L, infotypeService x, bool &berhasil) {
    adrService baru;
    if (searchService(L, x.kode) != NULL) {
        berhasil = false;            
    } else {
        baru = createElmService(x);
        baru->next = L.first;        
        L.first = baru;
        berhasil = true;
    }
}

void updateStatusService(ListService &L, string kode, string statusBaru, bool &berhasil) {
    adrService p = searchService(L, kode);
    if (p == NULL) {
        berhasil = false;
    } else {
        p->info.status = statusBaru;
        berhasil = true;
    }
}

void deleteService(ListService &L, string kode, bool &berhasil) {
    adrService p = L.first;
    adrService prev = NULL;
    while (p != NULL && p->info.kode != kode) {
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
        delete p;
        berhasil = true;
    }
}

void deleteAllService(ListService &L) {
    adrService p;
    while (L.first != NULL) {
        p = L.first;
        L.first = p->next;
        delete p;
    }
}

void tampilService(ListService L) {
    adrService p = L.first;
    if (p == NULL) {
        cout << "Belum ada data service.\n";
    } else {
        while (p != NULL) {
            cout << p->info.kode << " | " << p->info.perangkat << " | "
                 << p->info.keluhan << " | Rp " << formatRupiah(p->info.biaya)
                 << " | " << p->info.status << endl;
            p = p->next;
        }
    }
}
