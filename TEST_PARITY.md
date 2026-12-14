# TEST_PARITY — K12 Pengelolaan Penggunaan Laboratorium

> Dokumen ini membandingkan implementasi C++17 dengan mesin JavaScript demo web. Test vector dijalankan ulang pada tahap 12. Hasil web di bawah berasal dari `tests/test_web_parity.js` melalui Node, bukan klaim uji UI browser. UI browser berstatus `NOT RUN` karena tidak ada browser terpasang di Codespace ini.

## 1. Sumber bukti

| Bukti | Isi |
|---|---|
| `evidence/stage10_test.log` | 106 pemeriksaan C++17 `PASS`, termasuk dataset, validasi, M1, M2, S, ranking, pencarian |
| `evidence/stage10_app_ranking.log` | Keluaran ranking 30 record dari aplikasi console |
| `evidence/stage10_reference.log` | Keluaran pencarian dan tabel skor M1/M2/S |
| `evidence/stage12_test.log` | Build/test final: 106 PASS, 0 FAIL |
| `evidence/stage12_web_parity.log` | 13/13 pemeriksaan parity web PASS |
| `evidence/stage12_web_static.log` | 7/7 pemeriksaan statis web PASS |

Nilai C++ adalah keluaran tampilan 2 desimal dari aplikasi (`formatAngka(..., 2)`). Perhitungan internal tetap menyimpan presisi penuh. Nilai web juga diformat 2 desimal; pemeriksaan numerik memakai toleransi kecil.

## 2. Test vector

| # | Skenario / input | Expected & actual C++17 | Status C++ | Actual web | Status web |
|---:|---|---|---|---|---|
| V1 | Hitung skor dataset, record `LAB-001` | M1=98.67, M2=99.10, S=98.88, peringkat 1 | PASS | M1=98.67, M2=99.10, S=98.88, peringkat 1 | PASS |
| V2 | Hitung skor dataset, record `LAB-020` | M1=79.59, M2=79.62, S=79.60, peringkat 2 | PASS | M1=79.59, M2=79.62, S=79.60, peringkat 2 | PASS |
| V3 | Hitung skor dataset, record `LAB-003` | M1=57.83, M2=68.46, S=63.15, peringkat 9 | PASS | M1=57.83, M2=68.46, S=63.15, peringkat 9 | PASS |
| V4 | Hitung skor dataset, tie `LAB-028` dan `LAB-029` | Keduanya M1=45.62, M2=56.59, S=51.11; `LAB-028` peringkat 18, `LAB-029` peringkat 19 | PASS | Nilai sama; `LAB-028` peringkat 18, `LAB-029` peringkat 19 | PASS |
| V5 | Hitung skor dataset, record `LAB-002` | M1=3.60, M2=14.00, S=8.80, peringkat 30 | PASS | M1=3.60, M2=14.00, S=8.80, peringkat 30 | PASS |
| V6 | Cari ID `LAB-001` | Ditemukan; Lab Komputasi A, slot 12, waktu 100.0, durasi 1.0, fasilitas 98.0, kapasitas 60, prioritas 4, VALID | PASS | Field identik; status VALID | PASS |
| V7 | Cari nama lab `lab robotika` (huruf kecil) | Ditemukan `LAB-002` (tidak peka huruf besar/kecil) | PASS | Ditemukan `LAB-002` | PASS |
| V8 | Cari ID `LAB-999` | `Data tidak ditemukan.` | PASS | Mengembalikan `null`; UI menampilkan tidak ditemukan | PASS |
| V9 | Tambah record dengan field teks/numerik kosong | Status `DATA_INCOMPLETE`; tidak masuk ranking; bukan skor nol | PASS | Status `DATA_INCOMPLETE`; skor `null`; tidak masuk ranking | PASS |
| V10 | Tambah record dengan `slot_tersedia=13` | Status `INVALID`; tidak masuk ranking | PASS | Status `INVALID`; tidak masuk ranking | PASS |
| V11 | Hitung skor fixture seragam 30 record (`max==min`) | Semua indikator, M1, M2, S = 50.00 | PASS | Semua indikator, M1, M2, S = 50.00 | PASS |
| V12 | Ranking dataset 30 record | 30 VALID; skor menurun; `LAB-001` teratas; tie `LAB-028` sebelum `LAB-029` | PASS | 30 VALID; skor menurun; tie-break ID sama | PASS |

Pemeriksaan tambahan web `D1`: dataset 30 record, seluruhnya VALID, dan 30 ID unik. Status: **PASS**.

## 3. Perintah reproduksi

### C++17

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o /tmp/opencode/app_k12
printf '6\n7\n0\n' | /tmp/opencode/app_k12 data/dataset_synthetic.csv \
  > evidence/stage12_app_ranking.log

SRC="src/algorithms.cpp src/app.cpp src/csv_loader.cpp src/csv_store.cpp \
src/linked_list.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp \
src/stack_history.cpp src/validation.cpp"
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc tests/test_stage10.cpp $SRC \
  -o /tmp/opencode/test_stage10
/tmp/opencode/test_stage10 > evidence/stage12_test.log 2>&1
```

### Web

```bash
node --check web/app.js
node tests/test_web_static.js > evidence/stage12_web_static.log 2>&1
node tests/test_web_parity.js > evidence/stage12_web_parity.log 2>&1
```

## 4. Kesimpulan parity

- **C++17:** 12/12 test vector PASS berdasarkan keluaran aktual dan harness tahap 10; build/test final tahap 12 juga 106 PASS.
- **Web engine:** 12/12 test vector PASS, ditambah D1, sehingga 13/13 pemeriksaan PASS.
- **UI browser:** NOT RUN; tidak ada browser terpasang. Uji web menjalankan mesin JavaScript `K12Engine` via Node dan memeriksa struktur statis HTML/CSS/JS, bukan interaksi DOM di browser.
- **Publikasi URL:** belum terverifikasi; lihat `WEB_DEMO_URL.txt` berisi `DEPLOY_BLOCKED`.
