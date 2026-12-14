#include "app.h"
#include "csv_loader.h"
#include "linked_list.h"
#include "ranking.h"
#include "scoring.h"
#include "validation.h"

#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

namespace {

int g_gagal = 0;

void cek(bool kondisi, const std::string& nama) {
    if (kondisi) {
        std::cout << "PASS  " << nama << '\n';
    } else {
        std::cout << "FAIL  " << nama << '\n';
        ++g_gagal;
    }
}

bool dekat(double a, double b, double toleransi = 1e-9) {
    return std::fabs(a - b) <= toleransi;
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

bool memuat(const std::string& teks, const std::string& bagian) {
    return teks.find(bagian) != std::string::npos;
}

std::size_t posisiId(const std::vector<Candidate>& data, const std::string& id) {
    for (std::size_t i = 0; i < data.size(); ++i) {
        if (data[i].id == id) {
            return i;
        }
    }
    return data.size();
}

} // namespace

int main() {
    std::cout << "== Integrasi skor M1/M2/S dan ranking dataset 30 ==\n";
    LinkedList data;
    const LoadResult hasil = loadCsv("data/dataset_synthetic.csv", data);
    cek(hasil.loaded == 30 && hasil.rejected == 0,
        "dataset: 30 record dimuat tanpa penolakan");

    const ScoringStats stats = hitungSkorAkhir(data);
    cek(stats.total == 30 && stats.valid == 30 && stats.dihitung == 30,
        "skor: 30 record VALID dihitung");
    cek(stats.adaDataValid && stats.m1.adaData && stats.m2.adaData,
        "skor: batas M1 dan M2 tersedia");

    const Node* lab1 = data.findById("LAB-001");
    cek(lab1 != nullptr, "skor: LAB-001 ditemukan");
    if (lab1 != nullptr) {
        const Candidate& c = lab1->data;
        cek(dekat(c.m1, 98.6666666666667) && dekat(c.m2, 99.1),
            "skor: LAB-001 M1=98.6667 dan M2=99.1");
        cek(dekat(c.skor_akhir, 98.8833333333333),
            "skor: LAB-001 S = 0.50*M1 + 0.50*M2 = 98.8833");
    }

    const Node* lab2 = data.findById("LAB-002");
    cek(lab2 != nullptr && dekat(lab2->data.skor_akhir, 8.8),
        "skor: LAB-002 S = 8.8");

    const Node* lab3 = data.findById("LAB-003");
    cek(lab3 != nullptr && dekat(lab3->data.skor_akhir, 63.1474358974359),
        "skor: LAB-003 S = 63.1474");

    bool formulaBenar = true;
    bool rentangBenar = true;
    const Node* node = data.head();
    while (node != nullptr) {
        const Candidate& c = node->data;
        if (c.status == DataStatus::Valid) {
            if (!dekat(c.skor_akhir, 0.50 * c.m1 + 0.50 * c.m2, 1e-12)) {
                formulaBenar = false;
            }
            if (c.m1 < 0.0 || c.m1 > 100.0 || c.m2 < 0.0 || c.m2 > 100.0 ||
                c.skor_akhir < 0.0 || c.skor_akhir > 100.0) {
                rentangBenar = false;
            }
        }
        node = node->next;
    }
    cek(formulaBenar, "skor: formula final konsisten untuk semua record");
    cek(rentangBenar, "skor: M1, M2, dan S berada di 0..100");

    const ScoringStats stats2 = hitungSkorAkhir(data);
    cek(stats2.dihitung == 30 && dekat(data.findById("LAB-001")->data.skor_akhir,
                                        98.8833333333333),
        "skor: hitung ulang idempoten");

    const RankingResult ranking = buildRankingByScore(data);
    cek(ranking.adaData && ranking.totalValid == 30 &&
            ranking.totalDiabaikan == 0 && ranking.peringkat.size() == 30,
        "ranking: 30 VALID, tanpa record diabaikan");

    bool urutMenurun = true;
    bool tieBreakBenar = true;
    for (std::size_t i = 0; i < ranking.peringkat.size(); ++i) {
        if (i > 0 && ranking.peringkat[i - 1].skor_akhir <
                         ranking.peringkat[i].skor_akhir) {
            urutMenurun = false;
        }
        if (i + 1 < ranking.peringkat.size() &&
            dekat(ranking.peringkat[i].skor_akhir,
                  ranking.peringkat[i + 1].skor_akhir) &&
            ranking.peringkat[i].id > ranking.peringkat[i + 1].id) {
            tieBreakBenar = false;
        }
    }
    cek(urutMenurun, "ranking: skor akhir menurun");
    cek(tieBreakBenar, "ranking: tie-break ID menaik");

    const std::size_t p28 = posisiId(ranking.peringkat, "LAB-028");
    const std::size_t p29 = posisiId(ranking.peringkat, "LAB-029");
    cek(p28 < p29 && dekat(ranking.peringkat[p28].skor_akhir,
                           ranking.peringkat[p29].skor_akhir),
        "ranking: LAB-028 sebelum LAB-029 saat skor sama");

    std::cout << "\n== Hanya VALID yang mendapat skor final ==\n";
    {
        LinkedList campur;
        campur.insertBack(buat("V", 5, 50.0, 2.0, 60.0, 20, 2));

        Candidate inc = buat("INC", 5, 50.0, 2.0, 60.0, 20, 2);
        inc.nama_lab.clear();
        classifyCandidate(inc);
        campur.insertBack(inc);

        Candidate inv = buat("INV", 13, 50.0, 2.0, 60.0, 20, 2);
        classifyCandidate(inv);
        campur.insertBack(inv);

        const ScoringStats s = hitungSkorAkhir(campur);
        cek(s.total == 3 && s.valid == 1 && s.dihitung == 1,
            "campuran: hanya 1 VALID dihitung");
        cek(campur.findById("V")->data.skor_akhir == 50.0,
            "campuran: satu record VALID -> M1/M2/S = 50");
        cek(campur.findById("INC")->data.skor_akhir == 0.0 &&
                campur.findById("INV")->data.skor_akhir == 0.0,
            "campuran: INCOMPLETE/INVALID tidak diberi skor");
        cek(!campur.findById("INC")->data.alasan_status.empty() &&
                !campur.findById("INV")->data.alasan_status.empty(),
            "campuran: alasan status tersedia");

        const RankingResult r = buildRankingByScore(campur);
        cek(r.peringkat.size() == 1 && r.totalValid == 1 &&
                r.totalDiabaikan == 2 && r.peringkat[0].id == "V",
            "campuran: ranking hanya memuat record VALID");
    }

    std::cout << "\n== Menu end-to-end: CRUD, skor, ranking, cari, muat ==\n";
    std::ostringstream skrip;
    skrip << "5\n1\nLAB-001\n"
          << "5\n2\nLab Robotika\n"
          << "2\nLAB-900\nLab Uji\nPemohon Uji\n5\n80\n2.5\n70\n20\n2\n"
          << "6\n"
          << "7\n"
          << "3\nLAB-900\nLab Uji Ubah\nPemohon Ubah\n6\n90\n1.5\n80\n30\n3\n"
          << "5\n1\nLAB-900\n"
          << "4\nLAB-900\n"
          << "5\n1\nLAB-900\n"
          << "99\nabc\n\n"
          << "2\nLAB-901\n\n\nabc\n"
          << "2\nLAB-903\n\n\n5\n50\n2\n60\n20\n2\n"
          << "2\nLAB-904\nLab Invalid\nUji\n13\n50\n2\n60\n20\n2\n"
          << "6\n7\n"
          << "4\nLAB-903\n"
          << "4\nLAB-904\n"
          << "10\n/tmp/opencode/tidak_ada_stage08.csv\n"
          << "10\n\n"
          << "8\n"
          << "9\n/tmp/opencode/stage08_export.csv\n"
          << "0\n";

    std::istringstream masukan(skrip.str());
    std::ostringstream keluaran;
    const int kode = jalankanAplikasi(masukan, keluaran, "data/dataset_synthetic.csv");
    const std::string log = keluaran.str();

    cek(kode == 0, "menu: selesai dengan kode 0");
    cek(memuat(log, "dimuat: 30") && memuat(log, "VALID=30"),
        "menu: data awal 30 record VALID");
    cek(memuat(log, "LAB-001\tLab Komputasi A"),
        "menu: pencarian ID mengembalikan LAB-001");
    cek(memuat(log, "LAB-002\tLab Robotika"),
        "menu: pencarian nama lab mengembalikan LAB-002");
    cek(memuat(log, "LAB-900 ditambahkan dengan status VALID"),
        "menu: tambah valid berhasil");
    cek(memuat(log, "LAB-900") && memuat(log, "Ranking skor akhir"),
        "menu: skor dan ranking menampilkan record baru");
    cek(memuat(log, "Record LAB-900 diubah dengan status VALID"),
        "menu: ubah record berhasil");
    cek(memuat(log, "LAB-900\tLab Uji Ubah") &&
            memuat(log, "Pemohon Ubah"),
        "menu: pencarian menampilkan hasil ubah");
    cek(memuat(log, "Record LAB-900 dihapus"),
        "menu: hapus record berhasil");
    cek(memuat(log, "Data tidak ditemukan."),
        "menu: cari ID terhapus melaporkan tidak ditemukan");
    cek(memuat(log, "Pilihan tidak dikenal. Gunakan 0-10."),
        "menu: pilihan di luar rentang ditangani");
    cek(memuat(log, "Pilihan harus berupa angka bulat."),
        "menu: pilihan nonangka ditangani");
    cek(memuat(log, "Pilihan tidak boleh kosong."),
        "menu: pilihan string kosong ditangani");
    cek(memuat(log, "Input numerik tidak sah; operasi dibatalkan."),
        "menu: input numerik nonangka tidak crash");
    cek(memuat(log, "LAB-903 ditambahkan dengan status DATA_INCOMPLETE"),
        "menu: field kosong menghasilkan DATA_INCOMPLETE");
    cek(memuat(log, "LAB-904 ditambahkan dengan status INVALID"),
        "menu: nilai di luar rentang menghasilkan INVALID");
    cek(memuat(log, "Tidak masuk ranking (bukan VALID)") &&
            memuat(log, "LAB-903 [DATA_INCOMPLETE]") &&
            memuat(log, "LAB-904 [INVALID]"),
        "menu: alasan INCOMPLETE dan INVALID tidak masuk ranking ditampilkan");
    cek(memuat(log, "Gagal membuka file; data aktif tidak diubah."),
        "menu: muat file gagal mempertahankan data aktif");
    cek(memuat(log, "Muat berhasil.") && memuat(log, "dimuat: 30"),
        "menu: muat ulang dataset 30 berhasil");
    cek(memuat(log, "Riwayat kosong (E006)."),
        "menu: riwayat kosong setelah muat ulang");
    cek(memuat(log, "Simpan CSV berhasil: 30 record"),
        "menu: simpan CSV berhasil");

    std::cout << "\n== Penjelasan max==min saat skor dihitung ==\n";
    {
        std::istringstream satu("6\n0\n");
        std::ostringstream hasilSatu;
        const int kodeSatu = jalankanAplikasi(
            satu, hasilSatu, "tests/fixtures/csv_uniform_30.csv");
        const std::string logSatu = hasilSatu.str();
        cek(kodeSatu == 0, "max==min: aplikasi selesai aman");
        cek(memuat(logSatu, "Catatan: slot_tersedia max==min (4)") &&
                memuat(logSatu, "Catatan: ordinal prioritas max==min (50)"),
            "max==min: catatan batas sama ditampilkan");
        cek(memuat(logSatu, "50.00\t50.00\tVALID"),
            "max==min: indikator dan skor akhir bernilai 50.00");
    }

    std::cout << "\n== List kosong dan EOF ==\n";
    {
        std::istringstream kosong("1\n6\n7\n0\n");
        std::ostringstream hasilKosong;
        const int kodeKosong = jalankanAplikasi(
            kosong, hasilKosong, "/tmp/opencode/tidak_ada_stage08.csv");
        const std::string logKosong = hasilKosong.str();
        cek(kodeKosong == 0, "kosong: aplikasi selesai aman");
        cek(memuat(logKosong, "(list kosong)"),
            "kosong: menu tampil memberi pesan list kosong");
        cek(memuat(logKosong, "Tidak ada record VALID; skor tidak dihitung (E002)."),
            "kosong: hitung skor dibatalkan");
        cek(memuat(logKosong, "Tidak ada record VALID; ranking kosong (E002)."),
            "kosong: ranking dibatalkan");
    }

    {
        std::istringstream eof("2\nLAB-EOF\n");
        std::ostringstream hasilEof;
        const int kodeEof = jalankanAplikasi(
            eof, hasilEof, "data/dataset_synthetic.csv");
        cek(kodeEof == 0 && memuat(hasilEof.str(), "Input berakhir (EOF); keluar dengan aman."),
            "EOF: input berakhir di tengah operasi, keluar tanpa loop");
    }

    std::cout << "\nRINGKASAN: "
              << (g_gagal == 0 ? std::string("SEMUA PASS")
                               : std::to_string(g_gagal) + " FAIL")
              << "\n";
    return g_gagal == 0 ? 0 : 1;
}
