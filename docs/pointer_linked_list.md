# Pointer dan Linked List Manual — Tahap 04

Dokumen ini menjelaskan implementasi pointer/singly linked list manual pada
`src/linked_list.h` dan `src/linked_list.cpp`, termasuk bukti alamat pointer dari
pengujian, operasi CRUD, kepemilikan memori, dan kompleksitas aktual.

## 1. Tujuan

- Memenuhi materi **Pointer** dan **Linked List manual** tanpa `std::list`.
- Menyimpan maksimal 30 record `Candidate` sebagai node yang saling tersambung.
- Menunjukkan bahwa `head`, `next`, `nullptr`, `new`, dan `delete` benar-benar
  dipakai di source dan terlihat pada output.

## 2. Struktur Node

```cpp
struct Node {
    Candidate data;
    Node* next = nullptr;
};

class LinkedList {
private:
    Node* head_ = nullptr;
    int size_ = 0;
};
```

- `head_` adalah pointer ke node pertama; `nullptr` berarti list kosong.
- `Node::next` adalah pointer ke node berikutnya; node terakhir memakai `nullptr`.
- Setiap node dialokasikan dinamis dengan `new` dan dibebaskan dengan `delete`.
- `size_` disimpan agar `count()` berjalan `O(1)` tanpa traversal.
- Copy constructor, copy assignment, move constructor, dan move assignment
  dihapus (`= delete`) untuk mencegah dua objek `LinkedList` memiliki node yang
  sama (risiko double free).

## 3. Pointer dan alamat nyata

Contoh keluaran dari `evidence/stage04_test.log` saat pengujian dengan
AddressSanitizer/UBSan:

```text
Rantai alamat node (head menuju nullptr):
  node[0] ptr=0x5120000016c0 id=LAB-A next=0x512000001840
  node[1] ptr=0x512000001840 id=LAB-B next=0x5120000019c0
  node[2] ptr=0x5120000019c0 id=LAB-C next=0
```

- `head` menunjuk alamat node[0] (`LAB-A`).
- `node[0].next` menunjuk alamat node[1] (`LAB-B`).
- `node[1].next` menunjuk alamat node[2] (`LAB-C`).
- `node[2].next` adalah `nullptr` (tercetak `0`), menandai akhir list.

Alamat aktual berubah setiap proses dijalankan, terutama karena ASan memakai
memori virtual sendiri. Yang penting adalah **relasi** antarpointer, bukan nilai
alamat absolutnya. Demonstrasi ini dihasilkan oleh `tests/test_stage04.cpp`
(bagian "Demonstrasi pointer/alamat").

## 4. Operasi CRUD dan perubahan pointer

### 4.1 `insertBack`

1. Tolak `id` kosong atau duplikat (cek lewat `containsId`, traversal manual).
2. Alokasikan node baru dengan `new (std::nothrow) Node(candidate)`.
3. Jika `head_ == nullptr`, jadikan node baru sebagai `head_`.
4. Jika tidak, traversal `p = p->next` sampai `p->next == nullptr`, lalu
   `p->next = node`.
5. `size_` ditambah satu.

Kompleksitas `O(n)` karena pengecekan duplikat dan pencarian ujung list.

### 4.2 `insertFront`

1. Tolak `id` kosong atau duplikat.
2. Alokasikan node baru.
3. `node->next = head_`, lalu `head_ = node`.
4. `size_` ditambah satu.

Kompleksitas `O(n)` karena pengecekan duplikat; penyambungannya sendiri `O(1)`.

### 4.3 `findById` / `containsId`

Traversal manual dari `head_` mengikuti `next` sampai node ditemukan atau
`nullptr`. Tidak memakai `std::find`. Kompleksitas `O(n)`.

### 4.4 `updateById`

- `id` pada data tidak boleh diubah; jika `updated.id != id`, operasi ditolak.
- Node dicari dengan `findById`, lalu `p->data = updated`, kemudian `id` asli
  dipulihkan agar identitas node tetap.
- Kompleksitas `O(n)`.

### 4.5 `removeById` (awal/tengah/akhir)

- **Awal:** jika `head_->data.id == id`, simpan `victim = head_`,
  `head_ = head_->next`, lalu `delete victim`.
- **Tengah/akhir:** traversal dengan dua pointer `prev` dan `cur`.
  Saat `cur->data.id == id`, lakukan `prev->next = cur->next`, lalu
  `delete cur`. Jika `cur` adalah node terakhir, `cur->next` bernilai
  `nullptr`, sehingga `prev->next` menjadi `nullptr`.
- `size_` dikurangi satu.
- Kompleksitas `O(n)`.

### 4.6 `removeFront` / `removeBack`

- `removeFront`: `O(1)`, cukup memindahkan `head_` lalu `delete` node lama.
- `removeBack`: `O(n)`, traversal sampai `cur->next == nullptr`, putuskan
  `prev->next = nullptr`, lalu `delete cur`.

### 4.7 `clear` dan destructor

`clear()` menyimpan `next` sebelum `delete`, sehingga traversal tetap aman:

```cpp
Node* p = head_;
while (p != nullptr) {
    Node* next = p->next;
    delete p;
    p = next;
}
head_ = nullptr;
size_ = 0;
```

Destructor memanggil `clear()`. Karena copy/move dihapus, tidak ada dua list
yang membebaskan node yang sama.

## 5. Kepemilikan memori dan keamanan pointer

| Risiko | Pencegahan di implementasi |
|---|---|
| Memory leak | Destructor dan `clear()` membebaskan semua node; diuji dengan ASan `detect_leaks=1`. |
| Double free | Copy/move dihapus; setiap node dimiliki tepat satu `LinkedList`. |
| Dangling pointer | Setelah `delete`, pointer tidak dipakai lagi; `head_`/`prev->next` langsung diperbarui. |
| Kehilangan rantai saat hapus | `next` disimpan sebelum `delete` pada `clear()`; `removeById` memakai `prev->next = cur->next`. |
| Alokasi gagal | `insertBack`/`insertFront` memakai `new (std::nothrow)` dan mengembalikan `false` bila gagal. |

## 6. Traversal manual (tanpa `std::find`)

Semua pencarian, penghitungan status, dan penampilan data memakai loop pointer:

```cpp
const Node* p = head_;
while (p != nullptr) {
    // proses p->data
    p = p->next;
}
```

## 7. Kompleksitas aktual

| Operasi | Kompleksitas | Alasan |
|---|---|---|
| `insertBack` | `O(n)` | cek duplikat `O(n)` + traversal ke ujung `O(n)` |
| `insertFront` | `O(n)` | cek duplikat `O(n)`, penyambungan `O(1)` |
| `findById` / `containsId` | `O(n)` | traversal linear |
| `updateById` | `O(n)` | pencarian node |
| `removeById` | `O(n)` | pencarian node + penyambungan ulang |
| `removeFront` | `O(1)` | hanya memindahkan `head_` |
| `removeBack` | `O(n)` | traversal ke node terakhir |
| `count` / `empty` | `O(1)` | memakai `size_` / cek `head_` |
| `clear` / destructor | `O(n)` | membebaskan semua node |
| `display` | `O(n)` | traversal seluruh node |
| Memori | `O(n)` | satu node per record |

## 8. Memuat CSV ke linked list

`loadCsv()` di `src/csv_loader.cpp`:

- Memvalidasi header persis 12 kolom.
- Memecah baris dengan dukungan tanda kutip ganda.
- Mengubah token kosong/`-`/`NA`/`N/A`/`null` menjadi sentinel
  `kMissingInt`/`kMissingDouble`, bukan `0`.
- Menolak baris dengan jumlah kolom salah, ID kosong, ID duplikat, atau angka
  tidak sah, serta melaporkan **nomor baris**.
- Memasukkan baris yang lolos ke linked list melalui `insertBack`.
- Mengklasifikasikan status lewat `classifyCandidate()`; nilai di luar rentang
  menjadi `INVALID`, field tidak diketahui menjadi `DATA_INCOMPLETE`.

Hasil uji utama: 30 record dataset dimuat, 0 ditolak, 30 `VALID`. Fixture edge
case: 4 dimuat, 3 ditolak (baris 6, 7, 8), dengan 2 `VALID`,
1 `DATA_INCOMPLETE`, dan 1 `INVALID`.

## 9. Cara membangun dan menjalankan uji

```bash
mkdir -p /tmp/opencode
g++ -std=c++17 -Wall -Wextra -pedantic \
    -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc \
    src/linked_list.cpp src/validation.cpp src/csv_loader.cpp \
    tests/test_stage04.cpp -o /tmp/opencode/test_stage04

ASAN_OPTIONS=detect_leaks=1 /tmp/opencode/test_stage04
```

Hasil terakhir: **66 PASS, 0 FAIL**, tanpa laporan ASan/UBSan, dan ringkasan
`SEMUA PASS` (lihat `evidence/stage04_test.log`).

## 10. Kepatuhan larangan

- Tidak memakai `std::list`; list diimplementasikan manual dengan `Node*`.
- Tidak memakai `std::find`; pencarian dilakukan dengan traversal pointer.
- Tidak memakai `std::sort`/`std::stack` pada tahap ini.
