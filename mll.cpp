#include "header.h"

using namespace std;

void createList(List &L){
    L.first = nullptr;
    L.last = nullptr;
}
adrDivisi createDivisi(string namaDiv){
    adrDivisi p;
    p->info.namaDiv = namaDiv;
    p->next = nullptr;
    p->prev = nullptr;
    p->childNext = nullptr;

    return p;
}
adrAnggota createAnggota(string id,string nama,string jabatan,int angkatan){
    adrAnggota p;
    p->info.id = id;
    p->info.nama = nama;
    p->info.jabatan = jabatan;
    p->info.angkatan = angkatan;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}
void insertDivisi(List &L,adrDivisi p){
    if(p != nullptr){
        if(L.first != nullptr){
            L.first = p;
            L.last = p;
        }else{
            p->prev = L.last;
            L.last->next = p;
            L.last = p;
        }
    }
}
adrDivisi findDivisi(List &L,string namaDiv){
    adrDivisi p = L.first;

    while(p != nullptr){
        if(p->info.namaDiv == namaDiv){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}
