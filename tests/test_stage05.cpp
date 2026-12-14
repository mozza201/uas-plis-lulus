#include "algorithms.h"
#include "candidate.h"
#include "csv_loader.h"
#include "linked_list.h"
#include "ranking.h"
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
               int prioritas,
               double waktu,
               double skor,
               double m1 = 0.0) {
    Candidate c;
    c.id = id;
    c.nama_lab = "Lab " + id;
    c.pemohon = "Kelas Uji";
    c.slot_tersedia = 4;
    c.kesesuaian_waktu = waktu;
    c.durasi_jam = 2.0;
    c.kesesuaian_fasilitas = 60.0;
    c.kapasitas_orang = 20;
    c.prioritas_level = prioritas;
    c.data_origin = "SYNTHETIC";
    c.seed = 42;
    classifyCandidate(c);
    c.skor_akhir = skor;
    c.m1 = m1;
    c.m2 = skor / 2.0;
    return c;
}

std::vector<std::string> daftarId(const std::vector<Candidate>& data) {
    std::vector<std::string> hasil;
    for (const Candidate& c : data) {
        hasil.push_back(c.id);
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

int hitungKemunculan(const std::string& teks, const std::string& pola) {
    if (pola.empty()) {
        return 0;
    }
    int jumlah = 0;
    std::size_t pos = 0;
    while ((pos = teks.find(pola, pos)) != std::string::npos) {
        ++jumlah;
        pos += pola.size();
    }
    return jumlah;
}

bool urutPrioritasKonsisten(const std::vector<Candidate>& data) {
    for (std::size_t i = 1; i < data.size(); ++i) {
        const Candidate& sebelum = data[i - 1];
        const Candidate& sekarang = data[i];
        if (sebelum.prioritas_level < sekarang.prioritas_level) {
            return false;
        }
        if (sebelum.prioritas_level == sekarang.prioritas_level &&
            sebelum.kesesuaian_waktu < sekarang.kesesuaian_waktu) {
            return false;
        }
        if (sebelum.prioritas_level == sekarang.prioritas_level &&
            sebelum.kesesuaian_waktu == sekarang.kesesuaian_waktu &&
            sebelum.id > sekarang.id) {
            return false;
        }
    }
    return true;
}

} // namespace

int main() {
    std::cout << "== Selection Sort berdasarkan skor akhir ==\n";
    {
        std::vector<Candidate> kosong;
        selectionSortByScore(kosong);
        check(kosong.empty(), "sort skor: data kosong aman");

        std::vector<Candidate> satu;
        satu.push_back(buat("A", 1, 50.0, 10.0));
        selectionSortByScore(satu);
        check(satu.size() == 1 && satu[0].id == "A",
              "sort skor: satu elemen tetap");

        std::vector<Candidate> terbalik;
        terbalik.push_back(buat("P", 1, 50.0, 10.0));
        terbalik.push_back(buat("Q", 1, 50.0, 20.0));
        terbalik.push_back(buat("R", 1, 50.0, 30.0));
        terbalik.push_back(buat("S", 1, 50.0, 40.0));
        selectionSortByScore(terbalik);
        check(urutanSama(daftarId(terbalik), {"S", "R", "Q", "P"}),
              "sort skor: urutan terbalik menjadi menurun");
        check(terbalik[1].id == "R" && terbalik[1].nama_lab == "Lab R" &&
                  terbalik[1].skor_akhir == 30.0,
              "sort skor: seluruh record ikut tertukar");

        std::vector<Candidate> seri;
        seri.push_back(buat("D", 2, 50.0, 50.0, 99.0));
        seri.push_back(buat("B", 2, 50.0, 50.0, 10.0));
        seri.push_back(buat("A", 2, 50.0, 50.0, 50.0));
        seri.push_back(buat("C", 2, 50.0, 50.0, 1.0));
        seri.push_back(buat("E", 2, 50.0, 10.0));
        selectionSortByScore(seri);
        check(urutanSama(daftarId(seri), {"A", "B", "C", "D", "E"}),
              "sort skor: seri memakai tie-break ID menaik (spesifikasi proyek)");
        check(seri[3].id == "D" && seri[3].m1 == 99.0,
              "sort skor: M1 tidak dipakai sebagai tie-break (spesifikasi proyek)");
    }

    std::cout << "\n== Selection Sort berdasarkan prioritas ==\n";
    {
        std::vector<Candidate> kosong;
        selectionSortByPriority(kosong);
        check(kosong.empty(), "sort prioritas: data kosong aman");

        std::vector<Candidate> pri;
        pri.push_back(buat("B", 4, 50.0, 0.0));
        pri.push_back(buat("C", 4, 70.0, 0.0));
        pri.push_back(buat("A", 4, 50.0, 0.0));
        pri.push_back(buat("D", 3, 90.0, 0.0));
        pri.push_back(buat("E", 1, 95.0, 0.0));
        selectionSortByPriority(pri);
        check(urutanSama(daftarId(pri), {"C", "A", "B", "D", "E"}),
              "sort prioritas: level menurun, waktu menurun, ID menaik");
    }

    std::cout << "\n== Linear Search manual ==\n";
    {
        LinkedList cari;
        cari.insertBack(buat("LAB-A", 2, 50.0, 0.0));
        cari.insertBack(buat("LAB-B", 3, 60.0, 0.0));
        cari.insertBack(buat("LAB-C", 4, 70.0, 0.0));

        check(linearSearchById(cari, "LAB-A") == cari.head(),
              "linear ID: elemen awal ditemukan");
        const Node* tengah = linearSearchById(cari, "LAB-B");
        check(tengah != nullptr && tengah->data.id == "LAB-B",
              "linear ID: elemen tengah ditemukan");
        check(linearSearchById(cari, "LAB-C") != nullptr,
              "linear ID: elemen akhir ditemukan");
        check(linearSearchById(cari, "LAB-X") == nullptr,
              "linear ID: target tidak ditemukan");

        const Node* lab = linearSearchByLab(cari, "lab lab-b");
        check(lab != nullptr && lab->data.id == "LAB-B",
              "linear lab: pencarian case-insensitive ditemukan");
        check(linearSearchByLab(cari, "Lab Tidak Ada") == nullptr,
              "linear lab: target tidak ditemukan");

        LinkedList kosong;
        check(linearSearchById(kosong, "LAB-A") == nullptr,
              "linear ID: list kosong aman");
        check(linearSearchByLab(kosong, "Lab A") == nullptr,
              "linear lab: list kosong aman");
    }

    std::cout << "\n== Ranking prioritas dataset utama ==\n";
    LinkedList data;
    const LoadResult hasil = loadCsv("data/dataset_synthetic.csv", data);
    check(hasil.loaded == 30 && hasil.rejected == 0,
          "dataset: 30 record dimuat, 0 ditolak");
    {
        const RankingResult ranking = buildRankingByPriority(data);
        check(ranking.adaData && ranking.peringkat.size() == 30,
              "ranking prioritas: 30 record VALID");
        check(ranking.totalValid == 30 && ranking.totalDiabaikan == 0,
              "ranking prioritas: hitungan VALID/diabaikan benar");
        check(urutPrioritasKonsisten(ranking.peringkat),
              "ranking prioritas: urutan level/waktu/ID konsisten");

        std::ostringstream os;
        showRankingByPriority(os, data);
        check(os.str().find("=== Ranking prioritas (tahap 05) ===") !=
                  std::string::npos,
              "ranking prioritas: judul keluaran benar");
        check(os.str().find("LAB-") != std::string::npos,
              "ranking prioritas: ID tampil pada keluaran");
    }

    std::cout << "\n== Ranking data kosong, satu elemen, dan campuran status ==\n";
    {
        LinkedList kosong;
        const RankingResult rk = buildRankingByPriority(kosong);
        check(!rk.adaData && rk.peringkat.empty() && rk.totalValid == 0,
              "ranking: data kosong ditangani");

        LinkedList satu;
        satu.insertBack(buat("LAB-ONE", 3, 80.0, 0.0));
        const RankingResult rs = buildRankingByPriority(satu);
        check(rs.adaData && rs.peringkat.size() == 1 &&
                  rs.peringkat[0].id == "LAB-ONE",
              "ranking: satu elemen tetap");

        LinkedList tepi;
        const LoadResult et = loadCsv("tests/fixtures/csv_edge_cases.csv", tepi);
        const RankingResult rt = buildRankingByPriority(tepi);
        check(et.loaded == 4 && rt.totalValid == 2 && rt.totalDiabaikan == 2,
              "ranking: hanya 2 VALID, 2 record tidak valid diabaikan");
        check(rt.peringkat.size() == 2, "ranking: peringkat hanya berisi VALID");
    }

    std::cout << "\n== Ranking berdasarkan skor akhir (skor disuntikkan) ==\n";
    {
        LinkedList skor;
        skor.insertBack(buat("LAB-S1", 2, 50.0, 10.0, 5.0));
        skor.insertBack(buat("LAB-S2", 2, 50.0, 30.0, 20.0));
        skor.insertBack(buat("LAB-S3", 2, 50.0, 30.0, 10.0));

        const RankingResult rsk = buildRankingByScore(skor);
        check(rsk.adaData && rsk.peringkat.size() == 3,
              "ranking skor: semua record VALID ikut");
        check(urutanSama(daftarId(rsk.peringkat),
                         {"LAB-S2", "LAB-S3", "LAB-S1"}),
              "ranking skor: menurun, seri memakai ID menaik");

        std::ostringstream os;
        showRankingByScore(os, skor);
        check(os.str().find("=== Ranking skor akhir ===") != std::string::npos,
              "ranking skor: judul keluaran benar");
        check(os.str().find("LAB-S2") != std::string::npos,
              "ranking skor: ID tampil pada keluaran");
    }

    std::cout << "\n== Call Stack runtime (fungsi bertingkat + rekursif) ==\n";
    {
        std::ostringstream jejak;
        showRankingByPriority(jejak, data, true);
        const std::string teks = jejak.str();

        check(hitungKemunculan(teks, "[masuk ]") ==
                  hitungKemunculan(teks, "[keluar]"),
              "call stack: jumlah masuk == jumlah keluar");
        check(teks.find("showRankingByPriority") != std::string::npos,
              "call stack: showRankingByPriority tercatat");
        check(teks.find("buildRankingByPriority") != std::string::npos,
              "call stack: buildRankingByPriority tercatat");
        check(teks.find("kumpulkanValid") != std::string::npos,
              "call stack: kumpulkanValid tercatat");
        check(teks.find("kumpulkanNodeRekursif") != std::string::npos,
              "call stack: rekursi kumpulkanNodeRekursif tercatat");
        check(teks.find("depth=3") != std::string::npos,
              "call stack: kedalaman bertingkat tercatat");
        check(teks.find("depth=30") != std::string::npos,
              "call stack: rekursi mencapai kedalaman >= 30");
        check(teks.find("frame=0x") != std::string::npos,
              "call stack: alamat frame runtime tercatat");

        std::cout << "Cuplikan jejak call stack (10 baris pertama):\n";
        std::istringstream baris(teks);
        std::string isi;
        int ditampilkan = 0;
        while (ditampilkan < 10 && std::getline(baris, isi)) {
            if (!isi.empty()) {
                std::cout << "  " << isi << '\n';
                ++ditampilkan;
            }
        }
    }

    std::cout << "\nRINGKASAN: "
              << (g_gagal == 0 ? std::string("SEMUA PASS")
                               : std::to_string(g_gagal) + " FAIL")
              << "\n";
    return g_gagal == 0 ? 0 : 1;
}
