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

adrAnggota createAnggota(string id,string nama,string jabatan,string angkatan){
    adrAnggota q = new elmAnggota;
    q->info.idAng = id;
    q->info.namaAng = nama;
    q->info.jabatanAng = jabatan;
    q->info.angkatan = angkatan;
    q->next = nullptr;
    q->prev = nullptr;
    q->anakNext = nullptr;
    return q;
}
void insertAnggota(List &L,string namaDiv,adrAnggota q){
    if(q==nullptr){
        return;
    }
    adrDivisi p = findDivisi(L,namaDiv);
    if(p==nullptr){
        cout<<"Divisi "<<namaDiv<<" tidak ditemukan"<<endl;
        delete q;
        return;
    }
    if(findAnggota(p,q->info.idAng)!=nullptr){
        cout<<"anggota dengan id ("<<q->info.idAng<<") sudah ada"<<endl;
        delete q;
        return;
    }
    if(p->anggotaNext==nullptr){
        p->anggotaNext = q;
    } else {
        adrAnggota last = p->anggotaNext;
        while(last->next!=nullptr){
            last = last->next;
        }
        last->next = q;
        q->prev = last;
    }
}
adrAnggota findAnggota(adrDivisi p,string id){
    if(p==nullptr){
        return nullptr;
    }
    adrAnggota q = p->anggotaNext;
    while(q!=nullptr){
        if(q->info.idAng==id){
            return q;
        }
        q = q->next;
    }
    return nullptr;
}
void deleteAnggota(List &L,string namaDiv,string id){
    adrDivisi p = findDivisi(L,namaDiv);
    if(p==nullptr){
        cout<<"Divisi "<<namaDiv<<" tidak ditemukan"<<endl;
        return;
    }
    adrAnggota q = findAnggota(p,id);
    if(q==nullptr){
        cout<<"Anggota dengan id "<<id<<" tidak ditemukan"<<endl;
        return;
    }
    adrAnak r = q->anakNext;
    while(r!=nullptr){
        adrAnak hapus = r;
        r = r->next;
        delete hapus;
    }
    q->anakNext = nullptr;
    if(q==p->anggotaNext){
        p->anggotaNext = q->next;
        if(p->anggotaNext!=nullptr){
            p->anggotaNext->prev=nullptr;
        }
    } else {
        q->prev->next = q->next;
        if(q->next!=nullptr){
            q->next->prev = q->prev;
        }
    }
    delete q;
}
void printAnggotaByDivisi(List L,string namaDiv){
    adrDivisi p = findDivisi(L,namaDiv);
    if(p==nullptr){
        cout<<"Divisi "<<namaDiv<<" tidak ditemukan"<<endl;
        return;
    }
    adrAnggota q = p->anggotaNext;
    cout<<"----- ANGGOTA DIVISI "<<namaDiv<<" -----"<<endl;
    if(q==nullptr){
        cout<<"- Belum ada anggota"<<endl;
        return;
    }
    while(q!=nullptr){
        cout<<"- ID: "<<q->info.idAng<<endl;
        cout<<"Nama: "<<q->info.namaAng<<endl;
        cout<<"Jabatan: "<<q->info.jabatanAng<<endl;
        cout<<"Angkatan: "<<q->info.angkatan<<endl;
        cout<<endl;
        q = q->next;
    }
}
int jumlahAllAnggotaByDivisi(List L,string namaDiv){
    adrDivisi p = findDivisi(L,namaDiv);
    if(p==nullptr){
        return 0;
    }
    int jumlah = 0;
    adrAnggota q = p->anggotaNext;
    while(q!=nullptr){
        jumlah++;
        q = q->next;
    }
    return jumlah;
}
