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
    p->anggotaNext = nullptr;
    return p;
}
void insertDivisi(List &L, adrDivisi p){
    if(p != nullptr){
        if(L.first != nullptr){
            p->prev = L.last;
            L.last->next = p;
            L.last = p;
        } else {
            L.first = p;
            L.last = p;
        }
    }
}
adrDivisi findDivisi(List &L, string namaDiv){
    adrDivisi p = L.first;
    while(p != nullptr){
        if(p->info.namaDiv == namaDiv){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}
void printAllDivisi(List L){
    adrDivisi p = L.first;
    cout<<"----- DIVISI KEPANITIAAN -----"<<endl;
    while(p!=nullptr){
        cout<<"- "<<p->info.namaDiv<<endl;
        p = p->next;
    }
}
