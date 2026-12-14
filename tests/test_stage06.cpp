#include "candidate.h"
#include "csv_loader.h"
#include "m1.h"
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

Candidate buat(const std::string& id, int slot, double waktu, double durasi) {
    Candidate c;
    c.id = id;
    c.nama_lab = "Lab " + id;
    c.pemohon = "Kelas Uji";
    c.slot_tersedia = slot;
    c.kesesuaian_waktu = waktu;
    c.durasi_jam = durasi;
    c.kesesuaian_fasilitas = 60.0;
    c.kapasitas_orang = 20;
    c.prioritas_level = 2;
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
    std::cout << "== Konversi indikator M1 ==\n";
    {
        check(dekat(konversiSlotBenefit(0, 0, 12), 0.0),
              "slot BENEFIT: nilai minimum -> 0");
        check(dekat(konversiSlotBenefit(12, 0, 12), 100.0),
              "slot BENEFIT: nilai maksimum -> 100");
        check(dekat(konversiSlotBenefit(6, 0, 12), 50.0),
              "slot BENEFIT: nilai tengah -> 50");
        check(dekat(konversiSlotBenefit(3, 0, 12), 25.0),
              "slot BENEFIT: batas 3 dari 0..12 -> 25");
        check(dekat(konversiSlotBenefit(5, 5, 5), 50.0),
              "slot BENEFIT: max==min -> 50");

        check(dekat(konversiWaktuBenefit(0.0, 0.0, 100.0), 0.0),
              "waktu BENEFIT: nilai minimum -> 0");
        check(dekat(konversiWaktuBenefit(100.0, 0.0, 100.0), 100.0),
              "waktu BENEFIT: nilai maksimum -> 100");
        check(dekat(konversiWaktuBenefit(50.0, 0.0, 100.0), 50.0),
              "waktu BENEFIT: nilai tengah -> 50");
        check(dekat(konversiWaktuBenefit(50.0, 20.0, 80.0), 50.0),
              "waktu BENEFIT: min bukan nol, tengah -> 50");
        check(dekat(konversiWaktuBenefit(70.0, 70.0, 70.0), 50.0),
              "waktu BENEFIT: max==min -> 50");

        check(dekat(konversiDurasiCost(0.5, 0.5, 8.0), 100.0),
              "durasi COST: durasi terpendek -> 100");
        check(dekat(konversiDurasiCost(8.0, 0.5, 8.0), 0.0),
              "durasi COST: durasi terpanjang -> 0");
        check(dekat(konversiDurasiCost(4.25, 0.5, 8.0), 50.0),
              "durasi COST: nilai tengah -> 50");
        check(dekat(konversiDurasiCost(6.5, 0.5, 8.0), 20.0),
              "durasi COST: 6.5 jam dari 0.5..8 -> 20");
        check(dekat(konversiDurasiCost(2.0, 2.0, 2.0), 50.0),
              "durasi COST: max==min -> 50");
    }

    std::cout << "\n== Batas min-max hanya dari record VALID ==\n";
    {
        const Candidate v1 = buat("V1", 0, 10.0, 1.0);
        const Candidate v2 = buat("V2", 12, 90.0, 8.0);
        const Candidate v3 = buat("V3", 6, 50.0, 3.0);

        Candidate inc = buat("INC", 3, 40.0, 2.0);
        inc.slot_tersedia = kMissingInt;
        classifyCandidate(inc);

        Candidate inv = buat("INV", 13, 200.0, 0.0);
        classifyCandidate(inv);

        std::vector<Candidate> campur{v1, v2, v3, inc, inv};
        const M1Bounds b = hitungBatasM1(campur);
        check(b.adaData, "batas: ada data VALID");
        check(b.slotMin == 0 && b.slotMax == 12,
              "batas slot: 0..12, nilai INVALID/INCOMPLETE diabaikan");
        check(dekat(b.waktuMin, 10.0) && dekat(b.waktuMax, 90.0),
              "batas waktu: 10..90 dari record VALID");
        check(dekat(b.durasiMin, 1.0) && dekat(b.durasiMax, 8.0),
              "batas durasi: 1..8 dari record VALID");

        std::vector<Candidate> hanyaTidakValid{inc, inv};
        M1Bounds b2;
        const int n2 = hitungM1Semua(hanyaTidakValid, &b2);
        check(n2 == 0 && !b2.adaData,
              "batas: tanpa record VALID -> tidak dihitung");
        check(hanyaTidakValid[0].m1 == 0.0 && hanyaTidakValid[1].m1 == 0.0,
              "batas: record tidak valid tidak diberi skor");
    }

    std::cout << "\n== Contoh hitung manual M1 ==\n";
    {
        M1Bounds b;
        b.adaData = true;
        b.slotMin = 0;
        b.slotMax = 12;
        b.waktuMin = 0.0;
        b.waktuMax = 100.0;
        b.durasiMin = 0.5;
        b.durasiMax = 8.0;

        Candidate a = buat("A", 0, 0.0, 8.0);
        Candidate bb = buat("B", 12, 100.0, 0.5);
        Candidate c = buat("C", 6, 50.0, 4.25);
        Candidate d = buat("D", 3, 25.0, 6.5);

        check(dekat(hitungM1(a, b), 0.0),
              "manual A: 0 slot, 0 waktu, durasi terpanjang -> M1 0");
        check(dekat(hitungM1(bb, b), 100.0),
              "manual B: 12 slot, 100 waktu, durasi terpendek -> M1 100");
        check(dekat(hitungM1(c, b), 50.0),
              "manual C: semua indikator tengah -> M1 50");

        const double m1d = hitungM1(d, b);
        check(dekat(d.s_slot, 25.0) && dekat(d.s_waktu, 25.0) &&
                  dekat(d.s_durasi, 20.0),
              "manual D: skor indikator 25/25/20");
        check(dekat(m1d, 24.0),
              "manual D: M1 = 0.50*25 + 0.30*25 + 0.20*20 = 24");
        check(dekat(kBobotM1Slot + kBobotM1Waktu + kBobotM1Durasi, 1.0),
              "bobot M1 total 100% (0.50 + 0.30 + 0.20)");
    }

    std::cout << "\n== Presisi internal dan rentang nol ==\n";
    {
        M1Bounds b;
        b.adaData = true;
        b.slotMin = 0;
        b.slotMax = 3;
        b.waktuMin = 0.0;
        b.waktuMax = 3.0;
        b.durasiMin = 0.0;
        b.durasiMax = 3.0;

        Candidate p = buat("P", 1, 1.0, 2.0);
        const double m1p = hitungM1(p, b);
        check(dekat(p.s_slot, 100.0 / 3.0) &&
                  dekat(p.s_waktu, 100.0 / 3.0) &&
                  dekat(p.s_durasi, 100.0 / 3.0),
              "presisi: skor indikator tidak dibulatkan");
        check(dekat(m1p, 100.0 / 3.0),
              "presisi: M1 menyimpan pecahan penuh");
        check(!dekat(m1p, 33.33, 1e-6),
              "presisi: M1 bukan hasil pembulatan 2 desimal");

        std::vector<Candidate> satu{buat("S", 5, 70.0, 2.0)};
        M1Bounds bs;
        const int ns = hitungM1Semua(satu, &bs);
        check(ns == 1 && bs.adaData && bs.slotMin == bs.slotMax &&
                  dekat(bs.waktuMin, bs.waktuMax) &&
                  dekat(bs.durasiMin, bs.durasiMax),
              "rentang nol: satu record -> semua min==max");
        check(dekat(satu[0].s_slot, 50.0) &&
                  dekat(satu[0].s_waktu, 50.0) &&
                  dekat(satu[0].s_durasi, 50.0) &&
                  dekat(satu[0].m1, 50.0),
              "rentang nol: max==min -> skor 50 dan M1 50");
    }

    std::cout << "\n== Uji dataset 30 record ==\n";
    LinkedList data;
    const LoadResult hasil = loadCsv("data/dataset_synthetic.csv", data);
    check(hasil.loaded == 30 && hasil.rejected == 0,
          "dataset: 30 record dimuat, 0 ditolak");

    const RankingResult validRanking = buildRankingByPriority(data);
    std::vector<Candidate> valid = validRanking.peringkat;
    check(valid.size() == 30, "dataset: 30 record VALID siap dihitung");

    M1Bounds bd;
    const int dihitung = hitungM1Semua(valid, &bd);
    check(dihitung == 30, "dataset: 30 record dihitung M1");
    check(bd.adaData && bd.slotMin == 0 && bd.slotMax == 12,
          "dataset: batas slot aktual 0..12");
    check(dekat(bd.waktuMin, 0.0) && dekat(bd.waktuMax, 100.0),
          "dataset: batas waktu aktual 0..100");
    check(dekat(bd.durasiMin, 0.5) && dekat(bd.durasiMax, 8.0),
          "dataset: batas durasi aktual 0.5..8");

    bool formulaBenar = true;
    bool skorDalamRentang = true;
    for (const Candidate& c : valid) {
        const double harap = kBobotM1Slot * c.s_slot +
                             kBobotM1Waktu * c.s_waktu +
                             kBobotM1Durasi * c.s_durasi;
        if (!dekat(c.m1, harap, 1e-12)) {
            formulaBenar = false;
        }
        if (c.s_slot < 0.0 || c.s_slot > 100.0 || c.s_waktu < 0.0 ||
            c.s_waktu > 100.0 || c.s_durasi < 0.0 || c.s_durasi > 100.0 ||
            c.m1 < 0.0 || c.m1 > 100.0) {
            skorDalamRentang = false;
        }
    }
    check(formulaBenar, "dataset: M1 = weighted sum skor indikator untuk semua record");
    check(skorDalamRentang, "dataset: seluruh skor indikator dan M1 berada di 0..100");

    const Candidate* lab1 = cariId(valid, "LAB-001");
    check(lab1 != nullptr, "dataset: LAB-001 ditemukan");
    if (lab1 != nullptr) {
        check(dekat(lab1->s_slot, 100.0), "LAB-001: slot 12 -> skor 100");
        check(dekat(lab1->s_waktu, 100.0), "LAB-001: waktu 100 -> skor 100");
        check(dekat(lab1->s_durasi, 93.3333333333333),
              "LAB-001: durasi 1 jam -> skor 93.3333");
        check(dekat(lab1->m1, 98.6666666666667),
              "LAB-001: M1 = 98.6667 (presisi penuh)");
    }

    const Candidate* lab2 = cariId(valid, "LAB-002");
    check(lab2 != nullptr, "dataset: LAB-002 ditemukan");
    if (lab2 != nullptr) {
        check(dekat(lab2->s_slot, 0.0) && dekat(lab2->s_waktu, 12.0) &&
                  dekat(lab2->s_durasi, 0.0),
              "LAB-002: skor indikator 0/12/0");
        check(dekat(lab2->m1, 3.6), "LAB-002: M1 = 3.6");
    }

    const Candidate* lab3 = cariId(valid, "LAB-003");
    check(lab3 != nullptr, "dataset: LAB-003 ditemukan");
    if (lab3 != nullptr) {
        check(dekat(lab3->s_slot, 50.0) && dekat(lab3->s_waktu, 65.0) &&
                  dekat(lab3->s_durasi, 66.6666666666667),
              "LAB-003: skor indikator 50/65/66.6667");
        check(dekat(lab3->m1, 57.8333333333333), "LAB-003: M1 = 57.8333");
    }

    bool adaSlotMin = false;
    bool adaSlotMax = false;
    bool adaWaktuMin = false;
    bool adaWaktuMax = false;
    bool adaDurasiMin = false;
    bool adaDurasiMax = false;
    for (const Candidate& c : valid) {
        if (c.slot_tersedia == bd.slotMin && dekat(c.s_slot, 0.0)) {
            adaSlotMin = true;
        }
        if (c.slot_tersedia == bd.slotMax && dekat(c.s_slot, 100.0)) {
            adaSlotMax = true;
        }
        if (dekat(c.kesesuaian_waktu, bd.waktuMin) && dekat(c.s_waktu, 0.0)) {
            adaWaktuMin = true;
        }
        if (dekat(c.kesesuaian_waktu, bd.waktuMax) && dekat(c.s_waktu, 100.0)) {
            adaWaktuMax = true;
        }
        if (dekat(c.durasi_jam, bd.durasiMin) && dekat(c.s_durasi, 100.0)) {
            adaDurasiMin = true;
        }
        if (dekat(c.durasi_jam, bd.durasiMax) && dekat(c.s_durasi, 0.0)) {
            adaDurasiMax = true;
        }
    }
    check(adaSlotMin && adaSlotMax,
          "dataset: batas slot menghasilkan skor 0 dan 100");
    check(adaWaktuMin && adaWaktuMax,
          "dataset: batas waktu menghasilkan skor 0 dan 100");
    check(adaDurasiMin && adaDurasiMax,
          "dataset: durasi min/max menghasilkan skor 100 dan 0");

    std::cout << "\nContoh keluaran M1 (2 desimal):\n";
    std::cout << std::fixed << std::setprecision(2);
    for (const char* id : {"LAB-001", "LAB-002", "LAB-003"}) {
        const Candidate* c = cariId(valid, id);
        if (c != nullptr) {
            std::cout << "  " << c->id << " s_slot=" << c->s_slot
                      << " s_waktu=" << c->s_waktu
                      << " s_durasi=" << c->s_durasi << " M1=" << c->m1
                      << '\n';
        }
    }
    std::cout.unsetf(std::ios::fixed);
    std::cout.precision(6);

    std::cout << "\n== Campuran status dan data kosong ==\n";
    {
        Candidate v = buat("V", 5, 70.0, 2.0);

        Candidate inc = buat("INC2", 3, 40.0, 2.0);
        inc.slot_tersedia = kMissingInt;
        classifyCandidate(inc);

        Candidate inv = buat("INV2", 13, 200.0, 0.0);
        classifyCandidate(inv);

        std::vector<Candidate> campur{v, inc, inv};
        M1Bounds b;
        const int n = hitungM1Semua(campur, &b);
        check(n == 1 && b.adaData,
              "campuran: hanya 1 record VALID dihitung");
        check(dekat(campur[0].m1, 50.0),
              "campuran: record VALID dengan rentang nol -> M1 50");
        check(campur[1].m1 == 0.0 && campur[2].m1 == 0.0,
              "campuran: DATA_INCOMPLETE/INVALID tidak dihitung");

        std::vector<Candidate> kosong;
        M1Bounds bk;
        const int nk = hitungM1Semua(kosong, &bk);
        check(nk == 0 && !bk.adaData,
              "kosong: tidak ada data, 0 record dihitung tanpa crash");
    }

    std::cout << "\nRINGKASAN: "
              << (g_gagal == 0 ? std::string("SEMUA PASS")
                               : std::to_string(g_gagal) + " FAIL")
              << "\n";
    return g_gagal == 0 ? 0 : 1;
}
