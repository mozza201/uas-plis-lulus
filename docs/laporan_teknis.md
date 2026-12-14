# Laporan Teknis — K12 Pengelolaan Penggunaan Laboratorium

> Kelompok **K12 — Pengelolaan Penggunaan Laboratorium**. Laporan ini merangkum implementasi C++17, demo web statis, pengujian, validasi, dan audit final. Data bersifat sintetis; tidak ada klaim validitas empiris, kausalitas, keadilan, keselamatan, atau sertifikasi.

## 1. Masalah dan kebutuhan

### 1.1 Masalah

Pengelola laboratorium perlu membandingkan permohonan penggunaan laboratorium yang berbeda slot, waktu, durasi, fasilitas, kapasitas, dan prioritas. Perbandingan manual rawan tidak konsisten karena:

- satuan indikator berbeda (slot, jam, orang, level ordinal, skor 0–100);
- data dapat kosong atau di luar rentang;
- permohonan yang tidak lengkap tidak boleh dianggap bernilai nol;
- bobot antarmodul harus diterapkan setelah normalisasi;
- hasil harus dapat ditelusuri, diuji, dan didemonstrasikan.

### 1.2 Kebutuhan fungsional utama

1. Memuat dan menampilkan 30 record sintetis.
2. Menambah, mengubah, menghapus, mencari, dan menyimpan/memuat data.
3. Mengklasifikasikan data menjadi `VALID`, `DATA_INCOMPLETE`, atau `INVALID`.
4. Menghitung M1, M2, dan S dengan bobot yang ditetapkan.
5. Meranking hanya record `VALID`.
6. Menyediakan riwayat aksi LIFO dan undo.
7. Menyediakan demo web statis untuk dosen tanpa backend.

### 1.3 Kebutuhan nonfungsional

- C++17, `g++`, standard library; tanpa Python sebagai implementasi utama.
- Tidak memakai `std::sort`, `std::find`, `std::list`, atau `std::stack` untuk menggantikan materi manual.
- Dataset tepat 30 record, fiktif, seed 42, reproducible.
- Build/test harus jujur dan dapat direproduksi.
- Tidak ada token, password, API key, atau secret di repository.
- Tidak ada layanan berbayar atau dependency berbayar.

## 2. Desain IPO dan alur

### 2.1 IPO keseluruhan

| Tahap | Isi |
|---|---|
| Input | Dataset CSV 30 record; pilihan menu; input CRUD; path simpan/muat; data form web. |
| Process | Load/validasi; CRUD linked list; klasifikasi status; normalisasi min–maks dari record VALID; hitung M1/M2/S; Selection Sort; Linear Search; stack undo; simpan/muat transaksional. |
| Output | Tabel data; status dan alasan; skor 2 desimal; ranking; hasil pencarian; riwayat aksi; file CSV; tampilan web. |

### 2.2 Alur ringkas

```mermaid
flowchart TD
    A[Mulai] --> B[Muat CSV 30 record]
    B --> C[Validasi dan klasifikasi status]
    C --> D[Menu aplikasi]
    D --> E{Pilihan}
    E -->|CRUD| F[Linked List manual]
    E -->|Cari| G[Linear Search manual]
    E -->|Hitung skor| H[Normalisasi VALID lalu M1, M2, S]
    E -->|Ranking| I[Selection Sort manual]
    E -->|Riwayat| J[Stack LIFO dan undo]
    E -->|Simpan/Muat| K[CSV transaksional]
    F --> D
    G --> D
    H --> D
    I --> D
    J --> D
    K --> D
    E -->|Keluar| L[Bersihkan linked list]
    L --> M[Selesai]
```

Flowchart lengkap (IPO per modul, CRUD, skoring, ranking, searching, stack, file handling) tersedia di `docs/design.md`. Rendering Mermaid dengan CLI **NOT RUN** karena `mmdc` tidak tersedia; dokumen divalidasi secara struktural.

## 3. Struktur data

| Struktur | Lokasi | Peran |
|---|---|---|
| `Candidate` | `src/candidate.h` | Satu record permohonan: ID, lab, pemohon, enam indikator, status, alasan, skor indikator, M1, M2, S. |
| `Node` | `src/linked_list.h` | Simpul dengan `Candidate data` dan `Node* next`. |
| `LinkedList` | `src/linked_list.h` | Kepemilikan `head_` dan `size_`; operasi insert/find/update/remove/clear. |
| `ActionStack` | `src/stack_history.h` | Array `Aksi items_[100]` dengan indeks `top_` untuk undo LIFO. |
| `M1Bounds`, `M2Bounds` | `src/m1.h`, `src/m2.h` | Batas min–maks dari record VALID. |
| `RankingResult` | `src/ranking.h` | Daftar candidate terurut, jumlah valid, jumlah diabaikan. |

Pointer digunakan nyata untuk rantai `head -> next -> ... -> nullptr`, pencarian node, penyisipan, penghapusan, dan pertukaran kepemilikan list. Tidak ada `std::list`.

## 4. Formula dan normalisasi

```text
S = 0.50*M1 + 0.50*M2

M1 = 0.50*s_slot + 0.30*s_waktu + 0.20*s_durasi
M2 = 0.45*s_fasilitas + 0.35*s_kapasitas + 0.20*s_prioritas
```

| Indikator | Arah | Konversi |
|---|---|---|
| `slot_tersedia` | BENEFIT | `100*(x-min)/(max-min)` |
| `kesesuaian_waktu` | BENEFIT | `100*(x-min)/(max-min)` |
| `durasi_jam` | COST | `100*(max-x)/(max-min)` |
| `kesesuaian_fasilitas` | BENEFIT | `100*(x-min)/(max-min)` |
| `kapasitas_orang` | BENEFIT | `100*(x-min)/(max-min)` |
| `prioritas_level` | URGENCY | ordinal 0–4 = 0/25/50/75/100, lalu BENEFIT |

Aturan:

- Normalisasi hanya memakai record `VALID` pada dataset dan skenario yang sama.
- Jika `max == min`, skor indikator = 50 dan alasan ditampilkan.
- Presisi internal dipertahankan; tampilan skor 2 desimal.
- Record `DATA_INCOMPLETE`/`INVALID` tidak diberi skor nol dan tidak masuk ranking.
- Bobot tidak diubah: M1 50/30/20; M2 45/35/20; final 50/50.

## 5. Generator data

- Implementasi: `tools/generate_data.cpp`.
- Jumlah: tepat 30 record; seluruhnya fiktif dan `VALID`.
- Seed: 42; model profil delapan laboratorium dan skenario kegiatan.
- ID: `LAB-001`..`LAB-030`.
- Metadata: `data_origin=SYNTHETIC`, `seed=42`.
- Tie sengaja dibuat: `LAB-028` dan `LAB-029` identik untuk menguji tie-break ID.
- Reproduksibilitas: hash dataset aktual
  `e90dc20c867a718ece9f4d6d8a4169acc6bab3a64ef36e60b42f6bf5bed2320c`.
- Data tidak memuat nama orang nyata, email, telepon, atau identitas pribadi.

## 6. Pemetaan enam materi RPS

Ringkasan; detail file/fungsi/bukti ada di `docs/pemetaan_materi_rps.md`.

| Materi | Implementasi utama | Bukti |
|---|---|---|
| Sorting manual | `selectionSortByScore`, `selectionSortByPriority` di `src/algorithms.cpp`; ranking di `src/ranking.cpp` | T10-170..T10-174 di `evidence/stage10_test.log`; `evidence/stage12_app_ranking.log` |
| Searching manual | `linearSearchById`, `linearSearchByLab` di `src/algorithms.cpp` | T10-180..T10-184; menu 5; `evidence/stage10_reference.log` |
| Pointer | `Node* head_`, `next`, operasi insert/find/remove | T10-190..T10-199; `docs/pointer_linked_list.md` |
| Linked List manual | `src/linked_list.h/.cpp`; tanpa `std::list` | T10-190..T10-199; audit fungsi terlarang |
| Stack LIFO manual | `ActionStack` di `src/stack_history.*`; undo menu 8 | T10-210..T10-215; `docs/stack_file_handling.md` |
| Call Stack | Rantai `jalankanAplikasi` -> handler -> `buildRankingByScore` -> `bangunRanking` -> `kumpulkanNodeRekursif`; M1/M2 berlapis | T10-200; `docs/algorithm_notes.md`, `docs/design.md` |

## 7. Implementasi

| Modul | File | Isi |
|---|---|---|
| Entry point | `src/main.cpp` | Memanggil `jalankanAplikasi`. |
| Menu/UI | `src/app.cpp` | Menu 0–10, input, CRUD, skor, ranking, riwayat, simpan/muat. |
| Validasi | `src/validation.*` | Klasifikasi status dan alasan. |
| Linked list | `src/linked_list.*` | CRUD dan pointer manual. |
| CSV awal | `src/csv_loader.*` | Parsing dataset, isu baris, tolak duplikat. |
| CSV simpan/muat | `src/csv_store.*` | Escaping, transaksi, validasi 30 baris. |
| M1 | `src/m1.*` | Batas, konversi BENEFIT/COST, agregasi. |
| M2 | `src/m2.*` | Ordinal prioritas, konversi, agregasi. |
| Skor akhir | `src/scoring.*` | Pembersihan skor, hitung semua VALID. |
| Searching/Sorting | `src/algorithms.*` | Linear Search dan Selection Sort manual. |
| Ranking | `src/ranking.*` | Kumpulkan VALID, ranking, call stack rekursif. |
| Stack | `src/stack_history.*` | Stack LIFO undo. |
| Generator | `tools/generate_data.cpp` | Dataset sintetis reproducible. |
| Validator | `tools/validasi_sensitivitas.cpp` | Validasi, statistik, korelasi, 9 skenario what-if. |
| Web | `web/index.html`, `web/style.css`, `web/app.js` | Demo statis; mesin JavaScript `K12Engine`; UI DOM. |
| Pages copy | `docs/index.html`, `docs/style.css`, `docs/app.js` | Salinan demo untuk GitHub Pages. |

### 7.1 Demo web

Demo web menyediakan:

- tabel 30 record dengan status dan alasan;
- form tambah record dengan validasi `DATA_INCOMPLETE`/`INVALID`;
- perhitungan ulang M1/M2/S dari record VALID aktif;
- ranking dengan Selection Sort manual;
- pencarian ID/nama lab dengan Linear Search manual;
- hapus record dan muat ulang dataset.

Mesin JavaScript diekspos sebagai `K12Engine` agar dapat diuji Node tanpa DOM. UI browser belum diuji karena tidak ada browser terpasang; yang diuji adalah sintaks, mesin, dan struktur statis.

## 8. Pengujian final

### 8.1 Build

| Item | Hasil | Log |
|---|---|---|
| Aplikasi `src/*.cpp` | exit 0, tanpa warning | `evidence/stage12_build.log` (0 byte) |
| Harness `tests/test_stage10.cpp` | exit 0, tanpa warning | `evidence/stage12_test_build.log` (0 byte) |
| Validator `tools/validasi_sensitivitas.cpp` | exit 0, tanpa warning | `evidence/stage12_validate_build.log` (0 byte) |
| Build sanitizer | exit 0 | `evidence/stage12_sanitizer_build.log` (0 byte) |

### 8.2 Hasil uji

| Uji | Hasil aktual | Status |
|---|---|---|
| Harness C++ tahap 10 | 106 PASS, 0 FAIL | PASS |
| ASan/UBSan harness | 106 PASS, tidak ada laporan memori | PASS |
| Validator dataset utama | 30 record, header/status/metadata PASS | PASS |
| Validator negatif | 4 fixture/dataset ditolak dengan temuan | PASS |
| Web syntax | `node --check web/app.js` exit 0 | PASS |
| Web parity | 13/13 PASS | PASS |
| Regresi tahap 04–09 | 6/6 suite PASS (tahap 10) | PASS |
| UI browser | Tidak ada browser terpasang | NOT RUN |
| Mermaid render | `mmdc` tidak tersedia | NOT RUN |

Log utama: `evidence/stage12_test.log`, `evidence/stage12_sanitizer.log`, `evidence/stage12_validate.log`, `evidence/stage12_web_parity.log`.

### 8.3 Nilai kunci

| Record | M1 | M2 | S | Peringkat |
|---|---:|---:|---:|---:|
| LAB-001 | 98.67 | 99.10 | 98.88 | 1 |
| LAB-020 | 79.59 | 79.62 | 79.60 | 2 |
| LAB-003 | 57.83 | 68.46 | 63.15 | 9 |
| LAB-028 | 45.62 | 56.59 | 51.11 | 18 |
| LAB-029 | 45.62 | 56.59 | 51.11 | 19 |
| LAB-002 | 3.60 | 14.00 | 8.80 | 30 |

## 9. Validasi, statistik, dan sensitivitas

Ringkasan dari `docs/validation_report.md`:

- 30/30 record awal `VALID`; ID unik dan berurutan.
- Statistik M1 mean 54.17 / median 51.75; M2 mean 56.27 / median 58.55; S mean 55.22 / median 52.48.
- Korelasi sintetis: slot–waktu 0.6338; slot–kapasitas 0.9213; prioritas–waktu 0.2413; prioritas–durasi 0.0039.
- Outlier IQR tidak dihapus; sebagian berasal dari record batas yang memang dirancang.
- Baseline tidak memiliki `max == min`; uji seragam 30 record menghasilkan semua indikator, M1, M2, dan S = 50.
- Sembilan skenario what-if tidak mengubah bobot baseline; `LAB-001` tetap peringkat 1; Top-5 overlap 4–5; Spearman 0.9448–0.9969.
- Hasil sensitivitas adalah simulasi kebijakan, bukan bukti keadilan empiris.

## 10. Audit final

Lihat `docs/audit_final.md` untuk rincian perintah dan hasil.

| Audit | Hasil |
|---|---|
| Token/API key/password/secret di repo | Tidak ditemukan pola kredensial pada audit file proyek |
| File kredensial umum (`.env`, private key) | Tidak ditemukan |
| Layanan/dependency berbayar | Tidak ada; web tanpa CDN/API/database |
| Fungsi C++ terlarang | Tidak ada `std::sort`, `std::find`, `std::list`, `std::stack` |
| URL palsu | Tidak ada; `WEB_DEMO_URL.txt` berisi status blokir |
| Persetujuan publikasi | Belum diberikan |
| Commit/push/Pages | Belum dijalankan |
| Repo remote | `mozza201/uas-plis-lulus`, terdeteksi publik |

## 11. Keterbatasan dan rekomendasi

1. Dataset 30 record sintetis tidak dapat dipakai untuk generalisasi populasi nyata.
2. Bobot dan formula adalah simulasi UAS, bukan kebijakan resmi atau standar keselamatan.
3. UI web belum diuji di browser; diperlukan uji manual setelah browser tersedia atau setelah deployment.
4. URL demo belum aktif; publikasi memerlukan persetujuan eksplisit dan verifikasi tanpa login.
5. Rendering Mermaid belum dijalankan; flowchart perlu diperiksa visual bila alat tersedia.
6. Kategori label akhir tidak ditambahkan secara diam-diam; hanya status validasi dan skor yang dilaporkan.
7. Jika Big Pickle/Codespaces mencapai batas gratis, pekerjaan harus dihentikan tanpa berpindah provider atau mengaktifkan billing.
