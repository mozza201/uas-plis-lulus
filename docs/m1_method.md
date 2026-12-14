# Metode Perhitungan M1 — Tahap 06

Dokumen ini menjelaskan implementasi modul **M1-Jadwal** untuk kelompok K12:
rumus, bobot, normalisasi, contoh hitung manual, penanganan status, asumsi,
keterbatasan, dan bukti pengujian.

## 1. Indikator dan bobot M1

| Indikator | Field | Satuan | Arah | Bobot |
|---|---|---|---:|---:|
| Ketersediaan slot | `slot_tersedia` | slot | BENEFIT | 50% |
| Kesesuaian waktu | `kesesuaian_waktu` | skor 0–100 | BENEFIT | 30% |
| Durasi penggunaan | `durasi_jam` | jam | COST | 20% |

Total bobot M1 = `0.50 + 0.30 + 0.20 = 1.00` (100%). Bobot tidak diubah dari
spesifikasi K12.

## 2. Rumus

Normalisasi min–maks dilakukan **hanya di antara record `VALID`** pada dataset
dan skenario yang sama.

```text
BENEFIT: s = 100 * (x - min) / (max - min)
COST   : s = 100 * (max - x) / (max - min)
Jika max == min: s = 50 untuk seluruh record indikator tersebut.
M1 = 0.50 * s_slot + 0.30 * s_waktu + 0.20 * s_durasi
```

- `slot_tersedia` dan `kesesuaian_waktu` memakai BENEFIT.
- `durasi_jam` memakai COST, sehingga durasi lebih singkat memperoleh skor lebih
  tinggi.
- Skor indikator dan M1 disimpan tanpa pembulatan; pembulatan dua desimal hanya
  dilakukan saat menampilkan.
- M1 tidak memakai kategori ordinal; kategori/urgensi berada di modul M2.

## 3. Lokasi kode

| Bagian | Lokasi |
|---|---|
| Konstanta bobot M1 | `src/m1.h:7` |
| `M1Bounds` | `src/m1.h:11` |
| Konversi slot BENEFIT | `src/m1.cpp:36` |
| Konversi waktu BENEFIT | `src/m1.cpp:42` |
| Konversi durasi COST | `src/m1.cpp:46` |
| `hitungBatasM1` | `src/m1.cpp:50` |
| `hitungM1` | `src/m1.cpp:92` |
| `hitungM1Semua` | `src/m1.cpp:111` |
| Uji tahap 06 | `tests/test_stage06.cpp` |
| Log eksekusi | `evidence/stage06_test.log` |

## 4. Penanganan status

- Hanya record dengan `status == VALID` yang masuk perhitungan batas min–maks
  dan skor.
- `DATA_INCOMPLETE` dan `INVALID` tidak dihitung dan tidak diberi skor; nilainya
  tidak diperlakukan sebagai nol.
- `hitungBatasM1` juga memeriksa field hilang/`NaN` sebagai pertahanan tambahan.
- Bila tidak ada record `VALID`, `adaData == false`, `hitungM1Semua` mengembalikan
  `0`, dan tidak ada skor yang ditulis.
- Bila hanya ada satu record `VALID` (atau semua nilai indikator sama), maka
  `min == max` dan setiap indikator memperoleh skor 50.

## 5. Contoh hitung manual (data sintetis)

Batas aktual dataset utama: slot `0..12`, waktu `0..100`, durasi `0.5..8`.

| Record | Slot | Waktu | Durasi | s_slot | s_waktu | s_durasi | M1 |
|---|---:|---:|---:|---:|---:|---:|---:|
| `LAB-001` | 12 | 100 | 1.0 | 100.0000 | 100.0000 | 93.3333 | **98.6667** |
| `LAB-002` | 0 | 12 | 8.0 | 0.0000 | 12.0000 | 0.0000 | **3.6000** |
| `LAB-003` | 6 | 65 | 3.0 | 50.0000 | 65.0000 | 66.6667 | **57.8333** |

Perhitungan `LAB-001`:

```text
s_slot   = 100 * (12 - 0) / (12 - 0)       = 100.0000
s_waktu  = 100 * (100 - 0) / (100 - 0)     = 100.0000
s_durasi = 100 * (8 - 1) / (8 - 0.5)       = 93.3333...
M1 = 0.50(100) + 0.30(100) + 0.20(93.3333) = 98.6666...
```

Perhitungan `LAB-002`:

```text
s_slot   = 0
s_waktu  = 100 * (12 - 0) / 100 = 12
s_durasi = 100 * (8 - 8) / 7.5  = 0
M1 = 0.50(0) + 0.30(12) + 0.20(0) = 3.6
```

Perhitungan `LAB-003`:

```text
s_slot   = 100 * 6 / 12 = 50
s_waktu  = 65
s_durasi = 100 * (8 - 3) / 7.5 = 66.6666...
M1 = 0.50(50) + 0.30(65) + 0.20(66.6666) = 57.8333...
```

Contoh sintetis tambahan dengan batas yang sama:

| Record | Slot | Waktu | Durasi | Skor indikator | M1 |
|---|---:|---:|---:|---|---:|
| A | 0 | 0 | 8.0 | 0 / 0 / 0 | 0 |
| B | 12 | 100 | 0.5 | 100 / 100 / 100 | 100 |
| C | 6 | 50 | 4.25 | 50 / 50 / 50 | 50 |
| D | 3 | 25 | 6.5 | 25 / 25 / 20 | 24 |

Perhitungan D: `0.50(25) + 0.30(25) + 0.20(20) = 24`.

## 6. Presisi dan tampilan

- Nilai internal tidak dibulatkan; contoh `100/3 = 33.3333...` tetap disimpan
  penuh.
- Unit test memastikan M1 bukan hasil pembulatan dua desimal.
- Tampilan contoh memakai `std::fixed` dan `std::setprecision(2)`:

```text
LAB-001 s_slot=100.00 s_waktu=100.00 s_durasi=93.33 M1=98.67
LAB-002 s_slot=0.00 s_waktu=12.00 s_durasi=0.00 M1=3.60
LAB-003 s_slot=50.00 s_waktu=65.00 s_durasi=66.67 M1=57.83
```

## 7. Asumsi

1. Rentang `slot 0–12`, `waktu 0–100`, `durasi > 0 dan <= 8.0` adalah asumsi
   kerja dari spesifikasi K12 karena workbook data dictionary tidak tersedia.
2. Normalisasi memakai himpunan `VALID` pada dataset/skenario yang sama; skor
   tidak dibandingkan lintas kelompok.
3. Data bersifat sintetis (`seed=42`), bukan data nyata.
4. Formula/bobot adalah simulasi UAS, bukan kebijakan resmi atau standar
   keselamatan.

## 8. Keterbatasan

- M1 belum menggabungkan M2 dan belum menghasilkan skor akhir `S`; itu dilakukan
  pada tahap 07–08.
- Perhitungan bergantung pada status yang sudah diklasifikasikan oleh modul
  validasi; bila status salah, batas min–maks ikut terpengaruh.
- Belum ada antarmuka menu; tahap 06 hanya menyediakan modul dan unit test.
- Dataset hanya 30 record sintetis sehingga generalisasi ke data nyata tidak
  diklaim.

## 9. Bukti pengujian

- Build: `g++ -std=c++17 -Wall -Wextra -pedantic` + ASan/UBSan, exit 0 tanpa
  warning.
- Unit test: **58 PASS, 0 FAIL**, ringkasan `SEMUA PASS`.
- Cakupan: nilai minimum/maksimum/tengah, batas kategori status, `max==min`,
  data kosong, satu record, campuran `VALID`/`DATA_INCOMPLETE`/`INVALID`,
  presisi internal, dan contoh manual `LAB-001`/`LAB-002`/`LAB-003`.
- ASan/UBSan tidak melaporkan leak/use-after-free/double free.
