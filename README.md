# K12 — Pengelolaan Penggunaan Laboratorium

Repositori tugas UAS simulasi pengelolaan penggunaan laboratorium. Aplikasi utama adalah program console **C++17**; demo web statis disediakan sebagai alat bantu presentasi. Seluruh data adalah **30 record sintetis** yang reproducible dengan seed `42`, bukan data nyata.

## Status

| Komponen | Status |
|---|---|
| Aplikasi console C++17 | Selesai, build dan 106 pemeriksaan lulus |
| Validasi dan sensitivitas | Selesai, validator dataset PASS dan 9 skenario what-if |
| Demo web statis | File tersedia dan parity mesin JavaScript diuji 13/13 PASS |
| Uji UI di browser | **NOT RUN** — tidak ada browser terpasang di Codespace ini |
| Publikasi GitHub Pages | **DEPLOY_BLOCKED** — belum ada persetujuan publikasi eksplisit |
| URL demo | **NOT VERIFIED**; lihat `WEB_DEMO_URL.txt` |

> Demo web tidak menggantikan implementasi C++17. GitHub Pages hanya menghosting file statis; browser tidak menjalankan binary C++.

## Akses demo web

### Lokal di Codespaces

1. Buka `web/index.html` langsung di browser melalui fitur preview Codespaces, atau
2. Buka salinan Pages-ready di `docs/index.html`.

Demo tidak memerlukan server, database, API, CDN, atau layanan berbayar.

### URL untuk dosen

URL GitHub Pages **belum diterbitkan**. Publikasi menunggu persetujuan eksplisit mahasiswa/kelompok dan pemeriksaan akhir. Status aktual selalu dicatat di `WEB_DEMO_URL.txt`.

Jangan mengarang URL. Jika nanti disetujui dan deployment berhasil diverifikasi tanpa login, URL aktif akan diisi di file tersebut.

## Fitur

### Aplikasi console C++17

- Memuat dataset awal 30 record dari CSV.
- Menampilkan data aktif dan status `VALID`, `DATA_INCOMPLETE`, atau `INVALID`.
- CRUD melalui linked list manual dengan pointer nyata.
- Pencarian manual berdasarkan ID atau nama lab (Linear Search).
- Perhitungan M1, M2, dan skor akhir S dengan presisi internal.
- Ranking hanya untuk record `VALID` menggunakan Selection Sort manual.
- Riwayat aksi berbasis stack LIFO dan undo tambah/ubah/hapus.
- Simpan/muat CSV transaksional dengan escaping field.
- Menangani `max == min`, list kosong, input salah, dan EOF.

### Demo web statis

- Melihat 30 record sintetis dan status validasinya.
- Menambah record baru; field kosong menghasilkan `DATA_INCOMPLETE`, nilai di luar rentang menghasilkan `INVALID`.
- Menghitung M1, M2, S, dan ranking secara otomatis setelah data berubah.
- Mencari berdasarkan ID atau nama lab.
- Menghapus record dan memuat ulang dataset awal.
- Menampilkan alasan status dan catatan batas simulasi.
- Tidak memakai dependensi eksternal atau layanan berbayar.

## Kebutuhan

- `g++` dengan dukungan C++17 (diuji GCC 13.3).
- Node.js 18+ hanya untuk menjalankan uji parity web (diuji Node `v24.22.2`).
- Tidak ada paket pihak ketiga yang wajib dipasang.

## Build dan jalankan C++17

Dari root repository:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o /tmp/opencode/app_k12
/tmp/opencode/app_k12 data/dataset_synthetic.csv
```

Contoh noninteraktif untuk menghitung skor, menampilkan ranking, lalu keluar:

```bash
printf '6\n7\n0\n' | /tmp/opencode/app_k12 data/dataset_synthetic.csv
```

Menu aplikasi:

```text
1. Tampilkan data
2. Tambah data
3. Ubah data
4. Hapus data
5. Cari data (Linear Search)
6. Hitung skor (M1, M2, S)
7. Ranking skor akhir
8. Riwayat/Undo aksi
9. Simpan CSV
10. Muat CSV
0. Keluar
```

## Menjalankan uji

### Harness C++17 tahap 10

```bash
SRC="src/algorithms.cpp src/app.cpp src/csv_loader.cpp src/csv_store.cpp \
src/linked_list.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp \
src/stack_history.cpp src/validation.cpp"
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc tests/test_stage10.cpp $SRC \
  -o /tmp/opencode/test_stage10
/tmp/opencode/test_stage10
```

Hasil aktual terakhir: **106 PASS, 0 FAIL**, termasuk build, validasi, M1/M2/S, ranking, searching, linked list, stack, file handling, dan menu.

### Validator tahap 11

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  tools/validasi_sensitivitas.cpp src/validation.cpp src/linked_list.cpp \
  src/m1.cpp src/m2.cpp src/scoring.cpp -o /tmp/opencode/validator_k12
/tmp/opencode/validator_k12 validate data/dataset_synthetic.csv
/tmp/opencode/validator_k12 analyze data/dataset_synthetic.csv
```

Hasil aktual: validator dataset PASS; 4 fixture/dataset negatif berhasil ditolak; 9 skenario sensitivitas dijalankan tanpa mengubah bobot baseline.

### Parity web

```bash
node --check web/app.js
node tests/test_web_parity.js
```

Hasil aktual: sintaks JavaScript PASS; **13/13 pemeriksaan parity PASS** untuk 12 test vector C++ ditambah pemeriksaan dataset web. Uji ini menjalankan mesin JavaScript demo, bukan UI browser.

### Bukti

- `evidence/stage12_test.log` — 106 PASS final.
- `evidence/stage12_sanitizer.log` — 106 PASS di bawah ASan/UBSan.
- `evidence/stage12_validate.log` — validator dataset PASS.
- `evidence/stage12_web_parity.log` — 13/13 PASS.
- `docs/test_plan.md` — rencana dan hasil tahap 10.
- `docs/validation_report.md` — validasi, statistik, korelasi, sensitivitas.
- `TEST_PARITY.md` — perbandingan C++17 dan web.
- `docs/laporan_teknis.md` — laporan teknis lengkap.
- `docs/panduan_demo.md` — panduan demo 8–12 menit.
- `docs/pemetaan_materi_rps.md` — pemetaan enam materi RPS.

## Dataset

- File: `data/dataset_synthetic.csv`
- Jumlah: tepat 30 record, seluruhnya `VALID` pada dataset awal.
- ID: `LAB-001` sampai `LAB-030`.
- Metadata: `data_origin=SYNTHETIC`, `seed=42`.
- SHA-256 aktual: `e90dc20c867a718ece9f4d6d8a4169acc6bab3a64ef36e60b42f6bf5bed2320c`.
- Delapan profil lab fiktif; `LAB-028` dan `LAB-029` sengaja identik untuk menguji tie-break ID.
- Jangan menambahkan data pribadi nyata.

Kolom CSV:

```text
id,nama_lab,pemohon,slot_tersedia,kesesuaian_waktu,durasi_jam,
kesesuaian_fasilitas,kapasitas_orang,prioritas_level,data_origin,seed,status
```

Rentang: slot 0–12, waktu 0–100, durasi >0–8, fasilitas 0–100, kapasitas 0–60, prioritas 0–4.

## Formula

```text
M1 = 0.50*s_slot + 0.30*s_waktu + 0.20*s_durasi
M2 = 0.45*s_fasilitas + 0.35*s_kapasitas + 0.20*s_prioritas
S  = 0.50*M1 + 0.50*M2
```

- BENEFIT: `100*(x-min)/(max-min)`.
- COST: `100*(max-x)/(max-min)`.
- Prioritas ordinal 0–4 dipetakan ke 0/25/50/75/100.
- Normalisasi hanya memakai record `VALID` pada data aktif.
- Jika `max == min`, indikator tersebut diberi skor 50.
- Internal tidak dibulatkan; tampilan skor 2 desimal.

Formula dan bobot adalah simulasi UAS, bukan kebijakan resmi, standar keselamatan, atau sertifikasi.

## Struktur folder

```text
.
├── src/                 aplikasi C++17 (menu, linked list, M1/M2, ranking, stack, CSV)
├── tools/               generator data dan validator/sensitivitas C++17
├── data/                dataset sintetis 30 record
├── tests/               harness C++17, fixture, dan uji parity web
├── evidence/            log build/test/audit aktual
├── docs/                desain, laporan, panduan, dan salinan demo Pages
├── web/                 demo web statis
├── TEST_PARITY.md       test vector C++17 vs web
├── PROGRESS.md          status dan bukti per tahap
└── PROJECT_SPEC.md      spesifikasi proyek
```

## Troubleshooting

| Gejala | Tindakan |
|---|---|
| `g++: command not found` | Pastikan compiler C++17 tersedia di Codespaces. |
| Dataset tidak ditemukan | Jalankan dari root repo dan berikan path `data/dataset_synthetic.csv`. |
| Ranking kosong | Pastikan ada record `VALID`; record `DATA_INCOMPLETE`/`INVALID` tidak diranking. |
| Skor indikator 50 | Semua nilai indikator sama (`max == min`); ini perilaku yang dijelaskan. |
| Nama lab tidak ditemukan | Pencarian nama lab tidak peka huruf besar/kecil, tetapi harus sama dengan salah satu dari 8 profil. |
| Web tidak memuat data | Buka `web/index.html` atau `docs/index.html`; pastikan `app.js` berada di folder yang sama. |
| Uji web gagal | Jalankan `node --check web/app.js` lalu `node tests/test_web_parity.js` dari root repo. |
| URL demo belum ada | Publikasi belum disetujui; lihat `WEB_DEMO_URL.txt`. |

## Keamanan dan publikasi

- Tidak ada token, password, API key, atau secret yang sengaja disimpan di repo.
- Audit rahasia dan audit full-online/free-tier dicatat di `docs/audit_final.md`.
- Jangan mengaktifkan billing, layanan berbayar, atau hosting pihak ketiga.
- Repository remote terdeteksi `mozza201/uas-plis-lulus` dan berstatus publik, tetapi commit/push serta GitHub Pages **belum** dijalankan pada tahap 12 karena persetujuan eksplisit belum diberikan.
- Jangan menganggap repository publik sebagai bukti demo sudah terbit.

## Batasan

- Data sintetis 30 record tidak dapat dipakai untuk klaim empiris, kausalitas, keadilan, keselamatan, atau sertifikasi.
- Demo web adalah salinan logika untuk presentasi, bukan backend atau eksekusi binary C++.
- Uji UI browser belum dijalankan karena tidak ada browser di lingkungan ini.
- Rendering Mermaid belum dijalankan dengan CLI; flowchart divalidasi sebagai dokumen sumber.
