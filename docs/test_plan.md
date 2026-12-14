# Test Plan — Tahap 10 Pengujian Fungsional dan Algoritma

> Kelompok K12 — Pengelolaan Penggunaan Laboratorium. Semua hasil di bawah adalah hasil aktual yang dijalankan pada lingkungan Codespace ini. Status `PASS` hanya ditulis setelah perintah dijalankan dan log disimpan.

## 1. Ruang lingkup dan lingkungan

| Item | Nilai |
|---|---|
| Bahasa/compiler | C++17, `g++` (GCC 13.3, Ubuntu 24.04) |
| Flag wajib | `-Wall -Wextra -pedantic` |
| Sanitizer | `-fsanitize=address,undefined -fno-omit-frame-pointer -g`, `ASAN_OPTIONS=detect_leaks=1` |
| Dataset utama | `data/dataset_synthetic.csv` (30 record `VALID`, seed 42) |
| Fixture | `tests/fixtures/csv_edge_cases.csv`, `tests/fixtures/csv_uniform_30.csv`, `tests/fixtures/bad_header.csv` |
| Harness baru | `tests/test_stage10.cpp` (106 pemeriksaan ber-ID) |
| Regresi | `tests/test_stage04.cpp` s.d. `tests/test_stage09.cpp` |
| Direktori keluaran sementara | `/tmp/opencode` (tidak masuk repository) |

## 2. Prasyarat umum

1. Berada di root repository `/workspaces/uas-plis-lulus`.
2. Seluruh source `src/*.cpp`, `src/*.h`, dataset, dan fixture tersedia.
3. Build aplikasi:
   ```bash
   g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o /tmp/opencode/app_stage10
   ```
4. Build harness:
   ```bash
   SRC="src/algorithms.cpp src/app.cpp src/csv_loader.cpp src/csv_store.cpp \
   src/linked_list.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp \
   src/stack_history.cpp src/validation.cpp"
   g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
       tests/test_stage10.cpp $SRC -o /tmp/opencode/test_stage10
   ```
5. Jalankan harness dan simpan log:
   ```bash
   /tmp/opencode/test_stage10 > evidence/stage10_test.log 2>&1
   ```
6. Setiap baris di bawah dengan ID `T10-1xx` s.d. `T10-254` berasal dari harness tersebut. Kolom “Tujuan / prasyarat / input / expected” merangkum skenario, masukan, dan nilai yang diharapkan; nilai numerik antara tanda kurung adalah expected result yang diperiksa.

## 3. Build, audit, sanitizer, regresi

| ID | Tujuan / prasyarat / input / expected | Actual result | Status |
|---|---|---|---|
| T10-001 | Build bersih aplikasi `src/*.cpp` dengan `-Wall -Wextra -pedantic`; expected exit 0 tanpa warning | exit 0; `evidence/stage10_build.log` kosong | PASS |
| T10-002 | Build bersih harness `tests/test_stage10.cpp` + seluruh source dengan flag yang sama; expected exit 0 tanpa warning | exit 0; `evidence/stage10_test_build.log` kosong | PASS |
| T10-003 | Build dan jalankan harness dengan ASan/UBSan + leak detection; expected 106 PASS tanpa laporan memori | 106 PASS, 0 FAIL; tidak ada laporan ASan/UBSan/leak (`evidence/stage10_sanitizer.log`) | PASS |
| T10-004 | Audit source tidak memakai `std::sort`, `std::find`, `std::list`, `std::stack` atau include `<list>`/`<stack>` | tidak ada kemunculan (`evidence/stage10_forbidden_audit.log`) | PASS |
| T10-005 | Regresi `tests/test_stage04.cpp` s.d. `tests/test_stage09.cpp` dengan flag wajib; expected seluruh suite PASS | 6/6 suite build dan run PASS (`evidence/stage10_regression.log`) | PASS |
| T10-006 | Jalankan harness lengkap; expected tidak ada FAIL | `RINGKASAN: 106 PASS, 0 FAIL -> SEMUA PASS` (`evidence/stage10_test.log`) | PASS |

## 4. Rencana dan hasil uji per ID

| ID | Tujuan / prasyarat / input / expected | Actual result | Status |
|---|---|---|---|
| T10-101 | dataset: 30 baris dimuat, 0 ditolak | PASS (evidence/stage10_test.log) | PASS |
| T10-102 | 30 ID unik dan berurutan LAB-001..LAB-030 | PASS (evidence/stage10_test.log) | PASS |
| T10-103 | seluruh indikator berada pada rentang sah, tanpa nilai negatif | PASS (evidence/stage10_test.log) | PASS |
| T10-104 | seluruh kategori prioritas 0-4 hadir (2/5/11/7/5) | PASS (evidence/stage10_test.log) | PASS |
| T10-105 | metadata SYNTHETIC, seed 42, dan status VALID seragam | PASS (evidence/stage10_test.log) | PASS |
| T10-106 | relasi sintetis slot-waktu dan slot-kapasitas searah | PASS (evidence/stage10_test.log) | PASS |
| T10-107 | record batas tetap LAB-001..LAB-005 sesuai data dictionary | PASS (evidence/stage10_test.log) | PASS |
| T10-108 | LAB-028 dan LAB-029 memiliki enam indikator identik (tie) | PASS (evidence/stage10_test.log) | PASS |
| T10-109 | delapan laboratorium fiktif terwakili | PASS (evidence/stage10_test.log) | PASS |
| T10-110 | seluruh field sah menghasilkan VALID | PASS (evidence/stage10_test.log) | PASS |
| T10-111 | slot kosong menjadi DATA_INCOMPLETE, bukan nol | PASS (evidence/stage10_test.log) | PASS |
| T10-112 | ID kosong menjadi DATA_INCOMPLETE | PASS (evidence/stage10_test.log) | PASS |
| T10-113 | nama_lab kosong menjadi DATA_INCOMPLETE | PASS (evidence/stage10_test.log) | PASS |
| T10-114 | pemohon kosong menjadi DATA_INCOMPLETE | PASS (evidence/stage10_test.log) | PASS |
| T10-115 | kesesuaian_waktu kosong menjadi DATA_INCOMPLETE | PASS (evidence/stage10_test.log) | PASS |
| T10-116 | durasi_jam kosong menjadi DATA_INCOMPLETE | PASS (evidence/stage10_test.log) | PASS |
| T10-117 | kesesuaian_fasilitas kosong menjadi DATA_INCOMPLETE | PASS (evidence/stage10_test.log) | PASS |
| T10-118 | kapasitas_orang kosong menjadi DATA_INCOMPLETE | PASS (evidence/stage10_test.log) | PASS |
| T10-119 | prioritas_level kosong menjadi DATA_INCOMPLETE | PASS (evidence/stage10_test.log) | PASS |
| T10-120 | slot -1 dan 13 menjadi INVALID | PASS (evidence/stage10_test.log) | PASS |
| T10-121 | waktu -1 dan 100.1 menjadi INVALID | PASS (evidence/stage10_test.log) | PASS |
| T10-122 | durasi 0 dan 8.1 menjadi INVALID | PASS (evidence/stage10_test.log) | PASS |
| T10-123 | fasilitas -1 dan 101 menjadi INVALID | PASS (evidence/stage10_test.log) | PASS |
| T10-124 | kapasitas -1 dan 61 menjadi INVALID | PASS (evidence/stage10_test.log) | PASS |
| T10-125 | prioritas -1 dan 5 menjadi INVALID | PASS (evidence/stage10_test.log) | PASS |
| T10-126 | INVALID diprioritaskan dan alasan DATA_INCOMPLETE tetap dicatat | PASS (evidence/stage10_test.log) | PASS |
| T10-127 | nilai batas bawah dan atas yang sah diterima sebagai VALID | PASS (evidence/stage10_test.log) | PASS |
| T10-128 | fixture tepi: valid/incomplete/invalid dihitung, baris rusak ditolak | PASS (evidence/stage10_test.log) | PASS |
| T10-129 | token kosong CSV menjadi DATA_INCOMPLETE dengan sentinel, bukan nol | PASS (evidence/stage10_test.log) | PASS |
| T10-130 | ID duplikat pada CSV ditolak dan dilaporkan | PASS (evidence/stage10_test.log) | PASS |
| T10-140 | konversi BENEFIT dan COST M1 sesuai rumus | PASS (evidence/stage10_test.log) | PASS |
| T10-141 | max==min setiap indikator M1 menghasilkan 50 | PASS (evidence/stage10_test.log) | PASS |
| T10-142 | batas M1 hanya memakai record VALID | PASS (evidence/stage10_test.log) | PASS |
| T10-143 | agregasi M1 manual A=0, B=100, C=50, D=24 | PASS (evidence/stage10_test.log) | PASS |
| T10-144 | M1 dataset: LAB-001=98.6667, LAB-002=3.6, LAB-003=57.8333 | PASS (evidence/stage10_test.log) | PASS |
| T10-145 | presisi internal M1 tidak dibulatkan sebelum agregasi | PASS (evidence/stage10_test.log) | PASS |
| T10-146 | dataset M1 kosong dihitung 0 tanpa crash | PASS (evidence/stage10_test.log) | PASS |
| T10-147 | satu record M1 menghasilkan 50 untuk semua indikator | PASS (evidence/stage10_test.log) | PASS |
| T10-150 | ordinal prioritas 0-4 = 0/25/50/75/100; di luar rentang sentinel | PASS (evidence/stage10_test.log) | PASS |
| T10-151 | konversi fasilitas, kapasitas, dan URGENCY M2 sesuai rumus | PASS (evidence/stage10_test.log) | PASS |
| T10-152 | max==min setiap indikator M2 menghasilkan 50 | PASS (evidence/stage10_test.log) | PASS |
| T10-153 | batas M2 hanya memakai record VALID | PASS (evidence/stage10_test.log) | PASS |
| T10-154 | agregasi M2 manual A=0, B=100, C=50, D=80, E=20 | PASS (evidence/stage10_test.log) | PASS |
| T10-155 | M2 dataset: LAB-001=99.1, LAB-002=14, LAB-003=68.4615 | PASS (evidence/stage10_test.log) | PASS |
| T10-156 | presisi internal M2 tidak dibulatkan sebelum agregasi | PASS (evidence/stage10_test.log) | PASS |
| T10-157 | dataset M2 kosong dihitung 0 tanpa crash | PASS (evidence/stage10_test.log) | PASS |
| T10-158 | satu record M2 menghasilkan 50 untuk semua indikator | PASS (evidence/stage10_test.log) | PASS |
| T10-160 | 30 record VALID dihitung, S=0.50*M1+0.50*M2, rentang 0-100 | PASS (evidence/stage10_test.log) | PASS |
| T10-161 | perhitungan skor akhir idempoten | PASS (evidence/stage10_test.log) | PASS |
| T10-162 | S dataset: LAB-001=98.8833, LAB-002=8.8, LAB-003=63.1474 | PASS (evidence/stage10_test.log) | PASS |
| T10-163 | campuran status: hanya VALID diberi skor, lainnya nol beralasan | PASS (evidence/stage10_test.log) | PASS |
| T10-164 | list kosong: skor akhir tidak dihitung dan tidak crash | PASS (evidence/stage10_test.log) | PASS |
| T10-165 | max==min seragam 30 record: M1=M2=S=50 | PASS (evidence/stage10_test.log) | PASS |
| T10-166 | skor lama dibersihkan sebelum perhitungan ulang | PASS (evidence/stage10_test.log) | PASS |
| T10-170 | Selection Sort menangani data kosong dan satu elemen | PASS (evidence/stage10_test.log) | PASS |
| T10-171 | skor menurun dan tie-break ID menaik (A,C,B,D) | PASS (evidence/stage10_test.log) | PASS |
| T10-172 | seluruh record ikut berpindah saat pertukaran | PASS (evidence/stage10_test.log) | PASS |
| T10-173 | sorting prioritas: level turun, waktu turun, ID naik | PASS (evidence/stage10_test.log) | PASS |
| T10-174 | ranking dataset 30 valid, terurut, LAB-001 teratas, tie 028<029 | PASS (evidence/stage10_test.log) | PASS |
| T10-180 | Linear Search ID menemukan awal, tengah, dan akhir | PASS (evidence/stage10_test.log) | PASS |
| T10-181 | Linear Search ID: tidak ditemukan dan list kosong -> nullptr | PASS (evidence/stage10_test.log) | PASS |
| T10-182 | Linear Search nama lab tidak peka huruf besar/kecil | PASS (evidence/stage10_test.log) | PASS |
| T10-183 | Linear Search nama lab: tidak ditemukan dan list kosong | PASS (evidence/stage10_test.log) | PASS |
| T10-184 | nama lab duplikat mengembalikan kemunculan pertama | PASS (evidence/stage10_test.log) | PASS |
| T10-190 | list kosong: head nullptr dan count 0 | PASS (evidence/stage10_test.log) | PASS |
| T10-191 | insertBack tiga record menambah count ke 3 | PASS (evidence/stage10_test.log) | PASS |
| T10-192 | rantai pointer head->next->next->nullptr nyata dan benar | PASS (evidence/stage10_test.log) | PASS |
| T10-193 | insertFront menambah di depan dengan urutan benar | PASS (evidence/stage10_test.log) | PASS |
| T10-194 | ID duplikat dan ID kosong ditolak | PASS (evidence/stage10_test.log) | PASS |
| T10-195 | findById mengembalikan pointer node yang sama, missing nullptr | PASS (evidence/stage10_test.log) | PASS |
| T10-196 | updateById mengubah field, menolak ganti ID dan ID hilang | PASS (evidence/stage10_test.log) | PASS |
| T10-197 | hapus depan/tengah/belakang dan operasi pada list kosong | PASS (evidence/stage10_test.log) | PASS |
| T10-198 | insertAt dan indexOf bekerja serta menolak posisi luar batas | PASS (evidence/stage10_test.log) | PASS |
| T10-199 | swap menukar kepemilikan list tanpa salinan | PASS (evidence/stage10_test.log) | PASS |
| T10-200 | call stack rekursif tercatat seimbang hingga depth=3 | PASS (evidence/stage10_test.log) | PASS |
| T10-210 | stack baru kosong, peek dan dariAtas aman | PASS (evidence/stage10_test.log) | PASS |
| T10-211 | pop pada stack kosong ditolak | PASS (evidence/stage10_test.log) | PASS |
| T10-212 | push A, B, C berhasil | PASS (evidence/stage10_test.log) | PASS |
| T10-213 | urutan pop C, B, A membuktikan LIFO | PASS (evidence/stage10_test.log) | PASS |
| T10-214 | kapasitas 100 penuh dan push ke-101 ditolak | PASS (evidence/stage10_test.log) | PASS |
| T10-215 | dariAtas menampilkan urutan LIFO dan clear mengosongkan | PASS (evidence/stage10_test.log) | PASS |
| T10-220 | round-trip 30 record: seluruh field identik | PASS (evidence/stage10_test.log) | PASS |
| T10-221 | header CSV hasil simpan sesuai format 12 kolom | PASS (evidence/stage10_test.log) | PASS |
| T10-222 | escaping koma dan kutip bolak-balik identik | PASS (evidence/stage10_test.log) | PASS |
| T10-223 | file tidak ada, kosong, atau header salah bersifat transaksional | PASS (evidence/stage10_test.log) | PASS |
| T10-224 | baris rusak, ID duplikat, INVALID/INCOMPLETE membatalkan muat | PASS (evidence/stage10_test.log) | PASS |
| T10-225 | mode utama menolak jumlah bukan 30; API umum menerima | PASS (evidence/stage10_test.log) | PASS |
| T10-226 | simpan ke path tak dapat ditulis dilaporkan gagal | PASS (evidence/stage10_test.log) | PASS |
| T10-227 | token kosong menjadi DATA_INCOMPLETE dengan sentinel, bukan nol | PASS (evidence/stage10_test.log) | PASS |
| T10-228 | presisi double dipertahankan saat simpan/muat | PASS (evidence/stage10_test.log) | PASS |
| T10-229 | nilai batas CSV yang sah diterima sebagai VALID | PASS (evidence/stage10_test.log) | PASS |
| T10-240 | menu menampilkan seluruh pilihan 0-10 | PASS (evidence/stage10_test.log) | PASS |
| T10-241 | aplikasi memuat dataset awal 30 record VALID | PASS (evidence/stage10_test.log) | PASS |
| T10-242 | menu 1 menampilkan data aktif | PASS (evidence/stage10_test.log) | PASS |
| T10-243 | pencarian ID dan nama lab (case-insensitive) berhasil | PASS (evidence/stage10_test.log) | PASS |
| T10-244 | tambah record VALID berhasil | PASS (evidence/stage10_test.log) | PASS |
| T10-245 | tambah ID duplikat ditolak | PASS (evidence/stage10_test.log) | PASS |
| T10-246 | hitung skor dan ranking memuat record baru | PASS (evidence/stage10_test.log) | PASS |
| T10-247 | ubah record dan hasil pencarian ikut berubah | PASS (evidence/stage10_test.log) | PASS |
| T10-248 | hapus record, cari ulang gagal, dan simpan 30 record | PASS (evidence/stage10_test.log) | PASS |
| T10-249 | undo TAMBAH, UBAH, HAPUS mengembalikan data semula | PASS (evidence/stage10_test.log) | PASS |
| T10-250 | record INCOMPLETE/INVALID ditampilkan dan tidak masuk ranking | PASS (evidence/stage10_test.log) | PASS |
| T10-251 | input salah, kosong, nonangka, dan EOF ditangani | PASS (evidence/stage10_test.log) | PASS |
| T10-252 | list kosong: tampil, skor, dan ranking ditangani | PASS (evidence/stage10_test.log) | PASS |
| T10-253 | max==min dijelaskan dan skor indikator/skor akhir 50.00 | PASS (evidence/stage10_test.log) | PASS |
| T10-254 | EOF di tengah operasi keluar dengan aman | PASS (evidence/stage10_test.log) | PASS |

## 5. Ringkasan hasil

| Kelompok | Jumlah | PASS | FAIL | NOT RUN |
|---|---:|---:|---:|---:|
| Build aplikasi + harness + sanitizer | 3 | 3 | 0 | 0 |
| Audit fungsi terlarang | 1 | 1 | 0 | 0 |
| Regresi tahap 04–09 | 6 suite | 6 | 0 | 0 |
| Harness `tests/test_stage10.cpp` | 106 | 106 | 0 | 0 |
| **Total pemeriksaan ber-ID di harness + build/audit** | **112** | **112** | **0** | **0** |

## 6. Defect dan ambiguitas

1. **Defect yang ditemukan:** tidak ada kegagalan fungsional pada 106 pemeriksaan. Build dan sanitizer bersih.
2. **Perbaikan yang dilakukan:** satu warning `-Wunused-variable` pada harness sendiri (`inv` belum dipakai) diperbaiki dengan menambahkan pemeriksaan status `INVALID`; implementasi aplikasi/formula tidak diubah.
3. **Ambiguitas yang tetap terbuka:** interpretasi URGENCY dan kategori label akhir tetap mengikuti `PROJECT_SPEC.md`/`docs/design.md`; tidak ada perubahan bobot/formula pada tahap ini.
4. **Batasan pengujian:** alamat pointer/call stack bersifat runtime dan berubah setiap eksekusi; yang diperiksa adalah relasi dan kedalaman, bukan nilai absolut.
