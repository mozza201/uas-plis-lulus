# Panduan Demo 8–12 Menit — K12

Panduan ini untuk demonstrasi aplikasi console C++17 dan demo web statis. Siapkan terminal di root `/workspaces/uas-plis-lulus`. Jika URL GitHub Pages belum aktif, gunakan `web/index.html` secara lokal dan katakan dengan jujur bahwa publikasi masih menunggu persetujuan.

## Persiapan sebelum tampil

```bash
cd /workspaces/uas-plis-lulus
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o /tmp/opencode/app_k12
test -s /tmp/opencode/app_k12 && echo "binary siap"
```

Buka tab tambahan untuk bukti:

- `evidence/stage12_test.log`
- `evidence/stage12_web_parity.log`
- `docs/validation_report.md`
- `src/linked_list.h`, `src/algorithms.cpp`, `src/stack_history.h`

## Alur waktu

| Waktu | Bagian | Yang ditunjukkan |
|---|---|---|
| 0:00–0:45 | Pembuka | Tema K12, data sintetis 30 record, C++17 sebagai implementasi utama. |
| 0:45–2:00 | Build dan load | Build bersih, jalankan aplikasi, dataset 30 VALID. |
| 2:00–4:00 | CRUD dan validasi | Tambah, ubah, hapus, dan tampilkan status. |
| 4:00–5:15 | Searching dan stack | Cari ID/nama lab; riwayat LIFO dan undo. |
| 5:15–7:15 | Skor dan ranking | M1, M2, S, ranking, tie-break. |
| 7:15–9:00 | Materi manual | Pointer, linked list, Selection Sort, Linear Search, call stack. |
| 9:00–10:15 | Simpan/muat | Simpan CSV 30 record dan muat kembali. |
| 10:15–12:00 | Web dan audit | Demo web, parity, status publikasi, keterbatasan. |

## 1. Pembuka (45 detik)

Ucapkan:

> Ini simulasi UAS K12 untuk memeringkat permohonan penggunaan laboratorium. Data 30 record fiktif, seed 42. Program utama C++17; demo web hanya alat bantu presentasi. Tidak ada klaim standar keselamatan atau data nyata.

Tunjukkan singkat struktur folder:

```bash
ls src tools data tests web docs
```

## 2. Build dan load (75 detik)

Jalankan:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o /tmp/opencode/app_k12
wc -c evidence/stage12_build.log
/tmp/opencode/app_k12 data/dataset_synthetic.csv
```

Yang dijelaskan:

- Build exit 0 dan log warning kosong.
- Aplikasi memuat `30 record`, `VALID=30`, `DATA_INCOMPLETE=0`, `INVALID=0`.
- Tekan `1` untuk menampilkan data aktif.
- Tekan `0` setelah selesai melihat data jika ingin memulai sesi CRUD baru.

## 3. CRUD dan validasi (2 menit)

Jalankan ulang aplikasi. Dari menu:

### Tambah

Pilih `2`, lalu isi:

```text
ID baru: LAB-031
nama_lab: Lab Komputasi A
pemohon: Demo K12
slot_tersedia: 8
kesesuaian_waktu: 80
durasi_jam: 2
kesesuaian_fasilitas: 85
kapasitas_orang: 40
prioritas_level: 3
```

Hasil yang diharapkan: `Record LAB-031 ditambahkan dengan status VALID.`

### Ubah

Pilih `3`, ID `LAB-031`, lalu isi nilai baru:

```text
nama_lab: Lab Multimedia
pemohon: Demo K12 Update
slot_tersedia: 6
kesesuaian_waktu: 70
durasi_jam: 3
kesesuaian_fasilitas: 75
kapasitas_orang: 30
prioritas_level: 2
```

Hasil: record berubah, ID tetap, status `VALID`.

### Hapus

Pilih `4`, ID `LAB-031`. Hasil: record dihapus, jumlah data kembali 30.

### Validasi status

Pilih `2` untuk menambah `LAB-901`, lalu kosongkan field teks dan numerik (tekan Enter pada setiap prompt). Hasil: status `DATA_INCOMPLETE`, alasan ditampilkan, dan record tidak masuk ranking.

Ulangi dengan `LAB-902`, isi `slot_tersedia=13`, field lain valid. Hasil: status `INVALID`, alasan di luar rentang, tidak masuk ranking.

> Jika ingin kembali bersih, pilih `10` lalu Enter untuk memuat ulang dataset awal, atau keluar dan jalankan ulang aplikasi.

## 4. Searching dan stack (75 detik)

### Linear Search

Pilih `5`, lalu `1`, ID `LAB-001`. Tunjukkan hasil dan field yang sama dengan C++.

Pilih `5`, lalu `2`, nama `lab robotika` (huruf kecil). Tunjukkan pencarian tidak peka huruf besar/kecil dan menemukan `LAB-002`.

Pilih `5`, lalu `1`, ID `LAB-999`. Tunjukkan `Data tidak ditemukan.`

### Stack LIFO dan undo

Setelah melakukan tambah/ubah/hapus, pilih `8`.

- Riwayat menampilkan aksi terbaru di atas.
- Pilih `y` untuk undo aksi terakhir.
- Tunjukkan Undo TAMBAH menghapus record, Undo UBAH mengembalikan snapshot, Undo HAPUS menyisipkan kembali pada posisi semula.

Jika riwayat kosong, tampilkan pesan `Riwayat kosong (E006)` dan jelaskan bahwa stack tidak melakukan pop pada kondisi kosong.

## 5. Skor dan ranking (2 menit)

Dari data awal 30 record, pilih `6`.

Tunjukkan:

- Rumus M1, M2, S di layar.
- Batas min–maks hanya dari record VALID.
- `LAB-001` M1=98.67, M2=99.10, S=98.88.
- `LAB-002` M1=3.60, M2=14.00, S=8.80.
- `LAB-028` dan `LAB-029` memiliki skor identik.

Pilih `7`.

Tunjukkan:

- 30 record masuk ranking.
- Urutan skor menurun.
- `LAB-001` peringkat 1.
- `LAB-003` peringkat 9.
- `LAB-028` peringkat 18 dan `LAB-029` peringkat 19 karena tie-break ID.
- Tidak ada record non-VALID di ranking.

Jika memakai fixture seragam 30 record, jelaskan aturan `max == min`: semua indikator dan skor akhir menjadi 50.

## 6. Materi manual (1 menit 45 detik)

Buka file, bukan hanya menjelaskan:

```bash
sed -n '1,120p' src/linked_list.h
sed -n '1,90p' src/algorithms.cpp
sed -n '1,90p' src/stack_history.h
```

Tunjukkan:

- `Node` memiliki `Candidate data` dan `Node* next`.
- `LinkedList` memiliki `head_`; operasi insert/find/remove memindahkan pointer nyata.
- `selectionSort` memakai perulangan manual, bukan `std::sort`.
- `linearSearchById` dan `linearSearchByLab` memakai perulangan manual, bukan `std::find`.
- `ActionStack` memakai array dan `top_`, bukan `std::stack`.

Untuk call stack, tunjukkan bukti T10-200 di harness:

```bash
sed -n '/T10-200/p' evidence/stage12_test.log
```

Jelaskan rantai pemanggilan: `jalankanAplikasi` -> handler menu -> `buildRankingByScore` -> `bangunRanking` -> `kumpulkanNodeRekursif`; perhitungan M1/M2 juga berlapis dari `hitungSkorAkhir` ke fungsi modul.

## 7. Simpan dan muat (75 detik)

Dari data 30 record:

Pilih `9`, path:

```text
/tmp/opencode/k12_demo.csv
```

Hasil: 30 record tersimpan.

Pilih `10`, path yang sama. Hasil:

```text
Baris data: 30; dimuat: 30; ditolak: 0
Status dimuat: VALID=30
Data aktif diganti: 30 record; riwayat aksi dikosongkan.
```

Jelaskan bahwa simpan/muat bersifat transaksional: file/header/baris yang salah tidak mengganti data aktif.

## 8. Demo web dan audit (1 menit 45 detik)

Buka `web/index.html` di browser lokal atau preview Codespaces. Jika URL GitHub Pages sudah terverifikasi, buka URL dari `WEB_DEMO_URL.txt`; jika belum, **jangan mengarang URL**.

Peragakan:

1. Tabel 30 record dan ringkasan valid.
2. Tambah record dengan field kosong -> `DATA_INCOMPLETE`.
3. Tambah record dengan slot 13 -> `INVALID`.
4. Cari `LAB-001` dan `lab robotika`.
5. Tunjukkan ranking `LAB-001`, tie `LAB-028`/`LAB-029`, dan status record non-VALID.
6. Hapus record lalu klik muat ulang 30 data.

Tutup dengan bukti:

```bash
tail -n 5 evidence/stage12_test.log
tail -n 5 evidence/stage12_web_parity.log
cat evidence/stage12_validate.log
```

Sampaikan status:

- C++: 106 PASS, sanitizer bersih.
- Validator: PASS; 4 uji negatif tertolak.
- Web engine: 13/13 parity PASS.
- UI browser: belum diuji di Codespace ini.
- Publikasi: `DEPLOY_BLOCKED` sampai persetujuan eksplisit dan verifikasi URL.

## Kalimat penutup

> Semua angka berasal dari data sintetis dan simulasi bobot UAS. Hasil ini bukan kebijakan resmi atau sertifikasi. Implementasi utama ada di C++17; demo web hanya menampilkan logika yang sama untuk kemudahan akses.

## Antisipasi pertanyaan

| Pertanyaan | Jawaban singkat |
|---|---|
| Mengapa skor bisa 50? | Karena `max == min` untuk indikator itu; aturan eksplisit. |
| Mengapa record invalid tidak mendapat nol? | Nol berarti nilai sah; data tidak diketahui diperlakukan berbeda. |
| Apakah memakai `std::sort`? | Tidak; Selection Sort manual di `src/algorithms.cpp`. |
| Apakah web menjalankan C++? | Tidak; web adalah implementasi ulang JavaScript untuk demo statis. |
| Apakah URL sudah aktif? | Belum; cek `WEB_DEMO_URL.txt`, jangan gunakan URL yang belum diverifikasi. |
| Apakah data nyata? | Tidak; 30 record fiktif, seed 42, reproducible. |
