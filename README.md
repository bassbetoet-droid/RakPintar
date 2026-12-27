# RakPintar

Program CLI berbasis **C++** yang mensimulasikan rak buku perpustakaan/taman baca kecil yang **selalu terurut berdasarkan judul (A–Z, tanpa membedakan huruf besar/kecil)**.

Buku yang dikembalikan tidak lagi diletakkan sembarangan — buku selalu masuk kembali ke posisi abjad yang tepat, sehingga pencarian terasa cepat karena rak terurut.

## Anggota Kelompok

| Nama  | NIM        | Peran |
|-------|------------|-------|
| Azril | _          | Struktur data, `main` + menu, utilitas input (`bacaAngka`, `bacaTeks`, `keLower`, `trim`), integrasi akhir |
| Anwar | —          | Binary search + trace, shift left, insertion |
| Julia | —          | Pinjam/kembalikan buku, antrean FIFO, laporan, file handling |

- **Mata kuliah:** Fundamental Programming (C++)
- **Program studi:** S1 Ilmu Komputer — UNU Blitar
- **Presentasi & wawancara:** 11–15 Januari 2027

## Fitur

| Menu | Fitur | Konsep yang dipakai |
|------|-------|---------------------|
| 1 | Lihat Rak Buku sebagai rak kotak **2 tingkat × 5 kolom** (termasuk slot kosong) | Array statis, perulangan, fungsi bantu tampilan (`rataTengah`, `bungkus2Baris`) |
| 2 | Cari Buku dengan *trace* posisi **Baris–Kolom** rak langkah demi langkah | Binary Search, `formatPosisiRak` |
| 3 | Pinjam Buku (rak bergeser ke kiri) + masuk antrean bila buku sedang dipinjam | Shift Left, `queue` FIFO |
| 4 | Kembalikan Buku (langsung ke pengantre terdepan, atau disisipkan tersusun ke rak) | Queue FIFO, Insertion |
| 5 | Laporan & Antrean (pinjaman aktif, antrean, sisa slot) | `vector`, `struct` |
| 6 | Tambah Buku Baru (tervalidasi, langsung masuk posisi terurut) | Percabangan, insertion |
| 7 | Keluar (semua data disimpan) | File handling (`fstream`) |

Menu **Lihat Rak** menampilkan rak sebagai kotak-kotak ASCII (`+`, `-`, `|`) **2 tingkat × 5 kolom** (total 10 slot) persis seperti rak perpustakaan fisik: judul panjang dibungkus maks. 2 baris (dipotong `...` bila lebih), teks diratakan di tengah, dan di bawah kotak tercetak daftar semua buku terisi. Setiap operasi penting juga menampilkan **trace** (langkah geser kiri/kanan, serta langkah `Cek Baris X, Kolom Y -> cari ke kiri/kanan/cocok!` pada binary search) agar cara kerja algoritmanya mudah dijelaskan saat presentasi.

## Topik C++ yang Diterapkan

- Variabel & `const` (`KAPASITAS`, nama file)
- Percabangan (`switch-case` menu, `if-else` validasi)
- Perulangan (`do-while` menu, `for`/`while` pergeseran dan pencarian)
- Array statis, `vector`, `queue`, dan `struct` (`Buku`, `Rak`, `Pinjaman`, `AntreanBuku`)
- Fungsi modular (`keLower`, `trim`, `bacaAngka`, `bacaTeks`, `formatPosisiRak`, `rataTengah`, `bungkus2Baris`, `binarySearchTrace`, `pinjamBuku`, `kembalikanBuku`, `muatData`, `simpanData`, dll.)
- File handling (`fstream`) — simpan/muat rak, pinjaman aktif, dan antrean

## Cara Menjalankan

Butuh compiler C++ (mis. **g++** dari MinGW/MSYS2 di Windows, atau `g++` di Linux/macOS).

```bash
# Compile (C++17)
g++ -std=c++17 -Wall -Wextra -o RakPintar RakPintar.cpp

# Jalankan
./RakPintar        # Linux/macOS
RakPintar.exe      # Windows
```

> Pertama kali dijalankan, program memuat 5 buku contoh. Pilih menu **7 (Keluar)** untuk menyimpan perubahan.

## Data & File Penyimpanan

| File | Isi |
|------|-----|
| `data_rak.txt` | Buku yang ada di rak terurut — format `id\|judul` |
| `data_pinjam.txt` | Buku yang sedang dipinjam — format `id\|judul\|namaPeminjam` |
| `data_antrean.txt` | Pengantre per judul (FIFO) — format `judulKey\|judulAsli\|namaPeminjam` |

Ketiganya dibuat/diperbarui otomatis dan dimuat saat program dimulai. File runtime (dan hasil compile `.exe`) tidak ikut disimpan di repository — lihat `.gitignore`.

## Aturan Data

- Rak selalu **terurut A–Z** berdasarkan judul (case-insensitive) — prasyarat binary search.
- Judul buku **unik** di seluruh sistem (rak + pinjaman aktif); `id` juga unik.
- Kapasitas total **10 buku** (`di rak + dipinjam ≤ 10`).
- Buku yang sedang dipinjam tidak ada di rak, melainkan tercatat di daftar pinjaman.
- Antrean hanya ada untuk buku yang sedang dipinjam, dan bersifat **FIFO per judul**.

## Struktur Repository

```
RakPintar/
├── RakPintar.cpp      # Seluruh program (menu, algoritma, file handling)
├── plan_RakPintar.md  # Rencana pengerjaan, desain data, dan test plan
├── README.md
└── .gitignore
```

Rancangan lengkap (struktur data, alur tiap menu, format file, pembagian tugas, dan skenario uji) ada di [`plan_RakPintar.md`](plan_RakPintar.md).

## Contoh Tampilan

```
====================================
          RAK PINTAR (CLI)
====================================
  1. Lihat Rak Buku
  2. Cari Buku (Binary Search)
  3. Pinjam Buku
  4. Kembalikan Buku
  5. Laporan & Antrean
  6. Tambah Buku Baru
  7. Keluar
------------------------------------
  Pilih menu (1-7): 1
=== ISI RAK BUKU ===
  Tingkat 1 (slot 1-5):
  +------------------+------------------+------------------+------------------+------------------+
  |  B01|Algoritma   |  B02|Basis Data  |  B03|C++ Dasar   | B04|Pemrograman  |B05|Struktur Data |
  |      Dasar       |                  |                  |       C++        |                  |
  +------------------+------------------+------------------+------------------+------------------+
  Tingkat 2 (slot 6-10):
  +------------------+------------------+------------------+------------------+------------------+
  |     (kosong)     |     (kosong)     |     (kosong)     |     (kosong)     |     (kosong)     |
  |                  |                  |                  |                  |                  |
  +------------------+------------------+------------------+------------------+------------------+

  Daftar buku di rak:
  B01|Algoritma Dasar
  B02|Basis Data
  B03|C++ Dasar
  B04|Pemrograman C++
  B05|Struktur Data
  Terisi: 5/10

  Pilih menu (1-7): 2
--- CARI BUKU (Binary Search) ---
  Judul yang dicari: Basis Data
Mencari: "Basis Data"
  Cek Baris 1, Kolom 3 ("C++ Dasar") -> cari ke kiri
  Cek Baris 1, Kolom 1 ("Algoritma Dasar") -> cari ke kanan
  Cek Baris 1, Kolom 2 ("Basis Data") -> cocok!
Hasil: Buku "Basis Data" ditemukan di Baris 1, Kolom 2 (slot 2) dalam 3 langkah.
  Detail: B02 | Basis Data
```
