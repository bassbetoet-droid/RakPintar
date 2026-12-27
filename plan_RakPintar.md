# Plan Pengerjaan Project UAS: RakPintar (C++ CLI)

**Mata Kuliah:** Fundamental Programming (C++)  
**Program Studi:** S1 Ilmu Komputer — UNU Blitar  
**Anggota Kelompok:**
1. **Azril** (NIM: `2655201006`)
2. **Anwar**
3. **Julia**

**Jadwal Presentasi & Wawancara:** 11 – 15 Januari 2027  
**Target Selesai:** 10 Januari 2027 (H-1 gladi resik)

---

## 1. Gambaran Proyek
**RakPintar** adalah program CLI berbasis C++ yang mensimulasikan rak buku perpustakaan/taman baca kecil yang **selalu terurut berdasarkan judul (A–Z, case-insensitive)**.

- **Masalah:** Buku yang dikembalikan sering diletakkan sembarangan sehingga sulit dicari.
- **Solusi Algoritmik:**
  - **Pinjam Buku (`Shift Left`):** Buku diambil dari rak, elemen di sebelah kanannya digeser ke kiri untuk menutup celah. Proses geser ditampilkan sebagai *trace*.
  - **Kembalikan Buku (`Insertion`):** Mencari posisi alfabetis yang tepat, menggeser elemen ke kanan, lalu menyisipkan buku. Proses geser ditampilkan sebagai *trace*.
  - **Cari Buku (`Binary Search`):** Pencarian cepat pada rak terurut dengan tampilan langkah (*trace* `kiri`, `tengah`, `kanan`).
  - **Antrean (`Queue` FIFO):** Jika buku sedang dipinjam, peminjam berikutnya masuk antrean per judul buku.

---

## 2. Tujuan & Batasan
### Tujuan
- Menerapkan konsep dasar C++ (variabel, percabangan, perulangan, array/vector/struct, fungsi, file handling) dalam satu program nyata.
- Mendemonstrasikan algoritma *binary search*, *shift left*, *insertion*, dan *queue* FIFO secara jelas saat presentasi.

### Batasan (scope)
- Aplikasi CLI (tanpa GUI/database).
- Kapasitas rak tetap: **10 slot**.
- Judul buku dianggap **unik** (case-insensitive) sebagai kunci operasi.
- Data disimpan lokal dalam file `.txt` (delimiter `|`).
- Fokus pada kejelasan logika dan demo, bukan fitur kompleks di luar materi.

---

## 3. Daftar Topik C++ yang Terpenuhi
- [x] **Variabel & `const`:** `KAPASITAS`, nama file (`FILE_RAK`, `FILE_PINJAM`, `FILE_ANTREAN`), counter/menu state.
- [x] **Percabangan:** `switch-case` menu utama, `if-else` validasi, status buku, dan keputusan antrean.
- [x] **Perulangan:** `do-while` loop menu, `for/while` shift left/right, binary search, validasi input, iterasi tampil data.
- [x] **Array, `vector`, & `struct`:**
  - Array statis: `Buku data[KAPASITAS]` di dalam `Rak`.
  - `struct`: `Buku`, `Rak`, `Pinjaman`, `AntreanBuku`.
  - `vector`: daftar pinjaman aktif (`vector<Pinjaman>`), daftar antrean per buku (`vector<AntreanBuku>`).
  - `queue`: `queue<string>` untuk antrean nama peminjam (FIFO) per judul.
- [x] **Fungsi Modular:** fungsi utilitas, pencarian, operasi rak, antrean, tampilan, dan file I/O.
- [x] **File Handling (`fstream`):** muat data saat program mulai, simpan saat keluar.

---

## 4. Struktur Menu Program
1. **Lihat Rak Buku**
   - Menampilkan semua slot rak (termasuk slot kosong) dalam format terurut.
   - Contoh: `[1] B001 | Algoritma Dasar` / `[2] (kosong)`.
2. **Cari Buku (Binary Search)**
   - Input judul.
   - Tampilkan *trace* tiap iterasi: `iterasi`, `kiri`, `tengah`, `kanan`, `judulTengah`, hasil perbandingan.
   - Tampilkan hasil: ditemukan di slot ke-berapa / tidak ditemukan.
3. **Pinjam Buku**
   - Input judul buku.
   - Cari di rak (binary search). Jika ditemukan: input nama peminjam, catat pinjaman, hapus dari rak dengan *shift left + trace*.
   - Jika tidak ada di rak: cek daftar pinjaman aktif.
     - Ada (sedang dipinjam) → tawarkan masuk antrean FIFO.
     - Tidak ada sama sekali → tampilkan "buku tidak ditemukan".
4. **Kembalikan Buku**
   - Input judul buku yang dikembalikan.
   - Cari di daftar pinjaman aktif.
     - Tidak ditemukan → tampilkan pesan error.
     - Ditemukan dan ada antrean → serahkan langsung ke peminjam terdepan (`pop` queue), buku tetap berstatus dipinjam.
     - Ditemukan dan antrean kosong → hapus dari daftar pinjaman, sisipkan kembali ke rak secara terurut (*insertion + trace*).
5. **Laporan & Antrean**
   - Tampilkan daftar buku sedang dipinjam (judul + peminjam).
   - Tampilkan antrean per judul (urutan FIFO).
   - Tampilkan ringkasan: jumlah buku di rak, jumlah dipinjam, slot kosong.
6. **Tambah Buku Baru** *(opsional, nilai tambah)*
   - Input `id` dan `judul`.
   - Validasi: kapasitas total belum penuh (`rak.jumlah + jumlahPinjaman < KAPASITAS`), `id`/judul tidak duplikat.
   - Sisipkan ke rak secara terurut (insertion) agar invariant rak tetap terjaga.
7. **Keluar**
   - Simpan semua data ke file `.txt`, lalu keluar program.

---

## 5. Rancangan Data

### 5.1 Konstanta & Struct
```cpp
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cctype>

const int KAPASITAS = 10;
const std::string FILE_RAK = "data_rak.txt";
const std::string FILE_PINJAM = "data_pinjam.txt";
const std::string FILE_ANTREAN = "data_antrean.txt";

struct Buku {
    std::string id;     // contoh: B01
    std::string judul;  // judul asli (untuk tampilan)
};

struct Rak {
    Buku data[KAPASITAS]; // array statis, selalu terurut berdasarkan judulKey
    int jumlah = 0;       // jumlah slot terisi
};

struct Pinjaman {
    Buku buku;
    std::string namaPeminjam;
};

struct AntreanBuku {
    std::string judulKey;   // kunci pencarian (lowercase)
    std::string judulAsli;  // untuk tampilan
    std::queue<std::string> namaPeminjam; // FIFO
};
```

### 5.2 State Program (di `main`)
```cpp
Rak rak;
std::vector<Pinjaman> daftarPinjaman;
std::vector<AntreanBuku> daftarAntrean;
```

### 5.3 Invariant / Aturan Data
- `rak.data[0..jumlah-1]` selalu **terurut A–Z** berdasarkan `keLower(judul)`.
- Judul buku **unik** (case-insensitive) di seluruh sistem (rak + pinjaman aktif).
- `rak.jumlah + daftarPinjaman.size() <= KAPASITAS`.
- Buku yang sedang dipinjam **tidak ada di rak**, tetapi ada di `daftarPinjaman`.
- Antrean hanya boleh ada untuk buku yang **sedang dipinjam**.
- Antrean bersifat FIFO per judul buku.

---

## 6. Alur Logika Utama

### 6.1 Normalisasi String
- `keLower(str)`: mengubah string ke huruf kecil untuk perbandingan.
- `trim(str)`: menghapus spasi di awal/akhir (opsional tapi disarankan).
- Semua pencarian/penyisipan/cek duplikat memakai `keLower(trim(judul))`.
- Tampilan ke user tetap memakai judul asli.

### 6.2 Binary Search (pada rak)
- Input: `rak`, `judulCari`.
- Bandingkan `keLower(judulCari)` dengan `keLower(rak.data[mid].judul)`.
- Tampilkan trace per iterasi:

```text
Iter 1 | kiri=0 | tengah=2 | kanan=4 | tengah="Dasar Pemrograman" | banding: "c++ dasar" < "dasar pemrograman" -> geser kanan
```

- Output: indeks ditemukan (`>=0`) atau `-1` jika tidak ada.

### 6.3 Pinjam Buku (Shift Left)
1. Validasi input judul tidak kosong.
2. `idx = binarySearchTrace(rak, judul)` (tampilkan trace).
3. Jika `idx != -1` (ada di rak):
   - Minta nama peminjam (tidak boleh kosong).
   - Simpan ke `daftarPinjaman`.
   - Hapus dari rak dengan **shift left**:
     - untuk `i = idx` sampai `jumlah-2`: `data[i] = data[i+1]`
     - `jumlah--`
   - Tampilkan trace per langkah geser.
4. Jika `idx == -1`:
   - Cek apakah judul ada di `daftarPinjaman`.
   - Jika ada: tampilkan "Buku sedang dipinjam oleh <nama>" dan tawarkan masuk antrean.
   - Jika tidak ada: tampilkan "Buku tidak ditemukan di rak maupun data pinjaman".

### 6.4 Kembalikan Buku (Queue + Insertion)
1. Validasi input judul tidak kosong.
2. Cari judul di `daftarPinjaman` (linear scan, data kecil).
3. Jika tidak ditemukan: tampilkan "Buku ini tidak tercatat sedang dipinjam".
4. Jika ditemukan:
   - Cek antrean untuk `judulKey`.
   - **Ada antrean:** `next = queue.front(); queue.pop();` lalu ganti `pinjaman.namaPeminjam = next`; buku tetap dipinjam. Tampilkan pesan serah terima.
   - **Antrean kosong:**
     - Ambil data buku dari pinjaman, hapus entri pinjaman.
     - Cari posisi sisip yang tepat (insertion position, berdasarkan judulKey).
     - Geser kanan dari belakang untuk membuka slot (*trace*).
     - Masukkan buku ke posisi tersebut, `jumlah++`.

### 6.5 Tambah Buku Baru (Opsional)
1. Cek kapasitas total: jika penuh, tolak.
2. Input `id` dan `judul`.
3. Validasi tidak kosong, `id` tidak duplikat, `judul` tidak duplikat (rak + pinjaman).
4. Cari posisi insertion terurut, geser kanan, sisipkan.

### 6.6 Laporan & Antrean
- Tampilkan tabel/list pinjaman aktif.
- Untuk setiap `AntreanBuku` yang tidak kosong, tampilkan judul dan daftar nama (FIFO).
  - Catatan: untuk menampilkan isi `std::queue` tanpa menghilangkan data, salin ke queue sementara lalu `pop` satu per satu untuk cetak.
- Tampilkan ringkasan: `Di rak: X | Dipinjam: Y | Slot kosong: KAPASITAS - X - Y`.

---

## 7. Desain File Penyimpanan

Semua file menggunakan delimiter `|` (satu record per baris). File dibaca saat program mulai dan ditulis ulang saat menu **Keluar**.

### 7.1 `data_rak.txt`
Format: `id|judul`
```text
B01|Algoritma Dasar
B02|Basis Data
B03|Pemrograman C++
```

### 7.2 `data_pinjam.txt`
Format: `id|judul|namaPeminjam`
```text
B04|Struktur Data|Andi
```

### 7.3 `data_antrean.txt`
Format: `judulKey|judulAsli|namaPeminjam` (disimpan sesuai urutan FIFO, satu nama per baris)
```text
struktur data|Struktur Data|Budi
struktur data|Struktur Data|Citra
```

### 7.4 Aturan Load/Save
- **Load saat startup:**
  - Jika file tidak ada, program tetap jalan dengan data kosong (tidak crash).
  - Setelah load rak, pastikan data tetap terurut (aman untuk demo).
- **Save saat keluar:**
  - Tulis ulang seluruh isi file (`ofstream` mode default/truncate).
  - Simpan antrean dengan mengopi queue sementara agar data runtime tidak hilang.
- **Penanganan error:** jika file gagal dibuka saat save, tampilkan pesan error yang jelas.

---

## 8. Daftar Fungsi (Rencana)

| Fungsi | Tugas | Keterangan |
|---|---|---|
| `std::string keLower(const std::string& s)` | Normalisasi huruf kecil | Untuk perbandingan |
| `std::string trim(const std::string& s)` | Hapus spasi awal/akhir | Validasi input |
| `int bacaAngka(const std::string& prompt, int min, int max)` | Baca input angka aman | Tangani non-angka & range |
| `std::string bacaTeks(const std::string& prompt)` | Baca input teks (getline) | Tolak kosong |
| `int binarySearchTrace(const Rak& rak, const std::string& judul)` | Binary search + trace | Return indeks / -1 |
| `int cariPosisiSisip(const Rak& rak, const std::string& judul)` | Cari indeks insertion | Untuk sisip terurut |
| `int cariPinjaman(const std::vector<Pinjaman>& daftar, const std::string& judul)` | Cari pinjaman by judul | Linear scan |
| `int cariAntrean(std::vector<AntreanBuku>& daftar, const std::string& judulKey)` | Cari antrean by judulKey | Return indeks / -1 |
| `void tampilRak(const Rak& rak)` | Tampilkan isi rak + slot kosong | Menu 1 |
| `void cariBuku(const Rak& rak)` | Handler menu cari | Panggil binary search trace |
| `void pinjamBuku(Rak& rak, std::vector<Pinjaman>& pinjam, std::vector<AntreanBuku>& antrean)` | Handler pinjam | Shift left + antrean |
| `void kembalikanBuku(Rak& rak, std::vector<Pinjaman>& pinjam, std::vector<AntreanBuku>& antrean)` | Handler kembali | Queue/insertion |
| `void tampilLaporan(const Rak& rak, const std::vector<Pinjaman>& pinjam, const std::vector<AntreanBuku>& antrean)` | Laporan & antrean | Menu 5 |
| `void tambahBukuBaru(Rak& rak, const std::vector<Pinjaman>& pinjam)` | Tambah buku terurut | Opsional |
| `void geserKiri(Rak& rak, int idx)` | Shift left + trace | Dipakai pinjam |
| `void sisipTerurut(Rak& rak, const Buku& buku)` | Insertion + trace | Dipakai kembali/tambah |
| `void muatData(Rak& rak, std::vector<Pinjaman>& pinjam, std::vector<AntreanBuku>& antrean)` | Load dari file | Startup |
| `void simpanData(const Rak& rak, const std::vector<Pinjaman>& pinjam, const std::vector<AntreanBuku>& antrean)` | Save ke file | Saat keluar |
| `void seedDataAwal(Rak& rak)` | Isi data contoh | Jika file kosong/tidak ada (opsional) |

> Catatan: nama fungsi boleh disesuaikan saat implementasi, tetapi tanggung jawabnya tetap dipisah modular.

---

## 9. Format Tampilan (Contoh)

### 9.1 Tampilan Rak
```text
=== RAK PINTAR ===
[1] B01 | Algoritma Dasar
[2] B02 | Basis Data
[3] B03 | Pemrograman C++
[4] (kosong)
...
[10] (kosong)
Terisi: 3/10
```

### 9.2 Trace Binary Search
```text
Cari judul: Pemrograman C++
Iter 1 | kiri=0 | tengah=1 | kanan=2 | tengah="Basis Data"      | "pemrograman c++" > "basis data"  -> ke kanan
Iter 2 | kiri=2 | tengah=2 | kanan=2 | tengah="Pemrograman C++" | cocok -> DITEMUKAN
Hasil: Buku ditemukan di slot 3.
```

### 9.3 Trace Shift Left (Pinjam)
```text
Mengambil slot 2: "Basis Data"
Geser kiri: slot 3 -> slot 2 ("Pemrograman C++")
Selesai. Jumlah buku sekarang: 2
```

### 9.4 Trace Insertion (Kembalikan)
```text
Posisi sisip: 2 (untuk "Basis Data")
Geser kanan: slot 2 -> slot 3 ("Pemrograman C++")
Sisipkan: slot 2 = "Basis Data"
Selesai. Jumlah buku sekarang: 3
```

---

## 10. Rencana Pengerjaan & Pembagian Tugas

### 10.1 Pembagian Tugas (disarankan)
| Anggota | Tanggung Jawab Utama | Output |
|---|---|---|
| **Azril** | Struktur data (`struct`), `main` + menu, utilitas input (`bacaAngka`, `bacaTeks`, `keLower`, `trim`), integrasi akhir | Program bisa jalan end-to-end |
| **Anwar** | `binarySearchTrace`, `cariPosisiSisip`, `geserKiri`, `sisipTerurut`, tampilan trace | Algoritma inti + demo trace |
| **Julia** | `pinjamBuku`, `kembalikanBuku`, antrean FIFO, `tampilLaporan`, file handling (`muatData`/`simpanData`) | Fitur transaksi + persistensi |

> Catatan: pembagian ini fleksibel. Semua anggota wajib paham alur keseluruhan untuk wawancara.

### 10.2 Timeline
| Waktu | Target |
|---|---|
| **H-7 s/d H-5** | Kunci desain final (struct, format file, alur menu). Buat skeleton program + menu jalan. |
| **H-5 s/d H-3** | Implementasi algoritma inti (binary search, shift left, insertion) + trace. |
| **H-3 s/d H-2** | Implementasi pinjam/kembali/antrean/laporan + file handling. |
| **H-2 s/d H-1** | Integrasi, testing semua skenario, perbaiki bug, rapikan output CLI. |
| **H-1 (10 Jan 2027)** | Gladi presentasi: bagi peran bicara, siapkan penjelasan algoritma & kode. |
| **11–15 Jan 2027** | Presentasi & wawancara. |

---

## 11. Skenario Uji (Test Plan)

### A. Fungsi Dasar
- [ ] Program jalan, menu tampil berulang sampai pilih Keluar.
- [ ] Input menu non-angka / di luar range tidak membuat program crash/loop rusak.
- [ ] Input judul kosong ditolak.

### B. Lihat Rak
- [ ] Rak kosong menampilkan semua slot kosong.
- [ ] Rak terisi menampilkan judul terurut A–Z.

### C. Binary Search
- [ ] Cari judul yang ada (awal/tengah/akhir) → ditemukan, trace benar.
- [ ] Cari judul yang tidak ada → tidak ditemukan, trace berhenti dengan benar.
- [ ] Cari dengan huruf besar/kecil berbeda → tetap ditemukan (case-insensitive).

### D. Pinjam Buku
- [ ] Pinjam buku yang ada di rak → buku hilang dari rak, slot bergeser kiri, tercatat di pinjaman.
- [ ] Pinjam buku yang sedang dipinjam → sistem tawarkan antrean.
- [ ] Pinjam judul yang tidak ada sama sekali → pesan tidak ditemukan.
- [ ] Pinjam sampai rak kosong → tetap aman.

### E. Antrean & Kembalikan
- [ ] Kembalikan buku tanpa antrean → buku masuk kembali ke rak di posisi terurut.
- [ ] Kembalikan buku dengan 1 antrean → buku langsung ke peminjam berikutnya, tidak masuk rak.
- [ ] Kembalikan buku dengan 2+ antrean → urutan FIFO benar.
- [ ] Kembalikan judul yang tidak sedang dipinjam → pesan error.

### F. Tambah Buku
- [ ] Tambah buku baru saat ada slot → masuk posisi terurut.
- [ ] Tolak jika judul duplikat (di rak / sedang dipinjam).
- [ ] Tolak jika kapasitas total penuh.

### G. File Handling
- [ ] Keluar program → data tersimpan ke file.
- [ ] Jalankan ulang program → data rak/pinjaman/antrean termuat dengan benar.
- [ ] Hapus file data lalu jalankan → program tetap jalan (data kosong/seed).

---

## 12. Risiko & Mitigasi

| Risiko | Dampak | Mitigasi |
|---|---|---|
| Campuran `cin >>` dan `getline()` bikin input lompat | Bug input saat demo | Standarkan input teks pakai `getline`, angka pakai `bacaAngka()` yang bersihkan buffer |
| Perbandingan judul tidak konsisten (case/space) | Buku "sama" dianggap beda / tidak ditemukan | Selalu pakai `keLower(trim(...))` untuk perbandingan |
| Queue sulit di-save karena tidak bisa di-iterasi | Data antrean hilang | Saat save/tampil, salin `std::queue` ke sementara lalu proses |
| Lupa update jumlah/kapasitas saat pinjam-kembali | Data rusak (overflow/slot hilang) | Pusatkan perubahan state di fungsi khusus (`geserKiri`/`sisipTerurut`/handler) |
| Kerja tim bentrok di satu file | Konflik/manual merge susah | Bagi fungsi per orang, gabungkan berkala, simpan backup copy |
| H-1 masih ada bug | Demo gagal | Bekukan fitur H-2, H-1 khusus testing & gladi |

---

## 13. Checklist Kesiapan Presentasi
- [ ] Semua menu berjalan tanpa crash.
- [ ] Bisa jelaskan kenapa rak harus terurut (prasyarat binary search).
- [ ] Bisa jelaskan perbedaan *shift left* vs *insertion shift right*.
- [ ] Bisa jelaskan FIFO pada antrean (contoh nyata).
- [ ] Bisa tunjukkan file `.txt` sebelum & sesudah program berjalan.
- [ ] Setiap anggota siap menjelaskan bagian kode yang dikerjakan.

---

## 14. Pengembangan Lanjutan (Jika Sisa Waktu)
- Pencarian parsial/prefix (linear) sebagai tambahan selain binary search.
- Riwayat transaksi pinjam/kembali ke file log.
- Urutkan tampilan laporan berdasarkan nama peminjam.
- Warna/format CLI yang lebih rapi (tanpa library eksternal).
- Opsi hapus buku (hanya jika ada di rak dan tidak punya antrean/pinjaman).