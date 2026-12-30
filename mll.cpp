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
        if(p->info.namaDiv==namaDiv){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}
void deleteDivisi(List &L, LKolab &LK, string namaDiv){
    adrDivisi p = findDivisi(L,namaDiv);
    if(p==nullptr){
        cout<<"Divisi "<<namaDiv<<" tidak ditemukan"<<endl;
        return;
    }
    adrKolab k = LK.first;
    while(k!=nullptr){
        adrKolab nextKolab = k->next;
        if(k->d1==p||k->d2==p){
            deleteKolab(LK,k->info.namaKegiatan);
        }
        k = nextKolab;
    }
    while(p->anggotaNext!=nullptr){
        deleteAnggota(L,namaDiv,p->anggotaNext->info.idAng);
    }
    if(p==L.first&&p==L.last){
        L.first= nullptr;
        L.last = nullptr;
    } else if(p==L.first){
        L.first = p->next;
        L.first->prev = nullptr;
    } else if(p==L.last){
        L.last = p->prev;
        L.last->next = nullptr;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    delete p;
}
void printAllDivisi(List L){
    adrDivisi p = L.first;
    cout<<"----- DIVISI KEPANITIAAN -----"<<endl;
    while(p!=nullptr){
        cout<<"- "<<p->info.namaDiv<<endl;
        p = p->next;
    }
}
void printAll(List L, LKolab LK){
    cout << "----- INFORMASI KEPANITIAAN -----" << endl;
    adrDivisi p = L.first;
    if(p == nullptr){
        cout << "- Belum ada divisi" << endl;
        return;
    }
    while(p != nullptr){
        cout << " " << p->info.namaDiv << endl;
        adrAnggota ketua = nullptr;
        adrAnggota q = p->anggotaNext;
        while(q != nullptr && ketua == nullptr){
            if(q->info.jabatanAng == "Ketua"){
                ketua = q;
            }
            q = q->next;
        }
        if(ketua != nullptr){
            cout << "- Ketua: " << ketua->info.namaAng;
            cout << endl;
        } else {
            cout << "- Ketua: -" << endl;
        }
        cout << "- Anggota:" << endl;
        bool adaAnggota = false;
        q = p->anggotaNext;
        while(q != nullptr){
            if(q->info.jabatanAng != "Ketua"){
                adaAnggota = true;
                cout << "  - " << q->info.namaAng;
                if(p->info.namaDiv == "LO"){
                    cout << " (" << jumlahAllAnak(q) << " Anak)";
                }
                cout << endl;
            }
            q = q->next;
        }
        if(!adaAnggota){
            cout << "  - Belum ada anggota" << endl;
        }
        cout << endl;
        p = p->next;
    }
    printAllKolaborasi(LK);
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
    if(q->info.jabatanAng == "Ketua"){
        if(q->info.angkatan != "2024"){
            cout<<"Ketua harus angkatan 2024"<<endl;
            delete q;
            return;
        }
        adrAnggota cek = p->anggotaNext;
        while(cek != nullptr){
            if(cek->info.jabatanAng == "Ketua"){
                cout<<"Divisi "<<namaDiv<<" sudah memiliki Ketua ("<<cek->info.namaAng<<")"<<endl;
                delete q;
                return;
            }
            cek = cek->next;
        }
    } else if(namaDiv == "INTI"){
        if(q->info.angkatan != "2024"){
            cout<<"Anggota divisi INTI harus angkatan 2024"<<endl;
            delete q;
            return;
        }
    } else {
        if(q->info.angkatan != "2025"){
            cout<<"Anggota divisi "<<namaDiv<<" harus angkatan 2025"<<endl;
            delete q;
            return;
        }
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
    cout << "Berhasil menambah anggota " << q->info.namaAng << " ke divisi " << namaDiv << endl;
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
    cout << "Berhasil menghapus anggota " << q->info.namaAng << " (" << id << ") dari divisi " << namaDiv << endl;
    delete q;
}
void printAnggotaByDivisi(List L,string namaDiv){
    adrDivisi p =findDivisi(L,namaDiv);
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





adrAnak createAnak(string id,string nama){
    adrAnak r = new elmAnak;
    r->info.idAnak = id;
    r->info.namaAnak = nama;
    r->next = nullptr;
    r->prev = nullptr;
    return r;
}
void insertAnak(List &L,string idLO,adrAnak r){
    if(r==nullptr){
        return;
    }
    adrAnggota q = findAnggota(findDivisi(L,"LO"),idLO);
    if(q==nullptr || findAnak(q,r->info.idAnak)!=nullptr){
        cout<<"Insert anak gagal: LO tidak ada atau ID anak sudah ada"<<endl;
        delete r;
        return;
    } else if(q->anakNext==nullptr){
        q->anakNext = r;
    } else {
        adrAnak last = q->anakNext;
        while(last->next!=nullptr){
            last = last->next;
        }
        r->prev = last;
        last->next = r;
    }
    cout << "Berhasil menambah anak " << r->info.namaAnak << " ke LO " << q->info.namaAng << endl;
}
adrAnak findAnak(adrAnggota q,string id){
    if(q==nullptr){
        return nullptr;
    }
    adrAnak r = q->anakNext;
    while(r!=nullptr){
        if(r->info.idAnak==id){
            return r;
        }
        r = r->next;
    }
    return nullptr;
}
void deleteAnak(List &L,string idLO,string idAnak){
    adrAnggota q = findAnggota(findDivisi(L,"LO"),idLO);
    adrAnak r = findAnak(q,idAnak);
    if(r==nullptr){
        cout<<"Data LO atau anak tidak ditemukan"<<endl;
        return;
    }
    if(r==q->anakNext){
        q->anakNext = r->next;
        if(q->anakNext!=nullptr){
            q->anakNext->prev = nullptr;
        }
    } else if(r->next==nullptr){
        r->prev->next = nullptr;
    } else {
        adrAnak prec = r->prev;
        prec->next = r->next;
        r->next->prev = prec;
    }
    r->next = nullptr;
    r->prev = nullptr;
    cout << "Berhasil menghapus anak " << r->info.namaAnak << " (" << idAnak << ") dari LO " << q->info.namaAng << endl;
    delete r;
}
void printAnakByLo(List L,string idLO){
    adrAnggota q = findAnggota(findDivisi(L,"LO"),idLO);
    if(q==nullptr){
        cout<<"LO dengan id "<<idLO<<" tidak ditemukan"<<endl;
        return;
    }
    cout<<"----- ANAK DARI LO "<<q->info.namaAng<<" -----"<<endl;
    adrAnak r = q->anakNext;
    if(r==nullptr){
        cout<<"- Belum ada anak"<<endl;
    }
    while(r!=nullptr){
        cout<<"- ID: "<<r->info.idAnak<<endl;
        cout<<"Nama: "<<r->info.namaAnak<<endl;
        r = r->next;
    }
}
int jumlahAllAnak(adrAnggota q){
    int jumlah = 0;
    if(q!=nullptr){
        adrAnak r = q->anakNext;
        while(r!=nullptr){
            jumlah++;
            r = r->next;
        }
    }
    return jumlah;
}






void createListKolab(LKolab &LK){
    LK.first = nullptr;
}
adrKolab createKolab(string namaKegiatan){
    adrKolab k = new elmKolab;
    k->info.namaKegiatan = namaKegiatan;
    k->d1 = nullptr;
    k->d2 = nullptr;
    k->next = nullptr;
    return k;
}
void insertKolab(LKolab &LK,List L,string namaKegiatan,string d1, string d2){
    adrDivisi p1 = findDivisi(L,d1);
    adrDivisi p2 = findDivisi(L,d2);
    if(p1==nullptr || p2==nullptr || p1==p2){
        cout<<"Kolaborasi butuh dua divisi berbeda yang terdaftar"<<endl;
        return;
    }
    adrKolab k = createKolab(namaKegiatan);
    k->d1 = p1;
    k->d2 = p2;
    if(LK.first == nullptr){
        LK.first = k;
    } else {
        adrKolab last = LK.first;
        while(last->next != nullptr){
            last = last->next;
        }
        last->next = k;
    }
    cout << "Berhasil menambah kolaborasi " << namaKegiatan << " (" << d1 << " & " << d2 << ")" << endl;
}
adrKolab findKolab(LKolab LK, string namaKegiatan){
    adrKolab k = LK.first;
    while(k != nullptr){
        if(k->info.namaKegiatan == namaKegiatan){
            return k;
        }
        k = k->next;
    }
    return nullptr;
}
void deleteKolab(LKolab &LK,string namaKegiatan){
    adrKolab k = LK.first;
    adrKolab prec = nullptr;
    while(k!=nullptr && k->info.namaKegiatan!=namaKegiatan){
        prec = k;
        k = k->next;
    }
    if(k==nullptr){
        cout<<"Kegiatan "<<namaKegiatan<<" tidak ditemukan"<<endl;
        return;
    }
    if(k==LK.first){
        LK.first = k->next;
    } else {
        prec->next = k->next;
    }
    k->next = nullptr;
    cout << "Berhasil menghapus kolaborasi " << namaKegiatan << endl;
    delete k;
}
void printAllKolaborasi(LKolab LK){
    cout<<"----- DAFTAR KOLABORASI -----"<<endl;
    adrKolab k = LK.first;
    if(k==nullptr){
        cout<<"- Belum ada kolaborasi"<<endl;
    }
    while(k!=nullptr){
        cout<<"- "<<k->info.namaKegiatan<<" ("<<k->d1->info.namaDiv<<" & "<<k->d2->info.namaDiv<<")"<<endl;
        k = k->next;
    }
}
