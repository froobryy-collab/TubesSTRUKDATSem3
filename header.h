#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED
#include <iostream>
using namespace std;
struct divisi{
    string namaDiv;
};
struct anggota{
    string idAng,namaAng,jabatanAng,angkatan;
};
struct anak{
    string idAnak,namaAnak;
};
struct kolaborasi{
    string namaKegiatan;
};

typedef struct elmDivisi *adrDivisi;
typedef struct elmAnggota *adrAnggota;
typedef struct elmAnak *adrAnak;
typedef struct elmKolab *adrKolab;

struct elmDivisi{
    divisi info;
    adrDivisi next,prev;
    adrAnggota anggotaNext;
};
struct elmAnggota{
    anggota info;
    adrAnggota next,prev;
    adrAnak anakNext;
};
struct elmAnak{
    anak info;
    adrAnak next,prev;
};
struct elmKolab{
    kolaborasi info;
    adrKolab next;
    adrDivisi d1,d2;
};
struct List{
    adrDivisi first,last;
};
struct LKolab{
    adrKolab first;
};

void createList(List &L);
adrDivisi createDivisi(string namaDiv);
void insertDivisi(List &L,adrDivisi p);
adrDivisi findDivisi(List &L,string namaDiv);
void deleteDivisi(List &L, LKolab &LK, string namaDiv);
void printAllDivisi(List L);
void printAll(List L, LKolab LK);

adrAnggota createAnggota(string id,string nama,string jabatan,string angkatan);
void insertAnggota(List &L,string namaDiv,adrAnggota q);
adrAnggota findAnggota(adrDivisi p,string id);
void deleteAnggota(List &L,string namaDiv,string id);
void printAnggotaByDivisi(List L,string namaDiv);
int jumlahAllAnggotaByDivisi(List L,string namaDiv);

adrAnak createAnak(string id,string nama);
void insertAnak(List &L,string idLO,adrAnak r);
adrAnak findAnak(adrAnggota q,string id);
void deleteAnak(List &L,string idLO,string idAnak);
void printAnakByLo(List L,string idLO);
int jumlahAllAnak(adrAnggota q);

void createListKolab(LKolab &LK);
adrKolab createKolab(string namaKegiatan);
void insertKolab(LKolab &LK,List L,string namaKegiatan,string d1, string d2);
adrKolab findKolab(LKolab LK, string namaKegiatan);
void deleteKolab(LKolab &LK,string namaKegiatan);
void printAllKolaborasi(LKolab LK);

#endif // HEADER_H_INCLUDED
