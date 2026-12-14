# docs/design.md — Desain Sistem K12 (Tahap 02)

> Dokumen desain untuk **K12 — Pengelolaan Penggunaan Laboratorium**.
> Acuan: `PROJECT_SPEC.md`, `AGENTS.md`, `01_analisis_spesifikasi.md`.
> **Tahap ini tidak menulis source code aplikasi.** Struktur data dan pseudocode di sini adalah desain, bukan file `src/`.

## 1. Tujuan dan ruang lingkup desain

Dokumen ini menetapkan:
1. IPO keseluruhan dan IPO per modul (M1-Jadwal, M2-Fasilitas).
2. Struktur data `Candidate`, `Node`, `LinkedList`, dan `ActionStack` beserta penggunaan pointer/linked list.
3. Pseudocode untuk validasi, normalisasi, agregasi, sorting/ranking, searching, stack undo, dan penyimpanan.
4. Menu aplikasi console, aturan validasi, error handling, dan aturan ranking.
5. Flowchart Mermaid untuk enam alur wajib.
6. Analisis kompleksitas waktu/ruang.

Formula dan bobot **tidak diubah**: `M1 = 0.50·s_slot + 0.30·s_waktu + 0.20·s_durasi`, `M2 = 0.45·s_fasilitas + 0.35·s_kapasitas + 0.20·s_prioritas`, `S = 0.50·M1 + 0.50·M2`.

## 2. IPO keseluruhan

| Komponen | Isi |
|---|---|
| **Input** | Dataset sintetis tepat 30 record (6 indikator + identitas), perintah menu, keyword pencarian, input CRUD, file CSV. |
| **Proses** | Klasifikasi status → filter `VALID` → min–maks per indikator → konversi skor (BENEFIT/COST/URGENCY) → agregasi M1/M2 → skor akhir S → Selection Sort/ranking → Linear Search → stack undo → simpan/muat CSV. |
| **Output** | Tabel data + status, skor indikator (2 desimal saat tampil), M1, M2, S, ranking, hasil pencarian, konfirmasi undo, file CSV, jejak call stack. |

## 3. IPO per modul

### 3.1 Modul M1 — Jadwal

| Aspek | Isi |
|---|---|
| Input | `slot_tersedia` (slot, BENEFIT), `kesesuaian_waktu` (skor 0–100, BENEFIT), `durasi_jam` (jam, COST). |
| Proses | Normalisasi min–maks hanya dari record `VALID`; `max == min` → skor 50. |
| Bobot | 50% / 30% / 20% (jumlah 100%). |
| Output | `M1 = 0.50·s_slot + 0.30·s_waktu + 0.20·s_durasi` (0–100, presisi penuh). |

### 3.2 Modul M2 — Fasilitas

| Aspek | Isi |
|---|---|
| Input | `kesesuaian_fasilitas` (skor 0–100, BENEFIT), `kapasitas_orang` (orang, BENEFIT), `prioritas_level` (level 0–4, URGENCY). |
| Proses | Normalisasi min–maks hanya dari record `VALID`; prioritas dipetakan ordinal 0→0, 1→25, 2→50, 3→75, 4→100 lalu diperlakukan BENEFIT; `max == min` → skor 50. |
| Bobot | 45% / 35% / 20% (jumlah 100%). |
| Output | `M2 = 0.45·s_fasilitas + 0.35·s_kapasitas + 0.20·s_prioritas` (0–100, presisi penuh). |

### 3.3 Skor akhir

`S = 0.50·M1 + 0.50·M2`. Skor internal disimpan presisi penuh; hanya **tampilan** yang dibulatkan 2 desimal. Pembulatan tidak dilakukan sebelum agregasi atau sorting.

> **Catatan interpretasi URGENCY (transparan).** `prioritas_level` adalah ordinal. Nilai level dipetakan ke nilai mentah 0/25/50/75/100, lalu dinormalisasi min–maks seperti BENEFIT di antara record `VALID`. Dengan seluruh level 0–4 hadir, hasil normalisasi tepat 0/25/50/75/100 sesuai tabel spesifikasi; bila level yang hadir tidak lengkap, normalisasi menyesuaikan dataset dan `max == min` menghasilkan 50. Interpretasi ini konsisten dengan aturan normalisasi dan aturan `max == min`; bila dosen menetapkan pemetaan langsung tanpa normalisasi, perubahan hanya pada fungsi skor prioritas.

## 4. Struktur data

### 4.1 `Candidate` (record)

```cpp
enum class DataStatus { VALID, DATA_INCOMPLETE, INVALID };

struct Candidate {
    // Identitas
    std::string id;                    // unik, mis. "LAB-001"
    std::string nama_lab;              // fiktif
    std::string pemohon;               // fiktif

    // Indikator M1
    int    slot_tersedia;              // slot, BENEFIT
    double kesesuaian_waktu;           // skor 0-100, BENEFIT
    double durasi_jam;                 // jam, COST

    // Indikator M2
    double kesesuaian_fasilitas;       // skor 0-100, BENEFIT
    int    kapasitas_orang;            // orang, BENEFIT
    int    prioritas_level;            // level 0-4, URGENCY

    // Metadata & status
    std::string data_origin;           // "SYNTHETIC"
    int         seed;                  // 42
    DataStatus  status;                // VALID / DATA_INCOMPLETE / INVALID
    std::string alasan_status;         // penjelasan bila tidak VALID

    // Hasil perhitungan (presisi penuh, diisi saat hitung skor)
    double s_slot, s_waktu, s_durasi;      // skor indikator M1
    double s_fasilitas, s_kapasitas, s_prioritas; // skor indikator M2
    double m1, m2, skor_akhir;             // agregat
};
```

**Aturan field kritis:** field kosong/tidak diketahui → `DATA_INCOMPLETE`; tipe salah atau di luar rentang → `INVALID`; hanya `VALID` yang dihitung. Rentang kerja: `slot_tersedia` 0–12; `kesesuaian_waktu`/`kesesuaian_fasilitas` 0–100; `durasi_jam` 0.1–8.0; `kapasitas_orang` 0–60; `prioritas_level` 0–4.

### 4.2 `Node` dan `LinkedList` (manual)

```cpp
struct Node {
    Candidate data;
    Node*     next;   // pointer ke node berikutnya, nullptr bila akhir
};

struct LinkedList {
    Node* head;       // pointer ke node pertama, nullptr bila kosong
    int   size;       // jumlah node
};
```

**Penggunaan pointer dan linked list (nyata, bukan komentar):**
- `head` menunjuk node pertama; traversal `p = p->next` sampai `p == nullptr`.
- Setiap node dialokasikan dinamis (`new`) dan dibebaskan (`delete`) pada penghapusan/cleanup (tanpa `std::list`).
- Tambah di akhir: traversal ke node terakhir lalu sambungkan `tail->next = newNode` (O(n)), atau simpan `tail` untuk O(1).
- Hapus berdasarkan ID: traversal sambil menyimpan `prev`, lalu `prev->next = cur->next` dan `delete cur`.
- Ubah data: temukan node, simpan snapshot lama ke stack, lalu ganti field.
- Pencarian: traversal pointer linear (tanpa `std::find`).
- Sorting/ranking: kumpulkan pointer node ke array dinamis `std::vector<Node*>` (bukan `std::list`), lalu Selection Sort manual menukar pointer; penyimpanan utama tetap linked list.

### 4.3 `ActionStack` (stack LIFO manual)

```cpp
enum class AksiType { TAMBAH, UBAH, HAPUS };

struct Action {
    AksiType  tipe;
    Candidate snapshot;    // data lama (UBAH/HAPUS) atau data baru (TAMBAH)
    std::string id_target; // ID yang terpengaruh
    int       posisi;      // posisi awal untuk memulihkan urutan (HAPUS)
};

struct ActionStack {
    static const int MAX = 100;
    Action items[MAX];
    int    top = -1;       // -1 = kosong
};
```

- `push`: `items[++top] = aksi` (O(1)).
- `pop`: ambil `items[top]`, lalu `--top` (O(1)).
- `peek`: lihat `items[top]` tanpa mengubah `top` (O(1)).
- `isEmpty`: `top == -1`.
- Tanpa `std::stack`. Undo membalik aksi terakhir: `TAMBAH`→hapus, `UBAH`→pulihkan snapshot, `HAPUS`→sisipkan kembali pada `posisi`.

## 5. Menu aplikasi console

| No | Menu | Aksi |
|---:|---|---|
| 1 | Tampilkan data | Traversal linked list + status + alasan status. |
| 2 | Tambah data | Input record, validasi, tambah node, `push` riwayat. |
| 3 | Ubah data | Cari ID, simpan snapshot, ubah field, `push` riwayat. |
| 4 | Hapus data | Cari ID, simpan snapshot + posisi, hapus node, `push` riwayat. |
| 5 | Cari data | Linear Search berdasarkan ID (pertama) atau nama lab (semua). |
| 6 | Hitung skor | Normalisasi, hitung M1/M2/S, tampilkan 2 desimal. |
| 7 | Ranking | Selection Sort menurun + tie-break, tampilkan peringkat. |
| 8 | Undo | `pop` stack dan pulihkan aksi terakhir. |
| 9 | Simpan CSV | Tulis dataset ke `data/dataset_synthetic.csv`. |
| 10 | Muat CSV | Baca dataset dari CSV, validasi 30 record. |
| 0 | Keluar | Bersihkan memori linked list, selesai. |

## 6. Validasi dan klasifikasi status

Urutan pemeriksaan per record:

1. **Kelengkapan:** semua field wajib ada. Kosong/`-`/`NA`/`null` → `DATA_INCOMPLETE` (bukan 0).
2. **Tipe:** field numerik harus dapat diparse. Gagal parse → `INVALID`.
3. **Rentang:** nilai di luar rentang → `INVALID` (mis. `slot_tersedia < 0`, `durasi_jam <= 0`, `prioritas_level > 4`, skor > 100).
4. **Keunikan:** `id` duplikat → `INVALID` untuk record duplikat.
5. **Nama:** `nama_lab`/`pemohon` kosong → `DATA_INCOMPLETE`.
6. Jika lolos semua → `VALID`.

| Kondisi | Status | Skor |
|---|---|---|
| Semua field lengkap, tipe benar, dalam rentang, ID unik | `VALID` | Dihitung & diranking |
| Ada field kosong/tidak diketahui | `DATA_INCOMPLETE` | Tidak dihitung, bukan 0 |
| Tipe salah / di luar rentang / ID duplikat | `INVALID` | Tidak dihitung |

Normalisasi min–maks **hanya** dari record `VALID` pada dataset & skenario yang sama. Dataset utama tetap tepat 30 record; fixture `DATA_INCOMPLETE`/`INVALID` disimpan terpisah atau ditandai eksplisit.

## 7. Error handling

| Kode | Kondisi | Penanganan |
|---|---|---|
| E001 | Jumlah record dataset ≠ 30 | Tolak muat, tampilkan pesan, kembali ke menu. |
| E002 | Tidak ada record `VALID` | Batalkan hitung/ranking, jelaskan. |
| E003 | Input angka tidak valid | Tampilkan pesan, minta ulang, tidak crash. |
| E004 | ID duplikat | Tolak simpan/tambah, jelaskan. |
| E005 | Data tidak ditemukan | Tampilkan "tidak ditemukan", kembali ke menu. |
| E006 | Undo saat stack kosong | Tampilkan "tidak ada riwayat", kembali ke menu. |
| E007 | File CSV gagal dibuka/ditulis | Tampilkan error I/O, kembali ke menu. |
| E008 | Alokasi memori `new` gagal | Tangkap `std::bad_alloc`, hentikan operasi dengan aman. |
| E009 | Pilihan menu tidak dikenal | Tampilkan pilihan valid, kembali ke menu. |
| E010 | `max == min` pada indikator | Set skor 50 untuk semua record indikator itu dan jelaskan. |

Prinsip: fungsi mengembalikan status/error (tidak `exit` mendadak); pesan jelas; program tetap di menu utama sampai pengguna memilih keluar.

## 8. Aturan ranking

1. Kandidat ranking **hanya** record `VALID` (yang sudah punya `skor_akhir`).
2. Urutkan **menurun** berdasarkan `skor_akhir`.
3. **Tie-break** bila `skor_akhir` sama: `id` menaik (leksikografis). ID unik sehingga tie-break deterministik.
4. Sorting memakai **Selection Sort manual**; dilarang `std::sort`.
5. Perbandingan memakai presisi penuh; hanya tampilan dibulatkan 2 desimal.
6. Ranking tidak lintas dataset/skenario: normalisasi dan ranking memakai himpunan `VALID` yang sama.
7. Bila tidak ada `VALID` → tidak ada ranking (E002).

## 9. Pseudocode

### 9.1 Loop utama

```text
ALGORITMA MainLoop
  dataset ← MuatDatasetSintetis(30), seed=42
  JIKA ukuran(dataset) ≠ 30 MAKA tampilkan E001; SELESAI
  KlasifikasiSemua(dataset)
  ULANG
    tampilkan Menu
    pilih ← BacaPilihan()
    KASUS pilih
      1: TampilkanData(dataset)
      2: TambahData(dataset)
      3: UbahData(dataset)
      4: HapusData(dataset)
      5: CariData(dataset)
      6: HitungSemuaSkor(dataset)
      7: Ranking(dataset)
      8: Undo(dataset)
      9: SimpanCSV(dataset)
      10: MuatCSV(dataset)
      0: SELESAI
      LAINNYA: tampilkan E009
  SAMPAI selesai
  BersihkanLinkedList(dataset)
```

### 9.2 Validasi/klasifikasi

```text
FUNGSI Klasifikasi(c) → DataStatus
  JIKA ada field wajib kosong/tidak diketahui MAKA
    c.alasan_status ← "field kosong"; KEMBALIKAN DATA_INCOMPLETE
  JIKA field numerik gagal diparse MAKA
    c.alasan_status ← "tipe salah"; KEMBALIKAN INVALID
  JIKA slot_tersedia < 0 ATAU slot_tersedia > 12 MAKA KEMBALIKAN INVALID
  JIKA kesesuaian_waktu < 0 ATAU > 100 MAKA KEMBALIKAN INVALID
  JIKA durasi_jam ≤ 0 ATAU > 8.0 MAKA KEMBALIKAN INVALID
  JIKA kesesuaian_fasilitas < 0 ATAU > 100 MAKA KEMBALIKAN INVALID
  JIKA kapasitas_orang < 0 ATAU > 60 MAKA KEMBALIKAN INVALID
  JIKA prioritas_level < 0 ATAU > 4 MAKA KEMBALIKAN INVALID
  JIKA id sudah dipakai MAKA KEMBALIKAN INVALID
  KEMBALIKAN VALID
```

### 9.3 Konversi skor dan agregasi

```text
FUNGSI Benefit(x, min, max) → double
  JIKA max == min MAKA KEMBALIKAN 50.0
  KEMBALIKAN 100.0 * (x - min) / (max - min)

FUNGSI Cost(x, min, max) → double
  JIKA max == min MAKA KEMBALIKAN 50.0
  KEMBALIKAN 100.0 * (max - x) / (max - min)

FUNGSI HitungSemuaSkor(list)
  valid ← semua node dengan data.status == VALID
  JIKA valid kosong MAKA tampilkan E002; KEMBALIKAN
  UNTUK setiap indikator i:
     min[i] ← minimum nilai mentah di valid
     max[i] ← maximum nilai mentah di valid
  UNTUK setiap c di valid:
     c.s_slot       ← Benefit(c.slot_tersedia, minSlot, maxSlot)
     c.s_waktu      ← Benefit(c.kesesuaian_waktu, minWaktu, maxWaktu)
     c.s_durasi     ← Cost(c.durasi_jam, minDurasi, maxDurasi)
     c.s_fasilitas  ← Benefit(c.kesesuaian_fasilitas, minFas, maxFas)
     c.s_kapasitas  ← Benefit(c.kapasitas_orang, minKap, maxKap)
     ord ← MapOrdinal(c.prioritas_level)   // 0,25,50,75,100
     c.s_prioritas  ← Benefit(ord, minOrd, maxOrd)
     c.m1 ← 0.50*c.s_slot + 0.30*c.s_waktu + 0.20*c.s_durasi
     c.m2 ← 0.45*c.s_fasilitas + 0.35*c.s_kapasitas + 0.20*c.s_prioritas
     c.skor_akhir ← 0.50*c.m1 + 0.50*c.m2
```

### 9.4 Selection Sort / ranking

```text
FUNGSI Ranking(list)
  arr ← kumpulkan pointer node VALID ke array (std::vector<Node*>)
  n ← ukuran(arr)
  UNTUK i ← 0 SAMPAI n-2:
     maxIdx ← i
     UNTUK j ← i+1 SAMPAI n-1:
        JIKA (arr[j].skor_akhir > arr[maxIdx].skor_akhir) ATAU
           (arr[j].skor_akhir == arr[maxIdx].skor_akhir DAN
            arr[j].id < arr[maxIdx].id) MAKA
           maxIdx ← j
     JIKA maxIdx ≠ i MAKA Tukar(arr[i], arr[maxIdx])
  Tampilkan arr dengan peringkat 1..n; skor 2 desimal
```

### 9.5 Linear Search

```text
FUNGSI CariById(list, kunci) → Node*
  p ← list.head
  SELAMA p ≠ null:
     JIKA p.data.id == kunci MAKA KEMBALIKAN p
     p ← p.next
  KEMBALIKAN null   // E005

FUNGSI CariByLab(list, kunci) → daftar hasil
  hasil ← kosong; p ← list.head
  SELAMA p ≠ null:
     JIKA p.data.nama_lab mengandung kunci MAKA tambahkan p
     p ← p.next
  JIKA hasil kosong MAKA tampilkan E005
```

### 9.6 Stack undo

```text
FUNGSI Push(stack, aksi)
  JIKA stack.top == MAX-1 MAKA tampilkan "riwayat penuh"; KEMBALIKAN
  stack.top ← stack.top + 1; stack.items[stack.top] ← aksi

FUNGSI Undo(list, stack)
  JIKA stack.top == -1 MAKA tampilkan E006; KEMBALIKAN
  a ← stack.items[stack.top]; stack.top ← stack.top - 1
  KASUS a.tipe
    TAMBAH: HapusNode(list, a.id_target)
    UBAH:   GantiData(list, a.id_target, a.snapshot)
    HAPUS:  SisipkanPadaPosisi(list, a.posisi, a.snapshot)
```

### 9.7 Simpan/muat CSV

```text
FUNGSI SimpanCSV(list, path)
  buka file tulis; JIKA gagal MAKA tampilkan E007; KEMBALIKAN
  tulis header: id,nama_lab,pemohon,slot_tersedia,kesesuaian_waktu,
                durasi_jam,kesesuaian_fasilitas,kapasitas_orang,
                prioritas_level,data_origin,seed,status
  p ← list.head
  SELAMA p ≠ null:
     tulis baris p.data (data_origin=SYNTHETIC, seed=42)
     p ← p.next
  tutup file; laporkan jumlah baris

FUNGSI MuatCSV(path, list)
  buka file; JIKA gagal ATAU jumlah data ≠ 30 MAKA tampilkan E001/E007
  baca header; untuk setiap baris bangun Candidate
  KlasifikasiSemua(list)
```

## 10. Flowchart Mermaid

### 10.1 Alur utama

```mermaid
flowchart TD
    A["Mulai aplikasi"] --> B["Muat dataset sintetis 30 record atau CSV"]
    B --> C{"Jumlah record tepat 30?"}
    C -- "Tidak" --> C1["Tampilkan error E001"]
    C1 --> Z["Selesai"]
    C -- "Ya" --> D["Klasifikasi status setiap record"]
    D --> E["Tampilkan menu utama"]
    E --> F{"Pilih menu"}
    F -- "1" --> G["Tampilkan linked list dan status"]
    G --> E
    F -- "2" --> H["Tambah data dan push riwayat"]
    H --> E
    F -- "3" --> I["Ubah data dan push riwayat"]
    I --> E
    F -- "4" --> J["Hapus data dan push riwayat"]
    J --> E
    F -- "5" --> K["Cari data dengan Linear Search"]
    K --> E
    F -- "6" --> L["Hitung skor M1, M2, dan S"]
    L --> E
    F -- "7" --> M["Ranking dengan Selection Sort"]
    M --> E
    F -- "8" --> N["Undo aksi terakhir dengan Stack"]
    N --> E
    F -- "9" --> O["Simpan dataset ke CSV"]
    O --> E
    F -- "0" --> Z
```

### 10.2 Input dan validasi

```mermaid
flowchart TD
    A["Terima record atau input field"] --> B{"Ada field kosong atau tidak diketahui?"}
    B -- "Ya" --> C["Status DATA_INCOMPLETE"]
    B -- "Tidak" --> D{"Tipe data benar?"}
    D -- "Tidak" --> E["Status INVALID"]
    D -- "Ya" --> F{"Dalam rentang?"}
    F -- "Tidak" --> E
    F -- "Ya" --> G{"ID unik?"}
    G -- "Tidak" --> E
    G -- "Ya" --> H["Status VALID"]
    C --> I["Catat alasan, jangan beri skor 0"]
    E --> I
    H --> J["Ikut normalisasi dan ranking"]
    I --> Z["Selesai validasi"]
    J --> Z
```

### 10.3 Hitung skor

```mermaid
flowchart TD
    A["Mulai hitung skor"] --> B["Filter record VALID"]
    B --> C{"Ada record VALID?"}
    C -- "Tidak" --> C1["Tampilkan error E002"] --> Z["Selesai"]
    C -- "Ya" --> D["Hitung min dan max tiap indikator dari VALID"]
    D --> E{"max sama dengan min?"}
    E -- "Ya" --> E1["Skor indikator = 50 untuk semua record"]
    E -- "Tidak" --> E2["BENEFIT/URGENCY: 100*(x-min)/(max-min), COST: 100*(max-x)/(max-min)"]
    E1 --> F["M1 = 0.50*s_slot + 0.30*s_waktu + 0.20*s_durasi"]
    E2 --> F
    F --> G["M2 = 0.45*s_fasilitas + 0.35*s_kapasitas + 0.20*s_prioritas"]
    G --> H["S = 0.50*M1 + 0.50*M2"]
    H --> I["Simpan presisi penuh, tampilkan 2 desimal"] --> Z
```

### 10.4 Sorting/ranking

```mermaid
flowchart TD
    A["Mulai ranking"] --> B["Kumpulkan pointer record VALID ke array"]
    B --> C["i = 0"]
    C --> D{"i kurang dari n-1?"}
    D -- "Tidak" --> R["Urutan ranking final"]
    R --> Z["Selesai"]
    D -- "Ya" --> E["maxIdx = i dan j = i+1"]
    E --> F{"j kurang dari n?"}
    F -- "Ya" --> G{"skor j lebih besar, atau seri dan id j lebih kecil?"}
    G -- "Ya" --> H["maxIdx = j"]
    H --> I["j = j + 1"]
    G -- "Tidak" --> I
    I --> F
    F -- "Tidak" --> J{"maxIdx tidak sama dengan i?"}
    J -- "Ya" --> K["Tukar data posisi i dan maxIdx"]
    K --> L["i = i + 1"]
    J -- "Tidak" --> L
    L --> D
```

### 10.5 Searching

```mermaid
flowchart TD
    A["Mulai pencarian"] --> B["p = head, hasil kosong"]
    B --> C{"p tidak null?"}
    C -- "Ya" --> D{"Kunci cocok dengan id atau nama lab?"}
    D -- "Ya" --> E["Tambahkan p ke hasil"]
    E --> F["p = p.next"]
    D -- "Tidak" --> F
    F --> C
    C -- "Tidak" --> G{"Hasil kosong?"}
    G -- "Ya" --> H["Tampilkan error E005 data tidak ditemukan"]
    G -- "Tidak" --> I["Tampilkan hasil pencarian"]
    H --> Z["Selesai"]
    I --> Z
```

### 10.6 Penyimpanan

```mermaid
flowchart TD
    A["Mulai simpan"] --> B["Buka file CSV"]
    B --> C{"Berhasil dibuka?"}
    C -- "Tidak" --> D["Tampilkan error E007"] --> Z["Selesai"]
    C -- "Ya" --> E["Tulis header dan metadata seed=42"]
    E --> F["p = head"]
    F --> G{"p tidak null?"}
    G -- "Ya" --> H["Tulis satu baris record"]
    H --> I["p = p.next"]
    I --> G
    G -- "Tidak" --> J["Tutup file dan laporkan jumlah baris"]
    J --> Z
```

## 11. Analisis kompleksitas

| Operasi | Kompleksitas waktu | Ruang | Catatan |
|---|---|---|---|
| Selection Sort (ranking) | O(n²) worst/average/best | O(1) tambahan + O(n) array pointer | Perbandingan ≈ n(n−1)/2, pertukaran ≤ n−1. |
| Linear Search | O(n) worst, O(1) best | O(1) | Tanpa `std::find`. |
| Traversal linked list | O(n) | O(1) | `p = p->next` sampai null. |
| Tambah di akhir | O(n), O(1) bila `tail` disimpan | O(1) per node | Alokasi `new`. |
| Hapus/ubah by ID | O(n) | O(1) | Cari node + sambung ulang pointer. |
| Stack push/pop/peek | O(1) | O(MAX) statis | Implementasi array dengan indeks `top`. |
| Normalisasi 6 indikator | O(n) | O(1) per indikator | Enam lintasan atas record `VALID`. |
| Hitung skor + agregasi | O(n) | O(1) per record | Setelah min/max diketahui. |
| Ranking keseluruhan | **O(n²)** | O(n) | Didominasi Selection Sort. |
| Simpan/muat CSV | O(n) | O(1) tambahan | I/O terikat disk. |

Untuk n = 30, O(n²) = 900 operasi perbandingan—kecil dan sesuai batas demonstrasi manual.

## 12. Pemetaan enam materi RPS (ringkas)

| Materi | Implementasi desain |
|---|---|
| Sorting manual | `Ranking()` Selection Sort pada array pointer `Node*`; tanpa `std::sort`. |
| Searching manual | `CariById()`/`CariByLab()` traversal linear; tanpa `std::find`. |
| Pointer | `head`, `next`, traversal, alokasi `new`/`delete`, tukar pointer pada sort. |
| Linked List manual | `LinkedList` + `Node`; tambah/ubah/hapus/traversal; tanpa `std::list`. |
| Stack LIFO manual | `ActionStack` array + `top`; push/pop/peek O(1); tanpa `std::stack`. |
| Call Stack | Fungsi bertingkat `HitungSemuaSkor → HitungModulM1/M2 → Benefit/Cost → MapOrdinal`; kedalaman call stack dicetak saat demonstrasi. |

## 13. Call Stack (desain demonstrasi)

Rantai pemanggilan nyata yang akan diimplementasikan pada tahap 06–08:

```text
main()
└─ HitungSemuaSkor(list)
   ├─ HitungModulM1(c)          // memanggil Benefit x2 dan Cost x1
   │  ├─ Benefit(slot)
   │  ├─ Benefit(waktu)
   │  └─ Cost(durasi)
   └─ HitungModulM2(c)          // memanggil Benefit x2 dan MapOrdinal x1
      ├─ Benefit(fasilitas)
      ├─ Benefit(kapasitas)
      └─ MapOrdinal(prioritas) → Benefit(ordinal)
```

Output demonstrasi akan mencetak `[call-stack depth=N] fungsi(...)` sehingga pemanggilan bertingkat terlihat, bukan sekadar komentar. (Implementasi menyusul pada tahap terkait; tahap 02 belum menulis source.)

## 14. Batasan dan asumsi

1. Rentang field pada §4.1 adalah asumsi kerja; finalisasi di `docs/data_dictionary.md` (tahap 03).
2. Interpretasi URGENCY dijelaskan di §3.3; dapat disesuaikan bila dosen menetapkan lain tanpa mengubah bobot.
3. Kategori/label akhir belum ditetapkan; bila dipakai, ambang wajib dilaporkan sebagai asumsi yang disetujui.
4. Formula/bobot adalah simulasi UAS, bukan standar resmi/keselamatan.
5. Tidak memakai `std::sort`, `std::find`, `std::list`, atau `std::stack`.
6. Tahap 02 tidak membuat file `src/` atau kode aplikasi.

## 15. Keterlacakan acceptance criteria tahap 02

- [x] `docs/design.md` memuat IPO keseluruhan dan IPO per modul M1/M2.
- [x] Pseudocode validasi, konversi skor, agregasi, sorting/ranking, searching, stack, simpan/muat.
- [x] Struktur `Candidate` dan `Node` ditetapkan; pointer & linked list dijelaskan.
- [x] Menu aplikasi, validasi, error handling, dan aturan ranking.
- [x] Enam flowchart Mermaid (alur utama, validasi, skor, ranking, searching, penyimpanan).
- [x] Kompleksitas: Selection Sort O(n²), Linear Search O(n), traversal O(n), stack O(1).
- [x] Tidak menulis source code aplikasi.
