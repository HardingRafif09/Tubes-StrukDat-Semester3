#ifndef SERVICE_H
#define SERVICE_H

#include <iostream>
#include <string>
using namespace std;

struct infotypeService {
    string kode;        
    string perangkat;   
    string keluhan;     
    int biaya;          
    string status;      
};

typedef struct elmService *adrService;

struct elmService {
    infotypeService info;
    adrService next;
};

struct ListService {
    adrService first;
};
 
void createListService(ListService &L);

adrService createElmService(infotypeService x);

bool isEmptyService(ListService L);

void insertService(ListService &L, infotypeService x, bool &berhasil);

adrService searchService(ListService L, string kode);

void updateStatusService(ListService &L, string kode, string statusBaru, bool &berhasil);

void deleteService(ListService &L, string kode, bool &berhasil);

void deleteAllService(ListService &L);

void tampilService(ListService L);

#endif
