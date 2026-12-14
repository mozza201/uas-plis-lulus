#include "candidate.h"
#include "csv_loader.h"
#include "linked_list.h"
#include "validation.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

int g_gagal = 0;

void check(bool kondisi, const std::string& nama) {
    if (kondisi) {
        std::cout << "PASS  " << nama << '\n';
    } else {
        std::cout << "FAIL  " << nama << '\n';
        ++g_gagal;
    }
}

Candidate buat(const std::string& id,
               int slot,
               double waktu,
               double durasi,
               double fasilitas,
               int kapasitas,
               int prioritas) {
    Candidate c;
    c.id = id;
    c.nama_lab = "Lab Uji";
    c.pemohon = "Kelas Uji";
    c.slot_tersedia = slot;
    c.kesesuaian_waktu = waktu;
    c.durasi_jam = durasi;
    c.kesesuaian_fasilitas = fasilitas;
    c.kapasitas_orang = kapasitas;
    c.prioritas_level = prioritas;
    c.data_origin = "SYNTHETIC";
    c.seed = 42;
    classifyCandidate(c);
    return c;
}

std::vector<std::string> daftarId(const LinkedList& list) {
    std::vector<std::string> hasil;
    const Node* p = list.head();
    while (p != nullptr) {
        hasil.push_back(p->data.id);
        p = p->next;
    }
    return hasil;
}

bool urutanSama(const std::vector<std::string>& a, const std::vector<std::string>& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

int hitungStatus(const LinkedList& list, DataStatus status) {
    int jumlah = 0;
    const Node* p = list.head();
    while (p != nullptr) {
        if (p->data.status == status) {
            ++jumlah;
        }
        p = p->next;
    }
    return jumlah;
}

int hitungId(const LinkedList& list, const std::string& id) {
    int jumlah = 0;
    const Node* p = list.head();
    while (p != nullptr) {
        if (p->data.id == id) {
            ++jumlah;
        }
        p = p->next;
    }
    return jumlah;
}

bool adaIssueBaris(const LoadResult& result, int baris) {
    for (const LoadIssue& issue : result.issues) {
        if (issue.line == baris) {
            return true;
        }
    }
    return false;
}

} // namespace

int main() {
    const Candidate a = buat("LAB-A", 4, 50.0, 2.0, 60.0, 20, 2);
    const Candidate b = buat("LAB-B", 6, 70.0, 3.0, 80.0, 30, 3);
    const Candidate c = buat("LAB-C", 2, 40.0, 1.5, 50.0, 15, 1);
    const Candidate d = buat("LAB-D", 8, 90.0, 4.0, 95.0, 40, 4);

    std::cout << "== Uji list kosong ==\n";
    {
        LinkedList kosong;
        check(kosong.empty(), "list kosong: empty()==true");
        check(kosong.count() == 0, "list kosong: count==0");
        check(kosong.head() == nullptr, "list kosong: head==nullptr");
        check(kosong.findById("LAB-X") == nullptr, "list kosong: findById==nullptr");
        check(!kosong.removeById("LAB-X"), "list kosong: removeById false");
        check(!kosong.removeFront(), "list kosong: removeFront false");
        check(!kosong.removeBack(), "list kosong: removeBack false");
        check(!kosong.updateById("LAB-X", a), "list kosong: updateById false");
    }

    std::cout << "\n== Uji satu node ==\n";
    {
        LinkedList satu;
        check(satu.insertBack(a), "insert satu node");
        check(satu.count() == 1 && !satu.empty(), "satu node: count 1, tidak kosong");
        Node* node = satu.findById("LAB-A");
        check(node != nullptr && node->data.id == "LAB-A", "satu node: ditemukan");
        check(node != nullptr && node->next == nullptr, "satu node: next==nullptr");
    }

    std::cout << "\n== Uji banyak node dan urutan traversal ==\n";
    LinkedList banyak;
    check(banyak.insertBack(a) && banyak.insertBack(b) &&
              banyak.insertBack(c) && banyak.insertBack(d),
          "insert banyak node di belakang");
    check(banyak.insertFront(buat("LAB-Z", 5, 60.0, 2.5, 70.0, 25, 2)),
          "insert satu node di depan");
    check(banyak.count() == 5, "banyak node: count==5");
    check(urutanSama(daftarId(banyak),
                     {"LAB-Z", "LAB-A", "LAB-B", "LAB-C", "LAB-D"}),
          "banyak node: urutan traversal sesuai");

    std::cout << "\n== Uji ID duplikat ==\n";
    check(!banyak.insertBack(a), "duplikat: insertBack ditolak");
    check(!banyak.insertFront(a), "duplikat: insertFront ditolak");
    check(banyak.count() == 5, "duplikat: count tidak berubah");

    std::cout << "\n== Uji update ==\n";
    {
        Candidate updated = a;
        updated.slot_tersedia = 11;
        updated.nama_lab = "Lab Diubah";
        check(banyak.updateById("LAB-A", updated), "update: node ada");
        Node* node = banyak.findById("LAB-A");
        check(node != nullptr && node->data.slot_tersedia == 11 &&
                  node->data.nama_lab == "Lab Diubah",
              "update: field tersimpan");
        check(node != nullptr && node->data.id == "LAB-A", "update: ID tetap");
        Candidate ubahId = updated;
        ubahId.id = "LAB-BARU";
        check(!banyak.updateById("LAB-A", ubahId), "update: ubah ID ditolak");
        check(!banyak.updateById("TIDAK-ADA", updated),
              "update: ID tidak ditemukan false");
    }

    std::cout << "\n== Uji hapus awal/tengah/akhir ==\n";
    {
        LinkedList hapus;
        hapus.insertBack(a);
        hapus.insertBack(b);
        hapus.insertBack(c);
        hapus.insertBack(d);

        check(hapus.removeById("LAB-A"), "hapus awal: berhasil");
        check(hapus.head() != nullptr && hapus.head()->data.id == "LAB-B" &&
                  hapus.count() == 3,
              "hapus awal: head pindah ke B");

        check(hapus.removeById("LAB-C"), "hapus tengah: berhasil");
        check(hapus.findById("LAB-C") == nullptr && hapus.count() == 2,
              "hapus tengah: node hilang, count turun");
        check(urutanSama(daftarId(hapus), {"LAB-B", "LAB-D"}),
              "hapus tengah: rantai tetap tersambung");

        check(hapus.removeById("LAB-D"), "hapus akhir: berhasil");
        check(hapus.count() == 1 && hapus.findById("LAB-D") == nullptr,
              "hapus akhir: node hilang");
        check(hapus.removeById("LAB-B"), "hapus node terakhir: berhasil");
        check(hapus.empty() && hapus.head() == nullptr && hapus.count() == 0,
              "hapus semua: list kosong");
        check(!hapus.removeById("LAB-B"), "hapus ID tidak ditemukan: false");
    }

    std::cout << "\n== Uji removeFront/removeBack/clear ==\n";
    {
        LinkedList ujung;
        ujung.insertBack(a);
        ujung.insertBack(b);
        check(ujung.removeFront(), "removeFront: berhasil");
        check(ujung.head() != nullptr && ujung.head()->data.id == "LAB-B",
              "removeFront: head menjadi B");
        check(ujung.removeBack(), "removeBack: berhasil");
        check(ujung.empty() && ujung.head() == nullptr, "removeBack: list kosong");

        LinkedList bersih;
        bersih.insertBack(a);
        bersih.insertBack(b);
        bersih.clear();
        check(bersih.empty() && bersih.count() == 0 && bersih.head() == nullptr,
              "clear: mengosongkan list");
        check(bersih.insertBack(a), "insert setelah clear: berhasil");
    }

    std::cout << "\n== Demonstrasi pointer/alamat ==\n";
    {
        LinkedList demo;
        demo.insertBack(a);
        demo.insertBack(b);
        demo.insertBack(c);

        std::cout << "Rantai alamat node (head menuju nullptr):\n";
        Node* p = demo.head();
        int indeks = 0;
        while (p != nullptr) {
            std::cout << "  node[" << indeks << "] ptr="
                      << static_cast<const void*>(p)
                      << " id=" << p->data.id
                      << " next=" << static_cast<const void*>(p->next) << '\n';
            p = p->next;
            ++indeks;
        }

        check(demo.head() != nullptr && demo.head()->next != nullptr &&
                  demo.head()->next->next != nullptr,
              "pointer: rantai tiga node tersambung");
        check(demo.head()->next == demo.findById("LAB-B"),
              "pointer: head->next menunjuk node B");
        check(demo.head()->next->next->next == nullptr,
              "pointer: ujung rantai nullptr");

        std::ostringstream tampilan;
        demo.display(tampilan, 2);
        check(!tampilan.str().empty(), "display: menghasilkan output");
        std::cout << "\nContoh display (maks 2 baris data):\n" << tampilan.str();
    }

    std::cout << "\n== Uji load CSV dataset utama ==\n";
    {
        LinkedList data;
        const LoadResult hasil = loadCsv("data/dataset_synthetic.csv", data);
        check(hasil.fileOpened, "CSV: file terbuka");
        check(hasil.headerValid, "CSV: header valid");
        check(hasil.loaded == 30, "CSV: 30 record dimuat");
        check(hasil.rejected == 0, "CSV: 0 record ditolak");
        check(data.count() == 30, "CSV: linked list berisi 30 node");
        check(hasil.insertedValid == 30, "CSV: 30 record VALID");
        check(data.findById("LAB-001") != nullptr, "CSV: LAB-001 ditemukan");
        check(data.findById("LAB-030") != nullptr, "CSV: LAB-030 ditemukan");
        check(data.findById("LAB-031") == nullptr, "CSV: ID tidak ada -> nullptr");
    }

    std::cout << "\n== Uji load CSV gagal/edge case ==\n";
    {
        LinkedList tidakAda;
        const LoadResult hilang = loadCsv("data/tidak_ada_file.csv", tidakAda);
        check(!hilang.fileOpened && tidakAda.count() == 0,
              "CSV: file tidak ada ditangani tanpa crash");

        LinkedList headerBuruk;
        const LoadResult hb = loadCsv("tests/fixtures/bad_header.csv", headerBuruk);
        check(hb.fileOpened && !hb.headerValid && headerBuruk.count() == 0,
              "CSV: header salah ditolak");

        LinkedList tepi;
        const LoadResult et = loadCsv("tests/fixtures/csv_edge_cases.csv", tepi);
        check(et.fileOpened && et.headerValid, "fixture: terbuka & header valid");
        check(et.loaded == 4 && et.rejected == 3, "fixture: 4 dimuat, 3 ditolak");
        check(et.insertedValid == 2 && et.insertedIncomplete == 1 &&
                  et.insertedInvalid == 1,
              "fixture: klasifikasi VALID/DATA_INCOMPLETE/INVALID");
        check(hitungStatus(tepi, DataStatus::Valid) == 2, "fixture: 2 VALID");
        check(hitungStatus(tepi, DataStatus::DataIncomplete) == 1,
              "fixture: 1 DATA_INCOMPLETE");
        check(hitungStatus(tepi, DataStatus::Invalid) == 1, "fixture: 1 INVALID");
        check(tepi.findById("LAB-005") == nullptr &&
                  tepi.findById("LAB-006") == nullptr,
              "fixture: baris parse gagal tidak dimasukkan");
        check(hitungId(tepi, "LAB-001") == 1, "fixture: ID duplikat tidak dimasukkan");
        check(adaIssueBaris(et, 6) && adaIssueBaris(et, 7) && adaIssueBaris(et, 8),
              "fixture: nomor baris gagal dilaporkan (6,7,8)");

        Node* incomplete = tepi.findById("LAB-003");
        check(incomplete != nullptr &&
                  incomplete->data.status == DataStatus::DataIncomplete &&
                  isMissing(incomplete->data.slot_tersedia),
              "fixture: LAB-003 DATA_INCOMPLETE, slot 'NA' (bukan 0)");

        Node* invalid = tepi.findById("LAB-004");
        check(invalid != nullptr && invalid->data.status == DataStatus::Invalid,
              "fixture: LAB-004 INVALID");

        std::cout << "Issue yang dilaporkan loader:\n";
        for (const LoadIssue& issue : et.issues) {
            std::cout << "  baris " << issue.line << ": " << issue.message << '\n';
        }
    }

    std::cout << "\nRINGKASAN: "
              << (g_gagal == 0 ? std::string("SEMUA PASS")
                               : std::to_string(g_gagal) + " FAIL")
              << "\n";
    return g_gagal == 0 ? 0 : 1;
}
