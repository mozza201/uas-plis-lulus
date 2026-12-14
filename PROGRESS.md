# PROGRESS — Kelompok K12 (Pengelolaan Penggunaan Laboratorium)

Diperbarui: tahap 12 (lokal selesai; publikasi diblokir). Status jujur berdasarkan bukti yang benar-benar dijalankan.

## Ringkasan status 12 tahap

| Tahap | Judul | Status | Artefak/inti |
|---|---|---|---|
| 01 | Analisis kebutuhan dan spesifikasi | **SELESAI** | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md` |
| 02 | IPO, pseudocode, flowchart, kompleksitas | **SELESAI** | `docs/design.md` (IPO, pseudocode, 6 flowchart Mermaid, `Candidate`/`Node`, kompleksitas) |
| 03 | Generator 30 data sintetis C++17 | **SELESAI** | `tools/generate_data.cpp`, `data/dataset_synthetic.csv` (30 valid), `docs/data_dictionary.md`, log uji |
| 04 | Pointer & Linked List CRUD | **SELESAI** | `src/candidate.h`, `src/validation.*`, `src/linked_list.*`, `src/csv_loader.*`, `tests/test_stage04.cpp`, fixture edge case, `docs/pointer_linked_list.md`, log uji |
| 05 | Sort/Search/Call Stack | **SELESAI** | `src/algorithms.*`, `src/ranking.*`, `tests/test_stage05.cpp`, `docs/algorithm_notes.md`, log uji |
| 06 | Implementasi M1 | **SELESAI** | `src/m1.*`, `tests/test_stage06.cpp`, `docs/m1_method.md`, log uji |
| 07 | Implementasi M2 | **SELESAI** | `src/m2.*`, `tests/test_stage07.cpp`, `docs/m2_method.md`, log uji |
| 08 | Integrasi menu & ranking | **SELESAI** | `src/scoring.*`, `src/app.*`, `src/main.cpp`, `tests/test_stage08.cpp`, `docs/menu_integration.md`, log uji |
| 09 | Stack & file handling | **SELESAI** | `src/stack_history.*`, `src/csv_store.*`, undo CRUD, simpan/muat CSV transaksional, `tests/test_stage09.cpp`, `docs/stack_file_handling.md`, log uji |
| 10 | Pengujian | **SELESAI** | `tests/test_stage10.cpp`, `docs/test_plan.md`, `TEST_PARITY.md` (12 vektor), 9 log bukti, 106 PASS |
| 11 | Validasi & sensitivitas | **SELESAI** | `tools/validasi_sensitivitas.cpp`, `docs/validation_report.md`, 10 log bukti, validator PASS + 4 uji negatif tertolak, 9 skenario what-if |
| 12 | Dokumentasi, demo web, audit | **SELESAI LOKAL — DEPLOY_BLOCKED** | `README.md`, laporan/panduan/pemetaan/audit, `web/`, salinan `docs/`, `WEB_DEMO_URL.txt` (status blokir), parity web 13/13 PASS; URL belum terverifikasi |

## Bukti Tahap 01

### File dibuat
| File | Ukuran | Keterangan |
|---|---:|---|
| `PROJECT_SPEC.md` | 15058 bytes | Spesifikasi lengkap: masalah, tujuan, aktor, ruang lingkup, FR/NFR, IPO, indikator (bobot disalin), status data, pemetaan 6 materi, risiko, batasan, acceptance criteria. |
| `AGENTS.md` | 4261 bytes | Aturan kerja OpenCode (provider/biaya, urutan, larangan fungsi, kejujuran, keamanan, konvensi). |
| `PROGRESS.md` | (file ini) | Status 12 tahap + bukti. |

### Keterlacakan sumber
- Workbook data dictionary dan dokumen pembagian kelompok **tidak ditemukan** di workspace/repo (hanya ada `00_README.md` dan `01`–`12`). Kode/tema **K12** dan semua indikator diambil dari `01_analisis_spesifikasi.md`.
- Rentang numerik field (`slot_tersedia` 0–12, `durasi_jam` 0.1–8.0, `kapasitas_orang` 0–60, dll.) dicatat sebagai **asumsi kerja** dan akan dikonfirmasi pada `docs/data_dictionary.md` (tahap 03). Bobot **tidak** diubah.

### Perintah verifikasi yang dijalankan (aktual)
```
$ for f in PROJECT_SPEC.md AGENTS.md PROGRESS.md; do test -f "$f" ...
$ awk 'BEGIN{m1=50+30+20; m2=45+35+20; f=0.50+0.50; ...}'
$ grep -qF "<indikator/formula>" PROJECT_SPEC.md
$ grep -cF "<materi>" PROJECT_SPEC.md
$ test -d src || test -d tools
$ git status --short
```

### Hasil aktual
- File wajib: `PROJECT_SPEC.md` PASS, `AGENTS.md` PASS; `PROGRESS.md` diverifikasi ulang setelah file ini dibuat (lihat catatan di bawah).
- Bobot: **M1 = 50+30+20 = 100**, **M2 = 45+35+20 = 100**, final = **0.50+0.50 = 1.00** → PASS.
- Indikator & formula (`Ketersediaan slot`, `Kesesuaian waktu`, `Durasi penggunaan`, `Kesesuaian fasilitas`, `Kapasitas tersedia`, `Prioritas penggunaan`, `0.50·M1 + 0.50·M2`): semua PASS ada di `PROJECT_SPEC.md`.
- Status `VALID`, `DATA_INCOMPLETE`, `INVALID`: PASS terdefinisi di `PROJECT_SPEC.md` dan `AGENTS.md`.
- Pemetaan enam materi: Sorting manual, Searching manual, Pointer, Linked List manual, Stack LIFO manual, Call Stack → semua PASS (masing-masing muncul ≥2x di `PROJECT_SPEC.md`).
- Coding fitur: **PASS** — belum ada `src/` atau `tools/`, sesuai larangan menulis kode pada tahap 01.
- Kompilasi/eksekusi C++: **NOT RUN** — tahap 01 hanya dokumentasi, belum ada source code. Tidak diklaim PASS.
- Git: file baru belum di-commit (tidak ada permintaan commit). Tidak ada `git push`.

### Masalah/risiko terbuka (tahap 01)
1. Workbook data dictionary asli tidak tersedia; asumsi rentang field perlu dikonfirmasi pada tahap 03.
2. Kategori/ambang label akhir belum ditetapkan; wajib dilaporkan sebagai asumsi bila dipakai.
3. Publikasi (push/Pages) belum dilakukan dan menunggu persetujuan eksplisit.

## Bukti Tahap 02

### File dibuat
| File | Ukuran | Keterangan |
|---|---:|---|
| `docs/design.md` | 22468 bytes, 543 baris | IPO keseluruhan + per modul M1/M2, pseudocode (validasi, skor, ranking, searching, stack, CSV), struktur `Candidate`/`Node`/`LinkedList`/`ActionStack`, menu, validasi, error handling, aturan ranking, 6 flowchart Mermaid, kompleksitas, jejak call stack. |

### Perintah verifikasi yang dijalankan (aktual)
```
$ bash loop mengekstrak blok ```mermaid dan memeriksa header serta karakter rawan
$ grep -qF "<section/simbol>" docs/design.md
$ test -d src || test -d tools
$ git status --short
```

### Hasil aktual
- File `docs/design.md`: **PASS** (22468 bytes, 543 baris).
- Blok Mermaid: **6/6** blok, header `flowchart TD` **6/6**, label dengan karakter rawan (`;`, `<`, `->`) **0** → **PASS struktur**.
- Section wajib (`IPO keseluruhan`, `IPO per modul`, `Struktur data`, `Menu aplikasi console`, `Validasi dan klasifikasi status`, `Error handling`, `Aturan ranking`, `Pseudocode`, `Flowchart Mermaid`, `Analisis kompleksitas`, `Call Stack`, `Candidate`, `Node`): semua **PASS**.
- Kompleksitas `O(n²)`, `O(n)`, `O(1)`: **PASS** tercantum.
- Larangan `std::sort`, `std::find`, `std::list`, `std::stack`: **PASS** dinyatakan sebagai larangan.
- Source aplikasi: **PASS** — belum ada `src/` atau `tools/` (sesuai larangan menulis kode tahap 02).
- Render Mermaid: **NOT RUN** — `mmdc` tidak terpasang dan tidak memasang paket demi menghindari unduhan/biaya; validasi dilakukan struktural, bukan render.
- Kompilasi/eksekusi C++: **NOT RUN** — tahap 02 belum membuat source. Tidak diklaim PASS.
- Git: `docs/` dan file tahap 01 belum di-commit (tidak ada permintaan commit); tidak ada push.

### Masalah/risiko terbuka (tahap 02)
1. Interpretasi URGENCY (ordinal 0/25/50/75/100 lalu normalisasi min–maks) didokumentasikan terbuka di `docs/design.md §3.3`; perlu konfirmasi bila dosen menetapkan pemetaan langsung.
2. Rentang field masih asumsi kerja sampai `docs/data_dictionary.md` (tahap 03).
3. Mermaid belum dirender dengan CLI; hanya divalidasi struktural.

## Bukti Tahap 03

### File dibuat
| File | Ukuran | Keterangan |
|---|---:|---|
| `tools/generate_data.cpp` | 16078 bytes | Generator C++17 (`<random>`, `<vector>`, `<fstream>`, `<iomanip>`, `<string>`), model profil lab + skenario, self-validation, penulisan CSV. |
| `data/dataset_synthetic.csv` | 2665 bytes | Header 12 kolom + **tepat 30 baris data**; `data_origin=SYNTHETIC`, `seed=42`, semua `VALID`. |
| `docs/data_dictionary.md` | 8732 bytes | Definisi kolom, satuan, rentang, model pembangkitan, relasi, edge case, statistik, asumsi, keterbatasan. |
| `evidence/stage03_generator.log` | 820 bytes | Log validasi CSV + cek reproduksibilitas (fail=0). |

### Perintah verifikasi yang dijalankan (aktual)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data
./generate_data
awk ... data/dataset_synthetic.csv        # validasi baris, kolom, ID, rentang, metadata, tie
sha256sum data/dataset_synthetic.csv
./generate_data                           # jalankan ulang untuk cek reproducibility
sha256sum data/dataset_synthetic.csv
```

### Hasil aktual
- **Kompilasi: PASS** (exit 0, tanpa warning pada build final). Kompilasi awal sempat memunculkan `-Wunused-variable`; diperbaiki sebelum build final.
- **Generator: PASS** — 30 record, seed 42, `data_origin=SYNTHETIC`.
- **Rentang data:** slot 0..12, waktu 0.0..100.0, durasi 0.5..8.0, fasilitas 0.0..100.0, kapasitas 8..60, prioritas 0..4.
- **CSV: PASS** — tepat 30 baris data, header & semua baris 12 kolom, 30 ID unik, tanpa field kosong, tanpa nilai negatif, metadata seragam (`SYNTHETIC`, `42`, `VALID`).
- **Edge case: PASS** — slot 0/12, waktu 0/100, durasi 0.5/8.0, fasilitas 0/100, kapasitas 8/60, seluruh level prioritas 0–4 hadir.
- **Tie-break: PASS** — `LAB-028` dan `LAB-029` memiliki profil enam indikator identik.
- **Reproduksibilitas: PASS** — hash identik saat generator dijalankan ulang: `sha256=e90dc20c867a718ece9f4d6d8a4169acc6bab3a64ef36e60b42f6bf5bed2320c`.
- **Statistik ringkas:** mean slot=5.37, waktu=67.33, durasi=3.65, fasilitas=67.84, kapasitas=29.40, prioritas=2.27. Delapan lab terwakili.
- **Larangan:** generator tidak memakai `std::sort`, `std::find`, `std::list`, atau `std::stack`.
- Binary `generate_data` dihapus setelah uji agar repo bersih; source tetap ada dan dapat dibangun ulang dengan perintah di atas.
- Tidak ada commit/push (tidak ada permintaan).

### Masalah/risiko terbuka (tahap 03)
1. Distribusi `std::normal_distribution`/`std::uniform_*_distribution` dapat berbeda antar-compiler; hash di atas berlaku untuk lingkungan ini (GCC 13.3/libstdc++). Reproducible dengan seed + binary yang sama.
2. Workbook data dictionary asli tetap tidak tersedia; rentang field adalah asumsi kerja yang kini terdokumentasi.
3. Dataset utama sengaja hanya berisi 30 record `VALID`; fixture `DATA_INCOMPLETE`/`INVALID` dibuat terpisah pada tahap pengujian, tidak disamarkan sebagai nol.

## Bukti Tahap 04

### File dibuat/diubah
| File | Ukuran | Keterangan |
|---|---:|---|
| `src/candidate.h` | 1404 bytes | `DataStatus`, sentinel `kMissingInt`/`kMissingDouble`, `isMissing`, `Candidate` lengkap dengan field skor. |
| `src/validation.h` | 84 bytes | Deklarasi `classifyCandidate`. |
| `src/validation.cpp` | 2906 bytes | Validasi field hilang/rentang; precedence `INVALID` > `DATA_INCOMPLETE` > `VALID`; alasan status. |
| `src/linked_list.h` | 1249 bytes | `Node` + `LinkedList` manual, copy/move dihapus. |
| `src/linked_list.cpp` | 4923 bytes | Insert depan/belakang, find, update, hapus awal/tengah/akhir, clear, destructor, display. |
| `src/csv_loader.h` | 477 bytes | `LoadIssue`, `LoadResult`, deklarasi `loadCsv`. |
| `src/csv_loader.cpp` | 9417 bytes | Parser CSV quote-aware, validasi header/nomor baris, sentinel missing, klasifikasi status. |
| `tests/test_stage04.cpp` | 11868 bytes | Uji CRUD, pointer/alamat, display, load dataset, fixture edge, file tidak ada, header salah. |
| `tests/fixtures/csv_edge_cases.csv` | 579 bytes | Header + 7 baris: 2 valid, 1 incomplete, 1 invalid, 3 ditolak. |
| `tests/fixtures/bad_header.csv` | 62 bytes | Header tidak sesuai (4 kolom). |
| `docs/pointer_linked_list.md` | 7337 bytes, 203 baris | Konsep pointer, alamat nyata, CRUD, ownership, kompleksitas, pencegahan leak/dangling. |
| `evidence/stage04_test.log` | 3184 bytes | Log compile/run aktual dan keluaran 66 PASS. |

### Perintah verifikasi yang dijalankan (aktual)
```bash
mkdir -p /tmp/opencode
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined \
    -fno-omit-frame-pointer -g -Isrc \
    src/linked_list.cpp src/validation.cpp src/csv_loader.cpp \
    tests/test_stage04.cpp -o /tmp/opencode/test_stage04
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage04 2>&1 | tee evidence/stage04_test.log
grep -c '^PASS  ' evidence/stage04_test.log
grep -c '^FAIL  ' evidence/stage04_test.log
```

### Hasil aktual
- **Kompilasi: PASS** — exit 0, tanpa warning pada build final (`-Wall -Wextra -pedantic`, ASan/UBSan).
- **Pengujian: PASS** — **66 PASS, 0 FAIL**, ringkasan `SEMUA PASS`.
- **ASan/UBSan: PASS** — tidak ada laporan use-after-free, double free, atau memory leak (`detect_leaks=1`).
- **List kosong:** `empty`, `count`, `head`, `findById`, hapus, update semuanya aman → PASS.
- **Satu node:** insert, `next == nullptr`, find → PASS.
- **Banyak node:** traversal berurutan `LAB-Z → LAB-A → LAB-B → LAB-C → LAB-D` → PASS.
- **Duplikat:** `insertBack`/`insertFront` menolak ID sama, count tidak berubah → PASS.
- **Update:** field tersimpan, ID tetap, perubahan ID ditolak, ID tidak ditemukan `false` → PASS.
- **Hapus:** awal, tengah, akhir, node terakhir, dan ID tidak ada → PASS.
- **Pointer:** demo alamat nyata `head → next → next → nullptr` tercetak; node B dapat ditemukan lewat `head()->next` → PASS.
- **Load dataset utama:** file terbuka, header valid, **30 record dimuat**, **0 ditolak**, **30 VALID**, `LAB-001`/`LAB-030` ada, `LAB-031` `nullptr` → PASS.
- **File tidak ada:** ditangani tanpa crash → PASS.
- **Header salah:** ditolak, list tetap kosong → PASS.
- **Fixture edge:** 4 dimuat, 3 ditolak (baris 6,7,8), 2 `VALID`, 1 `DATA_INCOMPLETE`, 1 `INVALID` → PASS.
- **Sentinel:** `LAB-003` slot `NA` menjadi `DATA_INCOMPLETE`, bukan `0` → PASS.
- **Larangan:** tidak memakai `std::list`, `std::find`, `std::sort`, atau `std::stack`.
- Binary uji berada di `/tmp/opencode`, bukan di repo. Tidak ada commit/push.

### Masalah/risiko terbuka (tahap 04)
1. Parser CSV bersifat ketat: token angka harus numerik penuh (tanpa pemisah ribuan/locale koma); sesuai dataset sintetis.
2. Petunjuk `status` pada CSV hanya dapat memperketat hasil validasi (tidak menurunkan `INVALID` menjadi `VALID`); aturan ini didokumentasikan pada kode.
3. Alamat pointer pada log bersifat ilustratif dan berubah setiap eksekusi/ASan; relasi pointer yang diuji, bukan nilai absolut.
4. Tahap 05 (sort/search/call stack) belum dimulai.

## Bukti Tahap 05

### File dibuat/diubah
| File | Ukuran | Keterangan |
|---|---:|---|
| `src/algorithms.h` | 579 bytes, 18 baris | Deklarasi komparator, Selection Sort, dan Linear Search. |
| `src/algorithms.cpp` | 2152 bytes, 83 baris | Selection Sort manual (tukar seluruh record), comparator skor/prioritas, Linear Search ID dan nama lab. |
| `src/ranking.h` | 641 bytes, 21 baris | `RankingResult`, `buildRanking*`, `showRanking*`. |
| `src/ranking.cpp` | 4775 bytes, 165 baris | Filter `VALID` rekursif, ranking prioritas/skor, jejak call stack (kedalaman + alamat frame). |
| `tests/test_stage05.cpp` | 11192 bytes, 298 baris | Uji sort/search/ranking/call stack, data kosong, satu elemen, terbalik, seri, target tidak ada. |
| `docs/algorithm_notes.md` | 7063 bytes, 217 baris | Pseudocode, trace, kompleksitas, tie-break, lokasi kode, bukti call stack. |
| `evidence/stage05_test.log` | 2789 bytes, 64 baris | Log compile/run aktual dan keluaran 38 PASS. |

### Perintah verifikasi yang dijalankan (aktual)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined \
    -fno-omit-frame-pointer -g -Isrc \
    src/linked_list.cpp src/validation.cpp src/csv_loader.cpp \
    src/algorithms.cpp src/ranking.cpp tests/test_stage05.cpp \
    -o /tmp/opencode/test_stage05
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage05 2>&1 | tee evidence/stage05_test.log
grep -c '^PASS  ' evidence/stage05_test.log
grep -c '^FAIL  ' evidence/stage05_test.log
```

### Hasil aktual
- **Kompilasi: PASS** — exit 0, tanpa warning (`-Wall -Wextra -pedantic`, ASan/UBSan).
- **Pengujian: PASS** — **38 PASS, 0 FAIL**, ringkasan `SEMUA PASS`.
- **ASan/UBSan: PASS** — tidak ada leak/use-after-free/double free.
- **Selection Sort skor:** data kosong, satu elemen, urutan terbalik, seri → PASS; seluruh record ikut tertukar.
- **Tie-break skor:** `skor_akhir` menurun lalu `id` menaik sesuai `PROJECT_SPEC.md`/`docs/design.md §8`; M1 tidak dipakai sebagai tie-break karena spesifikasi proyek menyatakan aturan berbeda dari default prompt → PASS.
- **Selection Sort prioritas:** `prioritas_level` menurun, `kesesuaian_waktu` menurun, `id` menaik → PASS.
- **Linear Search ID:** awal, tengah, akhir, tidak ditemukan, list kosong → PASS.
- **Linear Search nama lab:** case-insensitive, tidak ditemukan, list kosong → PASS.
- **Ranking dataset:** 30 `VALID`, 0 diabaikan, urutan level/waktu/ID konsisten → PASS.
- **Filter status:** fixture edge hanya menghasilkan 2 `VALID`; 2 `DATA_INCOMPLETE`/`INVALID` diabaikan → PASS.
- **Ranking kosong/satu elemen:** ditangani → PASS.
- **Ranking skor (disuntikkan):** 3 record, urutan menurun, seri memakai ID menaik → PASS. Skor asli baru dihitung pada tahap 06–07.
- **Call Stack runtime:** jumlah `[masuk ]` == `[keluar]`, fungsi `showRankingByPriority → buildRankingByPriority → kumpulkanValid → kumpulkanNodeRekursif` tercatat, rekursi mencapai `depth=30`, alamat frame runtime tercetak → PASS.
- **Larangan:** tidak memakai `std::sort`, `std::find`, `std::list`, atau `std::stack`.
- Binary uji di `/tmp/opencode`, bukan di repo. Tidak ada commit/push.

### Masalah/risiko terbuka (tahap 05)
1. Ranking tahap 05 memakai **kriteria prioritas** karena skor indikator/M1/M2 baru diimplementasikan pada tahap 06–07; `selectionSortByScore`/`buildRankingByScore` sudah siap dan diuji dengan skor yang disuntikkan.
2. Tie-break mengikuti aturan resmi proyek (`skor_akhir` menurun lalu `id` menaik), bukan default prompt yang menyebut M1; keputusan ini didokumentasikan di `docs/algorithm_notes.md §2.2`.
3. Pencarian nama lab memakai kecocokan persis case-insensitive dan mengembalikan node pertama; bukan pencarian substring.
4. Alamat frame pada log berubah setiap eksekusi/ASan; yang diuji adalah kedalaman dan pasangan masuk/keluar.
5. Tahap 06 (implementasi M1) belum dimulai.

## Bukti Tahap 06

### File dibuat/diubah
| File | Ukuran | Keterangan |
|---|---:|---|
| `src/m1.h` | 789 bytes, 27 baris | Konstanta bobot M1, `M1Bounds`, deklarasi fungsi konversi dan agregasi. |
| `src/m1.cpp` | 3563 bytes, 129 baris | Normalisasi BENEFIT/COST, konversi per indikator, batas min–maks `VALID`, `max==min`, agregasi M1. |
| `tests/test_stage06.cpp` | 12994 bytes, 343 baris | Uji konversi, batas, manual, presisi, dataset 30 record, campuran status, data kosong. |
| `docs/m1_method.md` | 5470 bytes, 153 baris | Rumus, bobot, contoh hitung, asumsi, keterbatasan, lokasi kode, bukti uji. |
| `evidence/stage06_test.log` | 3037 bytes, 76 baris | Log compile/run aktual dan keluaran 58 PASS. |

### Perintah verifikasi yang dijalankan (aktual)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined \
    -fno-omit-frame-pointer -g -Isrc \
    src/linked_list.cpp src/validation.cpp src/csv_loader.cpp \
    src/algorithms.cpp src/ranking.cpp src/m1.cpp tests/test_stage06.cpp \
    -o /tmp/opencode/test_stage06
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage06 2>&1 | tee evidence/stage06_test.log
grep -c '^PASS  ' evidence/stage06_test.log
grep -c '^FAIL  ' evidence/stage06_test.log
```

### Hasil aktual
- **Kompilasi: PASS** — exit 0, tanpa warning (`-Wall -Wextra -pedantic`, ASan/UBSan).
- **Pengujian: PASS** — **58 PASS, 0 FAIL**, ringkasan `SEMUA PASS`.
- **ASan/UBSan: PASS** — tidak ada leak/use-after-free/double free.
- **Konversi slot BENEFIT:** min 0, max 100, tengah 50, batas 3/12 → 25, `max==min` → 50 → PASS.
- **Konversi waktu BENEFIT:** min 0, max 100, tengah 50, min bukan nol 20..80, `max==min` → 50 → PASS.
- **Konversi durasi COST:** terpendek 100, terpanjang 0, tengah 50, 6.5 jam → 20, `max==min` → 50 → PASS.
- **Batas min–maks:** hanya record `VALID`; nilai ekstrem `INVALID`/`INCOMPLETE` diabaikan → PASS.
- **Manual:** A = 0, B = 100, C = 50, D = 24; bobot M1 total 1.00 → PASS.
- **Presisi:** skor indikator dan M1 menyimpan pecahan penuh, bukan pembulatan dua desimal → PASS.
- **Rentang nol:** satu record / semua nilai sama → setiap indikator 50 dan M1 50 → PASS.
- **Dataset 30 record:** 30 dihitung; batas slot `0..12`, waktu `0..100`, durasi `0.5..8`; semua skor di `0..100`; formula weighted sum konsisten → PASS.
- **Contoh aktual:** `LAB-001` M1 = 98.6667; `LAB-002` M1 = 3.6; `LAB-003` M1 = 57.8333 → PASS.
- **Campuran status:** hanya 1 `VALID` dihitung; `DATA_INCOMPLETE`/`INVALID` tidak diberi skor → PASS.
- **Data kosong:** 0 dihitung tanpa crash, `adaData == false` → PASS.
- Catatan proses: build pertama memunculkan 2 FAIL karena ekspektasi uji presisi keliru menghitung durasi COST sebagai BENEFIT; ekspektasi diperbaiki (implementasi tidak diubah), lalu seluruh uji PASS.
- Binary uji di `/tmp/opencode`, bukan di repo. Tidak ada commit/push.

### Masalah/risiko terbuka (tahap 06)
1. M1 belum digabung dengan M2 dan belum menghasilkan skor akhir `S`; integrasi dilakukan pada tahap 07–08.
2. Batas min–maks bergantung pada klasifikasi status dari modul validasi; status yang salah akan memengaruhi batas.
3. Rentang numerik tetap asumsi kerja dari spesifikasi K12 karena workbook data dictionary tidak tersedia.
4. Belum ada menu/aplikasi console; tahap 06 hanya modul M1, unit test, dan dokumentasi.
5. Tahap 07 (implementasi M2) belum dimulai.

## Bukti Tahap 07

### File dibuat/diubah
| File | Ukuran | Keterangan |
|---|---:|---|
| `src/m2.h` | 890 bytes, 28 baris | Konstanta bobot M2, `M2Bounds`, deklarasi konversi dan agregasi. |
| `src/m2.cpp` | 4362 bytes, 151 baris | Ordinal prioritas, BENEFIT fasilitas/kapasitas, URGENCY, batas `VALID`, `max==min`, agregasi M2. |
| `tests/test_stage07.cpp` | 15200 bytes, 381 baris | Uji ordinal, konversi, batas, manual, presisi, dataset 30 record, campuran status, data kosong. |
| `docs/m2_method.md` | 6806 bytes, 186 baris | Rumus, bobot, pemetaan ordinal, contoh hitung, asumsi, keterbatasan, bukti uji. |
| `evidence/stage07_test.log` | 3284 bytes, 78 baris | Log compile/run aktual dan keluaran 60 PASS. |

### Perintah verifikasi yang dijalankan (aktual)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined \
    -fno-omit-frame-pointer -g -Isrc \
    src/linked_list.cpp src/validation.cpp src/csv_loader.cpp \
    src/algorithms.cpp src/ranking.cpp src/m1.cpp src/m2.cpp \
    tests/test_stage07.cpp -o /tmp/opencode/test_stage07
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage07 2>&1 | tee evidence/stage07_test.log
grep -c '^PASS  ' evidence/stage07_test.log
grep -c '^FAIL  ' evidence/stage07_test.log
```

### Hasil aktual
- **Kompilasi: PASS** — exit 0, tanpa warning (`-Wall -Wextra -pedantic`, ASan/UBSan).
- **Pengujian: PASS** — **60 PASS, 0 FAIL**, ringkasan `SEMUA PASS`.
- **ASan/UBSan: PASS** — tidak ada leak/use-after-free/double free.
- **Ordinal prioritas:** level 0–4 → 0/25/50/75/100; level 5/−1 → sentinel, bukan angka default → PASS.
- **Fasilitas BENEFIT:** min 0, max 100, tengah 50, batas 25, `max==min` → 50 → PASS.
- **Kapasitas BENEFIT:** min 0, max 100, tengah 50, batas 15, `max==min` → 50 → PASS.
- **URGENCY:** rentang penuh menghasilkan 0/25/50/75/100; subset level 1–3 → 0/50/100; `max==min` → 50 → PASS.
- **Batas M2:** hanya record `VALID`; ekstrem `INVALID`/`INCOMPLETE` diabaikan; tanpa `VALID` → tidak dihitung → PASS.
- **Manual:** A = 0, B = 100, C = 50, D = 25, E = 81.3333; bobot M2 total 1.00 → PASS.
- **Presisi:** skor indikator dan M2 menyimpan pecahan penuh, bukan pembulatan dua desimal → PASS.
- **Rentang nol:** satu record/semua nilai sama → indikator 50 dan M2 50 → PASS.
- **Dataset 30 record:** 30 dihitung; fasilitas `0..100`, kapasitas `8..60`, ordinal `0..100`; semua level 0–4 hadir; formula dan rentang skor konsisten → PASS.
- **Contoh aktual:** `LAB-001` M2 = 99.1; `LAB-002` M2 = 14; `LAB-003` M2 = 68.4615 → PASS.
- **Campuran status:** hanya 1 `VALID` dihitung; `DATA_INCOMPLETE`/`INVALID` tidak diberi skor → PASS.
- **Data kosong:** 0 dihitung tanpa crash, `adaData == false` → PASS.
- **Larangan:** tidak memakai `std::sort`, `std::find`, `std::list`, atau `std::stack`.
- Binary uji di `/tmp/opencode`, bukan di repo. Tidak ada commit/push.

### Masalah/risiko terbuka (tahap 07)
1. M2 belum digabung dengan M1 dan belum menghasilkan skor akhir `S`; integrasi dilakukan pada tahap 08.
2. Normalisasi ordinal prioritas (level → 0/25/50/75/100 lalu min–maks) adalah interpretasi terbuka; bila dosen menetapkan pemetaan langsung, perubahan hanya pada fungsi konversi prioritas.
3. Batas min–maks bergantung pada klasifikasi status dari modul validasi.
4. Rentang numerik tetap asumsi kerja dari spesifikasi K12 karena workbook data dictionary tidak tersedia.
5. Belum ada menu/aplikasi console; tahap 08 (integrasi menu & ranking) belum dimulai.

## Bukti Tahap 08

### File dibuat/diubah
| File | Ukuran | Keterangan |
|---|---:|---|
| `src/scoring.h` | 467 bytes, 22 baris | Bobot final 0.50/0.50, `ScoringStats`, deklarasi integrasi skor. |
| `src/scoring.cpp` | 1585 bytes, 63 baris | Bersihkan skor, filter `VALID`, hitung M1/M2, tulis `S = 0.50*M1 + 0.50*M2` kembali ke node. |
| `src/app.h` | 191 bytes, 8 baris | Antarmuka `jalankanAplikasi`. |
| `src/app.cpp` | 23583 bytes, 721 baris | Menu console, CRUD, cari, hitung, ranking, muat, validasi input/EOF/list kosong. |
| `src/main.cpp` | 595 bytes, 21 baris | Entry point, path dataset opsional, tangkap `std::bad_alloc`. |
| `tests/test_stage08.cpp` | 11878 bytes, 295 baris | Uji integrasi skor/ranking dan end-to-end menu. |
| `docs/menu_integration.md` | 8259 bytes, 186 baris | Arsitektur, menu, formula, error handling, bukti, keterbatasan. |
| `evidence/stage08_test.log` | 2440 bytes, 60 baris | Log aktual 49 PASS. |

### Perintah verifikasi yang dijalankan (aktual)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined \
    -fno-omit-frame-pointer -g -Isrc \
    src/linked_list.cpp src/validation.cpp src/csv_loader.cpp \
    src/algorithms.cpp src/ranking.cpp src/m1.cpp src/m2.cpp \
    src/scoring.cpp src/app.cpp src/main.cpp -o /tmp/opencode/app_k12

g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined \
    -fno-omit-frame-pointer -g -Isrc \
    src/linked_list.cpp src/validation.cpp src/csv_loader.cpp \
    src/algorithms.cpp src/ranking.cpp src/m1.cpp src/m2.cpp \
    src/scoring.cpp src/app.cpp tests/test_stage08.cpp \
    -o /tmp/opencode/test_stage08

ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage08 2>&1 | tee evidence/stage08_test.log
grep -c '^PASS  ' evidence/stage08_test.log
grep -c '^FAIL  ' evidence/stage08_test.log
grep -rn -E 'std::(sort|find|list|stack)\b' src tests
```

### Hasil aktual
- **Kompilasi aplikasi: PASS** — exit 0, tanpa warning (`-Wall -Wextra -pedantic`, ASan/UBSan).
- **Kompilasi test: PASS** — exit 0, tanpa warning.
- **Pengujian: PASS** — **49 PASS, 0 FAIL**, ringkasan `SEMUA PASS`.
- **ASan/UBSan: PASS** — tidak ada leak/use-after-free/double free.
- **Integrasi skor:** 30 record `VALID` dihitung M1/M2/S; formula final konsisten; seluruh skor di `0..100`; hitung ulang idempoten → PASS.
- **Contoh aktual:** `LAB-001` M1=98.6667, M2=99.1, S=**98.8833**; `LAB-002` S=**8.8**; `LAB-003` S=**63.1474** → PASS.
- **Ranking:** 30 `VALID`, skor menurun, tie-break ID menaik; `LAB-028` sebelum `LAB-029` saat skor sama → PASS.
- **Hanya VALID:** campuran 1 `VALID` + 1 `DATA_INCOMPLETE` + 1 `INVALID` → skor/ranking hanya 1 `VALID`, record lain skor 0 dan punya alasan → PASS.
- **Menu end-to-end:** tambah, ubah, hapus, cari ID, cari nama lab, hitung skor, ranking, muat ulang 30 record, riwayat, simpan, keluar → PASS.
- **Alasan non-ranking:** `LAB-903 [DATA_INCOMPLETE]` dan `LAB-904 [INVALID]` tampil pada bagian tidak masuk ranking → PASS.
- **Input/error:** pilihan di luar 0–10, nonangka, string kosong, input numerik nonangka, ID tidak ditemukan, list kosong, dan EOF saat input → semuanya tertangani tanpa crash/infinite loop → PASS.
- **`max==min`:** saat semua record VALID memiliki nilai batas sama, aplikasi menampilkan catatan dan skor indikator/skor akhir 50.00 → PASS.
- **Muat gagal:** file tidak ada → data aktif dipertahankan; muat ulang dataset 30 → PASS.
- **Larangan:** tidak ada `std::sort`, `std::find`, `std::list`, atau `std::stack` di `src/`/`tests/`.
- Catatan proses: run pertama menghasilkan 1 FAIL karena ekspektasi teks pesan uji tidak cocok dengan pesan aplikasi; ekspektasi uji diperbaiki (implementasi tidak diubah), lalu seluruh 49 uji PASS.
- Binary aplikasi/uji di `/tmp/opencode`, bukan di repo. Tidak ada commit/push.

### Catatan cakupan menu (historis tahap 08)
- Menu **8 Riwayat** dan **9 Simpan** saat tahap 08 baru berupa entri status; keduanya **diimplementasikan pada tahap 09** (lihat bukti tahap 09).
- Menu **10 Muat** tahap 08 memakai loader tervalidasi sederhana; **diperketat menjadi transaksional pada tahap 09**.

### Masalah/risiko terbuka (tahap 08)
1. Stack riwayat/undo dan penulisan CSV belum diimplementasikan pada tahap 08; **diselesaikan tahap 09**.
2. Pencarian nama lab memakai Linear Search dan mengembalikan kecocokan pertama; pencarian semua kecocokan belum ditambahkan.
3. `Muat` tahap 08 belum memaksa tepat 30 record dan belum transaksional penuh; **diperketat tahap 09**.
4. Record manual diberi metadata `data_origin=SYNTHETIC`/`seed=42` agar konsisten dengan dataset simulasi.
5. Interpretasi URGENCY tetap mengikuti asumsi `docs/design.md §3.3`.
6. Tahap 09 (Stack & file handling) **SELESAI**; lihat bukti tahap 09 di bawah.

## Bukti Tahap 09

### File dibuat/diubah
| File | Ukuran | Keterangan |
|---|---:|---|
| `src/stack_history.h` | 647 bytes, 39 baris | Deklarasi `AksiType`, `Aksi`, `ActionStack` kapasitas tetap 100. |
| `src/stack_history.cpp` | 1107 bytes, 61 baris | Implementasi manual `push`, `pop`, `peek`, `dariAtas`, `kosong`, `penuh`, `clear`. |
| `src/csv_store.h` | 741 bytes, 33 baris | API `simpanCsv`, `muatCsvValid`, `escapeCsvField`, hasil save/load. |
| `src/csv_store.cpp` | 5500 bytes, 186 baris | Penulisan CSV dengan escaping/presisi, load transaksional ke list sementara, validasi ketat. |
| `src/linked_list.h/.cpp` | 6153 bytes, 278 baris | Tambahan `insertAt`, `indexOf`, dan `swap` untuk undo posisi asli dan load transaksional. |
| `src/app.cpp` | 28337 bytes, 863 baris | Integrasi riwayat/undo, simpan CSV, muat transaksional, reset riwayat, menu 8/9 aktif. |
| `tests/test_stage09.cpp` | 14811 bytes, 366 baris | Uji stack, overflow, LIFO, escaping, round-trip, error I/O, transaksi, undo aplikasi. |
| `tests/test_stage08.cpp` | 11869 bytes, 297 baris | Regresi disesuaikan dengan menu 8/9 aktif dan fixture `max==min` 30 record. |
| `tests/fixtures/csv_uniform_30.csv` | 2029 bytes, 31 baris | Fixture 30 record VALID dengan semua indikator sama untuk uji `max==min`. |
| `docs/stack_file_handling.md` | 6329 bytes, 149 baris | Desain stack, LIFO, escaping, load transaksional, error, perbedaan call stack. |
| `docs/menu_integration.md` | 8315 bytes, 186 baris | Diperbarui: menu 8/9 aktif dan muat transaksional. |
| `evidence/stage09_test.log` | 2628 bytes, 65 baris | Log aktual 50 PASS. |
| `evidence/stage08_test.log` | diperbarui | Log regresi terbaru 49 PASS. |

### Perintah verifikasi yang dijalankan (aktual)
```bash
g++ -std=c++17 -Wall -Wextra -Werror -pedantic src/*.cpp \
    -o /tmp/opencode/app_stage09

SRC="src/algorithms.cpp src/app.cpp src/csv_loader.cpp src/csv_store.cpp \
src/linked_list.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp \
src/stack_history.cpp src/validation.cpp"
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -Isrc \
    tests/test_stage09.cpp $SRC -o /tmp/opencode/test_stage09
/tmp/opencode/test_stage09

g++ -std=c++17 -Wall -Wextra -Werror -pedantic -g \
    -fsanitize=address,undefined -fno-omit-frame-pointer -Isrc \
    tests/test_stage09.cpp $SRC -o /tmp/opencode/test_stage09_san
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage09_san \
    > evidence/stage09_test.log 2>&1

g++ -std=c++17 -Wall -Wextra -Werror -pedantic -g \
    -fsanitize=address,undefined -fno-omit-frame-pointer -Isrc \
    tests/test_stage08.cpp $SRC -o /tmp/opencode/test_stage08_san
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage08_san \
    > evidence/stage08_test.log 2>&1

for t in 04 05 06 07; do
  g++ -std=c++17 -Wall -Wextra -Werror -pedantic -Isrc \
      tests/test_stage$t.cpp $SRC -o /tmp/opencode/test_stage$t &&
      /tmp/opencode/test_stage$t | tail -n 3
done
```

### Hasil aktual
- **Kompilasi aplikasi: PASS** — `src/*.cpp` dengan `-Wall -Wextra -Werror -pedantic`, exit 0.
- **Kompilasi test: PASS** — tahap 09 exit 0 tanpa warning.
- **Pengujian tahap 09: PASS** — **50 PASS, 0 FAIL**, ringkasan `SEMUA PASS`.
- **ASan/UBSan: PASS** — log tidak memuat laporan leak/use-after-free/double free.
- **Stack:** push/pop/peek LIFO, tampilan terbaru di atas, pop kosong ditolak, kapasitas 100 penuh, push ke-101 ditolak → PASS.
- **Undo aplikasi:** undo TAMBAH menghapus record baru; undo UBAH mengembalikan snapshot; undo HAPUS menyisipkan kembali pada posisi asli (LAB-003 posisi 2) → PASS.
- **Round-trip:** 30 record disimpan lalu dimuat kembali; header konsisten; seluruh field identik → PASS.
- **Escaping:** field `Lab, "Kutip"` dan `Tim, A "B"` kembali identik setelah save/load → PASS.
- **Load transaksional:** file tidak ada, file kosong, header salah, baris rusak, ID duplikat, dan satu record `INVALID` membatalkan load tanpa mengubah data aktif → PASS.
- **Jumlah record:** mode utama menolak 2 record karena diharapkan 30; API umum menerima jumlah bebas → PASS.
- **Error tulis:** path tujuan tidak dapat dibuka dilaporkan gagal tanpa crash → PASS.
- **Regresi tahap 08:** **49 PASS, 0 FAIL**, `SEMUA PASS`; log diperbarui.
- **Regresi tahap 04–07:** seluruh ringkasan `SEMUA PASS`.
- **Larangan:** tidak ada `std::sort`, `std::find`, `std::list`, atau `std::stack` di `src/`/`tests/`.
- Binary di `/tmp/opencode`, bukan di repo. Tidak ada commit/push.

### Masalah/risiko terbuka (tahap 09)
1. Kapasitas riwayat 100 aksi; saat penuh, aksi baru tetap dijalankan tetapi tidak dapat di-undo dan aplikasi memberi peringatan.
2. Undo `HAPUS` gagal bila ID yang sama sudah ditambahkan kembali sebelum undo; riwayat dipertahankan dan pengguna diberi pesan.
3. Load menolak seluruh file bila ada record `DATA_INCOMPLETE`/`INVALID`; file hasil simpan yang berisi record non-VALID tidak dapat dimuat ulang (sesuai aturan hanya data valid).
4. Teks dengan karakter baris baru diganti spasi saat simpan karena parser CSV aplikasi membaca per baris; input menu memang satu baris.
5. Tahap 10 (pengujian menyeluruh/paritas) telah dijalankan dan diselesaikan; lihat Bukti Tahap 10 di bawah.

## Bukti Tahap 10

### File dibuat/diubah
| File | Ukuran | Keterangan |
|---|---:|---|
| `tests/test_stage10.cpp` | 56914 bytes, 1378 baris | Harness pengujian menyeluruh: 106 pemeriksaan ber-ID untuk dataset, validasi, M1/M2, S, sorting, searching, pointer/list, stack, save/load, dan aplikasi console. |
| `docs/test_plan.md` | 15470 bytes, 177 baris | Test plan ber-ID dengan tujuan/skenario/input/expected, hasil aktual, status PASS/FAIL/NOT RUN, ringkasan, dan defect/ambiguitas. |
| `TEST_PARITY.md` | 3416 bytes, 47 baris | 12 test vector pembanding C++17; kolom web `NOT RUN` karena `web/` belum dibuat. |
| `evidence/stage10_test.log` | 7092 bytes | Log aktual 106 PASS, 0 FAIL. |
| `evidence/stage10_build.log` | 0 bytes | Build aplikasi bersih (tidak ada warning/error). |
| `evidence/stage10_test_build.log` | 0 bytes | Build harness bersih setelah perbaikan warning harness. |
| `evidence/stage10_sanitizer_build.log` | 0 bytes | Build ASan/UBSan bersih. |
| `evidence/stage10_sanitizer.log` | 7092 bytes | 106 PASS di bawah ASan/UBSan + leak detection tanpa laporan memori. |
| `evidence/stage10_forbidden_audit.log` | 269 bytes | Audit `std::sort/find/list/stack` dan include `<list>/<stack>`: tidak ditemukan. |
| `evidence/stage10_regression.log` | 396 bytes | Regresi tahap 04–09: 6/6 suite build dan run PASS. |
| `evidence/stage10_app_ranking.log` | 5233 bytes | Keluaran ranking 30 record dari aplikasi console. |
| `evidence/stage10_reference.log` | 4641 bytes | Keluaran pencarian dan tabel skor M1/M2/S untuk test vector. |
| `PROGRESS.md` | file ini | Status tahap 10 diperbarui berdasarkan bukti aktual. |

### Perintah verifikasi yang dijalankan (aktual)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o /tmp/opencode/app_stage10 \
    2>evidence/stage10_build.log

SRC="src/algorithms.cpp src/app.cpp src/csv_loader.cpp src/csv_store.cpp \
src/linked_list.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp \
src/stack_history.cpp src/validation.cpp"
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
    tests/test_stage10.cpp $SRC -o /tmp/opencode/test_stage10 \
    2>evidence/stage10_test_build.log

/tmp/opencode/test_stage10 > evidence/stage10_test.log 2>&1
grep -c '^PASS  ' evidence/stage10_test.log
grep -c '^FAIL  ' evidence/stage10_test.log

g++ -std=c++17 -Wall -Wextra -pedantic -g -fsanitize=address,undefined \
    -fno-omit-frame-pointer -Isrc tests/test_stage10.cpp $SRC \
    -o /tmp/opencode/test_stage10_san 2>evidence/stage10_sanitizer_build.log
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage10_san \
    > evidence/stage10_sanitizer.log 2>&1

grep -rn -E 'std::(sort|find|list|stack)\b' src tests
grep -rn -E '#include <(list|stack)>' src tests

for t in 04 05 06 07 08 09; do
  g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
      tests/test_stage$t.cpp $SRC -o /tmp/opencode/test_stage${t}_reg &&
  /tmp/opencode/test_stage${t}_reg | tail -n 1
done

printf '6\n7\n0\n' | /tmp/opencode/app_stage10 data/dataset_synthetic.csv \
  > evidence/stage10_app_ranking.log
printf '5\n1\nLAB-001\n5\n2\nlab robotika\n5\n1\nLAB-999\n6\n0\n' \
  | /tmp/opencode/app_stage10 data/dataset_synthetic.csv \
  > evidence/stage10_reference.log
```

### Hasil aktual
- **Build aplikasi: PASS** — exit 0, `-Wall -Wextra -pedantic`, `evidence/stage10_build.log` kosong tanpa warning.
- **Build harness: PASS** — exit 0, tanpa warning setelah satu warning harness (`inv` belum dipakai) diperbaiki; implementasi aplikasi tidak diubah.
- **Pengujian tahap 10: PASS** — **106 PASS, 0 FAIL**, ringkasan `SEMUA PASS`.
- **ASan/UBSan: PASS** — 106 PASS; tidak ada laporan `AddressSanitizer`, `runtime error`, atau `LeakSanitizer`.
- **Dataset 30 record: PASS** — 30 baris dimuat, 0 ditolak, 30 `VALID`, 30 ID unik `LAB-001`..`LAB-030`, 8 lab, metadata `SYNTHETIC`/seed `42` seragam.
- **Rentang dan kategori: PASS** — slot 0–12, waktu 0–100, durasi 0,5–8,0, fasilitas 0–100, kapasitas 8–60, prioritas 0–4; seluruh level 0–4 hadir (2/5/11/7/5).
- **Relasi sintetis: PASS** — korelasi slot–waktu dan slot–kapasitas searah; record batas tetap LAB-001..LAB-005 sesuai data dictionary; tie LAB-028/LAB-029 identik.
- **Validasi: PASS** — field kosong menjadi `DATA_INCOMPLETE` dengan sentinel (bukan 0); nilai di luar rentang menjadi `INVALID`; `INVALID` diprioritaskan; nilai batas sah diterima; baris CSV nonangka/rusak/duplikat ditolak.
- **M1/M2: PASS** — konversi BENEFIT/COST/URGENCY, `max==min` → 50, batas hanya `VALID`, agregasi manual, presisi penuh, data kosong. Contoh: LAB-001 M1=98,6667, M2=99,1.
- **Formula akhir: PASS** — 30 `VALID` dihitung; `S=0,50·M1+0,50·M2` konsisten; idempoten; campuran status hanya `VALID` diberi skor; seragam 30 record M1=M2=S=50. Contoh: LAB-001 S=98,8833, LAB-002 S=8,8, LAB-003 S=63,1474.
- **Sorting: PASS** — Selection Sort skor menurun + tie-break ID menaik; priority/time/ID; data kosong/satu elemen; ranking 30 valid dengan LAB-001 teratas dan `LAB-028` sebelum `LAB-029`.
- **Searching: PASS** — Linear Search ID awal/tengah/akhir, tidak ditemukan, list kosong; nama lab case-insensitive; duplikat nama mengembalikan kemunculan pertama.
- **Pointer/list: PASS** — rantai pointer `head->next->next->nullptr`, insert depan/belakang/tengah, duplikat/ID kosong ditolak, update, hapus, indexOf, swap; call stack rekursif seimbang hingga `depth=3`.
- **Stack LIFO: PASS** — push/pop/peek, LIFO, pop kosong ditolak, kapasitas 100, overflow ke-101 ditolak, clear.
- **Save/load: PASS** — round-trip 30 record identik, header 12 kolom, escaping koma/kutip, load transaksional (file tidak ada/kosong/header salah/baris rusak/duplikat/INVALID), mode 30 vs API umum, error tulis, sentinel missing bukan nol, presisi double, nilai batas sah.
- **Aplikasi console: PASS** — menu 0–10, muat awal 30, tampil, cari ID/nama lab, tambah/ubah/hapus, hitung skor, ranking, undo TAMBAH/UBAH/HAPUS, simpan 30, record `DATA_INCOMPLETE`/`INVALID` tidak masuk ranking, input salah/kosong/nonangka/EOF, list kosong, `max==min`.
- **Audit larangan: PASS** — tidak ada `std::sort`, `std::find`, `std::list`, `std::stack`, atau include `<list>`/`<stack>` di `src/`/`tests/`.
- **Regresi: PASS** — tahap 04, 05, 06, 07, 08, 09 seluruh suite build dan run `SEMUA PASS`.
- **TEST_PARITY:** 12 test vector C++17 aktual PASS; web `NOT RUN` karena `web/` belum dibuat (tahap 12).
- Binary build/uji berada di `/tmp/opencode`, bukan di repo. Tidak ada commit/push.

### Masalah/risiko terbuka (tahap 10)
1. **Tidak ada defect fungsional** yang ditemukan pada 106 pemeriksaan; satu warning hanya pada harness sendiri dan sudah diperbaiki tanpa mengubah aplikasi/formula.
2. **Paritas web belum diuji**; `web/` belum ada. `TEST_PARITY.md` mencatat `NOT RUN` untuk web dan harus dijalankan ulang pada tahap 12.
3. **Ambiguitas tetap terbuka:** interpretasi URGENCY dan kategori label akhir mengikuti `PROJECT_SPEC.md`/`docs/design.md`; bobot/formula tidak diubah.
4. Alamat pointer/call stack bersifat runtime; yang diuji adalah relasi pointer, kedalaman, dan pasangan masuk/keluar, bukan nilai alamat absolut.
5. Tahap 11 (validasi & sensitivitas) telah dijalankan dan diselesaikan; lihat Bukti Tahap 11 di bawah.

## Bukti Tahap 11

### File dibuat/diubah
| File | Ukuran | Keterangan |
|---|---:|---|
| `tools/validasi_sensitivitas.cpp` | 37100 bytes, 1025 baris | Validator C++17 + statistik deskriptif + korelasi + outlier + normalisasi/unit + sensitivitas what-if. |
| `docs/validation_report.md` | 14155 bytes, 215 baris | Laporan aktual: validasi, statistik, hubungan sintetis, normalisasi, unit, outlier, sensitivitas, temuan/keterbatasan/rekomendasi. |
| `evidence/stage11_build.log` | 0 bytes | Build tool bersih tanpa warning/error. |
| `evidence/stage11_validate_main.log` | 251 bytes | Validasi dataset utama: PASS. |
| `evidence/stage11_validate_bad_header.log` | 132 bytes | Fixture header salah: FAIL/exit 1 (ditolak). |
| `evidence/stage11_validate_edge.log` | 1028 bytes | Fixture edge case: FAIL/exit 1, 16 temuan. |
| `evidence/stage11_validate_range_bad.log` | 235 bytes | Dataset 30 baris dengan slot 13: FAIL/exit 1, 2 temuan. |
| `evidence/stage11_validate_duplicate_bad.log` | 199 bytes | Dataset 30 baris dengan ID duplikat: FAIL/exit 1, 2 temuan. |
| `evidence/stage11_analysis.log` | 6834 bytes, 139 baris | Statistik, frekuensi, korelasi, normalisasi, unit, outlier, 9 skenario sensitivitas. |
| `evidence/stage11_sanitizer_build.log` | 0 bytes | Build ASan/UBSan bersih. |
| `evidence/stage11_sanitizer.log` | 6834 bytes | Analisis di bawah ASan/UBSan tanpa laporan memori. |
| `evidence/stage11_forbidden_audit.log` | 581 bytes | Audit fungsi terlarang dan konstanta bobot baseline. |
| `PROGRESS.md` | file ini | Status tahap 11 diperbarui berdasarkan bukti aktual. |

### Perintah verifikasi yang dijalankan (aktual)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  tools/validasi_sensitivitas.cpp src/validation.cpp src/linked_list.cpp \
  src/m1.cpp src/m2.cpp src/scoring.cpp -o /tmp/opencode/stage11 \
  2>evidence/stage11_build.log

/tmp/opencode/stage11 validate data/dataset_synthetic.csv \
  > evidence/stage11_validate_main.log 2>&1

/tmp/opencode/stage11 analyze data/dataset_synthetic.csv \
  > evidence/stage11_analysis.log 2>&1

/tmp/opencode/stage11 validate tests/fixtures/bad_header.csv \
  > evidence/stage11_validate_bad_header.log 2>&1
/tmp/opencode/stage11 validate tests/fixtures/csv_edge_cases.csv \
  > evidence/stage11_validate_edge.log 2>&1

awk 'BEGIN{FS=OFS=","} NR==2{$4="13"} {print}' \
  data/dataset_synthetic.csv > /tmp/opencode/dataset_range_bad.csv
awk 'BEGIN{FS=OFS=","} NR==4{$1="LAB-002"} {print}' \
  data/dataset_synthetic.csv > /tmp/opencode/dataset_duplicate_bad.csv
/tmp/opencode/stage11 validate /tmp/opencode/dataset_range_bad.csv \
  > evidence/stage11_validate_range_bad.log 2>&1
/tmp/opencode/stage11 validate /tmp/opencode/dataset_duplicate_bad.csv \
  > evidence/stage11_validate_duplicate_bad.log 2>&1

g++ -std=c++17 -Wall -Wextra -pedantic -g -fsanitize=address,undefined \
  -fno-omit-frame-pointer -Isrc tools/validasi_sensitivitas.cpp src/validation.cpp \
  src/linked_list.cpp src/m1.cpp src/m2.cpp src/scoring.cpp \
  -o /tmp/opencode/stage11_san 2>evidence/stage11_sanitizer_build.log
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/stage11_san analyze \
  data/dataset_synthetic.csv > evidence/stage11_sanitizer.log 2>&1

grep -nE 'std::(sort|find|list|stack)\b|#include <(list|stack)>' \
  tools/validasi_sensitivitas.cpp
grep -nE 'kBobot(M1|M2|Final)' src/m1.h src/m2.h src/scoring.h
```

### Hasil aktual
- **Build: PASS** — exit 0, tanpa warning dengan `-Wall -Wextra -pedantic`; `evidence/stage11_build.log` kosong.
- **Validasi dataset utama: PASS** — 30 baris data, 30 record, header 12 kolom, ID unik/berurutan `LAB-001`..`LAB-030`, tipe/rentang/kategori/status/metadata valid, status turunan konsisten. Dataset hash `e90dc20c867a718ece9f4d6d8a4169acc6bab3a64ef36e60b42f6bf5bed2320c`.
- **Validator menolak input salah: PASS** — `bad_header.csv` exit 1 (1 temuan); `csv_edge_cases.csv` exit 1 (16 temuan: jumlah record, tipe, rentang, status, ID duplikat, kolom kurang); dataset 30 baris slot=13 exit 1 (2 temuan); dataset 30 baris ID duplikat exit 1 (2 temuan).
- **Skor turunan: PASS** — 30/30 dihitung; `M1=0,50s_slot+0,30s_waktu+0,20s_durasi`, `M2=0,45s_fasilitas+0,35s_kapasitas+0,20s_prioritas`, `S=0,50M1+0,50M2`; seluruh skor 0–100.
- **Statistik utama:** slot min 0 / maks 12 / mean 5,3667 / median 4,5; waktu 0 / 100 / 67,3333 / 69,9; durasi 0,5 / 8 / 3,6467 / 3,65; fasilitas 0 / 100 / 67,8433 / 77,75; kapasitas 8 / 60 / 29,4 / 24,5; prioritas 0 / 4 / 2,2667 / 2. Skor: M1 mean 54,17 median 51,75; M2 mean 56,27 median 58,55; S mean 55,22 median 52,48.
- **Frekuensi:** status `VALID=30`; prioritas 0/1/2/3/4 = 2/5/11/7/5; delapan lab terwakili (Fisika Terapan 6; Komputasi A dan Jaringan masing-masing 5; Robotika 4; Komputasi B dan Multimedia masing-masing 3; Elektronika dan Kimia Dasar masing-masing 2).
- **Korelasi sintetis:** slot–waktu 0,6338; slot–kapasitas 0,9213; prioritas–waktu 0,2413; prioritas–durasi 0,0039. Ditandai sebagai karakteristik data sintetis, bukan bukti empiris/kausal.
- **Normalisasi/pembagian nol: PASS** — semua denominator baseline >0; uji 30 record seragam `max==min` menghasilkan semua indikator/M1/M2/S=50 tanpa NaN/div0.
- **Unit/rentang: PASS** — keenam field berada pada rentang dan presisi yang dideklarasikan; tidak ada penjumlahan satuan mentah lintas indikator (normalisasi 0–100 dilakukan lebih dahulu).
- **Outlier IQR:** waktu `LAB-001, LAB-002, LAB-005, LAB-021`; kapasitas `LAB-001, LAB-014, LAB-019, LAB-021, LAB-023`; prioritas `LAB-004, LAB-017`; M1 `LAB-001, LAB-002`; M2 `LAB-001, LAB-002, LAB-004`; S `LAB-001, LAB-002`. Tidak dihapus karena sebagian merupakan record batas yang disengaja.
- **Sensitivitas what-if: PASS** — 9 skenario, jumlah bobot tiap skenario 100%. Baseline Top-5: `LAB-001 98,88`, `LAB-020 79,60`, `LAB-023 76,82`, `LAB-014 76,18`, `LAB-021 72,54`. `LAB-001` tetap peringkat 1 pada semua skenario; overlap Top-5 4–5; pergeseran maksimum 2–9 peringkat; Spearman 0,9448–0,9969. `LAB-028`/`LAB-029` tetap seri dan bergeser bersama.
- **Baseline tidak berubah: PASS** — konstanta `0,50/0,30/0,20`, `0,45/0,35/0,20`, final `0,50/0,50` tetap di source; perubahan hanya di perhitungan what-if tool.
- **ASan/UBSan: PASS** — analisis exit 0, tanpa laporan `AddressSanitizer`, `LeakSanitizer`, atau `runtime error`.
- **Audit larangan: PASS** — tidak ada `std::sort`, `std::find`, `std::list`, `std::stack`, atau include `<list>`/`<stack>` pada tool tahap 11.
- Binary dan data uji negatif berada di `/tmp/opencode`, bukan di repo. Tidak ada commit/push.

### Masalah/risiko terbuka (tahap 11)
1. Outlier IQR tidak dihapus; sebagian merupakan record batas yang sengaja dibuat. Pemantauan lanjutan memerlukan keputusan eksplisit, bukan penghapusan otomatis.
2. Kategori label akhir (mis. layak/tidak layak) belum ditetapkan; laporan tidak membuat ambang baru.
3. Korelasi dan sensitivitas hanya berlaku untuk dataset sintetis ini; bukan bukti empiris, kausalitas, fairness, atau standar profesional.
4. Hubungan fasilitas–spesialisasi tidak dapat diuji langsung dari CSV karena variabel kecocokan spesialisasi laten.
5. Paritas web masih `NOT RUN`; `web/` belum dibuat (tahap 12).
6. Reproduksibilitas hash dataset bergantung pada lingkungan/compiler; hash dicatat untuk lingkungan ini.
7. Tahap 12 (dokumentasi, demo web, audit publikasi) belum dimulai.

### Status publikasi
`PUBLISH_BLOCKED` — belum ada persetujuan eksplisit untuk repo publik/Pages; belum ada push.

## Bukti Tahap 12

### File dibuat/diubah
| File | Ukuran/baris | Keterangan |
|---|---:|---|
| `README.md` | 221 baris | Tujuan, fitur, kebutuhan, build/run, struktur, dataset, uji, troubleshooting, status publikasi. |
| `docs/laporan_teknis.md` | 243 baris | Masalah/kebutuhan, IPO/flowchart, struktur data, formula, generator, RPS, implementasi, test, validasi, audit, keterbatasan. |
| `docs/panduan_demo.md` | 248 baris | Skenario demo 8–12 menit, perintah, status yang diharapkan, antisipasi pertanyaan. |
| `docs/pemetaan_materi_rps.md` | 82 baris | Enam materi RPS ke file/fungsi/baris/bukti uji. |
| `docs/audit_final.md` | 105 baris | Audit rahasia, free-tier, fungsi terlarang, publikasi, keterbatasan. |
| `web/index.html` | 8376 bytes | Demo statis, form validasi, tabel data, pencarian, ranking. |
| `web/style.css` | 7300 bytes | Tampilan responsif tanpa aset eksternal. |
| `web/app.js` | 22761 bytes | Mesin `K12Engine`, data 30 record, skor/ranking/search/validasi, UI DOM. |
| `docs/index.html`, `docs/style.css`, `docs/app.js` | salinan identik | Salinan Pages-ready dari `web/`. |
| `tests/test_web_parity.js` | 13 pemeriksaan | V1–V12 + D1 terhadap mesin web. |
| `tests/test_web_static.js` | 7 pemeriksaan | Berkas, salinan docs, aset lokal, DOM ID, form, mesin, CSS. |
| `TEST_PARITY.md` | 67 baris | 12 vektor C++ dan hasil web aktual; UI browser NOT RUN. |
| `WEB_DEMO_URL.txt` | status blokir | `DEPLOY_BLOCKED`/`NOT VERIFIED`; tanpa URL palsu. |

### Log bukti
| Log | Ukuran | Isi |
|---|---:|---|
| `evidence/stage12_build.log` | 0 bytes | Build aplikasi bersih. |
| `evidence/stage12_test_build.log` | 0 bytes | Build harness bersih. |
| `evidence/stage12_validate_build.log` | 0 bytes | Build validator bersih. |
| `evidence/stage12_sanitizer_build.log` | 0 bytes | Build sanitizer bersih. |
| `evidence/stage12_test.log` | 7092 bytes | 106 PASS, 0 FAIL. |
| `evidence/stage12_sanitizer.log` | 7092 bytes | 106 PASS tanpa laporan ASan/UBSan/leak. |
| `evidence/stage12_validate.log` | 251 bytes | Validasi dataset utama PASS. |
| `evidence/stage12_app_ranking.log` | 5233 bytes | Keluaran aplikasi final untuk skor + ranking. |
| `evidence/stage12_web_syntax.log` | 0 bytes | `node --check web/app.js` bersih. |
| `evidence/stage12_web_parity.log` | 910 bytes | 13/13 web parity PASS. |
| `evidence/stage12_web_static.log` | 394 bytes | 7/7 web static PASS. |
| `evidence/stage12_secret_audit.log` | 882 bytes | Tidak ada pola kredensial; tidak mencetak nilai rahasia. |
| `evidence/stage12_free_tier_audit.log` | 1122 bytes | Tidak ada dependency/hosting berbayar. |
| `evidence/stage12_forbidden_audit.log` | 817 bytes | Tidak ada fungsi C++ terlarang. |
| `evidence/stage12_browser_check.log` | 197 bytes | Tidak ada browser terpasang; UI browser NOT RUN. |

### Perintah verifikasi yang dijalankan (aktual)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o /tmp/opencode/app_stage12 \
  2>evidence/stage12_build.log

SRC="src/algorithms.cpp src/app.cpp src/csv_loader.cpp src/csv_store.cpp \
src/linked_list.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp \
src/stack_history.cpp src/validation.cpp"
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc tests/test_stage10.cpp $SRC \
  -o /tmp/opencode/test_stage10_stage12 2>evidence/stage12_test_build.log
/tmp/opencode/test_stage10_stage12 >evidence/stage12_test.log 2>&1

g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  tools/validasi_sensitivitas.cpp src/validation.cpp src/linked_list.cpp \
  src/m1.cpp src/m2.cpp src/scoring.cpp -o /tmp/opencode/stage12_validate \
  2>evidence/stage12_validate_build.log
/tmp/opencode/stage12_validate validate data/dataset_synthetic.csv \
  >evidence/stage12_validate.log 2>&1

printf '6\n7\n0\n' | /tmp/opencode/app_stage12 data/dataset_synthetic.csv \
  >evidence/stage12_app_ranking.log 2>&1

g++ -std=c++17 -Wall -Wextra -pedantic -g -fsanitize=address,undefined \
  -fno-omit-frame-pointer -Isrc tests/test_stage10.cpp $SRC \
  -o /tmp/opencode/test_stage10_stage12_san \
  2>evidence/stage12_sanitizer_build.log
ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage10_stage12_san \
  >evidence/stage12_sanitizer.log 2>&1

node --check web/app.js >evidence/stage12_web_syntax.log 2>&1
node tests/test_web_parity.js >evidence/stage12_web_parity.log 2>&1
node tests/test_web_static.js >evidence/stage12_web_static.log 2>&1
```

### Hasil aktual
- **Build final: PASS** — aplikasi, harness, validator, dan sanitizer exit 0; seluruh log build 0 byte tanpa warning.
- **Harness final: PASS** — `RINGKASAN: 106 PASS, 0 FAIL -> SEMUA PASS`.
- **Sanitizer final: PASS** — 106 PASS, tidak ada laporan `AddressSanitizer`, `LeakSanitizer`, atau `runtime error`.
- **Validator final: PASS** — 30 baris data, 30 record, header 12 kolom, ID unik/berurutan, tipe/rentang/kategori/status/metadata PASS.
- **Parity web: PASS** — 13/13 (V1–V12 + D1); nilai M1/M2/S/peringkat sama dengan C++; status `DATA_INCOMPLETE`/`INVALID` dan `max==min` sesuai.
- **Web static: PASS** — 7/7; salinan `web/` dan `docs/` identik, aset lokal, DOM ID/form lengkap, tidak ada URL eksternal pada aset demo.
- **UI browser: NOT RUN** — tidak ada `chromium`/`google-chrome`/`firefox` terpasang; tidak diklaim lulus.
- **Audit rahasia: PASS** — tidak ada pola token/API key/private key/assignment kredensial; tidak ada `.env`/private key; tidak ada email pada data/docs/README.
- **Audit free-tier: PASS** — tidak ada manifest dependency/npm/pip/`node_modules`; tidak ada CDN/API/database/font eksternal; kata `billing` di README hanya kalimat larangan.
- **Audit fungsi terlarang: PASS** — tidak ada `std::sort`, `std::find`, `std::list`, `std::stack`, atau include `<list>`/`<stack>` pada source C++.
- **Remote/visibilitas:** `https://github.com/mozza201/uas-plis-lulus`, PUBLIC saat diperiksa; `gh auth status` terautentikasi tanpa mencetak token.
- **Persetujuan publikasi:** belum diberikan. Tidak ada commit, push, aktivasi Pages, atau perubahan visibility.
- **URL demo:** `WEB_DEMO_URL.txt` berisi `DEPLOY_BLOCKED`/`NOT VERIFIED`; tidak ada URL palsu.
- **Git:** seluruh file proyek masih untracked; tidak ada commit/push.

### Masalah/risiko terbuka (tahap 12)
1. URL GitHub Pages belum aktif; acceptance criteria publikasi belum terpenuhi sampai persetujuan eksplisit dan deployment terverifikasi tanpa login.
2. UI browser belum diuji; hanya mesin JavaScript dan struktur statis yang diuji. Perlu uji manual di browser setelah tersedia.
3. Rendering Mermaid belum dijalankan karena `mmdc` tidak tersedia.
4. Audit rahasia berbasis pola, bukan jaminan keamanan absolut.
5. Repo remote sudah publik, tetapi publikasi demo tetap diblokir karena persetujuan eksplisit belum diberikan.

