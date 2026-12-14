# Catatan Algoritma — Tahap 05

Dokumen ini mencatat implementasi **Selection Sort manual**, **Linear Search
manual**, aturan **tie-break**, dan **Call Stack runtime** nyata untuk kelompok
K12. Tidak ada `std::sort` atau `std::find` pada source.

## 1. Lokasi kode

| Bagian | Lokasi |
|---|---|
| Inti Selection Sort (tukar seluruh record) | `src/algorithms.cpp:10` |
| Komparator skor akhir | `src/algorithms.cpp:37` |
| Komparator prioritas | `src/algorithms.cpp:44` |
| `selectionSortByScore` | `src/algorithms.cpp:54` |
| `selectionSortByPriority` | `src/algorithms.cpp:58` |
| `linearSearchById` | `src/algorithms.cpp:62` |
| `linearSearchByLab` | `src/algorithms.cpp:73` |
| Pencatat kedalaman/frame call stack | `src/ranking.cpp:12` |
| Rekursi pengumpulan node | `src/ranking.cpp:45` |
| `kumpulkanValid` | `src/ranking.cpp:67` |
| `bangunRanking` | `src/ranking.cpp:77` |
| `buildRankingByPriority` / `buildRankingByScore` | `src/ranking.cpp:151` / `:155` |
| `showRankingByPriority` / `showRankingByScore` | `src/ranking.cpp:159` / `:163` |
| Uji tahap 05 | `tests/test_stage05.cpp` |
| Log eksekusi | `evidence/stage05_test.log` |

## 2. Selection Sort manual

### 2.1 Pseudocode

```text
ALGORITMA SelectionSort(data, lebihDulu)
  n ← ukuran(data)
  UNTUK i ← 0 SAMPAI n-2
    terbaik ← i
    UNTUK j ← i+1 SAMPAI n-1
      JIKA lebihDulu(data[j], data[terbaik]) MAKA
        terbaik ← j
    JIKA terbaik ≠ i MAKA
      sementara ← data[i]
      data[i] ← data[terbaik]
      data[terbaik] ← sementara
```

- Perbandingan dilakukan dengan fungsi `lebihDuluSkor` atau
  `lebihDuluPrioritas`.
- Yang ditukar adalah **seluruh `Candidate`**, bukan hanya skor/ID, sehingga
  nama lab, prioritas, status, dan field lain tetap menempel pada record.
- Tidak memakai `std::sort`.

### 2.2 Aturan urutan

**Skor akhir (untuk ranking final tahap lanjut):**

1. `skor_akhir` menurun.
2. Jika sama, `id` menaik (leksikografis).

`PROJECT_SPEC.md` dan `docs/design.md §8` menetapkan tie-break `id` menaik,
sehingga aturan resmi proyek ini dipakai dan menggantikan default prompt yang
menyebut M1 menurun. Karena `id` unik, urutan selalu deterministik.

**Prioritas (kriteria awal tahap 05):**

1. `prioritas_level` menurun.
2. Jika sama, `kesesuaian_waktu` menurun.
3. Jika masih sama, `id` menaik.

Kriteria prioritas dipakai pada tahap 05 karena skor indikator/M1/M2 baru
diimplementasikan pada tahap 06–07. `selectionSortByScore` sudah tersedia dan
diuji dengan skor yang disuntikkan pada unit test; ranking final akan memakainya
setelah skor terisi.

### 2.3 Trace contoh (skor menurun)

Input `[P=10, Q=40, R=30, S=20]`:

| i | Terbaik ditemukan | Setelah swap |
|---:|---|---|
| 0 | Q (40) | `[Q=40, P=10, R=30, S=20]` |
| 1 | R (30) | `[Q=40, R=30, P=10, S=20]` |
| 2 | S (20) | `[Q=40, R=30, S=20, P=10]` |

Hasil: `Q, R, S, P`. Trace ini juga diverifikasi di unit test dengan urutan
terbalik.

### 2.4 Kompleksitas

| Aspek | Nilai |
|---|---|
| Perbandingan | `n(n-1)/2` → `O(n²)` |
| Pertukaran record | paling banyak `n-1` → `O(n)` |
| Ruang tambahan | `O(1)` (satu `Candidate` sementara) |
| Ruang data ranking | `O(n)` karena salinan record `VALID` |

## 3. Linear Search manual

### 3.1 Pseudocode

```text
ALGORITMA LinearSearchById(head, target)
  p ← head
  SELAMA p ≠ nullptr
    JIKA p.data.id = target MAKA KEMBALIKAN p
    p ← p.next
  KEMBALIKAN nullptr

ALGORITMA LinearSearchByLab(head, target)
  targetKecil ← hurufKecil(target)
  p ← head
  SELAMA p ≠ nullptr
    JIKA hurufKecil(p.data.nama_lab) = targetKecil MAKA KEMBALIKAN p
    p ← p.next
  KEMBALIKAN nullptr
```

- ID dicocokkan persis; nama lab dicocokkan tanpa membedakan huruf besar/kecil.
- Pencarian mengembalikan node pertama yang cocok, atau `nullptr`.
- Tidak memakai `std::find`.

### 3.2 Trace contoh

List `LAB-A → LAB-B → LAB-C`:

| Target | Perbandingan | Hasil |
|---|---:|---|
| `LAB-B` | 2 | node `LAB-B` |
| `LAB-A` | 1 | node `LAB-A` |
| `LAB-C` | 3 | node `LAB-C` |
| `LAB-X` | 3 | `nullptr` |
| `lab lab-b` (nama lab) | 2 | node `LAB-B` (case-insensitive) |

### 3.3 Kompleksitas

| Aspek | Nilai |
|---|---|
| Waktu | `O(n)` |
| Ruang tambahan | `O(1)` |
| Kasus kosong | `O(1)`, langsung `nullptr` |

## 4. Ranking dan filter status

`bangunRanking`:

1. `kumpulkanValid` menelusuri linked list secara rekursif.
2. Record dengan `status == VALID` disalin ke `std::vector<Candidate>`.
3. Record `DATA_INCOMPLETE`/`INVALID` hanya dihitung sebagai `diabaikan`.
4. Vector diurutkan dengan Selection Sort manual.
5. Hasil memuat `peringkat`, `totalValid`, `totalDiabaikan`, dan `adaData`.

Kompleksitas: pengumpulan `O(n)`, sorting `O(n²)`, ruang `O(n)`.

## 5. Call Stack runtime

### 5.1 Alur fungsi nyata

Saat `showRankingByPriority(os, list, true)` dipanggil:

```text
main (tests/test_stage05.cpp)
└─ showRankingByPriority
   └─ bangunRanking (nama jejak: buildRankingByPriority)
      └─ kumpulkanValid
         └─ kumpulkanNodeRekursif (node 1)
            └─ kumpulkanNodeRekursif (node 2)
               └─ ... sampai node ke-30 dan nullptr
```

Tidak ada struktur data `CallStack` buatan. Yang dipakai adalah pemanggilan
fungsi C++ sungguhan; `Jejak` hanya RAII untuk mencatat **kedalaman** dan
**alamat frame** saat masuk/keluar.

### 5.2 Bukti keluaran aktual

Cuplikan dari `evidence/stage05_test.log`:

```text
[masuk ] showRankingByPriority depth=1 frame=0x74a36fb27b20
[masuk ] buildRankingByPriority depth=2 frame=0x74a36fb27c30
[masuk ] kumpulkanValid depth=3 frame=0x74a36fa39330
[masuk ] kumpulkanNodeRekursif depth=4 frame=0x74a36fa393b0
[masuk ] kumpulkanNodeRekursif depth=5 frame=0x74a36fa39630
...
```

- `depth` bertambah saat masuk dan berkurang saat keluar.
- `frame` adalah alamat variabel lokal pada frame fungsi; nilainya berbeda tiap
  frame dan berubah setiap eksekusi.
- Uji memverifikasi jumlah `[masuk ]` sama dengan `[keluar]`, rekursi mencapai
  `depth=30`, dan alamat frame tercatat.
- Karena rekursi mengikuti 30 node, kedalaman call stack aktual bertambah sampai
  sekitar 34 (30 node + `nullptr` + tiga fungsi pembungkus).

### 5.3 Kompleksitas call stack

| Aspek | Nilai |
|---|---|
| Kedalaman rekursi | `O(n)` (maksimum 30 record + 1) |
| Ruang stack | `O(n)` frame |
| Waktu traversal | `O(n)` |

## 6. Hasil pengujian

- Build: `g++ -std=c++17 -Wall -Wextra -pedantic` + ASan/UBSan, exit 0 tanpa
  warning.
- Unit test: **38 PASS, 0 FAIL**, ringkasan `SEMUA PASS`.
- Cakupan: data kosong, satu elemen, urutan terbalik, skor seri, tie-break,
  target ditemukan/tidak ditemukan, filter status, ranking dataset 30 record,
  dan jejak call stack.
- ASan/UBSan tidak melaporkan leak/use-after-free/double free.

## 7. Kepatuhan larangan

- Sorting memakai loop Selection Sort manual; tidak memakai `std::sort`.
- Searching memakai traversal pointer; tidak memakai `std::find`.
- Linked list tetap manual; tidak memakai `std::list`.
- Tidak ada `std::stack`; call stack yang didokumentasikan adalah call stack
  mesin dari pemanggilan fungsi nyata.
