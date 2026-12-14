# PROJECT_SPEC — K12 Pengelolaan Penggunaan Laboratorium

> Tahap: **01 — Analisis kebutuhan dan spesifikasi**. Dokumen ini menjadi acuan tahap 02–12.
> **Belum ada kode fitur yang ditulis pada tahap ini.**

## 0. Identitas dan sumber

| Item | Nilai |
|---|---|
| Kelompok | K12 |
| Tema | Pengelolaan penggunaan laboratorium |
| Modul | M1-Ketersediaan slot; M2-Kapasitas dan fasilitas |
| Formula skor akhir | `S = 0.50·M1 + 0.50·M2` |
| Bahasa implementasi utama | C++17 (`g++`, standard library) |
| Seed data sintetis | `42` |
| Jumlah record | tepat 30 record sintetis (fiktif) |
| Sumber utama | `01_analisis_spesifikasi.md` (spesifikasi K12) |

**Catatan keterlacakan sumber.** Sesuai tugas tahap 01, seharusnya dibaca juga dokumen sumber pembagian kelompok dan workbook data dictionary. Pada workspace/repository yang tersedia **tidak ditemukan** file workbook (`.xlsx`/`.xls`/`.csv`) maupun dokumen pembagian kelompok; repo hanya berisi `00_README.md` dan `01_...` s.d. `12_...`. Karena itu kode/tema **K12** dan seluruh indikator diambil dari `01_analisis_spesifikasi.md`. Bila dosen menyediakan workbook asli, nilai indikator, satuan, rentang, dan bobot wajib dicek ulang; **bobot tidak boleh diubah** dari spesifikasi di bawah.

## 1. Masalah

Pengelolaan penggunaan laboratorium (jadwal slot, kecocokan waktu, durasi, kesesuaian fasilitas, kapasitas, dan prioritas) perlu dinilai secara konsisten dan dapat diaudit. Tanpa aturan baku, penilaian usulan penggunaan laboratorium menjadi subjektif, sulit dibandingkan, dan rawan memakai data tidak lengkap/invalid seolah-olah bernilai nol.

## 2. Tujuan

1. Menyediakan aplikasi console C++17 yang menilai dan meranking usulan penggunaan laboratorium berdasarkan modul M1 dan M2.
2. Menerapkan normalisasi min–maks, pembobotan modul, dan formula akhir `S = 0.50·M1 + 0.50·M2` secara eksplisit dan reproducible.
3. Memisahkan status data `VALID`, `DATA_INCOMPLETE`, dan `INVALID`; hanya `VALID` yang dihitung dan diranking.
4. Mengintegrasikan enam materi RPS (Sorting manual, Searching manual, Pointer, Linked List manual, Stack LIFO manual, Call Stack) secara bermakna.
5. Menyediakan data sintetis tepat 30 record (seed `42`) dan bukti pengujian yang jujur (`PASS`/`FAIL`/`NOT RUN`).

## 3. Aktor

| Aktor | Peran |
|---|---|
| Petugas laboratorium (pengguna aplikasi) | Menjalankan menu, melihat data, menghitung skor, mencari, meranking, dan mengelola riwayat aksi. |
| Dosen/Asisten (penguji) | Memverifikasi formula, status data, ranking, dan bukti pengujian. |
| Sistem (program C++17) | Validasi input, penyimpanan linked list, perhitungan skor, sorting/ranking, searching, stack undo, dan logging call stack. |

## 4. Ruang lingkup

**Termasuk:**
- Dataset sintetis tepat 30 record dengan ID unik dan status data.
- Menu console: tampil data, tambah/ubah/hapus (CRUD), cari, hitung skor, ranking, riwayat/undo, simpan/muat.
- Perhitungan skor indikator, modul M1/M2, dan skor akhir S.
- Sorting manual (Selection Sort) + tie-break, Searching manual (Linear Search).
- Struktur linked list manual + pointer, stack LIFO manual, dan demonstrasi call stack.

**Tidak termasuk (non-fitur, lihat §7):** antarmuka GUI desktop, database server, autentikasi pengguna nyata, integrasi API eksternal, dan klaim standar keselamatan/sertifikasi.

## 5. Fitur inti

1. **F01 — Dataset & status data**: memuat/menghasilkan 30 record sintetis, menandai status `VALID`/`DATA_INCOMPLETE`/`INVALID`.
2. **F02 — CRUD linked list**: tambah, tampil, ubah, hapus record pada singly linked list manual.
3. **F03 — Searching manual**: cari record berdasarkan ID dan/atau nama lab dengan Linear Search.
4. **F04 — Hitung skor M1/M2**: normalisasi min–maks per indikator di antara record `VALID`, lalu agregasi modul.
5. **F05 — Ranking**: urutkan skor akhir S menurun (Selection Sort manual) dengan tie-break deterministik.
6. **F06 — Stack riwayat/undo**: catat aksi CRUD ke stack LIFO manual; `undo` mengembalikan aksi terakhir.
7. **F07 — Call stack**: agregasi skor modul/final melalui fungsi bertingkat/rekursif dengan jejak kedalaman call stack.
8. **F08 — Simpan/muat**: baca/tulis CSV (`data/dataset_synthetic.csv`) dengan header dan metadata (`data_origin=SYNTHETIC`, `seed=42`).

## 6. Kebutuhan fungsional (FR)

| ID | Kebutuhan |
|---|---|
| FR-01 | Program memuat tepat 30 record sintetis; menolak dataset yang jumlahnya bukan 30 untuk mode utama. |
| FR-02 | Setiap record memiliki ID unik; duplikasi ID ditolak. |
| FR-03 | Program menetapkan status `VALID` / `DATA_INCOMPLETE` / `INVALID` sesuai §11. |
| FR-04 | Hanya record `VALID` yang masuk normalisasi, perhitungan, dan ranking. |
| FR-05 | Normalisasi BENEFIT/COST/URGENCY mengikuti §13. |
| FR-06 | Jika `max == min` pada suatu indikator, seluruh record indikator itu diberi skor 50 dan dijelaskan. |
| FR-07 | Agregasi modul `M = Σ((bobot/100) × skor_indikator)`; jumlah bobot tiap modul tepat 100%. |
| FR-08 | Skor akhir `S = 0.50·M1 + 0.50·M2` dihitung setelah kedua modul valid. |
| FR-09 | Skor internal disimpan berpresisi penuh; tampilan skor 2 desimal; pembulatan tidak dilakukan sebelum agregasi. |
| FR-10 | Ranking memakai Selection Sort manual; dilarang `std::sort`. |
| FR-11 | Searching memakai Linear Search manual; dilarang `std::find`. |
| FR-12 | Penyimpanan memakai linked list manual; dilarang `std::list`. |
| FR-13 | Riwayat aksi memakai stack LIFO manual; dilarang `std::stack`. |
| FR-14 | Call stack didemonstrasikan lewat pemanggilan fungsi bertingkat/rekursif yang terlihat pada source dan output. |
| FR-15 | Program menyediakan simpan/muat CSV dan mempertahankan metadata seed/origin. |

## 7. Kebutuhan nonfungsional (NFR)

| ID | Kebutuhan |
|---|---|
| NFR-01 | C++17, dikompilasi `g++` dengan `-Wall -Wextra -pedantic` tanpa warning yang tidak dijelaskan. |
| NFR-02 | Modular, mudah dibaca, dan dapat dijalankan di GitHub Codespaces (console). |
| NFR-03 | Reproducible: seed `42` + algoritma sama → dataset sama. |
| NFR-04 | Full gratis: hanya GitHub + Codespaces + OpenCode/Big Pickle dalam kuota gratis; tanpa billing. |
| NFR-05 | Tidak menyimpan token/password/API key/secret di repo. |
| NFR-06 | Semua data fiktif; tidak memuat identitas nyata. |
| NFR-07 | Bukti uji dicatat jujur (`PASS`/`FAIL`/`NOT RUN`), tidak mengarang hasil. |
| NFR-08 | Output console ringkas dan tidak mencetak seluruh dataset/source secara berlebihan. |

## 8. Input–Proses–Output

| Tahap | Isi |
|---|---|
| **Input** | 30 record sintetis (6 indikator + identitas), perintah menu, keyword pencarian, aksi CRUD. |
| **Proses** | Validasi status → filter `VALID` → min–maks per indikator → konversi skor → agregasi M1/M2 → skor akhir S → Selection Sort/ranking → Linear Search → stack undo → simpan/muat. |
| **Output** | Tabel data + status, skor indikator (2 desimal), M1, M2, S, ranking, hasil pencarian, konfirmasi undo, file CSV, dan jejak call stack. |

## 9. Definisi data (record)

Struktur konseptual `Candidate` (finalisasi pada tahap 02–03):

| Field | Tipe | Satuan | Rentang/aturan | Modul |
|---|---|---|---|---|
| `id` | string | — | unik, tidak kosong (mis. `LAB-001`) | — |
| `nama_lab` | string | — | tidak kosong, fiktif | — |
| `pemohon` | string | — | tidak kosong, fiktif | — |
| `slot_tersedia` | int | slot | 0–12 | M1 |
| `kesesuaian_waktu` | double | skor 0–100 | 0–100 | M1 |
| `durasi_jam` | double | jam | > 0 dan ≤ 8.0 | M1 |
| `kesesuaian_fasilitas` | double | skor 0–100 | 0–100 | M2 |
| `kapasitas_orang` | int | orang | 0–60 | M2 |
| `prioritas_level` | int | level 0–4 | 0–4 | M2 |

> Rentang numerik di atas adalah **asumsi kerja** karena workbook data dictionary tidak tersedia di repo; akan dicatat ulang di `docs/data_dictionary.md` (tahap 03). Yang **tidak boleh berubah** adalah enam indikator, satuan konsep, arah, dan bobot pada §12.

## 10. Indikator, satuan, bobot, dan arah (disalin dari spesifikasi K12 — bobot TIDAK diubah)

| Modul | Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---|---:|---|---|---|
| M1 | Ketersediaan slot | 50% | slot | BENEFIT | Slot lebih banyak mendapat skor lebih tinggi |
| M1 | Kesesuaian waktu | 30% | skor 0–100 | BENEFIT | Nilai kecocokan 0–100 digunakan langsung |
| M1 | Durasi penggunaan | 20% | jam | COST | Durasi lebih singkat mendapat skor efisiensi slot lebih tinggi |
| M2 | Kesesuaian fasilitas | 45% | skor 0–100 | BENEFIT | Persentase kecocokan fasilitas dengan kebutuhan praktikum |
| M2 | Kapasitas tersedia | 35% | orang | BENEFIT | Kapasitas lebih besar dalam skenario |
| M2 | Prioritas penggunaan | 20% | level 0–4 | URGENCY | Level 0–4 = 0,25,50,75,100 |

**Verifikasi jumlah bobot:** M1 = 50 + 30 + 20 = **100%**; M2 = 45 + 35 + 20 = **100%**. Formula akhir: `S = 0.50·M1 + 0.50·M2` (50% + 50% = 100%).

**Catatan domain khusus (disalin):** Skenario penggunaan laboratorium fiktif. Jangan mengklaim pemenuhan standar keselamatan atau sertifikasi fasilitas.

**Agregasi (disalin):** untuk setiap modul, `M = Σ((bobot indikator/100) × skor indikator 0–100)`. Jumlah bobot indikator per modul harus tepat 100%. Formula akhir kelompok diterapkan setelah modul valid.

## 11. Status record

| Status | Definisi | Perlakuan |
|---|---|---|
| `VALID` | Semua field wajib terisi, bertipe benar, ID unik, dan setiap nilai berada dalam rentang §9. | Dihitung, dinormalisasi, dan diranking. |
| `DATA_INCOMPLETE` | Satu atau lebih field wajib kosong/tidak diketahui (mis. `""`, `-`, `null`, `NA`). | **Bukan skor 0.** Dikecualikan dari normalisasi, perhitungan, dan ranking; ditampilkan beralasan. |
| `INVALID` | Field terisi tetapi di luar rentang/aturan (mis. `slot_tersedia = -1`, `durasi_jam = 0`, `prioritas_level = 5`, `kesesuaian_waktu = 120`, nilai non-numerik). | Dikecualikan dari perhitungan dan ranking; ditampilkan beralasan. |

Aturan tambahan:
- Record `DATA_INCOMPLETE`/`INVALID` **tidak** boleh diperlakukan sebagai nol.
- Min–maks normalisasi dihitung **hanya** dari record `VALID` dalam satu dataset & satu skenario.
- Dataset utama tetap tepat 30 record; record uji `INCOMPLETE`/`INVALID` diletakkan sebagai *test fixture* terpisah atau ditandai eksplisit, bukan menyamarkan data kosong sebagai nol.
- Kategori akhir (mis. label kelayakan) belum ditetapkan spesifikasi. Bila nanti dipakai, ambang kategori wajib dilaporkan sebagai **asumsi yang disetujui** sebelum simulasi, bukan angka diam-diam.

## 12. Aturan konversi skor numerik (disalin)

- BENEFIT: `score = 100 * (x - min) / (max - min)`.
- COST: `score = 100 * (max - x) / (max - min)`.
- URGENCY: perlakukan seperti BENEFIT untuk tingkat urgensi (nilai lebih besar = prioritas lebih tinggi).
- Jika `max == min`, tetapkan skor 50 untuk seluruh record indikator tersebut dan jelaskan.
- Ordinal urgency level 0–4: 0, 25, 50, 75, 100. Ordinal cost level 0–4: 100, 75, 50, 25, 0.
- Normalisasi min–maks dilakukan di antara 30 record dalam satu dataset dan satu skenario yang sama. Jangan bandingkan skor lintas kelompok seolah-olah skala mentahnya identik.
- Kategori gunakan rubrik eksplisit per kelompok. Kategori yang belum didefinisikan harus dilaporkan sebagai asumsi yang disetujui sebelum simulasi, bukan diberi angka diam-diam.

## 13. Pemetaan enam materi RPS ke fungsi aplikasi

| Materi RPS | Fungsi/contoh nama fungsi | Integrasi nyata |
|---|---|---|
| Sorting manual (Selection Sort) | `selectionSortByScore()` | Mengurutkan record `VALID` menurun berdasarkan S; tie-break `id` menaik; tanpa `std::sort`. |
| Searching manual (Linear Search) | `linearSearchById()`, `linearSearchByLab()` | Mencari record berdasarkan ID/nama lab dengan pemindaian linear pada linked list; tanpa `std::find`. |
| Pointer | `Node* next`, `Node* best`, `swapNodeData(Node*, Node*)` | Node linked list, traversal via pointer, tukar data saat sorting, dan pointer ke kandidat terbaik. |
| Linked List manual | `insertNode()`, `deleteNode()`, `traverseList()` | Penyimpanan utama 30 record sebagai singly linked list manual; tanpa `std::list`. |
| Stack LIFO manual | `pushHistory()`, `popHistory()`, `peekHistory()` | Riwayat aksi CRUD/undo; implementasi array/linked stack manual; tanpa `std::stack`. |
| Call Stack | `hitungModulRekursif()`, `hitungSkorAkhirRekursif()`, `jejakKedalaman` | Agregasi skor indikator→modul→final lewat pemanggilan fungsi bertingkat/rekursif; kedalaman call stack dicetak sebagai bukti. |

## 14. Risiko

| ID | Risiko | Mitigasi |
|---|---|---|
| R-01 | Workbook/data dictionary asli tidak tersedia | Pakai spesifikasi K12; dokumentasikan asumsi; cek ulang bila workbook diberikan. |
| R-02 | Data tidak lengkap dianggap nol | Terapkan status §11 dan uji fixture `DATA_INCOMPLETE`/`INVALID`. |
| R-03 | Pembulatan dini merusak agregasi | Simpan presisi penuh; bulatkan hanya saat menampilkan. |
| R-04 | Memakai fungsi terlarang (`std::sort/find/list/stack`) | Audit source; sediakan uji/inspeksi. |
| R-05 | Ranking tidak deterministik saat seri | Tie-break eksplisit (`id` menaik). |
| R-06 | Kuota gratis Big Pickle/Codespaces habis | FULL STOP, simpan progres, laporkan; tanpa pembayaran/pindah model. |
| R-07 | Publikasi tanpa izin | Jangan push/aktifkan Pages sebelum persetujuan eksplisit; catat `PUBLISH_BLOCKED`. |
| R-08 | Klaim hasil uji palsu | Catat `PASS`/`FAIL`/`NOT RUN` berdasarkan bukti nyata. |

## 15. Batasan dan asumsi

1. Formula/bobot/rubrik adalah **rancangan simulasi UAS** dari data dictionary; bukan kebijakan resmi, standar keselamatan, atau bukti empiris.
2. Seluruh data fiktif; tidak memakai identitas nyata.
3. Hanya Big Pickle via OpenCode; tidak ada provider/model lain/fallback.
4. Hanya layanan gratis; tanpa billing/kartu kredit/upgrade.
5. Demo web (tahap 12) adalah antarmuka uji HTML/CSS/JS; C++17 tetap implementasi utama penilaian algoritma.
6. Rentang numerik §9 adalah asumsi kerja sampai data dictionary final (tahap 03).

## 16. Acceptance criteria

**Tahap 01 (dokumen ini):**
- [x] `PROJECT_SPEC.md` memuat masalah, tujuan, aktor, ruang lingkup, fitur, non-fitur, FR/NFR, IPO, status data, risiko, batasan, acceptance criteria.
- [x] Indikator, satuan, bobot, arah, formula, catatan khusus disalin; bobot tidak diubah (M1=100%, M2=100%).
- [x] Tabel pemetaan enam materi RPS ke fungsi nyata.
- [x] Definisi `VALID`/`DATA_INCOMPLETE`/`INVALID`; hanya `VALID` dihitung/ranking.
- [x] `AGENTS.md` dan `PROGRESS.md` (12 tahap) dibuat.
- [x] Tidak ada kode fitur aplikasi pada tahap ini.

**Proyek keseluruhan (ringkas, mengacu `00_README.md`):**
- [ ] C++17 berhasil dikompilasi & dijalankan (dibuktikan nanti).
- [ ] Tepat 30 data sintetis, fiktif.
- [ ] Enam materi algoritma tampak pada source dan bukti demo.
- [ ] `TEST_PARITY.md` minimal 5 test vector dengan hasil aktual.
- [ ] Dokumentasi, laporan, `PROGRESS.md` lengkap.
- [ ] Tidak ada secret di repo.
- [ ] Persetujuan publikasi diperoleh sebelum push/Pages.
- [ ] `WEB_DEMO_URL.txt` hanya URL aktif yang sudah diuji tanpa login.
- [ ] Dua tautan penyerahan (repo + demo) tersedia.
