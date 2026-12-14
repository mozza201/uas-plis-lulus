# Laporan Validasi, Statistik, dan Sensitivitas — K12

> Kelompok **K12 — Pengelolaan Penggunaan Laboratorium**. Dokumen ini memuat hasil aktual tahap 11 berdasarkan eksekusi C++17 di lingkungan Codespace ini. Data bersifat sintetis; tidak ada klaim validitas empiris, kausalitas, fairness, keselamatan, atau sertifikasi profesional.

## 1. Ruang lingkup dan berkas

| Item | Nilai |
|---|---|
| Dataset utama | `data/dataset_synthetic.csv` |
| SHA-256 dataset | `e90dc20c867a718ece9f4d6d8a4169acc6bab3a64ef36e60b42f6bf5bed2320c` |
| Jumlah record | 30, seluruhnya `VALID` |
| Tool tahap 11 | `tools/validasi_sensitivitas.cpp` |
| Build | `g++` 13.3, C++17, `-Wall -Wextra -pedantic` |
| Log analisis | `evidence/stage11_analysis.log` |
| Log validasi | `evidence/stage11_validate_main.log` dan log fixture negatif |
| Baseline bobot | M1 50/30/20, M2 45/35/20, final 50/50 — **tidak diubah** |

Perintah utama yang dijalankan:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  tools/validasi_sensitivitas.cpp src/validation.cpp src/linked_list.cpp \
  src/m1.cpp src/m2.cpp src/scoring.cpp -o /tmp/opencode/stage11

/tmp/opencode/stage11 validate data/dataset_synthetic.csv \
  > evidence/stage11_validate_main.log 2>&1

/tmp/opencode/stage11 analyze data/dataset_synthetic.csv \
  > evidence/stage11_analysis.log 2>&1
```

Build bersih: exit 0, `evidence/stage11_build.log` berukuran 0 byte (tanpa warning/error). Analisis dataset utama: exit 0. Audit ASan/UBSan: exit 0, tidak ada laporan memori (`evidence/stage11_sanitizer.log`).

## 2. Validasi struktur dan isi dataset

### 2.1 Dataset utama

| Pemeriksaan | Hasil aktual | Status |
|---|---|---|
| Header tepat 12 kolom dan namanya sesuai | 12 kolom, urutan sesuai data dictionary | PASS |
| Jumlah record | 30 baris data, 30 record terbaca | PASS |
| ID unik dan berurutan | `LAB-001`..`LAB-030`, tidak ada duplikat | PASS |
| Tipe data | Field int/double/string dapat diparse ketat; tidak ada `NaN`/`Inf` | PASS |
| Rentang | slot 0–12; waktu 0–100; durasi >0–8; fasilitas 0–100; kapasitas 0–60; prioritas 0–4 | PASS |
| Kategori | Status `VALID`; prioritas 0–4; nama lab termasuk 8 profil fiktif | PASS |
| Metadata | `data_origin=SYNTHETIC`, `seed=42` pada seluruh record | PASS |
| Status data | 30/30 `VALID`; tidak ada `DATA_INCOMPLETE`/`INVALID` | PASS |
| Konsistensi status turunan | Status CSV sama dengan hasil `classifyCandidate` | PASS |
| Konsistensi skor turunan | `M1`, `M2`, `S=0,50M1+0,50M2`, dan rentang 0–100 konsisten | PASS |
| **Status validasi** | **PASS** | **PASS** |

Log: `evidence/stage11_validate_main.log`. Validator juga memeriksa kesesuaian `status` CSV dengan status turunan dan memastikan hanya record `VALID` yang dihitung.

### 2.2 Uji negatif validator

| Berkas uji | Temuan aktual | Exit | Status |
|---|---|---:|---|
| `tests/fixtures/bad_header.csv` | Header hanya 4 kolom; seharusnya 12 | 1 | PASS (berhasil ditolak) |
| `tests/fixtures/csv_edge_cases.csv` | 16 temuan: 7 baris data bukan 30; record 6; ID duplikat; field kosong → `DATA_INCOMPLETE`; slot 13 → `INVALID`; `kesesuaian_waktu=abc`; baris 7 hanya 5 kolom | 1 | PASS (berhasil ditolak) |
| Dataset 30 baris dengan `slot_tersedia=13` | 2 temuan: status turunan `INVALID`, status CSV tidak konsisten | 1 | PASS (berhasil ditolak) |
| Dataset 30 baris dengan ID `LAB-002` duplikat | 2 temuan: ID duplikat dan ID tidak berurutan | 1 | PASS (berhasil ditolak) |

Dua dataset negatif 30 baris dibuat sementara di `/tmp/opencode` dari dataset utama, bukan berkas dataset proyek:

```bash
awk 'BEGIN{FS=OFS=","} NR==2{$4="13"} {print}' \
  data/dataset_synthetic.csv > /tmp/opencode/dataset_range_bad.csv
awk 'BEGIN{FS=OFS=","} NR==4{$1="LAB-002"} {print}' \
  data/dataset_synthetic.csv > /tmp/opencode/dataset_duplicate_bad.csv
```

Log: `evidence/stage11_validate_bad_header.log`, `evidence/stage11_validate_edge.log`, `evidence/stage11_validate_range_bad.log`, `evidence/stage11_validate_duplicate_bad.log`.

## 3. Statistik deskriptif

Statistik dihitung dari 30 record `VALID`. Median dan kuartil memakai data terurut manual; Q1/Q3 adalah median separuh bawah/atas. Outlier memakai pagar Tukey 1,5×IQR dan **tidak dihapus**.

| Field | Satuan | Min | Maks | Mean | Median | Q1 | Q3 | Outlier |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| `slot_tersedia` | slot | 0,0000 | 12,0000 | 5,3667 | 4,5000 | 3,0000 | 7,0000 | 0 |
| `kesesuaian_waktu` | skor | 0,0000 | 100,0000 | 67,3333 | 69,9000 | 60,6000 | 74,6000 | 4 |
| `durasi_jam` | jam | 0,5000 | 8,0000 | 3,6467 | 3,6500 | 2,2000 | 4,8000 | 0 |
| `kesesuaian_fasilitas` | skor | 0,0000 | 100,0000 | 67,8433 | 77,7500 | 47,5000 | 87,7000 | 0 |
| `kapasitas_orang` | orang | 8,0000 | 60,0000 | 29,4000 | 24,5000 | 22,0000 | 33,0000 | 5 |
| `prioritas_level` | level | 0,0000 | 4,0000 | 2,2667 | 2,0000 | 2,0000 | 3,0000 | 2 |
| `M1` | skor | 3,6000 | 98,6667 | 54,1700 | 51,7483 | 43,0867 | 63,9367 | 2 |
| `M2` | skor | 10,7692 | 99,1000 | 56,2667 | 58,5531 | 45,4769 | 66,3965 | 3 |
| `S` | skor | 8,8000 | 98,8833 | 55,2183 | 52,4756 | 47,9509 | 64,1766 | 2 |

Ringkasan skor (tampilan 2 desimal): M1 min 3,60 / maks 98,67 / mean 54,17 / median 51,75; M2 min 10,77 / maks 99,10 / mean 56,27 / median 58,55; S min 8,80 / maks 98,88 / mean 55,22 / median 52,48.

### 3.1 Frekuensi kategori

| Kategori | Frekuensi |
|---|---|
| Status `VALID` | 30 |
| Prioritas level 0 | 2 |
| Prioritas level 1 | 5 |
| Prioritas level 2 | 11 |
| Prioritas level 3 | 7 |
| Prioritas level 4 | 5 |
| Lab Komputasi A | 5 |
| Lab Komputasi B | 3 |
| Lab Jaringan | 5 |
| Lab Multimedia | 3 |
| Lab Elektronika | 2 |
| Lab Robotika | 4 |
| Lab Kimia Dasar | 2 |
| Lab Fisika Terapan | 6 |

Frekuensi pemohon: Kelas IF-2A=2, Kelas SI-1B=3, Kelompok Studi Sistem Cerdas=5, Kelompok Tugas Akhir=3, Pelatihan Git Dasar=3, Tim Lomba Robotik=2, Tim Proyek Capstone=1, Ujian Praktikum Basis Data=2, Ujian Praktikum Jaringan=2, Unit Riset Embedded=5, Workshop IoT=2.

### 3.2 Outlier

| Field | ID yang terdeteksi |
|---|---|
| `kesesuaian_waktu` | LAB-001, LAB-002, LAB-005, LAB-021 |
| `kapasitas_orang` | LAB-001, LAB-014, LAB-019, LAB-021, LAB-023 |
| `prioritas_level` | LAB-004, LAB-017 |
| `M1` | LAB-001, LAB-002 |
| `M2` | LAB-001, LAB-002, LAB-004 |
| `S` | LAB-001, LAB-002 |

`slot_tersedia`, `durasi_jam`, dan `kesesuaian_fasilitas` tidak memiliki outlier IQR. Outlier di atas sebagian besar berasal dari record batas yang memang ditetapkan pada tahap 03 (mis. LAB-001 dan LAB-002 sebagai batas maksimum/minimum, LAB-004 level 0/fasilitas 0, LAB-005 waktu 0). Karena itu outlier **tidak dianggap error otomatis** dan tidak dihapus; pembersihan data tidak dilakukan tanpa keputusan eksplisit.

## 4. Hubungan antarvariabel

| Pasangan | Pearson r | Interpretasi arah |
|---|---:|---|
| `slot_tersedia` vs `kesesuaian_waktu` | 0,6338 | Positif moderat; slot lebih banyak cenderung diikuti waktu lebih tinggi |
| `slot_tersedia` vs `kapasitas_orang` | 0,9213 | Positif kuat; profil lab besar cenderung punya slot dan kapasitas lebih tinggi |
| `prioritas_level` vs `kesesuaian_waktu` | 0,2413 | Positif lemah |
| `prioritas_level` vs `durasi_jam` | 0,0039 | Praktis tidak ada hubungan linear monoton |

Hubungan ini **sengaja dibangun** dalam generator melalui profil lab, skenario, dan noise. Nilainya adalah karakteristik dataset sintetis, **bukan bukti empiris atau kausalitas**. Hubungan fasilitas–spesialisasi juga dibangun generator, tetapi variabel kecocokan spesialisasi bersifat laten dan tidak disimpan sebagai kolom, sehingga tidak dapat diuji langsung dari CSV tanpa merekonstruksi proses generator. Data 30 record tidak dapat dipakai untuk menyimpulkan populasi nyata.

## 5. Normalisasi, `max==min`, pembagian nol, dan unit

| Indikator | Min | Maks | Delta | Status |
|---|---:|---:|---:|---|
| M1 slot | 0 | 12 | 12 | denominator > 0 |
| M1 waktu | 0,0000 | 100,0000 | 100,0000 | denominator > 0 |
| M1 durasi | 0,5000 | 8,0000 | 7,5000 | denominator > 0 |
| M2 fasilitas | 0,0000 | 100,0000 | 100,0000 | denominator > 0 |
| M2 kapasitas | 8 | 60 | 52 | denominator > 0 |
| M2 prioritas ordinal | 0 | 100 | 100 | denominator > 0 |

- Baseline tidak memiliki `max==min`, sehingga tidak ada pembagian nol pada dataset utama.
- Uji in-memory 30 record seragam (semua indikator sama) menghasilkan skor indikator 50, `M1=M2=S=50`, tanpa `NaN`/pembagian nol. Status: **PASS**.
- Pemeriksaan unit/rentang untuk keenam field: **PASS**. Field double memiliki presisi 1 desimal; field integer berada pada rentang satuan yang dideklarasikan.
- Satuan mentah memang berbeda (slot, skor 0–100, jam, orang, level 0–4). Tidak ada penjumlahan satuan mentah lintas indikator: setiap indikator dinormalisasi ke 0–100 terlebih dahulu, baru diagregasi dengan bobot. Pemeriksaan ini berbasis rentang dan presisi, bukan analisis dimensi formal.

## 6. Sensitivitas bobot (WHAT-IF terpisah)

Bobot baseline dari `src/m1.h`, `src/m2.h`, dan `src/scoring.h` **tidak diubah**. Semua skenario di bawah hanya perhitungan ulang di tool analisis menggunakan skor indikator yang sudah dinormalisasi pada dataset yang sama. Jumlah bobot setiap baris skenario diverifikasi 100%.

| Skenario | Perubahan bobot | Top-5 (skor 2 desimal) | Overlap top-5 | Pergeseran maks | Spearman ρ |
|---|---|---|---:|---:|---:|
| Baseline | M1 50/30/20; M2 45/35/20; final 50/50 | 001=98,88; 020=79,60; 023=76,82; 014=76,18; 021=72,54 | 5/5 | 0 | 1,0000 |
| Final M1 70 / M2 30 | final 70/30 | 001=98,80; 020=79,60; 023=78,67; 014=76,37; 021=75,54 | 5/5 | 9 | 0,9448 |
| Final M1 30 / M2 70 | final 30/70 | 001=98,97; 020=79,61; 014=75,99; 023=74,96; 026=71,11 | 4/5 | 6 | 0,9720 |
| M1 fokus slot | M1 60/25/15 | 001=99,05; 020=79,14; 023=78,08; 014=77,08; 021=73,12 | 5/5 | 2 | 0,9969 |
| M1 fokus waktu | M1 35/50/15 | 001=99,05; 020=80,19; 023=77,91; 014=77,68; 021=74,80 | 5/5 | 5 | 0,9831 |
| M1 fokus durasi | M1 35/25/40 | 001=98,22; 020=80,43; 014=71,99; 023=71,95; 026=70,30 | 4/5 | 5 | 0,9809 |
| M2 fokus fasilitas | M2 60/25/15 | 001=98,73; 020=81,83; 023=75,10; 014=72,13; 026=70,93 | 4/5 | 5 | 0,9884 |
| M2 fokus kapasitas | M2 30/55/15 | 001=99,03; 023=81,04; 014=80,23; 021=77,55; 020=74,78 | 5/5 | 8 | 0,9559 |
| M2 fokus prioritas | M2 35/25/40 | 001=98,98; 020=82,45; 014=78,88; 023=73,80; 021=73,41 | 5/5 | 7 | 0,9693 |

Catatan: awalan ID `LAB-` dihilangkan pada kolom Top-5 agar ringkas. Posisi kunci lain:

- `LAB-001` tetap peringkat 1 pada seluruh 9 skenario.
- `LAB-020` tetap peringkat 2 kecuali pada skenario M2 fokus kapasitas, turun ke peringkat 5.
- `LAB-003` bergerak antara peringkat 7–10; `LAB-026` masuk Top-5 pada skenario final M2 dominan, M1 fokus durasi, dan M2 fokus fasilitas.
- `LAB-028` dan `LAB-029` tetap seri (posisi bergeser bersama, mis. 18,5 → 19,5); tie-break ID tidak berubah.
- Korelasi peringkat baseline–skenario berkisar 0,9448–0,9969; perubahan bobot menggeser sebagian peringkat menengah/bawah, tetapi tidak mengubah pemuncak pada dataset ini.
- Sensitivitas ini adalah simulasi kebijakan bobot, bukan bukti bahwa salah satu bobot lebih adil/valid secara empiris.

## 7. Temuan, keterbatasan, dan rekomendasi

### Temuan
1. Dataset utama lolos seluruh pemeriksaan struktur, tipe, rentang, kategori, status, metadata, dan konsistensi turunan.
2. Validator berhasil menolak header salah, jumlah record salah, ID duplikat, tipe salah, nilai di luar rentang, status tidak konsisten, dan baris dengan jumlah kolom salah pada fixture negatif.
3. Tidak ditemukan pembagian nol pada dataset utama. Fallback `max==min → 50` terbukti bekerja pada uji seragam.
4. Terdapat outlier IQR, tetapi sebagian besar merupakan record batas yang sengaja dibuat; tidak ada dasar untuk menghapusnya otomatis.
5. Pemuncak ranking stabil pada semua skenario sensitivitas; komposisi Top-5 dan peringkat menengah lebih sensitif terhadap perubahan bobot.

### Keterbatasan
- Data 30 record sepenuhnya sintetis; tidak boleh dipakai untuk klaim empiris, kausal, fairness, diagnosis, keamanan, atau sertifikasi.
- Korelasi dihitung pada dataset yang dibangun dengan relasi laten; nilai korelasi bukan estimasi populasi.
- Outlier IQR hanya aturan deskriptif; bukan bukti kesalahan data.
- Kategori label akhir (mis. “layak/tidak layak”) belum ditetapkan; laporan ini tidak menciptakan ambang baru.
- Sensitivitas memakai skenario bobot yang dipilih untuk what-if, bukan sampel bobot acak atau analisis ketidakpastian formal.
- Hubungan fasilitas–spesialisasi tidak diuji langsung karena variabel kecocokan tidak tersimpan di CSV.

### Rekomendasi
1. Pertahankan bobot baseline 50/30/20, 45/35/20, dan final 50/50 sampai ada keputusan resmi yang eksplisit.
2. Jika bobot diubah, jalankan ulang tool ini dan laporkan perubahan peringkat; jangan menyamakan perubahan peringkat dengan perubahan validitas.
3. Jangan menghapus record batas/outlier tanpa persetujuan; dokumentasikan alasan jika ada pembersihan.
4. Jika kategori kelayakan akhir akan dipakai, tetapkan ambang sebagai asumsi yang disetujui pemangku kepentingan dan uji sensitivitas ambang tersebut.
5. Untuk klaim di luar simulasi UAS, diperlukan data nyata, desain pengambilan sampel, dan metode statistik yang sesuai.

## 8. Bukti

| Berkas | Isi |
|---|---|
| `evidence/stage11_build.log` | Build tool bersih (0 byte, exit 0) |
| `evidence/stage11_validate_main.log` | Validasi dataset utama PASS |
| `evidence/stage11_validate_bad_header.log` | Fixture header salah ditolak |
| `evidence/stage11_validate_edge.log` | Fixture edge case ditolak dengan 16 temuan |
| `evidence/stage11_validate_range_bad.log` | Dataset 30 baris dengan slot 13 ditolak |
| `evidence/stage11_validate_duplicate_bad.log` | Dataset 30 baris dengan ID duplikat ditolak |
| `evidence/stage11_analysis.log` | Statistik, korelasi, normalisasi, unit, outlier, sensitivitas |
| `evidence/stage11_sanitizer_build.log` | Build ASan/UBSan bersih (0 byte, exit 0) |
| `evidence/stage11_sanitizer.log` | Analisis di bawah ASan/UBSan, tanpa laporan memori |
| `evidence/stage11_forbidden_audit.log` | Tidak ada `std::sort/find/list/stack`; konstanta bobot baseline tercatat |
