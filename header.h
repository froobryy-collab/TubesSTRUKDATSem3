#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED
#include <iostream>
#include <string>

using namespace std;

struct anggota {
    string id,nama,jabatan;
    int angkatan;
};

struct divisi{
    string namaDiv;
};

struct anak {
    string idAnak,namaAnak;
};

struct kolaborasi{
    string namaKegiatan;
};

typedef struct elmKolab *adrKolab;
typedef struct elmAnak *adrAnak;
typedef struct elmAnggota *adrAnggota;
typedef struct elmDivisi *adrDivisi;

struct elmKolab{
    kolaborasi info;
    adrDivisi d1,d2;
    adrKolab next,prev;
};

struct elmAnak{
    anak info;
    adrAnak next,prev;
};

struct elmAnggota {
    anggota info;
    adrAnggota next,prev;
    adrAnak childAnak;
};

struct elmDivisi{
    divisi info;
    adrDivisi next,prev;
    adrAnggota childAnggota;
};

struct List{
    adrDivisi first,last;
};
struct ListKolab{
    adrKolab first,last;
};


void createList(List &L);
adrDivisi createDivisi(string namaDiv);
void insertDivisi(List &L,adrDivisi p);
adrDivisi findDivisi(List &L,string namaDiv);
void printDivisi(List L);

adrAnggota createAnggota(string id, string nama, string jabatan, int angkatan);
void insertAnggota(List &L, string namaDiv, adrAnggota q);
adrAnggota findAnggota(adrDivisi p, string id);
void deleteAnggota(List &L, string namaDiv, string id);
void printAnggota(List L, string namaDiv);

adrAnak createAnak(string idAnak,string namaAnak);
void insertAnak(List &L,string idLO,adrAnak r);
adrAnak findAnak(adrAnggota q,string idAnak);
void deleteAnak(List &L,string idLO,string idAnak);
void printAnak(List L,string idLO);
int jumlahAnak(adrAnggota q);

void createKolab(ListKolab &LK);
void insertKolab(ListKolab &LK,List L,string kegiatan,string d1,string d2);
void deleteKolab(ListKolab &LK,string kegiatan);
void printKegiatan(ListKolab LK);

void printAll(List L);
int hitungAnggota(List L, string namaDiv);

#endif // HEADER_H_INCLUDED
