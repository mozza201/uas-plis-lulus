# Integrasi Menu dan Ranking — Tahap 08

Dokumen ini mencatat integrasi modul yang sudah dibuat pada tahap 04–07 menjadi
aplikasi console K12, perhitungan skor akhir, ranking, CRUD, pencarian, dan
penanganan input.

## 1. Cakupan tahap ini

- Menyatukan linked list manual, CRUD, validasi status, M1, M2, skor akhir `S`,
  Selection Sort, Linear Search, dan menu console.
- Menghitung `S = 0.50*M1 + 0.50*M2` hanya untuk record `VALID`.
- Menampilkan skor indikator, M1, M2, S, peringkat, serta alasan record
  `DATA_INCOMPLETE`/`INVALID` tidak masuk ranking.
- Menyediakan seluruh entri menu tahap 08: tampil, tambah, ubah, hapus, cari,
  hitung skor, ranking, riwayat, simpan, muat, keluar.
- Menguji end-to-end dengan dataset 30 record, input tidak sah, list kosong, dan
  EOF.

Catatan pembaruan tahap 09: menu **8 Riwayat/Undo** dan **9 Simpan CSV** kini
aktif. Stack LIFO manual, undo, escaping CSV, dan load transaksional dijelaskan
di `docs/stack_file_handling.md`. Tabel dan batasan di bawah yang menyebut
“tahap 08” dipertahankan sebagai catatan historis; perilaku aplikasi terbaru
mengikuti tahap 09.

## 2. Struktur integrasi

| Bagian | File | Peran |
|---|---|---|
| Model dan status | `src/candidate.h` | `Candidate`, `DataStatus`, sentinel missing. |
| Validasi | `src/validation.*` | Mengisi status dan alasan. |
| Linked list | `src/linked_list.*` | Penyimpanan utama, traversal pointer, update/hapus. |
| Loader CSV | `src/csv_loader.*` | Muat data tervalidasi. |
| M1 | `src/m1.*` | Skor slot/waktu/durasi dan agregasi M1. |
| M2 | `src/m2.*` | Skor fasilitas/kapasitas/prioritas dan agregasi M2. |
| Integrasi skor | `src/scoring.*` | Filter `VALID`, hitung M1/M2, tulis `S` kembali ke node. |
| Sorting/searching | `src/algorithms.*` | Selection Sort manual, Linear Search manual. |
| Ranking | `src/ranking.*` | Kumpulkan `VALID`, urutkan skor menurun, tie-break ID. |
| Menu/aplikasi | `src/app.*` | Loop menu, CRUD, tampilan, input, error handling. |
| Entry point | `src/main.cpp` | Menjalankan aplikasi, path dataset opsional. |

Alur skor:

```text
LinkedList
  -> kumpulkan node VALID ke vector
  -> hitung batas + M1 semua VALID
  -> hitung batas + M2 semua VALID
  -> S = 0.50*M1 + 0.50*M2
  -> tulis kembali ke node berdasarkan ID
  -> ranking: salin VALID, Selection Sort S menurun, tie-break ID menaik
```

Lokasi kode utama:

| Fungsi | Lokasi |
|---|---|
| Konstanta bobot final | `src/scoring.h:8` |
| `hitungSkorAkhir` | `src/scoring.cpp:25` |
| Loop menu | `src/app.cpp:774` |
| Tambah data | `src/app.cpp:259` |
| Ubah data | `src/app.cpp:308` |
| Hapus data | `src/app.cpp:362` |
| Cari data | `src/app.cpp:403` |
| Hitung/tampil skor | `src/app.cpp:457` |
| Ranking dan alasan | `src/app.cpp:543` |
| Riwayat/undo | `src/app.cpp:625` |
| Simpan CSV | `src/app.cpp:682` |
| Muat CSV transaksional | `src/app.cpp:707` |
| Entry point | `src/main.cpp:8` |

## 3. Menu aplikasi

| No | Menu | Perilaku terbaru |
|---:|---|---|
| 1 | Tampilkan data | Traversal linked list, status, dan alasan status. |
| 2 | Tambah data | Input field, klasifikasi status, `insertBack`, ID duplikat ditolak. |
| 3 | Ubah data | Linear Search ID, tampilkan data lama, ganti field, klasifikasi ulang. |
| 4 | Hapus data | Linear Search ID, `removeById`, konfirmasi jumlah data. |
| 5 | Cari data | Submenu ID atau nama lab; memakai Linear Search manual. |
| 6 | Hitung skor | Normalisasi, M1, M2, S, tampilan 2 desimal, alasan non-VALID. |
| 7 | Ranking | Hitung otomatis bila skor belum aktual, Selection Sort, tie-break ID, alasan non-VALID. |
| 8 | Riwayat/Undo aksi | Menampilkan Stack LIFO dan meng-undo aksi teratas. |
| 9 | Simpan CSV | Menulis CSV dengan escaping dan pelaporan error I/O. |
| 10 | Muat CSV | Path opsional; load transaksional; hanya mengganti data bila seluruh record VALID, tidak ada baris ditolak, dan jumlah tepat 30 (mode utama). Riwayat dikosongkan setelah berhasil. |
| 0 | Keluar | Membersihkan linked list dan selesai. |

Judul menu menampilkan jumlah record aktif.

## 4. Perhitungan skor akhir

```text
M1 = 0.50*s_slot + 0.30*s_waktu + 0.20*s_durasi
M2 = 0.45*s_fasilitas + 0.35*s_kapasitas + 0.20*s_prioritas
S  = 0.50*M1 + 0.50*M2
```

- Bobot tidak diubah dari spesifikasi K12.
- Normalisasi min–maks hanya dari record `VALID` pada data aktif.
- Skor internal disimpan penuh; tampilan memakai 2 desimal.
- Sebelum menghitung, seluruh skor lama dibersihkan agar hasil CRUD tidak
  memakai nilai basi.
- Bila tidak ada `VALID`, M1/M2/S tidak dihitung dan menu melaporkan E002.
- Bila `max == min` pada indikator, skor indikator 50.

Contoh aktual dataset 30 record:

| Record | M1 | M2 | S (tampilan) |
|---|---:|---:|---:|
| `LAB-001` | 98.6667 | 99.1000 | **98.88** |
| `LAB-002` | 3.6000 | 14.0000 | **8.80** |
| `LAB-003` | 57.8333 | 68.4615 | **63.15** |

## 5. Ranking

1. Kandidat hanya record `VALID`.
2. Urutkan `S` menurun memakai Selection Sort manual di `src/algorithms.cpp`.
3. Tie-break `id` menaik; dataset memiliki `LAB-028` dan `LAB-029` dengan skor
   sama untuk menguji determinisme.
4. Ranking menampilkan peringkat, ID, nama lab, M1, M2, S, dan status.
5. Bagian terpisah menampilkan record `DATA_INCOMPLETE`/`INVALID` beserta
   alasannya, sehingga jelas mengapa tidak masuk ranking.
6. Bila skor belum aktual setelah CRUD/muat, ranking menghitung ulang lebih dulu.

## 6. Validasi input dan error handling

| Kondisi | Penanganan |
|---|---|
| Menu kosong | Pesan `Pilihan tidak boleh kosong`, kembali ke menu. |
| Menu nonangka/desimal | Pesan `Pilihan harus berupa angka bulat`, kembali ke menu. |
| Menu di luar 0–10 | Pesan pilihan tidak dikenal, kembali ke menu. |
| Angka field nonangka | Operasi dibatalkan, pesan jelas, tidak crash. |
| Field teks/angka kosong atau `-`/`NA`/`null` | Disimpan sebagai missing; status `DATA_INCOMPLETE`, bukan 0. |
| Nilai di luar rentang | Status `INVALID` dan alasan ditampilkan. |
| ID kosong/duplikat | Operasi ditolak. |
| ID tidak ditemukan (ubah/hapus/cari) | Pesan tidak ditemukan, kembali ke menu. |
| List kosong | Tampil pesan list kosong; hitung/ranking E002. |
| EOF pada menu atau tengah input | Keluar dengan aman tanpa loop tak berujung. |
| File muat gagal/header salah/kosong | Data aktif dipertahankan, alasan dicetak. |
| `std::bad_alloc` | Ditangkap di `main`, aplikasi berhenti aman tanpa crash. |

## 7. Cara build dan menjalankan

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
    src/linked_list.cpp src/validation.cpp src/csv_loader.cpp \
    src/algorithms.cpp src/ranking.cpp src/m1.cpp src/m2.cpp \
    src/scoring.cpp src/app.cpp src/main.cpp -o app_k12
./app_k12
./app_k12 data/dataset_synthetic.csv
```

Build uji dengan sanitizer:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined \
    -fno-omit-frame-pointer -g -Isrc \
    src/linked_list.cpp src/validation.cpp src/csv_loader.cpp \
    src/csv_store.cpp src/stack_history.cpp src/algorithms.cpp \
    src/ranking.cpp src/m1.cpp src/m2.cpp src/scoring.cpp src/app.cpp \
    tests/test_stage08.cpp -o /tmp/opencode/test_stage08
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage08
```

## 8. Bukti pengujian

- Kompilasi aplikasi dan test: exit 0, tanpa warning.
- Unit/end-to-end test: **49 PASS, 0 FAIL**, ringkasan `SEMUA PASS`.
- ASan/UBSan: tidak ada leak/use-after-free/double free.
- Cakupan: 30 record, formula S, batas M1/M2, ranking menurun, tie-break
  `LAB-028`/`LAB-029`, hanya VALID yang dihitung, CRUD, cari ID/nama lab,
  input nonangka/kosong/di luar menu, `DATA_INCOMPLETE`/`INVALID` beserta alasan,
  muat gagal mempertahankan data, muat ulang 30 record, penjelasan `max==min`,
  list kosong, dan EOF.
- Log: `evidence/stage08_test.log`.

## 9. Asumsi dan keterbatasan

1. Semua data adalah data sintetis/fiktif; tidak ada data nyata.
2. Record yang ditambah lewat menu diberi metadata `data_origin=SYNTHETIC` dan
   `seed=42` agar konsisten dengan dataset simulasi.
3. Sejak tahap 09, `Muat CSV` memakai loader transaksional: data aktif hanya
   diganti bila seluruh record valid dan jumlahnya tepat 30 untuk mode utama.
   Riwayat dikosongkan setelah muat berhasil.
4. Riwayat/undo aktif dengan Stack LIFO manual berkapasitas 100 aksi.
5. Penulisan CSV aktif dengan escaping koma/kutip dan pelaporan error I/O.
6. Kategori/label akhir tidak ditambahkan pada tahap ini; yang ditampilkan hanya
   status data dan skor numerik.
7. Interpretasi URGENCY tetap mengikuti `docs/design.md §3.3`.
