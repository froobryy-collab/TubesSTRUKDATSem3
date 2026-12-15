#include "header.h"

using namespace std;

void createList(List &L){
    L.first = nullptr;
    L.last = nullptr;
}
adrDivisi createDivisi(string namaDiv){
    adrDivisi p = new elmDivisi;
    p->info.namaDiv = namaDiv;
    p->next = nullptr;
    p->prev = nullptr;
    p->childAnggota = nullptr;

    return p;
}
void insertDivisi(List &L,adrDivisi p){
    if(p!=nullptr){
        if(L.first!=nullptr){
            p->prev = L.last;
            L.last->next = p;
            L.last = p;
        } else {
            L.first = p;
            L.last = p;
        }
    }
}
adrDivisi findDivisi(List &L,string namaDiv){
    adrDivisi p = L.first;
    while(p!=nullptr){
        if(p->info.namaDiv == namaDiv){
            return p;
        }
        p = p->next;
    }
    return p;
}
void printDivisi(List L){
    adrDivisi p = L.first;
    cout<<"-----Divisi Kepanitiaan Code Breaker-----"<<endl;
    while(p!=nullptr){
        cout<<"- "<<p->info.namaDiv<<endl;
        p = p->next;
    }
}



adrAnggota createAnggota(string id,string nama,string jabatan,int angkatan){
    adrAnggota p = new elmAnggota;
    p->info.id = id;
    p->info.nama = nama;
    p->info.jabatan = jabatan;
    p->info.angkatan = angkatan;
    p->next = nullptr;
    p->prev = nullptr;
    p->childAnak = nullptr;
    return p;
}


