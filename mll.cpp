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
    if(p != nullptr){
        if(L.first== nullptr){
            L.first = p;
            L.last = p;
        } else {
            p->prev = L.last;
            L.last->next = p;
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
    return nullptr;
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
adrAnggota findAnggota(adrDivisi p,string id){
    if(p==nullptr){
        return nullptr;
    }
    adrAnggota q = p->childAnggota;
    while(q!=nullptr){
        if(q->info.id==id){
            return q;
        }
        q = q->next;
    }
    return nullptr;
}
void insertAnggota(List &L,string namaDiv,adrAnggota q){
     if (q == nullptr) {
        return;
    }

    adrDivisi p = findDivisi(L, namaDiv);

    if (p == nullptr) {
        cout << "Divisi tidak ditemukan" << endl;
        delete q;
        return;
    }

    if (p->childAnggota == nullptr) {
        p->childAnggota = q;
    } else {
        adrAnggota last = p->childAnggota;

        while (last->next != nullptr) {
            last = last->next;
        }

        last->next = q;
        q->prev = last;
    }
}
void printAnggota(List L,string namaDiv){
    adrDivisi p = findDivisi(L,namaDiv);
    if(p == nullptr){
        cout<<"Divisi tidak ditemukan"<<endl;
        return;
    }
    adrAnggota q = p->childAnggota;
    cout<<"-----Daftar Anggota Divisi "<<namaDiv<<"-----"<<endl;
    if(q == nullptr){
        cout<<"- Belum ada anggota"<<endl;
        return;
    }
    while(q!=nullptr){
        cout<<"- "<<q->info.nama<<"("<<q->info.id<<")"<<endl;
        q = q->next;
    }
}
