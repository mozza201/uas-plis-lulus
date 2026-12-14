#include "app.h"
#include "csv_loader.h"
#include "csv_store.h"
#include "linked_list.h"
#include "stack_history.h"
#include "validation.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace {

int g_gagal = 0;

const char* kHeader =
    "id,nama_lab,pemohon,slot_tersedia,kesesuaian_waktu,durasi_jam,"
    "kesesuaian_fasilitas,kapasitas_orang,prioritas_level,data_origin,seed,status";

void cek(bool kondisi, const std::string& nama) {
    if (kondisi) {
        std::cout << "PASS  " << nama << '\n';
    } else {
        std::cout << "FAIL  " << nama << '\n';
        ++g_gagal;
    }
}

bool dekat(double a, double b, double toleransi = 1e-12) {
    return std::fabs(a - b) <= toleransi;
}

bool memuat(const std::string& teks, const std::string& bagian) {
    return teks.find(bagian) != std::string::npos;
}

Candidate buat(const std::string& id, int slot, double waktu, double durasi,
               double fasilitas, int kapasitas, int prioritas) {
    Candidate c;
    c.id = id;
    c.nama_lab = "Lab " + id;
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

bool samaCandidate(const Candidate& a, const Candidate& b) {
    return a.id == b.id && a.nama_lab == b.nama_lab &&
           a.pemohon == b.pemohon &&
           a.slot_tersedia == b.slot_tersedia &&
           dekat(a.kesesuaian_waktu, b.kesesuaian_waktu) &&
           dekat(a.durasi_jam, b.durasi_jam) &&
           dekat(a.kesesuaian_fasilitas, b.kesesuaian_fasilitas) &&
           a.kapasitas_orang == b.kapasitas_orang &&
           a.prioritas_level == b.prioritas_level &&
           a.data_origin == b.data_origin && a.seed == b.seed &&
           a.status == b.status;
}

bool samaList(const LinkedList& a, const LinkedList& b) {
    if (a.count() != b.count()) {
        return false;
    }
    const Node* pa = a.head();
    const Node* pb = b.head();
    while (pa != nullptr && pb != nullptr) {
        if (!samaCandidate(pa->data, pb->data)) {
            return false;
        }
        pa = pa->next;
        pb = pb->next;
    }
    return pa == nullptr && pb == nullptr;
}

void tulisFile(const std::string& path, const std::string& isi) {
    std::ofstream out(path);
    out << isi;
}

} // namespace

int main() {
    std::cout << "== Stack LIFO manual dan overflow ==\n";
    {
        ActionStack stack;
        Aksi keluar;
        cek(stack.kosong() && stack.ukuran() == 0 && stack.peek() == nullptr,
            "stack: awalnya kosong");
        cek(!stack.pop(keluar), "stack: pop kosong ditolak");

        Aksi a;
        a.tipe = AksiType::Tambah;
        a.id_target = "A";
        Aksi b;
        b.tipe = AksiType::Ubah;
        b.id_target = "B";

        cek(stack.push(a) && stack.push(b), "stack: push A lalu B berhasil");
        cek(stack.ukuran() == 2 && stack.peek() != nullptr &&
                stack.peek()->id_target == "B",
            "stack: peek mengembalikan elemen teratas B");
        cek(stack.dariAtas(0) != nullptr &&
                stack.dariAtas(0)->id_target == "B" &&
                stack.dariAtas(1) != nullptr &&
                stack.dariAtas(1)->id_target == "A" &&
                stack.dariAtas(2) == nullptr,
            "stack: tampilan riwayat berurutan LIFO");

        cek(stack.pop(keluar) && keluar.id_target == "B",
            "stack: pop pertama mengembalikan B");
        cek(stack.pop(keluar) && keluar.id_target == "A",
            "stack: pop kedua mengembalikan A");
        cek(stack.kosong() && !stack.pop(keluar),
            "stack: pop setelah kosong ditolak");

        for (int i = 0; i < ActionStack::kKapasitas; ++i) {
            Aksi isi;
            isi.id_target = "S" + std::to_string(i);
            stack.push(isi);
        }
        cek(stack.ukuran() == ActionStack::kKapasitas && stack.penuh(),
            "stack: penuh tepat pada kapasitas 100");
        Aksi lebih;
        lebih.id_target = "LEBIH";
        cek(!stack.push(lebih) && stack.ukuran() == ActionStack::kKapasitas,
            "stack: push ke-101 ditolak karena overflow");
        stack.clear();
        cek(stack.kosong() && stack.ukuran() == 0, "stack: clear mengosongkan");
    }

    std::cout << "\n== Linked list: insertAt, indexOf, swap ==\n";
    {
        LinkedList list;
        list.insertBack(buat("A", 1, 10, 1, 20, 5, 1));
        list.insertBack(buat("B", 2, 20, 2, 30, 10, 2));
        list.insertBack(buat("C", 3, 30, 3, 40, 15, 3));
        cek(list.indexOf("B") == 1 && list.indexOf("Z") == -1,
            "list: indexOf mengembalikan posisi yang benar");

        cek(list.insertAt(1, buat("D", 4, 40, 4, 50, 20, 4)),
            "list: insertAt posisi 1 berhasil");
        const Node* n = list.head();
        cek(n != nullptr && n->data.id == "A" && n->next != nullptr &&
                n->next->data.id == "D" && n->next->next != nullptr &&
                n->next->next->data.id == "B",
            "list: insertAt menyisipkan di tengah tanpa merusak urutan");
        cek(!list.insertAt(1, buat("D", 4, 40, 4, 50, 20, 4)),
            "list: insertAt menolak ID duplikat");
        cek(!list.insertAt(99, buat("E", 4, 40, 4, 50, 20, 4)),
            "list: insertAt menolak posisi di luar batas");

        LinkedList lain;
        lain.insertBack(buat("X", 1, 10, 1, 20, 5, 1));
        list.swap(lain);
        cek(list.count() == 1 && list.head() != nullptr &&
                list.head()->data.id == "X" && lain.count() == 4,
            "list: swap menukar kepemilikan tanpa salinan");
    }

    std::cout << "\n== Save/load round-trip dataset 30 ==\n";
    {
        LinkedList asli;
        const LoadResult awal = loadCsv("data/dataset_synthetic.csv", asli);
        cek(awal.loaded == 30 && awal.rejected == 0,
            "roundtrip: dataset awal 30 record");

        const std::string path = "/tmp/opencode/stage09_roundtrip.csv";
        const SaveResult simpan = simpanCsv(path, asli);
        cek(simpan.berhasil && simpan.barisDitulis == 30,
            "roundtrip: simpan 30 record berhasil");

        std::ifstream cekHeader(path);
        std::string header;
        std::getline(cekHeader, header);
        cek(header == kHeader, "roundtrip: header CSV konsisten");

        LinkedList hasil;
        const LoadValidResult muat = muatCsvValid(path, hasil, 30);
        cek(muat.berhasil && muat.issues.empty(),
            "roundtrip: muat kembali 30 record VALID");
        cek(samaList(asli, hasil),
            "roundtrip: seluruh field record identik setelah save/load");
    }

    std::cout << "\n== Escaping koma dan kutip ==\n";
    {
        cek(escapeCsvField("biasa") == "biasa" &&
                escapeCsvField("a,b") == "\"a,b\"" &&
                escapeCsvField("a\"b") == "\"a\"\"b\"",
            "escape: koma dan kutip ditangani sesuai CSV");

        LinkedList asli;
        Candidate c = buat("ESC-001", 5, 80, 2, 70, 20, 2);
        c.nama_lab = "Lab, \"Kutip\"";
        c.pemohon = "Tim, A \"B\"";
        asli.insertBack(c);

        const std::string path = "/tmp/opencode/stage09_escape.csv";
        cek(simpanCsv(path, asli).berhasil, "escape: simpan record berhasil");

        LinkedList hasil;
        const LoadValidResult muat = muatCsvValid(path, hasil, 1);
        cek(muat.berhasil && hasil.count() == 1,
            "escape: muat record hasil escaping berhasil");
        if (hasil.head() != nullptr) {
            cek(hasil.head()->data.nama_lab == c.nama_lab &&
                    hasil.head()->data.pemohon == c.pemohon,
                "escape: nilai koma/kutip kembali identik");
        } else {
            cek(false, "escape: record hasil muat tersedia");
        }
    }

    std::cout << "\n== Load transaksional dan error handling ==\n";
    {
        LinkedList aktif;
        aktif.insertBack(buat("AKT-1", 1, 10, 1, 20, 5, 1));
        aktif.insertBack(buat("AKT-2", 2, 20, 2, 30, 10, 2));
        aktif.insertBack(buat("AKT-3", 3, 30, 3, 40, 15, 3));

        const LoadValidResult tidakAda =
            muatCsvValid("/tmp/opencode/tidak_ada_stage09.csv", aktif, 0);
        cek(!tidakAda.berhasil && !tidakAda.fileOpened && aktif.count() == 3 &&
                aktif.head() != nullptr && aktif.head()->data.id == "AKT-1",
            "load: file tidak ada gagal tanpa mengubah data aktif");

        const LoadValidResult headerBuruk =
            muatCsvValid("tests/fixtures/bad_header.csv", aktif, 0);
        cek(!headerBuruk.berhasil && aktif.count() == 3,
            "load: header salah gagal tanpa mengubah data aktif");

        const std::string kosongPath = "/tmp/opencode/stage09_empty.csv";
        tulisFile(kosongPath, "");
        const LoadValidResult kosong = muatCsvValid(kosongPath, aktif, 0);
        cek(!kosong.berhasil && aktif.count() == 3,
            "load: file kosong gagal tanpa mengubah data aktif");

        const LoadValidResult tepi =
            muatCsvValid("tests/fixtures/csv_edge_cases.csv", aktif, 0);
        cek(!tepi.berhasil && tepi.rejected > 0 && aktif.count() == 3,
            "load: baris rusak/invalid ditolak dan data aktif tetap");

        const std::string duplikatPath = "/tmp/opencode/stage09_duplikat.csv";
        tulisFile(duplikatPath,
                  std::string(kHeader) + "\n" +
                      "DUP-1,Lab A,Tim A,1,80,2,70,20,2,SYNTHETIC,42,VALID\n" +
                      "DUP-1,Lab B,Tim B,2,70,2,60,20,2,SYNTHETIC,42,VALID\n");
        const LoadValidResult duplikat = muatCsvValid(duplikatPath, aktif, 0);
        cek(!duplikat.berhasil && duplikat.rejected > 0 && aktif.count() == 3,
            "load: ID duplikat ditolak dan data aktif tetap");

        const std::string campurPath = "/tmp/opencode/stage09_campur.csv";
        tulisFile(campurPath,
                  std::string(kHeader) + "\n" +
                      "OK-1,Lab A,Tim A,1,80,2,70,20,2,SYNTHETIC,42,VALID\n" +
                      "BAD-1,Lab B,Tim B,99,70,2,60,20,2,SYNTHETIC,42,INVALID\n");
        const LoadValidResult campur = muatCsvValid(campurPath, aktif, 0);
        cek(!campur.berhasil && campur.invalid > 0 && aktif.count() == 3,
            "load: satu record INVALID membatalkan seluruh muat");

        LinkedList dua;
        dua.insertBack(buat("DUA-1", 1, 10, 1, 20, 5, 1));
        dua.insertBack(buat("DUA-2", 2, 20, 2, 30, 10, 2));
        const std::string duaPath = "/tmp/opencode/stage09_dua.csv";
        cek(simpanCsv(duaPath, dua).berhasil, "load: simpan fixture 2 record");
        LinkedList ujiDua;
        const LoadValidResult jumlahSalah = muatCsvValid(duaPath, ujiDua, 30);
        cek(!jumlahSalah.berhasil && memuat(jumlahSalah.pesan, "diharapkan 30"),
            "load: jumlah bukan 30 ditolak untuk mode utama");
        const LoadValidResult jumlahBenar = muatCsvValid(duaPath, ujiDua, 0);
        cek(jumlahBenar.berhasil && ujiDua.count() == 2,
            "load: jumlah bebas diterima oleh API umum");

        const SaveResult gagalSimpan =
            simpanCsv("/tmp/opencode/tidak_ada_dir_stage09/keluar.csv", aktif);
        cek(!gagalSimpan.berhasil && memuat(gagalSimpan.pesan, "tidak dapat"),
            "save: path tidak dapat ditulis dilaporkan gagal");
    }

    std::cout << "\n== Aplikasi: undo LIFO dan save/load ==\n";
    {
        const std::string pathSimpan = "/tmp/opencode/stage09_app.csv";
        std::ostringstream skrip;
        skrip << "8\n"
              << "2\nLAB-910\nLab Undo\nTim Undo\n5\n80\n2\n70\n20\n2\n"
              << "8\ny\n"
              << "5\n1\nLAB-910\n"
              << "3\nLAB-002\nLab Ubah\nTim Ubah\n6\n90\n1.5\n80\n30\n3\n"
              << "8\ny\n"
              << "5\n1\nLAB-002\n"
              << "4\nLAB-003\n"
              << "8\ny\n"
              << "5\n1\nLAB-003\n"
              << "8\n"
              << "9\n" << pathSimpan << "\n"
              << "4\nLAB-001\n"
              << "10\n" << pathSimpan << "\n"
              << "5\n1\nLAB-001\n"
              << "0\n";

        std::istringstream masukan(skrip.str());
        std::ostringstream keluaran;
        const int kode = jalankanAplikasi(
            masukan, keluaran, "data/dataset_synthetic.csv");
        const std::string log = keluaran.str();

        cek(kode == 0, "app: selesai dengan kode 0");
        cek(memuat(log, "Riwayat kosong (E006)."),
            "app: riwayat awal kosong");
        cek(memuat(log, "Undo TAMBAH: record LAB-910 dihapus kembali."),
            "app: undo TAMBAH menghapus record baru");
        cek(memuat(log, "Data tidak ditemukan."),
            "app: record hasil undo TAMBAH tidak ditemukan");
        cek(memuat(log, "Undo UBAH: record LAB-002 dikembalikan"),
            "app: undo UBAH mengembalikan snapshot lama");
        cek(memuat(log, "LAB-002\tLab Robotika"),
            "app: data LAB-002 kembali seperti semula");
        cek(memuat(log, "Undo HAPUS: record LAB-003 dikembalikan pada posisi 2."),
            "app: undo HAPUS memakai posisi asli");
        cek(memuat(log, "LAB-003\tLab Multimedia"),
            "app: record hasil undo HAPUS dapat dicari");
        cek(memuat(log, "Simpan CSV berhasil: 30 record"),
            "app: simpan CSV 30 record berhasil");
        cek(memuat(log, "Data aktif diganti: 30 record; riwayat aksi dikosongkan."),
            "app: muat mengganti data dan mengosongkan riwayat");
        cek(memuat(log, "Muat berhasil.") &&
                memuat(log, "LAB-001\tLab Komputasi A"),
            "app: muat ulang memulihkan LAB-001 yang dihapus setelah simpan");
    }

    std::cout << "\n== Aplikasi: riwayat menampilkan urutan LIFO ==\n";
    {
        std::ostringstream skrip;
        skrip << "2\nLAB-920\nLab A\nTim A\n5\n80\n2\n70\n20\n2\n"
              << "2\nLAB-921\nLab B\nTim B\n5\n80\n2\n70\n20\n2\n"
              << "8\nn\n0\n";
        std::istringstream masukan(skrip.str());
        std::ostringstream keluaran;
        const int kode = jalankanAplikasi(
            masukan, keluaran, "data/dataset_synthetic.csv");
        const std::string log = keluaran.str();
        cek(kode == 0, "lifo: aplikasi selesai dengan kode 0");
        cek(memuat(log, "[1] TAMBAH LAB-921") &&
                memuat(log, "[2] TAMBAH LAB-920"),
            "lifo: aksi terbaru tampil di atas");
        cek(memuat(log, "Undo dibatalkan."),
            "lifo: jawaban n tidak mengubah data");
    }

    std::cout << "\nRINGKASAN: "
              << (g_gagal == 0 ? std::string("SEMUA PASS")
                               : std::to_string(g_gagal) + " FAIL")
              << "\n";
    return g_gagal == 0 ? 0 : 1;
}
