# Sistem Manajemen Kepanitiaan CodeBreaker 2026

Tugas Besar Mata Kuliah **Struktur Data** — S1 Rekayasa Perangkat Lunak (Semester 3).  
Program berbasis CLI menggunakan bahasa **C++** untuk mengelola data kepanitiaan **CodeBreaker 2026** dengan struktur **3-Level Multi-Linked List** dan **Single Linked List** untuk kegiatan kolaborasi.

## Struktur Data

1. **Level 1 — `elmDivisi` (Double Linked List)**  
   Menyimpan 5 divisi kepanitiaan tetap dari sistem: `INTI`, `ACARA`, `LOGISTIK`, `PDD`, dan `LO`.
2. **Level 2 — `elmAnggota` (Double Linked List, child dari Divisi)**  
   Menyimpan `idAng`, `namaAng`, `jabatanAng`, dan `angkatan`.
3. **Level 3 — `elmAnak` (Double Linked List, child dari Anggota LO)**  
   Menyimpan `idAnak` dan `namaAnak` (peserta yang didampingi oleh LO).
4. **Fitur Tambahan — `elmKolab` (Single Linked List / `LKolab`)**  
   Menyimpan `namaKegiatan` serta dua pointer (`d1`, `d2`) yang menunjuk langsung ke dua node `elmDivisi` yang berkolaborasi.

## Fitur & Menu Program

1. **Informasi Kepanitiaan**
   - Tampilkan seluruh divisi (`printAllDivisi`)
   - Tampilkan keseluruhan data divisi, ketua, anggota, jumlah anak LO, dan kolaborasi (`printAll`)
2. **Anggota Kepanitiaan**
   - Tampilkan anggota per divisi beserta total anggota (`printAnggotaByDivisi`, `jumlahAllAnggotaByDivisi`)
   - Tambah anggota (`insertAnggota`)
   - Hapus anggota beserta seluruh child anak terkait (`deleteAnggota`)
   - Cari anggota berdasarkan divisi dan ID (`findAnggota`)
3. **Anak (Divisi LO)**
   - Tampilkan daftar anak per LO (`printAnakByLo`)
   - Tambah anak (`insertAnak`)
   - Hapus anak (`deleteAnak`)
   - Cari anak berdasarkan ID LO dan ID anak (`findAnak`)
4. **Kolaborasi Kegiatan**
   - Tampilkan seluruh kegiatan kolaborasi (`printAllKolaborasi`)
   - Tambah kegiatan kolaborasi antar 2 divisi berbeda (`insertKolab`)
   - Hapus kegiatan kolaborasi (`deleteKolab`)
   - Cari kegiatan kolaborasi (`findKolab`)

## Aturan Validasi

- Setiap divisi hanya boleh memiliki **1 `Ketua`**.
- **`Ketua`** di divisi mana pun wajib angkatan **`2024`**.
- Seluruh anggota divisi **`INTI`** wajib angkatan **`2024`**.
- Anggota (non-Ketua) di divisi selain `INTI` wajib angkatan **`2025`**.
- Tidak boleh ada **ID anggota** duplikat dalam satu divisi atau **ID anak** duplikat pada satu LO.
- Kegiatan kolaborasi wajib melibatkan **dua divisi berbeda** yang terdaftar.
- Penghapusan node parent (`deleteAnggota` dan `deleteDivisi`) ikut menghapus seluruh child/relasi terkait untuk mencegah *memory leak* dan *dangling pointer*.

## Cara Menjalankan

1. Buka file `TubesSTRUKDAT.cbp` menggunakan **Code::Blocks** (atau compile manual):
   ```bash
   g++ -std=c++17 main.cpp mll.cpp -o tubes_strukdat
   ./tubes_strukdat
