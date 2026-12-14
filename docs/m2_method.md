# Metode Perhitungan M2 — Tahap 07

Dokumen ini menjelaskan implementasi modul **M2-Fasilitas** untuk kelompok K12:
rumus, bobot, normalisasi, pemetaan ordinal prioritas, contoh hitung manual,
penanganan status, asumsi, keterbatasan, dan bukti pengujian.

## 1. Indikator dan bobot M2

| Indikator | Field | Satuan | Arah | Bobot |
|---|---|---|---:|---:|
| Kesesuaian fasilitas | `kesesuaian_fasilitas` | skor 0–100 | BENEFIT | 45% |
| Kapasitas tersedia | `kapasitas_orang` | orang | BENEFIT | 35% |
| Prioritas penggunaan | `prioritas_level` | level 0–4 | URGENCY | 20% |

Total bobot M2 = `0.45 + 0.35 + 0.20 = 1.00` (100%). Bobot tidak diubah dari
spesifikasi K12.

## 2. Rumus

Normalisasi min–maks hanya memakai record `VALID` pada dataset dan skenario yang
sama.

```text
BENEFIT: s = 100 * (x - min) / (max - min)
URGENCY: level 0..4 dipetakan ke ordinal 0/25/50/75/100,
         lalu diperlakukan seperti BENEFIT.
Jika max == min: s = 50 untuk seluruh record indikator tersebut.
M2 = 0.45 * s_fasilitas + 0.35 * s_kapasitas + 0.20 * s_prioritas
```

- `kesesuaian_fasilitas` dan `kapasitas_orang` langsung memakai BENEFIT.
- `prioritas_level` bukan angka kontinu; level dipetakan lebih dulu ke ordinal
  eksplisit, lalu dinormalisasi min–maks ordinal di antara record `VALID`.
- Bila semua level 0–4 hadir, ordinal min/max = 0/100 sehingga skor prioritas
  tepat 0/25/50/75/100. Bila level yang hadir tidak lengkap, normalisasi
  menyesuaikan himpunan data; bila `max == min`, skor 50.
- Skor indikator dan M2 disimpan tanpa pembulatan; dua desimal hanya untuk
  tampilan.

## 3. Pemetaan kategori/ordinal prioritas

| `prioritas_level` | Ordinal |
|---:|---:|
| 0 | 0 |
| 1 | 25 |
| 2 | 50 |
| 3 | 75 |
| 4 | 100 |
| lainnya | `kMissingInt` (tidak diberi angka default) |

Level di luar 0–4 sudah diklasifikasikan `INVALID` oleh modul validasi. Fungsi
`ordinalPrioritas` mengembalikan sentinel untuk level tak dikenal, dan
`hitungM2` tidak menghitung record tersebut.

## 4. Lokasi kode

| Bagian | Lokasi |
|---|---|
| Konstanta bobot M2 | `src/m2.h:7` |
| `M2Bounds` | `src/m2.h:11` |
| `ordinalPrioritas` | `src/m2.cpp:31` |
| Konversi fasilitas BENEFIT | `src/m2.cpp:48` |
| Konversi kapasitas BENEFIT | `src/m2.cpp:52` |
| Konversi prioritas URGENCY | `src/m2.cpp:58` |
| `hitungBatasM2` | `src/m2.cpp:68` |
| `hitungM2` | `src/m2.cpp:112` |
| `hitungM2Semua` | `src/m2.cpp:133` |
| Uji tahap 07 | `tests/test_stage07.cpp` |
| Log eksekusi | `evidence/stage07_test.log` |

## 5. Penanganan status

- Hanya record `VALID` yang masuk perhitungan batas min–maks dan skor M2.
- `DATA_INCOMPLETE` dan `INVALID` tidak dihitung dan tidak diberi skor; nilainya
  bukan nol.
- `hitungBatasM2` juga memeriksa field hilang/`NaN` dan level prioritas yang
  tidak dikenal sebagai pertahanan tambahan.
- Bila tidak ada record `VALID`, `adaData == false`, `hitungM2Semua`
  mengembalikan `0`, dan tidak ada skor yang ditulis.
- Bila hanya ada satu record `VALID` atau semua nilai indikator sama, maka
  `max == min` dan setiap indikator memperoleh skor 50.

## 6. Contoh hitung manual (data sintetis)

Batas aktual dataset utama: fasilitas `0..100`, kapasitas `8..60`, ordinal
prioritas `0..100`.

| Record | Fasilitas | Kapasitas | Level | s_fasilitas | s_kapasitas | s_prioritas | M2 |
|---|---:|---:|---:|---:|---:|---:|---:|
| `LAB-001` | 98 | 60 | 4 | 98.0000 | 100.0000 | 100.0000 | **99.1000** |
| `LAB-002` | 20 | 8 | 1 | 20.0000 | 0.0000 | 25.0000 | **14.0000** |
| `LAB-003` | 100 | 28 | 2 | 100.0000 | 38.4615 | 50.0000 | **68.4615** |

Perhitungan `LAB-001`:

```text
s_fasilitas = 100 * (98 - 0) / (100 - 0)      = 98
s_kapasitas = 100 * (60 - 8) / (60 - 8)       = 100
s_prioritas = ordinal(level 4) = 100
M2 = 0.45(98) + 0.35(100) + 0.20(100) = 99.1
```

Perhitungan `LAB-002`:

```text
s_fasilitas = 20
s_kapasitas = 100 * (8 - 8) / 52 = 0
s_prioritas = ordinal(level 1) = 25
M2 = 0.45(20) + 0.35(0) + 0.20(25) = 14
```

Perhitungan `LAB-003`:

```text
s_fasilitas = 100
s_kapasitas = 100 * (28 - 8) / (60 - 8) = 38.4615...
s_prioritas = ordinal(level 2) = 50
M2 = 0.45(100) + 0.35(38.4615) + 0.20(50) = 68.4615...
```

Contoh sintetis tambahan:

| Record | Fasilitas | Kapasitas | Level | Skor indikator | M2 |
|---|---:|---:|---:|---|---:|
| A | 0 | 0 | 0 | 0 / 0 / 0 | 0 |
| B | 100 | 60 | 4 | 100 / 100 / 100 | 100 |
| C | 50 | 30 | 2 | 50 / 50 / 50 | 50 |
| D | 25 | 15 | 1 | 25 / 25 / 25 | 25 |
| E | 80 | 52 | 3 | 80 / 86.6667 / 75 | 81.3333 |

Perhitungan E: `0.45(80) + 0.35(86.6667) + 0.20(75) = 81.3333`.

Contoh normalisasi ordinal subset level 1–3 (ordinal 25–75):

```text
level 1 -> 100*(25-25)/(75-25) = 0
level 2 -> 100*(50-25)/50      = 50
level 3 -> 100*(75-25)/50      = 100
```

## 7. Presisi dan tampilan

- Nilai internal tidak dibulatkan; `100/3 = 33.3333...` tetap disimpan penuh.
- Unit test memastikan M2 bukan hasil pembulatan dua desimal.
- Tampilan contoh memakai `std::fixed` dan `std::setprecision(2)`:

```text
LAB-001 s_fasilitas=98.00 s_kapasitas=100.00 s_prioritas=100.00 M2=99.10
LAB-002 s_fasilitas=20.00 s_kapasitas=0.00 s_prioritas=25.00 M2=14.00
LAB-003 s_fasilitas=100.00 s_kapasitas=38.46 s_prioritas=50.00 M2=68.46
```

## 8. Asumsi

1. Rentang fasilitas `0–100`, kapasitas `0–60` (generator 8–60), dan prioritas
   level `0–4` adalah asumsi kerja dari spesifikasi K12 karena workbook data
   dictionary tidak tersedia.
2. Pemetaan ordinal prioritas mengikuti `docs/design.md §3.3`: level ke
   0/25/50/75/100 lalu normalisasi min–maks seperti BENEFIT.
3. Normalisasi memakai himpunan `VALID` pada dataset/skenario yang sama; skor
   tidak dibandingkan lintas kelompok.
4. Data sintetis (`seed=42`), bukan data nyata.
5. Formula/bobot adalah simulasi UAS, bukan kebijakan resmi atau standar
   keselamatan.

## 9. Keterbatasan

- M2 belum digabung dengan M1 dan belum menghasilkan skor akhir `S`; integrasi
  dilakukan pada tahap 08.
- Perhitungan bergantung pada status hasil modul validasi.
- Interpretasi normalisasi ordinal prioritas adalah asumsi terbuka; bila dosen
  menetapkan pemetaan langsung tanpa normalisasi, perubahan hanya pada fungsi
  konversi prioritas.
- Dataset hanya 30 record sintetis; generalisasi ke data nyata tidak diklaim.
- Belum ada menu/aplikasi console pada tahap ini.

## 10. Bukti pengujian

- Build: `g++ -std=c++17 -Wall -Wextra -pedantic` + ASan/UBSan, exit 0 tanpa
  warning.
- Unit test: **60 PASS, 0 FAIL**, ringkasan `SEMUA PASS`.
- Cakupan: ordinal level 0–4 dan level tak dikenal, BENEFIT fasilitas/kapasitas,
  URGENCY rentang penuh dan subset, `max==min` (pembagian nol), nilai ekstrem
  sah, data kosong, satu record, campuran status, presisi internal, dan contoh
  manual `LAB-001`/`LAB-002`/`LAB-003`.
- ASan/UBSan tidak melaporkan leak/use-after-free/double free.
