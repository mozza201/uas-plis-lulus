#include "candidate.h"
#include "csv_loader.h"
#include "m2.h"
#include "ranking.h"
#include "validation.h"

#include <cmath>
#include <iomanip>
#include <iostream>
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

bool dekat(double a, double b, double toleransi = 1e-9) {
    return std::fabs(a - b) <= toleransi;
}

Candidate buat(const std::string& id, double fasilitas, int kapasitas, int prioritas) {
    Candidate c;
    c.id = id;
    c.nama_lab = "Lab " + id;
    c.pemohon = "Kelas Uji";
    c.slot_tersedia = 6;
    c.kesesuaian_waktu = 50.0;
    c.durasi_jam = 2.0;
    c.kesesuaian_fasilitas = fasilitas;
    c.kapasitas_orang = kapasitas;
    c.prioritas_level = prioritas;
    c.data_origin = "SYNTHETIC";
    c.seed = 42;
    classifyCandidate(c);
    return c;
}

const Candidate* cariId(const std::vector<Candidate>& data, const std::string& id) {
    for (const Candidate& c : data) {
        if (c.id == id) {
            return &c;
        }
    }
    return nullptr;
}

} // namespace

int main() {
    std::cout << "== Ordinal prioritas dan konversi M2 ==\n";
    {
        check(ordinalPrioritas(0) == 0 && ordinalPrioritas(1) == 25 &&
                  ordinalPrioritas(2) == 50 && ordinalPrioritas(3) == 75 &&
                  ordinalPrioritas(4) == 100,
              "ordinal: level 0..4 -> 0/25/50/75/100");
        check(ordinalPrioritas(5) == kMissingInt &&
                  ordinalPrioritas(-1) == kMissingInt,
              "ordinal: level tak dikenal -> sentinel, bukan angka default");

        check(dekat(konversiFasilitasBenefit(0.0, 0.0, 100.0), 0.0),
              "fasilitas BENEFIT: minimum -> 0");
        check(dekat(konversiFasilitasBenefit(100.0, 0.0, 100.0), 100.0),
              "fasilitas BENEFIT: maksimum -> 100");
        check(dekat(konversiFasilitasBenefit(50.0, 0.0, 100.0), 50.0),
              "fasilitas BENEFIT: tengah -> 50");
        check(dekat(konversiFasilitasBenefit(25.0, 0.0, 100.0), 25.0),
              "fasilitas BENEFIT: batas 25 -> 25");
        check(dekat(konversiFasilitasBenefit(70.0, 70.0, 70.0), 50.0),
              "fasilitas BENEFIT: max==min -> 50");

        check(dekat(konversiKapasitasBenefit(0, 0, 60), 0.0),
              "kapasitas BENEFIT: minimum -> 0");
        check(dekat(konversiKapasitasBenefit(60, 0, 60), 100.0),
              "kapasitas BENEFIT: maksimum -> 100");
        check(dekat(konversiKapasitasBenefit(30, 0, 60), 50.0),
              "kapasitas BENEFIT: tengah -> 50");
        check(dekat(konversiKapasitasBenefit(15, 0, 60), 25.0),
              "kapasitas BENEFIT: batas 15 -> 25");
        check(dekat(konversiKapasitasBenefit(20, 20, 20), 50.0),
              "kapasitas BENEFIT: max==min -> 50");

        check(dekat(konversiPrioritasUrgency(0, 0, 100), 0.0) &&
                  dekat(konversiPrioritasUrgency(1, 0, 100), 25.0) &&
                  dekat(konversiPrioritasUrgency(2, 0, 100), 50.0) &&
                  dekat(konversiPrioritasUrgency(3, 0, 100), 75.0) &&
                  dekat(konversiPrioritasUrgency(4, 0, 100), 100.0),
              "urgensi: rentang penuh 0..100 menghasilkan 0/25/50/75/100");
        check(dekat(konversiPrioritasUrgency(1, 25, 75), 0.0) &&
                  dekat(konversiPrioritasUrgency(2, 25, 75), 50.0) &&
                  dekat(konversiPrioritasUrgency(3, 25, 75), 100.0),
              "urgensi: normalisasi subset level 1..3 -> 0/50/100");
        check(dekat(konversiPrioritasUrgency(2, 50, 50), 50.0),
              "urgensi: max==min -> 50");
        check(dekat(konversiPrioritasUrgency(5, 0, 100), 0.0),
              "urgensi: level tak dikenal tidak diberi skor default");
    }

    std::cout << "\n== Batas min-max M2 hanya dari record VALID ==\n";
    {
        const Candidate v1 = buat("V1", 0.0, 8, 0);
        const Candidate v2 = buat("V2", 100.0, 60, 4);
        const Candidate v3 = buat("V3", 50.0, 30, 2);

        Candidate inv = buat("INV", 999.0, 999, 5);
        classifyCandidate(inv);

        Candidate inc = buat("INC", 40.0, 20, 2);
        inc.kesesuaian_fasilitas = kMissingDouble;
        classifyCandidate(inc);

        std::vector<Candidate> campur{v1, v2, v3, inv, inc};
        const M2Bounds b = hitungBatasM2(campur);
        check(b.adaData, "batas M2: ada data VALID");
        check(dekat(b.fasilitasMin, 0.0) && dekat(b.fasilitasMax, 100.0),
              "batas fasilitas: 0..100, nilai tidak valid diabaikan");
        check(b.kapasitasMin == 8 && b.kapasitasMax == 60,
              "batas kapasitas: 8..60 dari record VALID");
        check(b.prioritasOrdinalMin == 0 && b.prioritasOrdinalMax == 100,
              "batas urgensi: ordinal 0..100 dari level VALID");

        std::vector<Candidate> hanyaTidakValid{inv, inc};
        M2Bounds b2;
        const int n2 = hitungM2Semua(hanyaTidakValid, &b2);
        check(n2 == 0 && !b2.adaData,
              "batas M2: tanpa record VALID -> tidak dihitung");
        check(hanyaTidakValid[0].m2 == 0.0 && hanyaTidakValid[1].m2 == 0.0,
              "batas M2: record tidak valid tidak diberi skor");
    }

    std::cout << "\n== Contoh hitung manual M2 ==\n";
    {
        M2Bounds b;
        b.adaData = true;
        b.fasilitasMin = 0.0;
        b.fasilitasMax = 100.0;
        b.kapasitasMin = 0;
        b.kapasitasMax = 60;
        b.prioritasOrdinalMin = 0;
        b.prioritasOrdinalMax = 100;

        Candidate a = buat("A", 0.0, 0, 0);
        Candidate bb = buat("B", 100.0, 60, 4);
        Candidate c = buat("C", 50.0, 30, 2);
        Candidate d = buat("D", 25.0, 15, 1);
        Candidate e = buat("E", 80.0, 52, 3);

        check(dekat(hitungM2(a, b), 0.0),
              "manual A: fasilitas/kapasitas/prioritas minimum -> M2 0");
        check(dekat(hitungM2(bb, b), 100.0),
              "manual B: semua maksimum -> M2 100");
        check(dekat(hitungM2(c, b), 50.0),
              "manual C: semua tengah -> M2 50");

        const double m2d = hitungM2(d, b);
        check(dekat(d.s_fasilitas, 25.0) && dekat(d.s_kapasitas, 25.0) &&
                  dekat(d.s_prioritas, 25.0),
              "manual D: skor indikator 25/25/25 (urgensi level 1)");
        check(dekat(m2d, 25.0),
              "manual D: M2 = 0.45*25 + 0.35*25 + 0.20*25 = 25");

        const double m2e = hitungM2(e, b);
        check(dekat(e.s_fasilitas, 80.0) &&
                  dekat(e.s_kapasitas, 86.6666666666667) &&
                  dekat(e.s_prioritas, 75.0),
              "manual E: skor indikator 80/86.6667/75");
        check(dekat(m2e, 81.3333333333333),
              "manual E: M2 = 36 + 30.3333 + 15 = 81.3333");
        check(dekat(kBobotM2Fasilitas + kBobotM2Kapasitas + kBobotM2Prioritas, 1.0),
              "bobot M2 total 100% (0.45 + 0.35 + 0.20)");
    }

    std::cout << "\n== Presisi internal dan rentang nol ==\n";
    {
        M2Bounds b;
        b.adaData = true;
        b.fasilitasMin = 0.0;
        b.fasilitasMax = 3.0;
        b.kapasitasMin = 0;
        b.kapasitasMax = 3;
        b.prioritasOrdinalMin = 25;
        b.prioritasOrdinalMax = 100;

        Candidate p = buat("P", 1.0, 1, 2);
        const double m2p = hitungM2(p, b);
        check(dekat(p.s_fasilitas, 100.0 / 3.0) &&
                  dekat(p.s_kapasitas, 100.0 / 3.0) &&
                  dekat(p.s_prioritas, 100.0 / 3.0),
              "presisi: skor indikator tidak dibulatkan");
        check(dekat(m2p, 100.0 / 3.0),
              "presisi: M2 menyimpan pecahan penuh");
        check(!dekat(m2p, 33.33, 1e-6),
              "presisi: M2 bukan hasil pembulatan 2 desimal");

        std::vector<Candidate> satu{buat("S", 40.0, 20, 2)};
        M2Bounds bs;
        const int ns = hitungM2Semua(satu, &bs);
        check(ns == 1 && bs.adaData && dekat(bs.fasilitasMin, bs.fasilitasMax) &&
                  bs.kapasitasMin == bs.kapasitasMax &&
                  bs.prioritasOrdinalMin == bs.prioritasOrdinalMax,
              "rentang nol: satu record -> semua min==max");
        check(dekat(satu[0].s_fasilitas, 50.0) &&
                  dekat(satu[0].s_kapasitas, 50.0) &&
                  dekat(satu[0].s_prioritas, 50.0) &&
                  dekat(satu[0].m2, 50.0),
              "rentang nol: max==min -> skor 50 dan M2 50");
    }

    std::cout << "\n== Uji dataset 30 record ==\n";
    LinkedList data;
    const LoadResult hasil = loadCsv("data/dataset_synthetic.csv", data);
    check(hasil.loaded == 30 && hasil.rejected == 0,
          "dataset: 30 record dimuat, 0 ditolak");

    const RankingResult validRanking = buildRankingByPriority(data);
    std::vector<Candidate> valid = validRanking.peringkat;
    check(valid.size() == 30, "dataset: 30 record VALID siap dihitung");

    M2Bounds bd;
    const int dihitung = hitungM2Semua(valid, &bd);
    check(dihitung == 30, "dataset: 30 record dihitung M2");
    check(bd.adaData && dekat(bd.fasilitasMin, 0.0) &&
              dekat(bd.fasilitasMax, 100.0),
          "dataset: batas fasilitas aktual 0..100");
    check(bd.kapasitasMin == 8 && bd.kapasitasMax == 60,
          "dataset: batas kapasitas aktual 8..60");
    check(bd.prioritasOrdinalMin == 0 && bd.prioritasOrdinalMax == 100,
          "dataset: batas ordinal prioritas aktual 0..100");

    bool formulaBenar = true;
    bool skorDalamRentang = true;
    bool urgensiBenar = true;
    bool levelLengkap[5] = {false, false, false, false, false};
    for (const Candidate& c : valid) {
        const double harap = kBobotM2Fasilitas * c.s_fasilitas +
                             kBobotM2Kapasitas * c.s_kapasitas +
                             kBobotM2Prioritas * c.s_prioritas;
        if (!dekat(c.m2, harap, 1e-12)) {
            formulaBenar = false;
        }
        if (c.s_fasilitas < 0.0 || c.s_fasilitas > 100.0 ||
            c.s_kapasitas < 0.0 || c.s_kapasitas > 100.0 ||
            c.s_prioritas < 0.0 || c.s_prioritas > 100.0 ||
            c.m2 < 0.0 || c.m2 > 100.0) {
            skorDalamRentang = false;
        }

        const double harapUrgensi =
            bd.prioritasOrdinalMin == bd.prioritasOrdinalMax
                ? 50.0
                : 100.0 * (ordinalPrioritas(c.prioritas_level) -
                           bd.prioritasOrdinalMin) /
                      (bd.prioritasOrdinalMax - bd.prioritasOrdinalMin);
        if (!dekat(c.s_prioritas, harapUrgensi, 1e-12)) {
            urgensiBenar = false;
        }

        if (c.prioritas_level >= 0 && c.prioritas_level <= 4) {
            levelLengkap[c.prioritas_level] = true;
        }
    }
    check(formulaBenar, "dataset: M2 = weighted sum skor indikator untuk semua record");
    check(skorDalamRentang, "dataset: seluruh skor indikator dan M2 berada di 0..100");
    check(urgensiBenar, "dataset: skor urgensi sesuai ordinal dan normalisasi");
    check(levelLengkap[0] && levelLengkap[1] && levelLengkap[2] &&
              levelLengkap[3] && levelLengkap[4],
          "dataset: semua level prioritas 0..4 hadir");

    const Candidate* lab1 = cariId(valid, "LAB-001");
    check(lab1 != nullptr, "dataset: LAB-001 ditemukan");
    if (lab1 != nullptr) {
        check(dekat(lab1->s_fasilitas, 98.0) &&
                  dekat(lab1->s_kapasitas, 100.0) &&
                  dekat(lab1->s_prioritas, 100.0),
              "LAB-001: skor indikator 98/100/100");
        check(dekat(lab1->m2, 99.1), "LAB-001: M2 = 99.1");
    }

    const Candidate* lab2 = cariId(valid, "LAB-002");
    check(lab2 != nullptr, "dataset: LAB-002 ditemukan");
    if (lab2 != nullptr) {
        check(dekat(lab2->s_fasilitas, 20.0) &&
                  dekat(lab2->s_kapasitas, 0.0) &&
                  dekat(lab2->s_prioritas, 25.0),
              "LAB-002: skor indikator 20/0/25");
        check(dekat(lab2->m2, 14.0), "LAB-002: M2 = 14");
    }

    const Candidate* lab3 = cariId(valid, "LAB-003");
    check(lab3 != nullptr, "dataset: LAB-003 ditemukan");
    if (lab3 != nullptr) {
        check(dekat(lab3->s_fasilitas, 100.0) &&
                  dekat(lab3->s_kapasitas, 38.4615384615385) &&
                  dekat(lab3->s_prioritas, 50.0),
              "LAB-003: skor indikator 100/38.4615/50");
        check(dekat(lab3->m2, 68.4615384615385), "LAB-003: M2 = 68.4615");
    }

    bool adaFasilitasMin = false;
    bool adaFasilitasMax = false;
    bool adaKapasitasMin = false;
    bool adaKapasitasMax = false;
    for (const Candidate& c : valid) {
        if (dekat(c.kesesuaian_fasilitas, bd.fasilitasMin) &&
            dekat(c.s_fasilitas, 0.0)) {
            adaFasilitasMin = true;
        }
        if (dekat(c.kesesuaian_fasilitas, bd.fasilitasMax) &&
            dekat(c.s_fasilitas, 100.0)) {
            adaFasilitasMax = true;
        }
        if (c.kapasitas_orang == bd.kapasitasMin &&
            dekat(c.s_kapasitas, 0.0)) {
            adaKapasitasMin = true;
        }
        if (c.kapasitas_orang == bd.kapasitasMax &&
            dekat(c.s_kapasitas, 100.0)) {
            adaKapasitasMax = true;
        }
    }
    check(adaFasilitasMin && adaFasilitasMax,
          "dataset: batas fasilitas menghasilkan skor 0 dan 100");
    check(adaKapasitasMin && adaKapasitasMax,
          "dataset: batas kapasitas menghasilkan skor 0 dan 100");

    std::cout << "\nContoh keluaran M2 (2 desimal):\n";
    std::cout << std::fixed << std::setprecision(2);
    for (const char* id : {"LAB-001", "LAB-002", "LAB-003"}) {
        const Candidate* c = cariId(valid, id);
        if (c != nullptr) {
            std::cout << "  " << c->id << " s_fasilitas=" << c->s_fasilitas
                      << " s_kapasitas=" << c->s_kapasitas
                      << " s_prioritas=" << c->s_prioritas << " M2=" << c->m2
                      << '\n';
        }
    }
    std::cout.unsetf(std::ios::fixed);
    std::cout.precision(6);

    std::cout << "\n== Campuran status dan data kosong ==\n";
    {
        Candidate v = buat("V", 50.0, 30, 2);

        Candidate inc = buat("INC2", 40.0, 20, 2);
        inc.kesesuaian_fasilitas = kMissingDouble;
        classifyCandidate(inc);

        Candidate inv = buat("INV2", 999.0, 999, 5);
        classifyCandidate(inv);

        std::vector<Candidate> campur{v, inc, inv};
        M2Bounds b;
        const int n = hitungM2Semua(campur, &b);
        check(n == 1 && b.adaData,
              "campuran: hanya 1 record VALID dihitung");
        check(dekat(campur[0].m2, 50.0),
              "campuran: record VALID dengan rentang nol -> M2 50");
        check(campur[1].m2 == 0.0 && campur[2].m2 == 0.0,
              "campuran: DATA_INCOMPLETE/INVALID tidak dihitung");

        std::vector<Candidate> kosong;
        M2Bounds bk;
        const int nk = hitungM2Semua(kosong, &bk);
        check(nk == 0 && !bk.adaData,
              "kosong: tidak ada data, 0 record dihitung tanpa crash");
    }

    std::cout << "\nRINGKASAN: "
              << (g_gagal == 0 ? std::string("SEMUA PASS")
                               : std::to_string(g_gagal) + " FAIL")
              << "\n";
    return g_gagal == 0 ? 0 : 1;
}
