# Data Dictionary — Dataset Sintetis K12

> Berkas data: `data/dataset_synthetic.csv` · Generator: `tools/generate_data.cpp` (C++17)
| Atribut | Nilai |
|---|---|
| Kelompok | K12 — Pengelolaan Penggunaan Laboratorium |
| Jumlah record | **tepat 30** (semua `VALID`) |
| Seed default | **42** |
| `data_origin` | `SYNTHETIC` |
| Status data | Seluruh 30 record `VALID`; tidak ada data kosong yang disamarkan sebagai nol |
| Sifat data | Fiktif, bukan data nyata/identitas asli |

## 1. Cara menghasilkan ulang

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data
./generate_data            # memakai seed default 42
# opsional: ./generate_data <seed>   (mis. ./generate_data 42)
```

Generator menulis `data/dataset_synthetic.csv`, memvalidasi 30 record, ID unik, rentang, metadata, edge case, dan keberadaan pasangan tie. Ringkasan hash dataset seed 42 yang dihasilkan di lingkungan ini:
`sha256 = e90dc20c867a718ece9f4d6d8a4169acc6bab3a64ef36e60b42f6bf5bed2320c`.

**Reproduksibilitas:** seed 42 + algoritma sama + implementasi standard library yang sama → dataset identik. Distribusi `std::normal_distribution`/`std::uniform_*_distribution` dapat berbeda antar-kompatibel compiler; hash di atas berlaku untuk lingkungan build ini (GCC 13.3, libstdc++ Ubuntu 24.04).

## 2. Format berkas

Header CSV (12 kolom):

```text
id,nama_lab,pemohon,slot_tersedia,kesesuaian_waktu,durasi_jam,kesesuaian_fasilitas,kapasitas_orang,prioritas_level,data_origin,seed,status
```

Setiap baris data memuat `data_origin=SYNTHETIC`, `seed=42`, `status=VALID`.

## 3. Definisi kolom

| Kolom | Tipe | Satuan | Rentang | Modul | Deskripsi |
|---|---|---|---|---|---|
| `id` | string | — | `LAB-001`..`LAB-030`, unik | — | Identitas record; unik dan berurutan. |
| `nama_lab` | string | — | 8 lab fiktif | — | Nama laboratorium fiktif. |
| `pemohon` | string | — | label kelas/tim fiktif | — | Pemohon fiktif (kelas/tim/unit), bukan orang nyata. |
| `slot_tersedia` | int | slot | 0–12 | M1 | Jumlah slot tersedia; BENEFIT (lebih banyak lebih baik). |
| `kesesuaian_waktu` | double | skor 0–100 | 0.0–100.0 (1 desimal) | M1 | Kecocokan waktu permintaan; BENEFIT. |
| `durasi_jam` | double | jam | 0.5–8.0 (1 desimal) | M1 | Durasi penggunaan; COST (lebih singkat lebih baik). |
| `kesesuaian_fasilitas` | double | skor 0–100 | 0.0–100.0 (1 desimal) | M2 | Kecocokan fasilitas dengan kebutuhan; BENEFIT. |
| `kapasitas_orang` | int | orang | 8–60 (validasi 0–60) | M2 | Kapasitas tersedia; BENEFIT. |
| `prioritas_level` | int | level 0–4 | 0–4 | M2 | Prioritas; URGENCY (ordinal 0/25/50/75/100). |
| `data_origin` | string | — | `SYNTHETIC` | — | Penanda data sintetis. |
| `seed` | int | — | `42` | — | Seed generator; mereproduksi dataset. |
| `status` | string | — | `VALID` | — | Semua record utama valid; status lain khusus fixture uji terpisah. |

> Rentang generator sedikit lebih sempit dari batas validasi untuk menjaga plausibilitas: `durasi_jam` 0.5–8.0 (valid >0–8.0) dan `kapasitas_orang` 8–60 (valid 0–60). Nilai tetap berada dalam rentang sah.

## 4. Model pembangkitan (relasi antarvariabel)

Data dibangun dari **profil lab** dan **skenario permintaan** (variabel laten), bukan variabel independen acak. Notasi: `N(0,sd)` noise normal, `U(a,b)` uniform, `clamp` pemotongan rentang.

### 4.1 Profil lab (8 fiktif)

| Lab | Spesialisasi | Kapasitas dasar | Slot dasar |
|---|---|---:|---:|
| Lab Komputasi A | komputasi | 56 | 10 |
| Lab Komputasi B | komputasi | 36 | 7 |
| Lab Jaringan | jaringan | 24 | 5 |
| Lab Multimedia | multimedia | 28 | 6 |
| Lab Elektronika | elektronika | 18 | 3 |
| Lab Robotika | robotika | 16 | 2 |
| Lab Kimia Dasar | kimia | 24 | 4 |
| Lab Fisika Terapan | fisika | 20 | 3 |

### 4.2 Skenario permintaan (5)

| Skenario | Durasi dasar (jam) | Prioritas dasar | Modifier fasilitas | Kumpulan pemohon (fiktif) |
|---|---:|---:|---:|---|
| Praktikum Rutin | 2.0 | 1 | 0 | Kelas IF-2A, Kelas SI-1B, Kelas Teknik Komputer 3 |
| Praktikum Ujian | 1.5 | 4 | +4 | Ujian Praktikum Basis Data, Ujian Praktikum Jaringan |
| Proyek Mahasiswa | 4.0 | 2 | −3 | Tim Proyek Capstone, Kelompok Tugas Akhir, Tim Lomba Robotik |
| Pelatihan | 3.0 | 2 | +2 | Pelatihan Git Dasar, Workshop IoT |
| Riset Terjadwal | 5.5 | 3 | −5 | Unit Riset Embedded, Kelompok Studi Sistem Cerdas |

### 4.3 Rumus turunan per record acak

1. Pilih profil lab dan skenario secara acak (seed).
2. Tentukan kebutuhan spesialisasi; jika sama dengan spesialisasi lab → cocok. Jika tidak cocok, dengan peluang 0.65 dipaksa cocok (kebutuhan disesuaikan).
3. `prioritas_level = clamp(prioritas_dasar + round(N(0,0.8)), 0, 4)`.
4. `slot_tersedia = clamp(slot_dasar + round(N(0,1.2)), 0, 12)`.
5. `kapasitas_orang = clamp(kapasitas_dasar + round(N(0,3.0)), 8, 60)`.
6. `durasi_jam = clamp(durasi_dasar + N(0,0.8), 0.5, 8.0)` dibulatkan 1 desimal.
7. `kesesuaian_fasilitas = clamp(base + modifier_skenario + N(0,2.0), 0, 100)`, dengan `base ~ U(78,96)` bila cocok dan `base ~ U(38,68)` bila tidak cocok; dibulatkan 1 desimal.
8. `kesesuaian_waktu = clamp(48 + 3.2·slot_tersedia + 2.5·prioritas_level + N(0,6.0), 0, 100)` dibulatkan 1 desimal.

Hubungan yang dibangun (bukan klaim kausal empiris):
- Lab lebih besar → kapasitas dan slot cenderung lebih tinggi.
- Skenario ujian/riset → prioritas lebih tinggi; proyek/riset → durasi lebih panjang.
- Kecocokan kebutuhan dengan spesialisasi lab → skor kesesuaian fasilitas lebih tinggi.
- Slot dan prioritas lebih tinggi → kecocokan waktu cenderung lebih tinggi (lebih mudah dijadwalkan).

### 4.4 Record tetap (edge case) dan tie fixture

Record `LAB-001`–`LAB-006` ditetapkan secara skenario (bukan acak) untuk menjamin batas pengujian:
- slot minimum 0 dan maksimum 12;
- kesesuaian waktu minimum 0 dan maksimum 100;
- durasi minimum 0.5 dan maksimum 8.0;
- kesesuaian fasilitas minimum 0 dan maksimum 100;
- kapasitas minimum 8 dan maksimum 60;
- seluruh level prioritas 0–4 hadir.

`LAB-028` dan `LAB-029` sengaja memiliki **profil enam indikator identik** (ID berbeda) untuk menguji **tie-break** deterministik berdasarkan ID. Keduanya tetap `VALID`.

## 5. Statistik ringkas dataset seed 42

| Indikator | Min | Maks | Rata-rata |
|---|---:|---:|---:|
| `slot_tersedia` | 0 | 12 | 5.37 |
| `kesesuaian_waktu` | 0.0 | 100.0 | 67.33 |
| `durasi_jam` | 0.5 | 8.0 | 3.65 |
| `kesesuaian_fasilitas` | 0.0 | 100.0 | 67.84 |
| `kapasitas_orang` | 8 | 60 | 29.40 |
| `prioritas_level` | 0 | 4 | 2.27 |

Sebaran level prioritas: level 0 = 2, level 1 = 5, level 2 = 11, level 3 = 7, level 4 = 5. Delapan lab terwakili; distribusi tersebar (mis. Lab Fisika Terapan 6 record, Lab Komputasi A 5 record, Lab Elektronika/Kimia Dasar 2 record).

## 6. Status data dan fixture terpisah

- Dataset utama **hanya** berisi 30 record `VALID`.
- `DATA_INCOMPLETE` (field kosong/tidak diketahui) dan `INVALID` (di luar rentang/tipe salah) **tidak** disamarkan sebagai nol di dataset utama.
- Fixture `DATA_INCOMPLETE`/`INVALID` akan dibuat **terpisah** pada tahap pengujian (mis. `tests/` atau `data/` fixture khusus) dan diberi status eksplisit.
- Normalisasi min–maks dan ranking hanya memakai record `VALID`.

## 7. Asumsi dan keterbatasan

1. Seluruh data **fiktif**; nama lab, kelas, tim, dan unit tidak merujuk institusi/orang nyata.
2. Model pembangkitan adalah simulasi untuk latihan UAS, **bukan** bukti empiris atau klaim kausalitas.
3. Rentang field adalah asumsi kerja; bila dosen/workbook menetapkan rentang lain, generator dan dokumen ini harus disesuaikan **tanpa mengubah bobot indikator**.
4. Distribusi tidak diklaim mewakili populasi nyata; tujuannya variasi untuk menguji ranking, tie-break, batas, dan edge case.
5. Kategori/label kelayakan akhir belum didefinisikan; bila dipakai, ambang wajib dilaporkan sebagai asumsi yang disetujui.
6. Skor indikator, M1, M2, dan S **belum** dihitung pada tahap 03; perhitungan dilakukan pada tahap 06–08 memakai aturan normalisasi min–maks dari record `VALID`.
7. Reproduksibilitas lintas compiler tidak dijamin identik karena implementasi distribusi standard library dapat berbeda; dalam lingkungan build ini hash tercatat pada §1.

## 8. Validasi yang dijalankan (ringkas)

| Pemeriksaan | Hasil |
|---|---|
| Tepat 30 baris data | PASS |
| Header 12 kolom; semua baris 12 kolom | PASS |
| 30 ID unik, tidak ada field kosong | PASS |
| Semua indikator dalam rentang; tidak ada nilai negatif | PASS |
| Semua baris `data_origin=SYNTHETIC`, `seed=42`, `status=VALID` | PASS |
| Level prioritas 0–4 lengkap; ada grup tie | PASS |
| Hash identik saat generator dijalankan ulang | PASS |

Log lengkap: `evidence/stage03_generator.log`.
