# Pemetaan Enam Materi RPS — K12

Dokumen ini memetakan enam materi wajib ke implementasi, bukti source, dan bukti uji. Semua fungsi inti berada di C++17; demo web hanya menyalin logika untuk presentasi.

## 1. Sorting manual

| Aspek | Keterangan |
|---|---|
| File | `src/algorithms.cpp`, `src/algorithms.h`, `src/ranking.cpp` |
| Fungsi | `selectionSort` (`src/algorithms.cpp:10`), `lebihDuluSkor` (`:37`), `lebihDuluPrioritas` (`:44`), `selectionSortByScore` (`:54`), `selectionSortByPriority` (`:58`) |
| Mekanisme | Perulangan bersarang memilih elemen terbaik lalu menukar posisi; tidak memakai `std::sort`. |
| Bukti uji | T10-170 sampai T10-174 di `evidence/stage10_test.log`; ranking final di `evidence/stage12_app_ranking.log` |
| Bukti desain | `docs/algorithm_notes.md`, `docs/design.md` bagian sorting/ranking |
| Demo web | `web/app.js` fungsi `selectionSort` dan `buildRanking` |

## 2. Searching manual

| Aspek | Keterangan |
|---|---|
| File | `src/algorithms.cpp`, `src/algorithms.h`, `src/app.cpp` |
| Fungsi | `linearSearchById` (`src/algorithms.cpp:62`), `linearSearchByLab` (`:73`); handler `cariData` di `src/app.cpp:403` |
| Mekanisme | Menelusuri node linked list dari `head` sampai `nullptr`; nama lab dibandingkan tanpa peka huruf besar/kecil; tidak memakai `std::find`. |
| Bukti uji | T10-180 sampai T10-184 di `evidence/stage10_test.log`; `LAB-001`, `lab robotika`, dan `LAB-999` di `evidence/stage10_reference.log` |
| Bukti desain | `docs/algorithm_notes.md`, menu 5 di `docs/menu_integration.md` |
| Demo web | `web/app.js` fungsi `cariById` dan `cariByLab` |

## 3. Pointer

| Aspek | Keterangan |
|---|---|
| File | `src/linked_list.h`, `src/linked_list.cpp` |
| Struktur/fungsi | `Node` dengan `Node* next`; `LinkedList::head_`; `insertBack` (`src/linked_list.cpp:24`), `insertFront` (`:47`), `insertAt` (`:63`), `findById` (`:95`), `removeById` (`:146`), `swap` (`:221`) |
| Mekanisme | Pointer `head` dan `next` membentuk rantai nyata; penyisipan/penghapusan mengubah tautan, bukan menyalin seluruh list. |
| Bukti uji | T10-190 sampai T10-199, termasuk T10-192 (rantai `head->next->next->nullptr`) dan T10-199 (swap kepemilikan) di `evidence/stage10_test.log` |
| Bukti desain | `docs/pointer_linked_list.md`, `docs/design.md` bagian `Node`/`LinkedList` |
| Catatan | Alamat absolut berubah tiap eksekusi; bukti memeriksa relasi pointer, bukan alamat tetap. |

## 4. Linked List manual

| Aspek | Keterangan |
|---|---|
| File | `src/linked_list.h`, `src/linked_list.cpp`, `src/app.cpp` |
| Fungsi | `insertBack`, `insertFront`, `insertAt`, `findById`, `indexOf`, `updateById`, `removeById`, `removeFront`, `removeBack`, `clear`, `display` |
| Mekanisme | Implementasi manual dengan `head_` dan `size_`; tidak memakai `std::list` atau include `<list>`. |
| Bukti uji | T10-190 sampai T10-199; CRUD menu T10-240 sampai T10-250 di `evidence/stage10_test.log` |
| Bukti desain | `docs/pointer_linked_list.md`, `docs/menu_integration.md` |
| Demo web | `web/app.js` memakai array untuk demo statis; ini bukan pengganti linked list C++17. |

## 5. Stack LIFO manual

| Aspek | Keterangan |
|---|---|
| File | `src/stack_history.h`, `src/stack_history.cpp`, `src/app.cpp` |
| Struktur/fungsi | `ActionStack` dengan `Aksi items_[100]` dan `top_`; `push` (`src/stack_history.cpp:15`), `pop` (`:24`), `peek` (`:33`), `dariAtas` (`:40`), `clear` (`:59`) |
| Mekanisme | Push menaikkan `top_`, pop menurunkan `top_`; undo memakai aksi teratas. Tidak memakai `std::stack`. |
| Bukti uji | T10-210 sampai T10-215, termasuk urutan pop C, B, A dan kapasitas 100, di `evidence/stage10_test.log` |
| Bukti desain | `docs/stack_file_handling.md`, `docs/design.md` bagian stack |
| Demo | Menu 8 menampilkan riwayat dan undo; Undo TAMBAH/UBAH/HAPUS diuji T10-249. |

## 6. Call Stack

| Aspek | Keterangan |
|---|---|
| Rantai menu/ranking | `jalankanAplikasi` (`src/app.cpp:774`) -> `tampilkanRanking` (`src/app.cpp:543`) -> `buildRankingByScore` (`src/ranking.cpp:155`) -> `bangunRanking` (`src/ranking.cpp:77`) -> `kumpulkanNodeRekursif` (`src/ranking.cpp:45`) |
| Rantai skor | `hitungSkorAkhir` (`src/scoring.cpp:25`) -> `hitungM1Semua` (`src/m1.cpp:111`) / `hitungM2Semua` (`src/m2.cpp:133`) -> `hitungM1` (`src/m1.cpp:92`) / `hitungM2` (`src/m2.cpp:112`) |
| Mekanisme | Setiap pemanggilan memiliki frame sendiri; fungsi rekursif `kumpulkanNodeRekursif` mengumpulkan node dan mencatat kedalaman. |
| Bukti uji | T10-200 (call stack rekursif seimbang hingga depth 3) di `evidence/stage10_test.log` |
| Bukti desain | `docs/algorithm_notes.md`, `docs/design.md` bagian `Call Stack` |
| Catatan | Bukti memeriksa relasi/kedalaman, bukan alamat absolut frame. |

## Ringkasan bukti

| Materi | Source | Uji utama | Log |
|---|---|---|---|
| Sorting manual | `src/algorithms.cpp` | T10-170..174 | `evidence/stage10_test.log`, `evidence/stage12_app_ranking.log` |
| Searching manual | `src/algorithms.cpp` | T10-180..184 | `evidence/stage10_test.log`, `evidence/stage10_reference.log` |
| Pointer | `src/linked_list.cpp` | T10-190..199 | `evidence/stage10_test.log` |
| Linked List manual | `src/linked_list.cpp` | T10-190..199, T10-240..250 | `evidence/stage10_test.log` |
| Stack LIFO manual | `src/stack_history.cpp` | T10-210..215, T10-249 | `evidence/stage10_test.log` |
| Call Stack | `src/ranking.cpp`, `src/m1.cpp`, `src/m2.cpp` | T10-200 | `evidence/stage10_test.log` |

Semua pengujian di atas dijalankan pada tahap 10 dan diulang sebagai bagian build/test final tahap 12 (`evidence/stage12_test.log`, 106 PASS). Audit fungsi terlarang memastikan tidak ada `std::sort`, `std::find`, `std::list`, atau `std::stack` di source C++.
