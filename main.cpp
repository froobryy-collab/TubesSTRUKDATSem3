#include <iostream>
#include "header.h"

using namespace std;

int main()
{
    List L;
    LKolab LK;
    createList(L);
    createListKolab(LK);

    insertDivisi(L, createDivisi("INTI"));
    insertDivisi(L, createDivisi("ACARA"));
    insertDivisi(L, createDivisi("LOGISTIK"));
    insertDivisi(L, createDivisi("PDD"));
    insertDivisi(L, createDivisi("LO"));

    string namaDiv, id, nama, jabatan, angkatan;
    string idLO, idAnak, namaAnak;
    string namaKegiatan, d1, d2;

    int menu,pilih;
    do{
        cout << endl;
        cout << "-----KEPANITIAAN CODE BREAKER-----" << endl;
        cout << "1. Informasi Kepanitiaan" << endl;
        cout << "2. Anggota Kepanitiaan" << endl;
        cout << "3. Anak (Divisi LO)" << endl;
        cout << "4. Kolaborasi Kegiatan" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> menu;
        cout << endl;

        switch (menu){
            case 1:
                cout << "--- INFORMASI KEPANITIAAN ---" << endl;
                cout << "1. Data Divisi" << endl;
                cout << "2. Keseluruhan" << endl;
                cout << "0. Kembali" << endl;
                cout << "Pilih: ";
                cin >> pilih;
                cout << endl;
                if (pilih == 1) {
                    printAllDivisi(L);
                } else if (pilih == 2) {
                    printAll(L, LK);
                } else if (pilih != 0) {
                    cout << "Pilihan tidak valid!" << endl;
                }
                break;

            case 2:
                cout << "--- ANGGOTA KEPANITIAAN ---" << endl;
                cout << "1. Data Anggota dari Divisi" << endl;
                cout << "2. Tambah Anggota" << endl;
                cout << "3. Hapus Anggota" << endl;
                cout << "4. Cari Anggota" << endl;
                cout << "0. Kembali" << endl;
                cout << "Pilih: ";
                cin >> pilih;
                cout << endl;
               if (pilih == 1) {
                    cout << "Divisi (PASTIKAN NAMA DIVISI BENAR): ";
                    cin >> namaDiv;
                    printAnggotaByDivisi(L, namaDiv);
                    if (findDivisi(L, namaDiv) != nullptr) {
                        cout << "Total: " << jumlahAllAnggotaByDivisi(L, namaDiv) << endl;
                    }
                } else if (pilih == 2) {
                    cout << "Divisi (PASTIKAN NAMA DIVISI BENAR): ";
                    cin >> namaDiv;
                    cout << "ID: ";
                    cin >> id;
                    cout << "Nama (_ untuk spasi): ";
                    cin >> nama;
                    cout << "Jabatan (Ketua/Anggota): ";
                    cin >> jabatan;
                    cout << "Angkatan (2024=Ketua/INTI, 2025=Anggota lain): ";
                    cin >> angkatan;
                    insertAnggota(L, namaDiv, createAnggota(id, nama, jabatan, angkatan));
                } else if (pilih == 3) {
                    cout << "Divisi (PASTIKAN NAMA DIVISI BENAR): ";
                    cin >> namaDiv;
                    cout << "ID Anggota: ";
                    cin >> id;
                    deleteAnggota(L, namaDiv, id);
                }else if (pilih == 4) {
                    cout << "Divisi (PASTIKAN NAMA DIVISI BENAR): ";
                    cin >> namaDiv;
                    cout << "ID Anggota: ";
                    cin >> id;
                    adrAnggota q = findAnggota(findDivisi(L, namaDiv), id);
                    if (q != nullptr) {
                        cout << q->info.namaAng << " (" << q->info.idAng << ") | "
                             << q->info.jabatanAng << " | " << q->info.angkatan;
                        if (namaDiv == "LO") {
                            cout << " | " << jumlahAllAnak(q) << " Anak";
                        }
                        cout << endl;
                    } else {
                        cout << "Data tidak ditemukan" << endl;
                    }
                }
                break;

            case 3:
                cout << "--- ANAK (DIVISI LO) ---" << endl;
                cout << "1. Data Anak dari LO" << endl;
                cout << "2. Tambah Anak" << endl;
                cout << "3. Hapus Anak" << endl;
                cout << "4. Cari Anak" << endl;
                cout << "0. Kembali" << endl;
                cout << "Pilih: ";
                cin >> pilih;
                cout << endl;
                if (pilih == 1) {
                    cout << "ID LO: ";
                    cin >> idLO;
                    printAnakByLo(L, idLO);
                } else if (pilih == 2) {
                    cout << "ID LO: ";
                    cin >> idLO;
                    cout << "ID Anak: ";
                    cin >> idAnak;
                    cout << "Nama Anak (_ untuk spasi): ";
                    cin >> namaAnak;
                    insertAnak(L, idLO, createAnak(idAnak, namaAnak));
                } else if (pilih == 3) {
                    cout << "ID LO: ";
                    cin >> idLO;
                    cout << "ID Anak: ";
                    cin >> idAnak;
                    deleteAnak(L, idLO, idAnak);
                } else if (pilih == 4) {
                    cout << "ID LO: ";
                    cin >> idLO;
                    cout << "ID Anak: ";
                    cin >> idAnak;
                    adrAnak r = findAnak(findAnggota(findDivisi(L, "LO"), idLO), idAnak);
                    if (r != nullptr) {
                        cout << r->info.namaAnak << " (" << r->info.idAnak << ")" << endl;
                    } else {
                        cout << "Data tidak ditemukan" << endl;
                    }
                }
                break;

            case 4:
                cout << "--- KOLABORASI KEGIATAN ---" << endl;
                cout << "1. Data Kolaborasi" << endl;
                cout << "2. Tambah Kegiatan" << endl;
                cout << "3. Hapus Kolaborasi" << endl;
                cout << "4. Cari Kegiatan" << endl;
                cout << "0. Kembali" << endl;
                cout << "Pilih: ";
                cin >> pilih;
                cout << endl;
                if (pilih == 1) {
                    printAllKolaborasi(LK);
                } else if (pilih == 2) {
                    cout << "Nama Kegiatan (_ untuk spasi): ";
                    cin >> namaKegiatan;
                    cout << "Divisi 1 (PASTIKAN NAMA DIVISI BENAR): ";
                    cin >> d1;
                    cout << "Divisi 2 (PASTIKAN NAMA DIVISI BENAR): ";
                    cin >> d2;
                    insertKolab(LK, L, namaKegiatan, d1, d2);
                } else if (pilih == 3) {
                    cout << "Nama Kegiatan (_ untuk spasi): ";
                    cin >> namaKegiatan;
                    deleteKolab(LK, namaKegiatan);
                } else if (pilih == 4) {
                    cout << "Nama Kegiatan (_ untuk spasi): ";
                    cin >> namaKegiatan;
                    adrKolab k = findKolab(LK, namaKegiatan);
                    if (k != nullptr) {
                        cout << k->info.namaKegiatan << " (" << k->d1->info.namaDiv
                             << " & " << k->d2->info.namaDiv << ")" << endl;
                    } else {
                        cout << "Data tidak ditemukan" << endl;
                    }
                }
                break;

            case 0:
                cout << "Program selesai." << endl;
                break;

            default:
                cout << "Pilihan tidak valid." << endl;
        }
    } while (menu != 0);

    return 0;
}
