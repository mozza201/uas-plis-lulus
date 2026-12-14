# Stack Manual, Riwayat Undo, dan File Handling — Tahap 09

Dokumen ini menjelaskan implementasi Stack LIFO manual, riwayat/undo, serta
save/load CSV pada aplikasi K12. Seluruh data bersifat sintetis dan hasil
pengujian dicatat apa adanya.

## 1. Stack data aplikasi (manual)

Implementasi berada di `src/stack_history.h` dan `src/stack_history.cpp`.
Stack **tidak** memakai `std::stack`; ia menggunakan array tetap berisi
`Aksi` dengan indeks `top_`.

| Operasi | Perilaku |
|---|---|
| `push` | Menambah aksi di atas; gagal bila kapasitas 100 penuh. |
| `pop` | Mengambil aksi teratas; gagal bila kosong. |
| `peek` | Melihat aksi teratas tanpa mengubah stack. |
| `kosong` | `top_ < 0`. |
| `penuh` | `top_ >= 99`. |
| `dariAtas(i)` | Menampilkan riwayat dari terbaru ke terlama untuk menu. |

Kapasitas tetap `ActionStack::kKapasitas = 100`. Overflow tidak menimpa data
lama: `push` mengembalikan `false`, lalu aplikasi memberi peringatan bahwa aksi
tersebut tidak dapat di-undo.

```text
Aksi { tipe, snapshot, id_target, posisi }
TAMBAH -> undo menghapus record id_target
UBAH   -> undo mengembalikan snapshot lama
HAPUS  -> undo menyisipkan snapshot pada posisi asli
```

## 2. Demonstrasi LIFO pada aplikasi

Setiap tambah/ubah/hapus yang berhasil dicatat ke stack. Menu `8`
(`Riwayat/Undo aksi`) menampilkan aksi dari yang terbaru:

```text
[1] TAMBAH LAB-921
[2] TAMBAH LAB-920
```

Undo mengambil elemen `[1]` lebih dulu. Setelah pop, elemen `[2]` menjadi
teratas. Jika stack kosong, aplikasi menampilkan `E006` dan tidak mengubah
data. Untuk `HAPUS`, posisi asli disimpan sebelum node dihapus, sehingga
`LinkedList::insertAt` dapat mengembalikan urutan data. `LinkedList::swap`
digunakan agar penggantian dataset saat load bersifat transaksional.

## 3. Save CSV

`simpanCsv` di `src/csv_store.cpp` menulis header tetap 12 kolom:

```text
id,nama_lab,pemohon,slot_tersedia,kesesuaian_waktu,durasi_jam,
kesesuaian_fasilitas,kapasitas_orang,prioritas_level,data_origin,seed,status
```

Aturan format:

- Field yang mengandung koma, kutip, atau baris baru dibungkus tanda kutip.
- Tanda kutip di dalam field digandakan (`"` menjadi `""`).
- Angka desimal ditulis dengan presisi `max_digits10` agar round-trip tidak
  kehilangan nilai. Locale dipaksa `std::locale::classic()` agar pemisah
  desimal tidak berubah mengikuti locale sistem.
- Nilai kosong/tidak diketahui ditulis sebagai field kosong.
- Karakter baris baru pada teks diganti spasi karena parser CSV aplikasi
  membaca per baris; input menu juga berupa satu baris.
- File dibuka dengan `std::ofstream`; kegagalan buka/tulis/close dilaporkan
  sebagai error, bukan diabaikan.

Menu `9` meminta path tujuan (kosong = path awal). Jumlah record yang ditulis
dilaporkan setelah proses selesai.

## 4. Load CSV transaksional

`muatCsvValid` memakai parser yang sudah ada, tetapi memuat ke `LinkedList`
sementara. Data aktif hanya diganti melalui `swap` bila seluruh syarat berikut
terpenuhi:

1. file berhasil dibuka;
2. header tepat 12 kolom sesuai format;
3. ada minimal satu baris data;
4. tidak ada baris yang ditolak (kolom kurang, kutip rusak, angka tidak sah,
   ID kosong, atau ID duplikat);
5. jumlah baris terbaca sama dengan jumlah baris data;
6. tidak ada record `DATA_INCOMPLETE` atau `INVALID`;
7. untuk mode utama aplikasi, jumlah record tepat 30.

Jika salah satu syarat gagal, data aktif dan riwayat lama tetap dipertahankan.
Jika berhasil, riwayat aksi dikosongkan karena aksi lama merujuk dataset yang
sudah diganti. API `muatCsvValid(path, list, 0)` dapat dipakai pengujian untuk
jumlah record bebas; aplikasi memakai `30` untuk mode utama.

## 5. Penanganan error

| Kondisi | Perilaku |
|---|---|
| File tidak ditemukan | `Gagal membuka file; data aktif tidak diubah.` |
| File kosong | Header tidak ditemukan; data aktif dipertahankan. |
| Header salah | `Header tidak valid; data aktif tidak diubah.` |
| Field kurang / CSV rusak | Baris ditolak, load dibatalkan. |
| ID duplikat | Baris duplikat ditolak, load dibatalkan. |
| Record invalid/incomplete | Seluruh load dibatalkan. |
| Jumlah bukan 30 (mode utama) | Menampilkan jumlah aktual dan harapan 30. |
| Gagal tulis | `Simpan CSV gagal: ...`; tidak crash. |
| Undo saat kosong | `Riwayat kosong (E006).` |
| Kapasitas stack penuh | Peringatan; aksi tetap dilakukan tetapi tidak tercatat. |

## 6. Perbedaan Stack data aplikasi dan Call Stack runtime

| Aspek | Stack data aplikasi | Call Stack runtime |
|---|---|---|
| Pemilik | Kode aplikasi (`ActionStack`) | Runtime/compiler dan OS |
| Isi | Aksi `TAMBAH`/`UBAH`/`HAPUS` dan snapshot data | Frame fungsi, return address, variabel lokal, argumen |
| Kapan push/pop | Saat CRUD sukses dan saat pengguna memilih undo | Saat fungsi dipanggil dan saat fungsi kembali |
| Kapasitas | Tetap 100 elemen, overflow diperiksa manual | Terbatas stack OS; overflow dapat menyebabkan crash |
| Tujuan | Riwayat/undo tingkat aplikasi | Alur eksekusi fungsi, rekursi, dan pemulihan return |

Keduanya sama-sama LIFO, tetapi berbeda tingkat. Stack aplikasi menyimpan
riwayat bisnis dan bertahan di loop menu; call stack mengatur eksekusi fungsi
dan hanya hidup selama pemanggilan fungsi. Demonstrasi call stack bertingkat
dan rekursi sudah dicatat pada tahap 05 (`docs/algorithm_notes.md` dan
`tests/test_stage05.cpp`).

## 7. Bukti pengujian

Perintah utama:

```bash
SRC="src/algorithms.cpp src/app.cpp src/csv_loader.cpp src/csv_store.cpp \
src/linked_list.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp \
src/stack_history.cpp src/validation.cpp"
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -g \
  -fsanitize=address,undefined -fno-omit-frame-pointer -Isrc \
  tests/test_stage09.cpp $SRC -o /tmp/opencode/test_stage09_san
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage09_san
```

Hasil aktual: **50 PASS, 0 FAIL**, ringkasan `SEMUA PASS`, tanpa laporan
ASan/UBSan. Log: `evidence/stage09_test.log`.

Cakupan: operasi stack dan overflow, LIFO aplikasi, undo tambah/ubah/hapus,
penyisipan posisi asli, escaping koma/kutip, round-trip 30 record, file tidak
ada, file kosong, header salah, baris rusak, ID duplikat, record invalid,
jumlah bukan 30, serta error tulis.

Regresi tahap sebelumnya juga dijalankan ulang dengan source terbaru:
tahap 04–08 `SEMUA PASS`; log tahap 08 diperbarui di
`evidence/stage08_test.log`.
