// ============================================================
// RakPintar - Program CLI Rak Buku Perpustakaan (C++)
// Mata Kuliah : Fundamental Programming (C++)
// Program Studi: S1 Ilmu Komputer - UNU Blitar
// Anggota:
//   1. Azril  (NIM: 2655201006)
//   2. Anwar
//   3. Julia
//
// Deskripsi:
//   Program mensimulasikan rak buku yang SELALU terurut
//   berdasarkan judul (A-Z, tanpa membedakan huruf besar/kecil).
//   Fitur: binary search + trace, pinjam (shift left),
//   kembalikan (insertion), antrean FIFO, laporan, file handling.
//
// Pembagian tanggung jawab pada file ini:
//   - Azril   : struct/konstanta, main + menu, utilitas input
//               (keLower, trim, bacaAngka, bacaTeks), integrasi akhir.
//               -> ditandai komentar "BAGIAN AZRIL"
//   - Anwar   : binarySearchTrace, cariPosisiSisip, geserKiri,
//               sisipTerurut, trace.
//               -> ditandai komentar "BAGIAN ANWAR"
//   - Julia   : pinjamBuku, kembalikanBuku, antrean FIFO,
//               tampilLaporan, muatData/simpanData (file handling).
//               -> ditandai komentar "BAGIAN JULIA"
//
//   Catatan: bagian Anwar & Julia di file ini adalah implementasi
//   kerja hasil integrasi awal agar program dapat dijalankan
//   end-to-end. Silakan pemilik bagian meninjau/menyempurnakan.
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cctype>

using namespace std;

// ------------------------------------------------------------
// BAGIAN AZRIL: Konstanta & Struktur Data
// ------------------------------------------------------------
const int KAPASITAS = 10;

const string FILE_RAK     = "data_rak.txt";
const string FILE_PINJAM  = "data_pinjam.txt";
const string FILE_ANTREAN = "data_antrean.txt";
const char DELIM          = '|';

struct Buku {
    string id;    // contoh: "B01"
    string judul; // judul asli (untuk tampilan)
};

struct Rak {
    Buku data[KAPASITAS]; // array statis, selalu terurut A-Z (case-insensitive)
    int jumlah = 0;       // jumlah slot terisi
};

struct Pinjaman {
    Buku buku;
    string namaPeminjam;
};

struct AntreanBuku {
    string judulKey;                     // judul dinormalisasi (lowercase, trimmed)
    string judulAsli;                    // judul untuk tampilan
    queue<string> namaPeminjam;          // FIFO: push belakang, front/pop depan
};

// ------------------------------------------------------------
// BAGIAN AZRIL: Utilitas String & Input
// ------------------------------------------------------------

// Mengubah semua huruf menjadi huruf kecil.
// Dipakai untuk SEMUA perbandingan judul (binary search, insertion,
// cek duplikat, antrean) agar pencarian tidak sensitif huruf.
string keLower(const string &s) {
    string hasil;
    hasil.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        hasil += static_cast<char>(tolower(static_cast<unsigned char>(s[i])));
    }
    return hasil;
}

// Menghapus spasi di awal dan akhir string.
string trim(const string &s) {
    size_t awal = 0;
    while (awal < s.size() && isspace(static_cast<unsigned char>(s[awal]))) ++awal;

    size_t akhir = s.size();
    while (akhir > awal && isspace(static_cast<unsigned char>(s[akhir - 1]))) --akhir;

    return s.substr(awal, akhir - awal);
}

// Kunci pencarian judul: selalu lewat trim + keLower.
string judulKey(const string &judul) {
    return keLower(trim(judul));
}

// Baca input teks dengan getline (bukan operator>>).
// - Jika kosong setelah trim, minta ulang (kecuali allowEmpty = true).
// - Mengembalikan teks yang sudah di-trim.
string bacaTeks(const string &prompt, bool allowEmpty = false) {
    string input;
    while (true) {
        cout << prompt;
        if (!getline(cin, input)) {
            return ""; // EOF (mis. input test habis): berhenti, jangan loop selamanya
        }
        input = trim(input);
        if (!input.empty() || allowEmpty) return input;
        cout << "  Input tidak boleh kosong. Coba lagi.\n";
    }
}

// Baca input angka yang aman dengan getline.
// - Menolak teks non-angka, desimal, dan angka di luar rentang [minVal, maxVal].
// - Mengembalikan nilai int yang valid.
int bacaAngka(const string &prompt, int minVal, int maxVal) {
    string input;
    while (true) {
        cout << prompt;
        if (!getline(cin, input)) {
            return minVal; // EOF: hindari infinite loop
        }
        input = trim(input);
        if (input.empty()) {
            cout << "  Input kosong. Masukkan angka " << minVal << "-" << maxVal << ".\n";
            continue;
        }
        try {
            size_t pos = 0;
            int nilai = stoi(input, &pos);
            if (pos != input.size()) throw invalid_argument("bukan angka penuh");
            if (nilai < minVal || nilai > maxVal) {
                cout << "  Angka harus antara " << minVal << " dan " << maxVal << ". Coba lagi.\n";
                continue;
            }
            return nilai;
        } catch (...) {
            cout << "  Input harus berupa angka. Coba lagi.\n";
        }
    }
}

// Membuat garis pemisah untuk tampilan.
void garis(int panjang = 52) {
    cout << string(panjang, '-') << "\n";
}

// ------------------------------------------------------------
// Deklarasi fungsi (forward declaration) agar urutan
// penulisan fungsi di bawah bebas.
// ------------------------------------------------------------
int binarySearchTrace(const Rak &rak, const string &judul);
int cariPosisiSisip(const Rak &rak, const string &judul);
int cariPinjaman(const vector<Pinjaman> &daftar, const string &judul);
int cariAntrean(const vector<AntreanBuku> &daftar, const string &keyJudul);
void geserKiri(Rak &rak, int idx, bool tampilTrace = true);
void sisipTerurut(Rak &rak, const Buku &buku, bool tampilTrace = true);

void tampilRak(const Rak &rak);
void cariBuku(const Rak &rak);
void pinjamBuku(Rak &rak, vector<Pinjaman> &daftarPinjaman, vector<AntreanBuku> &daftarAntrean);
void kembalikanBuku(Rak &rak, vector<Pinjaman> &daftarPinjaman, vector<AntreanBuku> &daftarAntrean);
void tampilLaporan(const Rak &rak, const vector<Pinjaman> &daftarPinjaman,
                   const vector<AntreanBuku> &daftarAntrean);
void tambahBukuBaru(Rak &rak, const vector<Pinjaman> &daftarPinjaman);

void muatData(Rak &rak, vector<Pinjaman> &daftarPinjaman, vector<AntreanBuku> &daftarAntrean);
void simpanData(const Rak &rak, const vector<Pinjaman> &daftarPinjaman,
                const vector<AntreanBuku> &daftarAntrean);
void seedDataAwal(Rak &rak);

// ------------------------------------------------------------
// BAGIAN ANWAR: Algoritma Inti Rak (Binary Search, Shift, Insertion)
// ------------------------------------------------------------

// Ubah indeks slot rak (0-based) menjadi posisi pada rak 2 baris x 5 kolom.
// Contoh: idx 0 -> "Baris 1, Kolom 1", idx 6 -> "Baris 2, Kolom 2".
string formatPosisiRak(int idx, int kolomPerBaris = 5) {
    if (kolomPerBaris <= 0) kolomPerBaris = 5;
    int baris = (idx / kolomPerBaris) + 1;
    int kolom = (idx % kolomPerBaris) + 1;
    return "Baris " + to_string(baris) + ", Kolom " + to_string(kolom);
}

// Binary search pada rak yang sudah terurut + trace tiap iterasi
// mengikuti susunan rak 2 baris x 5 kolom (sama seperti tampilRak()).
// Return: indeks buku ditemukan, atau -1 bila tidak ada.
int binarySearchTrace(const Rak &rak, const string &judul) {
    string key = judulKey(judul);
    string judulTampil = trim(judul);
    int kiri = 0;
    int kanan = rak.jumlah - 1;
    int langkah = 0;

    cout << "Mencari: \"" << judulTampil << "\"\n";
    if (rak.jumlah == 0) {
        cout << "Hasil: Buku \"" << judulTampil << "\" tidak ditemukan di rak.\n";
        return -1;
    }

    while (kiri <= kanan) {
        int tengah = (kiri + kanan) / 2;
        string keyTengah = judulKey(rak.data[tengah].judul);
        ++langkah;

        cout << "  Cek " << formatPosisiRak(tengah) << " (\"" << rak.data[tengah].judul << "\")";

        if (key == keyTengah) {
            cout << " -> cocok!\n";
            cout << "Hasil: Buku \"" << judulTampil << "\" ditemukan di "
                 << formatPosisiRak(tengah) << " (slot " << (tengah + 1)
                 << ") dalam " << langkah << " langkah.\n";
            return tengah;
        } else if (key < keyTengah) {
            cout << " -> cari ke kiri\n";
            kanan = tengah - 1;
        } else {
            cout << " -> cari ke kanan\n";
            kiri = tengah + 1;
        }
    }
    cout << "Hasil: Buku \"" << judulTampil << "\" tidak ditemukan di rak.\n";
    return -1;
}

// Cari posisi sisip insertion: indeks pertama yang judulKey-nya
// LEBIH BESAR dari key. Bila semua lebih kecil, return rak.jumlah.
int cariPosisiSisip(const Rak &rak, const string &judul) {
    string key = judulKey(judul);
    int pos = 0;
    while (pos < rak.jumlah && judulKey(rak.data[pos].judul) < key) ++pos;
    return pos;
}

// Hapus elemen di idx dengan menggeser semua elemen di kanannya ke kiri.
// Disiapkan untuk dipakai pinjamBuku.
void geserKiri(Rak &rak, int idx, bool tampilTrace) {
    if (idx < 0 || idx >= rak.jumlah) return;
    if (tampilTrace) {
        cout << "  Mengambil slot " << (idx + 1) << ": \"" << rak.data[idx].judul << "\"\n";
    }
    for (int i = idx; i < rak.jumlah - 1; ++i) {
        rak.data[i] = rak.data[i + 1];
        if (tampilTrace) {
            cout << "  Geser kiri: slot " << (i + 2) << " -> slot " << (i + 1)
                 << " (\"" << rak.data[i].judul << "\")\n";
        }
    }
    // Kosongkan slot terakhir agar tidak ada data "menggantung".
    rak.data[rak.jumlah - 1] = Buku{};
    rak.jumlah--;
    if (tampilTrace) {
        cout << "  Selesai. Jumlah buku di rak sekarang: " << rak.jumlah << "\n";
    }
}

// Sisipkan buku ke rak pada posisi terurut (insertion):
// geser elemen dari kanan ke kiri untuk membuka slot, lalu isi slot.
// Asumsi: rak belum penuh dan buku belum ada (cek duplikat di pemanggil).
void sisipTerurut(Rak &rak, const Buku &buku, bool tampilTrace) {
    if (rak.jumlah >= KAPASITAS) {
        if (tampilTrace) cout << "  Rak penuh, buku tidak dapat disisipkan.\n";
        return;
    }
    int pos = cariPosisiSisip(rak, buku.judul);
    if (tampilTrace) {
        cout << "  Posisi sisip slot " << (pos + 1) << " untuk \"" << buku.judul << "\"\n";
    }
    for (int i = rak.jumlah; i > pos; --i) {
        rak.data[i] = rak.data[i - 1];
        if (tampilTrace) {
            cout << "  Geser kanan: slot " << i << " -> slot " << (i + 1)
                 << " (\"" << rak.data[i].judul << "\")\n";
        }
    }
    rak.data[pos] = buku;
    rak.jumlah++;
    if (tampilTrace) {
        cout << "  Sisipkan: slot " << (pos + 1) << " = \"" << buku.judul << "\"\n";
        cout << "  Selesai. Jumlah buku di rak sekarang: " << rak.jumlah << "\n";
    }
}

// ------------------------------------------------------------
// BAGIAN AZRIL: Helper cek data (dipakai semua menu)
// ------------------------------------------------------------

bool idSudahAda(const Rak &rak, const vector<Pinjaman> &daftarPinjaman, const string &id) {
    for (int i = 0; i < rak.jumlah; ++i) {
        if (rak.data[i].id == id) return true;
    }
    for (size_t i = 0; i < daftarPinjaman.size(); ++i) {
        if (daftarPinjaman[i].buku.id == id) return true;
    }
    return false;
}

bool judulSudahAda(const Rak &rak, const vector<Pinjaman> &daftarPinjaman, const string &key) {
    for (int i = 0; i < rak.jumlah; ++i) {
        if (judulKey(rak.data[i].judul) == key) return true;
    }
    for (size_t i = 0; i < daftarPinjaman.size(); ++i) {
        if (judulKey(daftarPinjaman[i].buku.judul) == key) return true;
    }
    return false;
}

// ------------------------------------------------------------
// BAGIAN JULIA: Pencarian pinjaman & antrean
// ------------------------------------------------------------

int cariPinjaman(const vector<Pinjaman> &daftar, const string &judul) {
    string key = judulKey(judul);
    for (size_t i = 0; i < daftar.size(); ++i) {
        if (judulKey(daftar[i].buku.judul) == key) return static_cast<int>(i);
    }
    return -1;
}

int cariAntrean(const vector<AntreanBuku> &daftar, const string &keyJudul) {
    string key = judulKey(keyJudul);
    for (size_t i = 0; i < daftar.size(); ++i) {
        if (daftar[i].judulKey == key) return static_cast<int>(i);
    }
    return -1;
}

// ------------------------------------------------------------
// BAGIAN AZRIL: Tampilan Rak & Handler Menu Cari / Tambah Buku
// (Handler pinjam/kembali/laporan di bagian Julia di bawah)
// ------------------------------------------------------------

// Ratakan teks di tengah secara horizontal dalam lebar tertentu.
// Bila teks lebih panjang dari lebar, teks dipotong sampai muat.
string rataTengah(const string &teks, int lebar) {
    if (lebar <= 0) return "";
    if (static_cast<int>(teks.size()) >= lebar) return teks.substr(0, static_cast<size_t>(lebar));
    int sisa = lebar - static_cast<int>(teks.size());
    int kiri = sisa / 2;
    int kanan = sisa - kiri;
    return string(static_cast<size_t>(kiri), ' ') + teks + string(static_cast<size_t>(kanan), ' ');
}

// Bungkus teks menjadi maksimal 2 baris selebar 'lebar' karakter.
// - Pemotongan diutamakan pada batas kata (spasi); kata yang lebih
//   panjang dari lebar tetap dipotong per karakter agar tidak merusak kotak.
// - Bila teks masih bersisa setelah 2 baris, baris ke-2 dipotong
//   dan diakhiri "..." (dijamin tidak melebihi lebar).
vector<string> bungkus2Baris(const string &teks, int lebar) {
    vector<string> semuaBaris;
    string sisa = trim(teks);
    if (sisa.empty() || lebar <= 0) return {""};

    while (static_cast<int>(sisa.size()) > lebar) {
        size_t pos = sisa.rfind(' ', static_cast<size_t>(lebar));
        if (pos == string::npos || pos == 0) {
            // Tidak ada batas kata: potong keras tepat 'lebar' karakter.
            semuaBaris.push_back(sisa.substr(0, static_cast<size_t>(lebar)));
            sisa = trim(sisa.substr(static_cast<size_t>(lebar)));
        } else {
            semuaBaris.push_back(sisa.substr(0, pos));
            sisa = trim(sisa.substr(pos + 1));
        }
        if (semuaBaris.size() > 2) break; // cukup tahu teks terlalu panjang
    }
    if (!sisa.empty() && semuaBaris.size() <= 2) semuaBaris.push_back(sisa);

    if (semuaBaris.size() <= 2) return semuaBaris;

    // Lebih dari 2 baris: pertahankan baris 1, potong baris 2 + "...".
    string baris2 = semuaBaris[1];
    if (static_cast<int>(baris2.size()) + 3 > lebar) {
        size_t potong = lebar >= 3 ? static_cast<size_t>(lebar - 3) : 0;
        baris2 = trim(baris2.substr(0, potong)) + "...";
    } else {
        baris2 += "...";
    }
    return {semuaBaris[0], baris2};
}

// Tampilan rak 2 tingkat x 5 kotak (total 10 slot) memakai garis ASCII
// (+, -, |) agar aman di PowerShell Windows. Setiap kotak berisi
// "ID|Judul" (atau "(kosong)") yang dibungkus maks. 2 baris dan
// diratakan di tengah. Di bawah kotak ditampilkan daftar buku terisi.
void tampilRak(const Rak &rak) {
    const int LEBAR_ISI_KOTAK = 18; // lebar teks di dalam satu kotak
    const int KOLOM = 5;            // 5 kotak per tingkat, 2 tingkat
    const int BARIS_TEKS = 2;       // maks. 2 baris teks per kotak

    auto garisKotak = [&]() {
        cout << "  +";
        for (int k = 0; k < KOLOM; ++k) {
            cout << string(static_cast<size_t>(LEBAR_ISI_KOTAK), '-') << "+";
        }
        cout << "\n";
    };

    cout << "\n=== ISI RAK BUKU ===\n";
    for (int tingkat = 0; tingkat < 2; ++tingkat) {
        cout << "  Tingkat " << (tingkat + 1) << " (slot "
             << (tingkat * KOLOM + 1) << "-" << (tingkat * KOLOM + KOLOM) << "):\n";
        garisKotak();
        for (int b = 0; b < BARIS_TEKS; ++b) {
            cout << "  |";
            for (int k = 0; k < KOLOM; ++k) {
                int idx = tingkat * KOLOM + k;
                string isi = (idx < rak.jumlah)
                                 ? (rak.data[idx].id + "|" + rak.data[idx].judul)
                                 : string("(kosong)");
                vector<string> barisn = bungkus2Baris(isi, LEBAR_ISI_KOTAK);
                string teks = (static_cast<size_t>(b) < barisn.size()) ? barisn[static_cast<size_t>(b)] : "";
                cout << rataTengah(teks, LEBAR_ISI_KOTAK) << "|";
            }
            cout << "\n";
        }
        garisKotak();
    }

    cout << "\n  Daftar buku di rak:\n";
    if (rak.jumlah == 0) {
        cout << "  (tidak ada buku)\n";
    } else {
        for (int i = 0; i < rak.jumlah; ++i) {
            cout << "  " << rak.data[i].id << "|" << rak.data[i].judul << "\n";
        }
    }
    cout << "  Terisi: " << rak.jumlah << "/" << KAPASITAS << "\n";
}

void cariBuku(const Rak &rak) {
    cout << "\n--- CARI BUKU (Binary Search) ---\n";
    string judul = bacaTeks("  Judul yang dicari: ");
    int idx = binarySearchTrace(rak, judul);
    if (idx != -1) {
        // Baris "Hasil: ..." sudah dicetak binarySearchTrace();
        // di sini cukup tampilkan detail ID buku yang ditemukan.
        cout << "  Detail: " << rak.data[idx].id << " | " << rak.data[idx].judul << "\n";
    }
}

void tambahBukuBaru(Rak &rak, const vector<Pinjaman> &daftarPinjaman) {
    cout << "\n--- TAMBAH BUKU BARU ---\n";
    int total = rak.jumlah + static_cast<int>(daftarPinjaman.size());
    if (total >= KAPASITAS) {
        cout << "  Rak penuh (" << total << "/" << KAPASITAS << "). Tidak bisa menambah buku.\n";
        return;
    }

    string id, judul;
    while (true) {
        id = bacaTeks("  ID buku (contoh B06): ");
        if (!idSudahAda(rak, daftarPinjaman, id)) break;
        cout << "  ID \"" << id << "\" sudah dipakai. Coba ID lain.\n";
    }
    while (true) {
        judul = bacaTeks("  Judul buku: ");
        string key = judulKey(judul);
        if (!judulSudahAda(rak, daftarPinjaman, key)) break;
        cout << "  Judul \"" << judul << "\" sudah ada (di rak / sedang dipinjam). Coba judul lain.\n";
    }

    Buku bukuBaru{id, judul};
    sisipTerurut(rak, bukuBaru, true);
    cout << "  Buku \"" << judul << "\" berhasil ditambahkan.\n";
}

// ------------------------------------------------------------
// BAGIAN JULIA: Pinjam, Kembalikan, Laporan & Antrean
// ------------------------------------------------------------

void pinjamBuku(Rak &rak, vector<Pinjaman> &daftarPinjaman, vector<AntreanBuku> &daftarAntrean) {
    cout << "\n--- PINJAM BUKU ---\n";
    if (rak.jumlah == 0 && daftarPinjaman.empty()) {
        cout << "  Belum ada buku sama sekali. Tambahkan buku dulu (menu 6).\n";
        return;
    }

    string judul = bacaTeks("  Judul buku yang mau dipinjam: ");
    int idx = binarySearchTrace(rak, judul);

    if (idx != -1) {
        // Buku ada di rak -> pinjam langsung (shift left).
        Buku buku = rak.data[idx];
        string nama = bacaTeks("  Nama peminjam: ");
        daftarPinjaman.push_back(Pinjaman{buku, nama});
        geserKiri(rak, idx, true);
        cout << "  Buku \"" << buku.judul << "\" dipinjam oleh " << nama << ".\n";
        return;
    }

    // Tidak ada di rak -> cek apakah sedang dipinjam.
    int idxPinjam = cariPinjaman(daftarPinjaman, judul);
    if (idxPinjam == -1) {
        cout << "  Buku \"" << judul << "\" tidak ditemukan di rak maupun data pinjaman.\n";
        return;
    }

    // Sedang dipinjam -> tawarkan antrean FIFO.
    cout << "  Buku \"" << daftarPinjaman[idxPinjam].buku.judul
         << "\" sedang dipinjam oleh " << daftarPinjaman[idxPinjam].namaPeminjam << ".\n";
    int pilihan = bacaAngka("  Masuk daftar antrean? [1=Ya, 2=Tidak]: ", 1, 2);
    if (pilihan != 1) {
        cout << "  Oke, tidak dimasukkan ke antrean.\n";
        return;
    }

    string nama = bacaTeks("  Nama pengantre: ");
    string key = judulKey(daftarPinjaman[idxPinjam].buku.judul);
    int idxAntre = cariAntrean(daftarAntrean, key);
    if (idxAntre == -1) {
        AntreanBuku baru;
        baru.judulKey = key;
        baru.judulAsli = daftarPinjaman[idxPinjam].buku.judul;
        daftarAntrean.push_back(baru);
        idxAntre = static_cast<int>(daftarAntrean.size()) - 1;
    }
    daftarAntrean[idxAntre].namaPeminjam.push(nama);
    cout << "  " << nama << " masuk antrean untuk \"" << daftarAntrean[idxAntre].judulAsli
         << "\" (posisi antrean ke-" << daftarAntrean[idxAntre].namaPeminjam.size() << ").\n";
}

void kembalikanBuku(Rak &rak, vector<Pinjaman> &daftarPinjaman, vector<AntreanBuku> &daftarAntrean) {
    cout << "\n--- KEMBALIKAN BUKU ---\n";
    string judul = bacaTeks("  Judul buku yang dikembalikan: ");

    int idxPinjam = cariPinjaman(daftarPinjaman, judul);
    if (idxPinjam == -1) {
        cout << "  Buku \"" << judul << "\" tidak tercatat sedang dipinjam.\n";
        return;
    }

    Buku buku = daftarPinjaman[idxPinjam].buku;
    string peminjamLama = daftarPinjaman[idxPinjam].namaPeminjam;
    string key = judulKey(buku.judul);
    int idxAntre = cariAntrean(daftarAntrean, key);

    // Ada antrean -> serahkan langsung ke peminjam terdepan (FIFO).
    if (idxAntre != -1 && !daftarAntrean[idxAntre].namaPeminjam.empty()) {
        string berikutnya = daftarAntrean[idxAntre].namaPeminjam.front();
        daftarAntrean[idxAntre].namaPeminjam.pop();

        daftarPinjaman[idxPinjam].namaPeminjam = berikutnya;
        cout << "  Buku \"" << buku.judul << "\" dikembalikan oleh " << peminjamLama << ".\n";
        cout << "  Sesuai antrean FIFO, langsung dipinjam oleh " << berikutnya << ".\n";
        cout << "  (Buku tetap berstatus dipinjam, tidak masuk rak.)\n";

        if (daftarAntrean[idxAntre].namaPeminjam.empty()) {
            daftarAntrean.erase(daftarAntrean.begin() + idxAntre);
        }
        return;
    }

    // Tidak ada antrean -> hapus dari pinjaman, sisipkan tersusun ke rak.
    daftarPinjaman.erase(daftarPinjaman.begin() + idxPinjam);
    cout << "  Buku \"" << buku.judul << "\" dikembalikan oleh " << peminjamLama
         << ". Tidak ada antrean, buku masuk rak:\n";
    sisipTerurut(rak, buku, true);
}

void tampilLaporan(const Rak &rak, const vector<Pinjaman> &daftarPinjaman,
                   const vector<AntreanBuku> &daftarAntrean) {
    cout << "\n=== LAPORAN & ANTREAN ===\n";

    cout << "  Buku sedang dipinjam:\n";
    if (daftarPinjaman.empty()) {
        cout << "    (tidak ada)\n";
    } else {
        for (size_t i = 0; i < daftarPinjaman.size(); ++i) {
            cout << "    " << (i + 1) << ". " << daftarPinjaman[i].buku.judul
                 << " -> dipinjam oleh " << daftarPinjaman[i].namaPeminjam << "\n";
        }
    }

    cout << "  Antrean aktif (FIFO per judul):\n";
    bool adaAntrean = false;
    for (size_t i = 0; i < daftarAntrean.size(); ++i) {
        if (daftarAntrean[i].namaPeminjam.empty()) continue;
        adaAntrean = true;
        cout << "    * \"" << daftarAntrean[i].judulAsli << "\": ";
        // std::queue tidak bisa di-iterasi; salin ke queue sementara untuk dicetak.
        queue<string> salinan = daftarAntrean[i].namaPeminjam;
        int urutan = 1;
        while (!salinan.empty()) {
            cout << urutan++ << ". " << salinan.front();
            salinan.pop();
            if (!salinan.empty()) cout << ", ";
        }
        cout << "\n";
    }
    if (!adaAntrean) cout << "    (tidak ada)\n";

    int dipinjam = static_cast<int>(daftarPinjaman.size());
    cout << "  Ringkasan: Di rak = " << rak.jumlah
         << " | Dipinjam = " << dipinjam
         << " | Slot kosong = " << (KAPASITAS - rak.jumlah - dipinjam) << "\n";
}

// ------------------------------------------------------------
// BAGIAN JULIA: File Handling (muatData / simpanData)
// Format: id|judul   (rak)
//         id|judul|namaPeminjam   (pinjaman)
//         judulKey|judulAsli|namaPeminjam   (antrean, per nama)
// ------------------------------------------------------------

// Pecah satu baris dengan DELIM menjadi vector<string>.
vector<string> pecahBaris(const string &baris) {
    vector<string> hasil;
    stringstream ss(baris);
    string potongan;
    while (getline(ss, potongan, DELIM)) hasil.push_back(trim(potongan));
    return hasil;
}

bool fileAda(const string &namaFile) {
    ifstream f(namaFile);
    return f.good();
}

void muatData(Rak &rak, vector<Pinjaman> &daftarPinjaman, vector<AntreanBuku> &daftarAntrean) {
    // --- Rak ---
    if (fileAda(FILE_RAK)) {
        ifstream f(FILE_RAK);
        string baris;
        while (getline(f, baris)) {
            if (trim(baris).empty()) continue;
            vector<string> p = pecahBaris(baris);
            if (p.size() < 2) continue;
            if (rak.jumlah >= KAPASITAS) break;
            // Sisipkan tersusun tanpa trace agar invariant terurut tetap terjaga.
            sisipTerurut(rak, Buku{p[0], p[1]}, false);
        }
    }

    // --- Pinjaman aktif ---
    if (fileAda(FILE_PINJAM)) {
        ifstream f(FILE_PINJAM);
        string baris;
        while (getline(f, baris)) {
            if (trim(baris).empty()) continue;
            vector<string> p = pecahBaris(baris);
            if (p.size() < 3) continue;
            daftarPinjaman.push_back(Pinjaman{Buku{p[0], p[1]}, p[2]});
        }
    }

    // --- Antrean (satu nama per baris, urutan = urutan FIFO) ---
    if (fileAda(FILE_ANTREAN)) {
        ifstream f(FILE_ANTREAN);
        string baris;
        while (getline(f, baris)) {
            if (trim(baris).empty()) continue;
            vector<string> p = pecahBaris(baris);
            if (p.size() < 3) continue;
            string key = p[0];
            int idx = cariAntrean(daftarAntrean, key);
            if (idx == -1) {
                AntreanBuku baru;
                baru.judulKey = key;
                baru.judulAsli = p[1];
                daftarAntrean.push_back(baru);
                idx = static_cast<int>(daftarAntrean.size()) - 1;
            }
            daftarAntrean[idx].namaPeminjam.push(p[2]);
        }
    }
}

void simpanData(const Rak &rak, const vector<Pinjaman> &daftarPinjaman,
                const vector<AntreanBuku> &daftarAntrean) {
    // --- Rak ---
    {
        ofstream f(FILE_RAK);
        if (!f) { cout << "  PERINGATAN: gagal membuka " << FILE_RAK << " untuk disimpan!\n"; }
        else {
            for (int i = 0; i < rak.jumlah; ++i) {
                f << rak.data[i].id << DELIM << rak.data[i].judul << "\n";
            }
        }
    }
    // --- Pinjaman aktif ---
    {
        ofstream f(FILE_PINJAM);
        if (!f) { cout << "  PERINGATAN: gagal membuka " << FILE_PINJAM << " untuk disimpan!\n"; }
        else {
            for (size_t i = 0; i < daftarPinjaman.size(); ++i) {
                f << daftarPinjaman[i].buku.id << DELIM << daftarPinjaman[i].buku.judul
                  << DELIM << daftarPinjaman[i].namaPeminjam << "\n";
            }
        }
    }
    // --- Antrean: salin queue sementara agar data runtime tidak hilang ---
    {
        ofstream f(FILE_ANTREAN);
        if (!f) { cout << "  PERINGATAN: gagal membuka " << FILE_ANTREAN << " untuk disimpan!\n"; }
        else {
            for (size_t i = 0; i < daftarAntrean.size(); ++i) {
                queue<string> salinan = daftarAntrean[i].namaPeminjam;
                while (!salinan.empty()) {
                    f << daftarAntrean[i].judulKey << DELIM << daftarAntrean[i].judulAsli
                      << DELIM << salinan.front() << "\n";
                    salinan.pop();
                }
            }
        }
    }
}

// Data contoh bila file belum ada (pertama kali program dijalankan).
void seedDataAwal(Rak &rak) {
    Buku contoh[] = {
        {"B01", "Algoritma Dasar"},
        {"B02", "Basis Data"},
        {"B03", "C++ Dasar"},
        {"B04", "Pemrograman C++"},
        {"B05", "Struktur Data"},
    };
    for (size_t i = 0; i < sizeof(contoh) / sizeof(contoh[0]); ++i) {
        sisipTerurut(rak, contoh[i], false);
    }
}

// ------------------------------------------------------------
// BAGIAN AZRIL: Menu Utama & main()
// ------------------------------------------------------------

void tampilMenu() {
    cout << "\n====================================\n";
    cout << "          RAK PINTAR (CLI)\n";
    cout << "====================================\n";
    cout << "  1. Lihat Rak Buku\n";
    cout << "  2. Cari Buku (Binary Search)\n";
    cout << "  3. Pinjam Buku\n";
    cout << "  4. Kembalikan Buku\n";
    cout << "  5. Laporan & Antrean\n";
    cout << "  6. Tambah Buku Baru\n";
    cout << "  7. Keluar\n";
    garis();
}

int main() {
    Rak rak;
    vector<Pinjaman> daftarPinjaman;
    vector<AntreanBuku> daftarAntrean;

    // Muat data tersimpan; bila belum ada file rak, isi data contoh.
    if (!fileAda(FILE_RAK)) {
        seedDataAwal(rak);
        cout << "  (Data awal dimuat: 5 buku contoh. Pilih Keluar untuk menyimpan.)\n";
    } else {
        muatData(rak, daftarPinjaman, daftarAntrean);
    }

    int pilihan;
    do {
        tampilMenu();
        pilihan = bacaAngka("  Pilih menu (1-7): ", 1, 7);

        switch (pilihan) {
            case 1: tampilRak(rak); break;
            case 2: cariBuku(rak); break;
            case 3: pinjamBuku(rak, daftarPinjaman, daftarAntrean); break;
            case 4: kembalikanBuku(rak, daftarPinjaman, daftarAntrean); break;
            case 5: tampilLaporan(rak, daftarPinjaman, daftarAntrean); break;
            case 6: tambahBukuBaru(rak, daftarPinjaman); break;
            case 7:
                simpanData(rak, daftarPinjaman, daftarAntrean);
                cout << "  Data disimpan ke: " << FILE_RAK << ", " << FILE_PINJAM
                     << ", " << FILE_ANTREAN << "\n";
                cout << "  Terima kasih! Program selesai.\n";
                break;
            default:
                cout << "  Pilihan tidak dikenal.\n";
                break;
        }
    } while (pilihan != 7);

    return 0;
}
