#include "algorithms.h"
#include "app.h"
#include "candidate.h"
#include "csv_loader.h"
#include "csv_store.h"
#include "linked_list.h"
#include "m1.h"
#include "m2.h"
#include "ranking.h"
#include "scoring.h"
#include "stack_history.h"
#include "validation.h"

#include <cmath>
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

int g_gagal = 0;
int g_lulus = 0;

const char* kHeader =
    "id,nama_lab,pemohon,slot_tersedia,kesesuaian_waktu,durasi_jam,"
    "kesesuaian_fasilitas,kapasitas_orang,prioritas_level,data_origin,seed,status";

void cek(bool kondisi, const std::string& id, const std::string& nama) {
    if (kondisi) {
        std::cout << "PASS  " << id << "  " << nama << '\n';
        ++g_lulus;
    } else {
        std::cout << "FAIL  " << id << "  " << nama << '\n';
        ++g_gagal;
    }
}

bool dekat(double a, double b, double toleransi = 1e-9) {
    return std::fabs(a - b) <= toleransi;
}

bool memuat(const std::string& teks, const std::string& bagian) {
    return teks.find(bagian) != std::string::npos;
}

int jumlahSub(const std::string& teks, const std::string& sub) {
    if (sub.empty()) {
        return 0;
    }
    int jumlah = 0;
    std::size_t posisi = 0;
    while (true) {
        posisi = teks.find(sub, posisi);
        if (posisi == std::string::npos) {
            break;
        }
        ++jumlah;
        posisi += sub.size();
    }
    return jumlah;
}

Candidate dasar() {
    Candidate c;
    c.id = "V-001";
    c.nama_lab = "Lab Valid";
    c.pemohon = "Tim Valid";
    c.slot_tersedia = 6;
    c.kesesuaian_waktu = 50.0;
    c.durasi_jam = 2.0;
    c.kesesuaian_fasilitas = 50.0;
    c.kapasitas_orang = 20;
    c.prioritas_level = 2;
    c.data_origin = "SYNTHETIC";
    c.seed = 42;
    return c;
}

Candidate buat(const std::string& id, int slot, double waktu, double durasi,
               double fasilitas, int kapasitas, int prioritas) {
    Candidate c = dasar();
    c.id = id;
    c.nama_lab = "Lab " + id;
    c.pemohon = "Tim " + id;
    c.slot_tersedia = slot;
    c.kesesuaian_waktu = waktu;
    c.durasi_jam = durasi;
    c.kesesuaian_fasilitas = fasilitas;
    c.kapasitas_orang = kapasitas;
    c.prioritas_level = prioritas;
    classifyCandidate(c);
    return c;
}

std::vector<Candidate> keVector(const LinkedList& list) {
    std::vector<Candidate> hasil;
    const Node* p = list.head();
    while (p != nullptr) {
        hasil.push_back(p->data);
        p = p->next;
    }
    return hasil;
}

const Candidate* cariVec(const std::vector<Candidate>& data, const std::string& id) {
    for (const Candidate& c : data) {
        if (c.id == id) {
            return &c;
        }
    }
    return nullptr;
}

const Node* cariNode(const LinkedList& list, const std::string& id) {
    const Node* p = list.head();
    while (p != nullptr) {
        if (p->data.id == id) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

double korelasi(const std::vector<double>& x, const std::vector<double>& y) {
    if (x.size() != y.size() || x.empty()) {
        return 0.0;
    }
    const double n = static_cast<double>(x.size());
    double sx = 0.0;
    double sy = 0.0;
    double sxy = 0.0;
    double sxx = 0.0;
    double syy = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        sx += x[i];
        sy += y[i];
        sxy += x[i] * y[i];
        sxx += x[i] * x[i];
        syy += y[i] * y[i];
    }
    const double pembilang = n * sxy - sx * sy;
    const double penyebut = std::sqrt((n * sxx - sx * sx) * (n * syy - sy * sy));
    if (penyebut == 0.0) {
        return 0.0;
    }
    return pembilang / penyebut;
}

void tulisFile(const std::string& path, const std::string& isi) {
    std::ofstream out(path);
    out << isi;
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

void ujiDataset() {
    std::cout << "\n== T10 dataset 30 record ==\n";
    LinkedList list;
    const LoadResult hasil = loadCsv("data/dataset_synthetic.csv", list);
    cek(hasil.fileOpened && hasil.headerValid && hasil.dataLines == 30 &&
            hasil.loaded == 30 && hasil.rejected == 0,
        "T10-101", "dataset: 30 baris dimuat, 0 ditolak");

    std::vector<std::string> ids;
    const Node* p = list.head();
    bool idUnik = true;
    while (p != nullptr) {
        for (const std::string& id : ids) {
            if (id == p->data.id) {
                idUnik = false;
            }
        }
        ids.push_back(p->data.id);
        p = p->next;
    }
    bool idBerurutan = ids.size() == 30;
    for (std::size_t i = 0; i < ids.size() && idBerurutan; ++i) {
        char buffer[16];
        std::snprintf(buffer, sizeof(buffer), "LAB-%03d", static_cast<int>(i + 1));
        if (ids[i] != buffer) {
            idBerurutan = false;
        }
    }
    cek(list.count() == 30 && ids.size() == 30 && idUnik && idBerurutan,
        "T10-102", "30 ID unik dan berurutan LAB-001..LAB-030");

    bool rentangSah = true;
    bool tanpaNegatif = true;
    p = list.head();
    while (p != nullptr) {
        const Candidate& c = p->data;
        if (c.slot_tersedia < 0 || c.slot_tersedia > 12) {
            rentangSah = false;
        }
        if (c.kesesuaian_waktu < 0.0 || c.kesesuaian_waktu > 100.0) {
            rentangSah = false;
        }
        if (c.durasi_jam <= 0.0 || c.durasi_jam > 8.0) {
            rentangSah = false;
        }
        if (c.kesesuaian_fasilitas < 0.0 || c.kesesuaian_fasilitas > 100.0) {
            rentangSah = false;
        }
        if (c.kapasitas_orang < 0 || c.kapasitas_orang > 60) {
            rentangSah = false;
        }
        if (c.prioritas_level < 0 || c.prioritas_level > 4) {
            rentangSah = false;
        }
        if (c.slot_tersedia < 0 || c.kesesuaian_waktu < 0.0 ||
            c.durasi_jam < 0.0 || c.kesesuaian_fasilitas < 0.0 ||
            c.kapasitas_orang < 0 || c.prioritas_level < 0) {
            tanpaNegatif = false;
        }
        p = p->next;
    }
    cek(rentangSah && tanpaNegatif,
        "T10-103", "seluruh indikator berada pada rentang sah, tanpa nilai negatif");

    int level[5] = {0, 0, 0, 0, 0};
    p = list.head();
    while (p != nullptr) {
        const int lv = p->data.prioritas_level;
        if (lv >= 0 && lv <= 4) {
            ++level[lv];
        }
        p = p->next;
    }
    cek(level[0] == 2 && level[1] == 5 && level[2] == 11 && level[3] == 7 &&
            level[4] == 5,
        "T10-104", "seluruh kategori prioritas 0-4 hadir (2/5/11/7/5)");

    bool metadataSah = true;
    p = list.head();
    while (p != nullptr) {
        if (p->data.data_origin != "SYNTHETIC" || p->data.seed != 42 ||
            p->data.status != DataStatus::Valid) {
            metadataSah = false;
        }
        p = p->next;
    }
    cek(metadataSah, "T10-105", "metadata SYNTHETIC, seed 42, dan status VALID seragam");

    std::vector<double> slot;
    std::vector<double> waktu;
    std::vector<double> kapasitas;
    p = list.head();
    while (p != nullptr) {
        slot.push_back(static_cast<double>(p->data.slot_tersedia));
        waktu.push_back(p->data.kesesuaian_waktu);
        kapasitas.push_back(static_cast<double>(p->data.kapasitas_orang));
        p = p->next;
    }
    const double corrSlotWaktu = korelasi(slot, waktu);
    const double corrSlotKapasitas = korelasi(slot, kapasitas);
    cek(corrSlotWaktu > 0.3 && corrSlotKapasitas > 0.5,
        "T10-106", "relasi sintetis slot-waktu dan slot-kapasitas searah");

    const Node* lab001 = cariNode(list, "LAB-001");
    const Node* lab002 = cariNode(list, "LAB-002");
    const Node* lab003 = cariNode(list, "LAB-003");
    const Node* lab004 = cariNode(list, "LAB-004");
    const Node* lab005 = cariNode(list, "LAB-005");
    const bool ekstrem =
        lab001 != nullptr && lab001->data.slot_tersedia == 12 &&
        dekat(lab001->data.kesesuaian_waktu, 100.0) &&
        lab001->data.kapasitas_orang == 60 &&
        lab001->data.prioritas_level == 4 &&
        lab002 != nullptr && lab002->data.slot_tersedia == 0 &&
        dekat(lab002->data.durasi_jam, 8.0) &&
        lab002->data.kapasitas_orang == 8 &&
        lab003 != nullptr && dekat(lab003->data.kesesuaian_fasilitas, 100.0) &&
        lab004 != nullptr && dekat(lab004->data.durasi_jam, 0.5) &&
        dekat(lab004->data.kesesuaian_fasilitas, 0.0) &&
        lab004->data.prioritas_level == 0 &&
        lab005 != nullptr && dekat(lab005->data.kesesuaian_waktu, 0.0);
    cek(ekstrem, "T10-107", "record batas tetap LAB-001..LAB-005 sesuai data dictionary");

    const Node* tieA = cariNode(list, "LAB-028");
    const Node* tieB = cariNode(list, "LAB-029");
    cek(tieA != nullptr && tieB != nullptr &&
            tieA->data.slot_tersedia == tieB->data.slot_tersedia &&
            dekat(tieA->data.kesesuaian_waktu, tieB->data.kesesuaian_waktu) &&
            dekat(tieA->data.durasi_jam, tieB->data.durasi_jam) &&
            dekat(tieA->data.kesesuaian_fasilitas, tieB->data.kesesuaian_fasilitas) &&
            tieA->data.kapasitas_orang == tieB->data.kapasitas_orang &&
            tieA->data.prioritas_level == tieB->data.prioritas_level,
        "T10-108", "LAB-028 dan LAB-029 memiliki enam indikator identik (tie)");

    std::vector<std::string> labs;
    p = list.head();
    while (p != nullptr) {
        bool ada = false;
        for (const std::string& nama : labs) {
            if (nama == p->data.nama_lab) {
                ada = true;
            }
        }
        if (!ada) {
            labs.push_back(p->data.nama_lab);
        }
        p = p->next;
    }
    cek(labs.size() == 8, "T10-109", "delapan laboratorium fiktif terwakili");
}

void ujiValidasi() {
    std::cout << "\n== T10 validasi status data ==\n";

    Candidate valid = dasar();
    cek(classifyCandidate(valid) && valid.status == DataStatus::Valid &&
            valid.alasan_status.empty(),
        "T10-110", "seluruh field sah menghasilkan VALID");

    Candidate tanpaSlot = dasar();
    tanpaSlot.slot_tersedia = kMissingInt;
    cek(!classifyCandidate(tanpaSlot) &&
            tanpaSlot.status == DataStatus::DataIncomplete &&
            isMissing(tanpaSlot.slot_tersedia),
        "T10-111", "slot kosong menjadi DATA_INCOMPLETE, bukan nol");

    Candidate tanpaId = dasar();
    tanpaId.id.clear();
    cek(!classifyCandidate(tanpaId) && tanpaId.status == DataStatus::DataIncomplete,
        "T10-112", "ID kosong menjadi DATA_INCOMPLETE");

    Candidate tanpaNama = dasar();
    tanpaNama.nama_lab.clear();
    cek(!classifyCandidate(tanpaNama) &&
            tanpaNama.status == DataStatus::DataIncomplete,
        "T10-113", "nama_lab kosong menjadi DATA_INCOMPLETE");

    Candidate tanpaPemohon = dasar();
    tanpaPemohon.pemohon.clear();
    cek(!classifyCandidate(tanpaPemohon) &&
            tanpaPemohon.status == DataStatus::DataIncomplete,
        "T10-114", "pemohon kosong menjadi DATA_INCOMPLETE");

    Candidate tanpaWaktu = dasar();
    tanpaWaktu.kesesuaian_waktu = kMissingDouble;
    cek(!classifyCandidate(tanpaWaktu) &&
            tanpaWaktu.status == DataStatus::DataIncomplete,
        "T10-115", "kesesuaian_waktu kosong menjadi DATA_INCOMPLETE");

    Candidate tanpaDurasi = dasar();
    tanpaDurasi.durasi_jam = kMissingDouble;
    cek(!classifyCandidate(tanpaDurasi) &&
            tanpaDurasi.status == DataStatus::DataIncomplete,
        "T10-116", "durasi_jam kosong menjadi DATA_INCOMPLETE");

    Candidate tanpaFasilitas = dasar();
    tanpaFasilitas.kesesuaian_fasilitas = kMissingDouble;
    cek(!classifyCandidate(tanpaFasilitas) &&
            tanpaFasilitas.status == DataStatus::DataIncomplete,
        "T10-117", "kesesuaian_fasilitas kosong menjadi DATA_INCOMPLETE");

    Candidate tanpaKapasitas = dasar();
    tanpaKapasitas.kapasitas_orang = kMissingInt;
    cek(!classifyCandidate(tanpaKapasitas) &&
            tanpaKapasitas.status == DataStatus::DataIncomplete,
        "T10-118", "kapasitas_orang kosong menjadi DATA_INCOMPLETE");

    Candidate tanpaPrioritas = dasar();
    tanpaPrioritas.prioritas_level = kMissingInt;
    cek(!classifyCandidate(tanpaPrioritas) &&
            tanpaPrioritas.status == DataStatus::DataIncomplete,
        "T10-119", "prioritas_level kosong menjadi DATA_INCOMPLETE");

    Candidate slotRendah = dasar();
    slotRendah.slot_tersedia = -1;
    Candidate slotTinggi = dasar();
    slotTinggi.slot_tersedia = 13;
    cek(!classifyCandidate(slotRendah) &&
            slotRendah.status == DataStatus::Invalid &&
            !classifyCandidate(slotTinggi) &&
            slotTinggi.status == DataStatus::Invalid,
        "T10-120", "slot -1 dan 13 menjadi INVALID");

    Candidate waktuRendah = dasar();
    waktuRendah.kesesuaian_waktu = -1.0;
    Candidate waktuTinggi = dasar();
    waktuTinggi.kesesuaian_waktu = 100.1;
    cek(!classifyCandidate(waktuRendah) &&
            waktuRendah.status == DataStatus::Invalid &&
            !classifyCandidate(waktuTinggi) &&
            waktuTinggi.status == DataStatus::Invalid,
        "T10-121", "waktu -1 dan 100.1 menjadi INVALID");

    Candidate durasiNol = dasar();
    durasiNol.durasi_jam = 0.0;
    Candidate durasiLebih = dasar();
    durasiLebih.durasi_jam = 8.1;
    cek(!classifyCandidate(durasiNol) &&
            durasiNol.status == DataStatus::Invalid &&
            !classifyCandidate(durasiLebih) &&
            durasiLebih.status == DataStatus::Invalid,
        "T10-122", "durasi 0 dan 8.1 menjadi INVALID");

    Candidate fasilitasRendah = dasar();
    fasilitasRendah.kesesuaian_fasilitas = -1.0;
    Candidate fasilitasTinggi = dasar();
    fasilitasTinggi.kesesuaian_fasilitas = 101.0;
    cek(!classifyCandidate(fasilitasRendah) &&
            fasilitasRendah.status == DataStatus::Invalid &&
            !classifyCandidate(fasilitasTinggi) &&
            fasilitasTinggi.status == DataStatus::Invalid,
        "T10-123", "fasilitas -1 dan 101 menjadi INVALID");

    Candidate kapasitasRendah = dasar();
    kapasitasRendah.kapasitas_orang = -1;
    Candidate kapasitasTinggi = dasar();
    kapasitasTinggi.kapasitas_orang = 61;
    cek(!classifyCandidate(kapasitasRendah) &&
            kapasitasRendah.status == DataStatus::Invalid &&
            !classifyCandidate(kapasitasTinggi) &&
            kapasitasTinggi.status == DataStatus::Invalid,
        "T10-124", "kapasitas -1 dan 61 menjadi INVALID");

    Candidate prioritasRendah = dasar();
    prioritasRendah.prioritas_level = -1;
    Candidate prioritasTinggi = dasar();
    prioritasTinggi.prioritas_level = 5;
    cek(!classifyCandidate(prioritasRendah) &&
            prioritasRendah.status == DataStatus::Invalid &&
            !classifyCandidate(prioritasTinggi) &&
            prioritasTinggi.status == DataStatus::Invalid,
        "T10-125", "prioritas -1 dan 5 menjadi INVALID");

    Candidate campur = dasar();
    campur.slot_tersedia = 13;
    campur.kesesuaian_waktu = kMissingDouble;
    const bool campurValid = classifyCandidate(campur);
    cek(!campurValid && campur.status == DataStatus::Invalid &&
            memuat(campur.alasan_status, "INVALID") &&
            memuat(campur.alasan_status, "DATA_INCOMPLETE"),
        "T10-126", "INVALID diprioritaskan dan alasan DATA_INCOMPLETE tetap dicatat");

    Candidate batasA = dasar();
    batasA.slot_tersedia = 0;
    batasA.kesesuaian_waktu = 0.0;
    batasA.durasi_jam = 0.1;
    batasA.kesesuaian_fasilitas = 0.0;
    batasA.kapasitas_orang = 0;
    batasA.prioritas_level = 0;
    Candidate batasB = dasar();
    batasB.slot_tersedia = 12;
    batasB.kesesuaian_waktu = 100.0;
    batasB.durasi_jam = 8.0;
    batasB.kesesuaian_fasilitas = 100.0;
    batasB.kapasitas_orang = 60;
    batasB.prioritas_level = 4;
    const bool batasAValid = classifyCandidate(batasA);
    const bool batasBValid = classifyCandidate(batasB);
    cek(batasAValid && batasBValid && batasA.status == DataStatus::Valid &&
            batasB.status == DataStatus::Valid,
        "T10-127", "nilai batas bawah dan atas yang sah diterima sebagai VALID");

    LinkedList fixture;
    const LoadResult tepi = loadCsv("tests/fixtures/csv_edge_cases.csv", fixture);
    const Node* inc = cariNode(fixture, "LAB-003");
    const Node* inv = cariNode(fixture, "LAB-004");
    cek(tepi.fileOpened && tepi.headerValid && tepi.dataLines == 7 &&
            tepi.loaded == 4 && tepi.rejected == 3 &&
            tepi.insertedValid == 2 && tepi.insertedIncomplete == 1 &&
            tepi.insertedInvalid == 1 && fixture.count() == 4 &&
            inv != nullptr && inv->data.status == DataStatus::Invalid,
        "T10-128", "fixture tepi: valid/incomplete/invalid dihitung, baris rusak ditolak");
    cek(inc != nullptr && inc->data.status == DataStatus::DataIncomplete &&
            isMissing(inc->data.slot_tersedia) && !isMissing(0),
        "T10-129", "token kosong CSV menjadi DATA_INCOMPLETE dengan sentinel, bukan nol");

    bool adaDuplikat = false;
    for (const LoadIssue& issue : tepi.issues) {
        if (memuat(issue.message, "duplikat")) {
            adaDuplikat = true;
        }
    }
    cek(adaDuplikat, "T10-130", "ID duplikat pada CSV ditolak dan dilaporkan");
}

void ujiM1() {
    std::cout << "\n== T10 modul M1 ==\n";
    cek(dekat(konversiSlotBenefit(0, 0, 12), 0.0) &&
            dekat(konversiSlotBenefit(12, 0, 12), 100.0) &&
            dekat(konversiSlotBenefit(3, 0, 12), 25.0) &&
            dekat(konversiWaktuBenefit(0, 0, 100), 0.0) &&
            dekat(konversiWaktuBenefit(100, 0, 100), 100.0) &&
            dekat(konversiWaktuBenefit(25, 0, 100), 25.0) &&
            dekat(konversiDurasiCost(0.5, 0.5, 8), 100.0) &&
            dekat(konversiDurasiCost(8, 0.5, 8), 0.0) &&
            dekat(konversiDurasiCost(4.25, 0.5, 8), 50.0),
        "T10-140", "konversi BENEFIT dan COST M1 sesuai rumus");

    cek(dekat(konversiSlotBenefit(6, 6, 6), 50.0) &&
            dekat(konversiWaktuBenefit(50, 50, 50), 50.0) &&
            dekat(konversiDurasiCost(2, 2, 2), 50.0),
        "T10-141", "max==min setiap indikator M1 menghasilkan 50");

    std::vector<Candidate> campur;
    campur.push_back(buat("A", 0, 0.0, 8.0, 50, 20, 2));
    campur.push_back(buat("B", 12, 100.0, 0.5, 50, 20, 2));
    Candidate invalid = buat("C", 13, 120.0, 0.0, 50, 20, 2);
    Candidate incomplete = dasar();
    incomplete.id = "D";
    incomplete.slot_tersedia = kMissingInt;
    incomplete.kesesuaian_waktu = kMissingDouble;
    incomplete.durasi_jam = kMissingDouble;
    classifyCandidate(incomplete);
    campur.push_back(invalid);
    campur.push_back(incomplete);
    M1Bounds batasCampur;
    const int dihitungCampur = hitungM1Semua(campur, &batasCampur);
    cek(dihitungCampur == 2 && batasCampur.adaData &&
            batasCampur.slotMin == 0 && batasCampur.slotMax == 12 &&
            dekat(batasCampur.waktuMin, 0.0) &&
            dekat(batasCampur.waktuMax, 100.0) &&
            dekat(batasCampur.durasiMin, 0.5) &&
            dekat(batasCampur.durasiMax, 8.0),
        "T10-142", "batas M1 hanya memakai record VALID");

    std::vector<Candidate> manual;
    manual.push_back(buat("A", 0, 0.0, 8.0, 50, 20, 2));
    manual.push_back(buat("B", 12, 100.0, 0.5, 50, 20, 2));
    manual.push_back(buat("C", 6, 50.0, 4.25, 50, 20, 2));
    manual.push_back(buat("D", 3, 25.0, 6.5, 50, 20, 2));
    const int jumlahManual = hitungM1Semua(manual);
    const Candidate* mA = cariVec(manual, "A");
    const Candidate* mB = cariVec(manual, "B");
    const Candidate* mC = cariVec(manual, "C");
    const Candidate* mD = cariVec(manual, "D");
    cek(jumlahManual == 4 && mA != nullptr && dekat(mA->m1, 0.0) &&
            mB != nullptr && dekat(mB->m1, 100.0) &&
            mC != nullptr && dekat(mC->m1, 50.0) &&
            mD != nullptr && dekat(mD->m1, 24.0),
        "T10-143", "agregasi M1 manual A=0, B=100, C=50, D=24");

    LinkedList list;
    loadCsv("data/dataset_synthetic.csv", list);
    std::vector<Candidate> data = keVector(list);
    hitungM1Semua(data);
    const Candidate* d1 = cariVec(data, "LAB-001");
    const Candidate* d2 = cariVec(data, "LAB-002");
    const Candidate* d3 = cariVec(data, "LAB-003");
    cek(d1 != nullptr && dekat(d1->m1, 98.6666666666667, 1e-6) &&
            d2 != nullptr && dekat(d2->m1, 3.6, 1e-6) &&
            d3 != nullptr && dekat(d3->m1, 57.8333333333333, 1e-6),
        "T10-144", "M1 dataset: LAB-001=98.6667, LAB-002=3.6, LAB-003=57.8333");

    cek(d1 != nullptr && dekat(d1->s_durasi, 93.3333333333333, 1e-6) &&
            !dekat(d1->s_durasi, 93.33, 1e-12),
        "T10-145", "presisi internal M1 tidak dibulatkan sebelum agregasi");

    std::vector<Candidate> kosong;
    M1Bounds batasKosong;
    cek(hitungM1Semua(kosong, &batasKosong) == 0 && !batasKosong.adaData,
        "T10-146", "dataset M1 kosong dihitung 0 tanpa crash");

    Candidate satu = buat("S", 5, 50.0, 2.0, 50, 20, 2);
    std::vector<Candidate> satuData;
    satuData.push_back(satu);
    hitungM1Semua(satuData);
    cek(dekat(satuData[0].m1, 50.0),
        "T10-147", "satu record M1 menghasilkan 50 untuk semua indikator");
}

void ujiM2() {
    std::cout << "\n== T10 modul M2 ==\n";
    cek(ordinalPrioritas(0) == 0 && ordinalPrioritas(1) == 25 &&
            ordinalPrioritas(2) == 50 && ordinalPrioritas(3) == 75 &&
            ordinalPrioritas(4) == 100 && ordinalPrioritas(-1) == kMissingInt &&
            ordinalPrioritas(5) == kMissingInt,
        "T10-150", "ordinal prioritas 0-4 = 0/25/50/75/100; di luar rentang sentinel");

    cek(dekat(konversiFasilitasBenefit(0, 0, 100), 0.0) &&
            dekat(konversiFasilitasBenefit(100, 0, 100), 100.0) &&
            dekat(konversiFasilitasBenefit(25, 0, 100), 25.0) &&
            dekat(konversiKapasitasBenefit(0, 0, 60), 0.0) &&
            dekat(konversiKapasitasBenefit(60, 0, 60), 100.0) &&
            dekat(konversiKapasitasBenefit(15, 0, 60), 25.0) &&
            dekat(konversiPrioritasUrgency(2, 0, 100), 50.0) &&
            dekat(konversiPrioritasUrgency(1, 25, 75), 0.0) &&
            dekat(konversiPrioritasUrgency(3, 25, 75), 100.0),
        "T10-151", "konversi fasilitas, kapasitas, dan URGENCY M2 sesuai rumus");

    cek(dekat(konversiFasilitasBenefit(50, 50, 50), 50.0) &&
            dekat(konversiKapasitasBenefit(20, 20, 20), 50.0) &&
            dekat(konversiPrioritasUrgency(2, 50, 50), 50.0),
        "T10-152", "max==min setiap indikator M2 menghasilkan 50");

    std::vector<Candidate> campur;
    campur.push_back(buat("A", 5, 50.0, 2.0, 0.0, 0, 0));
    campur.push_back(buat("B", 5, 50.0, 2.0, 100.0, 60, 4));
    Candidate invalid = buat("C", 5, 50.0, 2.0, 101.0, 61, 5);
    Candidate incomplete = dasar();
    incomplete.id = "D";
    incomplete.kesesuaian_fasilitas = kMissingDouble;
    incomplete.kapasitas_orang = kMissingInt;
    incomplete.prioritas_level = kMissingInt;
    classifyCandidate(incomplete);
    campur.push_back(invalid);
    campur.push_back(incomplete);
    M2Bounds batasCampur;
    const int dihitungCampur = hitungM2Semua(campur, &batasCampur);
    cek(dihitungCampur == 2 && batasCampur.adaData &&
            dekat(batasCampur.fasilitasMin, 0.0) &&
            dekat(batasCampur.fasilitasMax, 100.0) &&
            batasCampur.kapasitasMin == 0 && batasCampur.kapasitasMax == 60 &&
            batasCampur.prioritasOrdinalMin == 0 &&
            batasCampur.prioritasOrdinalMax == 100,
        "T10-153", "batas M2 hanya memakai record VALID");

    std::vector<Candidate> manual;
    manual.push_back(buat("A", 5, 50.0, 2.0, 0.0, 0, 0));
    manual.push_back(buat("B", 5, 50.0, 2.0, 100.0, 60, 4));
    manual.push_back(buat("C", 5, 50.0, 2.0, 50.0, 30, 2));
    manual.push_back(buat("D", 5, 50.0, 2.0, 100.0, 60, 0));
    manual.push_back(buat("E", 5, 50.0, 2.0, 0.0, 0, 4));
    const int jumlahManual = hitungM2Semua(manual);
    const Candidate* mA = cariVec(manual, "A");
    const Candidate* mB = cariVec(manual, "B");
    const Candidate* mC = cariVec(manual, "C");
    const Candidate* mD = cariVec(manual, "D");
    const Candidate* mE = cariVec(manual, "E");
    cek(jumlahManual == 5 && mA != nullptr && dekat(mA->m2, 0.0) &&
            mB != nullptr && dekat(mB->m2, 100.0) &&
            mC != nullptr && dekat(mC->m2, 50.0) &&
            mD != nullptr && dekat(mD->m2, 80.0) &&
            mE != nullptr && dekat(mE->m2, 20.0),
        "T10-154", "agregasi M2 manual A=0, B=100, C=50, D=80, E=20");

    LinkedList list;
    loadCsv("data/dataset_synthetic.csv", list);
    std::vector<Candidate> data = keVector(list);
    hitungM2Semua(data);
    const Candidate* d1 = cariVec(data, "LAB-001");
    const Candidate* d2 = cariVec(data, "LAB-002");
    const Candidate* d3 = cariVec(data, "LAB-003");
    cek(d1 != nullptr && dekat(d1->m2, 99.1, 1e-6) &&
            d2 != nullptr && dekat(d2->m2, 14.0, 1e-6) &&
            d3 != nullptr && dekat(d3->m2, 68.4615384615385, 1e-6),
        "T10-155", "M2 dataset: LAB-001=99.1, LAB-002=14, LAB-003=68.4615");

    cek(d3 != nullptr && dekat(d3->s_kapasitas, 38.4615384615385, 1e-6) &&
            !dekat(d3->s_kapasitas, 38.46, 1e-12),
        "T10-156", "presisi internal M2 tidak dibulatkan sebelum agregasi");

    std::vector<Candidate> kosong;
    M2Bounds batasKosong;
    cek(hitungM2Semua(kosong, &batasKosong) == 0 && !batasKosong.adaData,
        "T10-157", "dataset M2 kosong dihitung 0 tanpa crash");

    Candidate satu = buat("S", 5, 50.0, 2.0, 50.0, 20, 2);
    std::vector<Candidate> satuData;
    satuData.push_back(satu);
    hitungM2Semua(satuData);
    cek(dekat(satuData[0].m2, 50.0),
        "T10-158", "satu record M2 menghasilkan 50 untuk semua indikator");
}

void ujiSkorAkhir() {
    std::cout << "\n== T10 formula skor akhir ==\n";
    LinkedList list;
    loadCsv("data/dataset_synthetic.csv", list);
    const ScoringStats stats = hitungSkorAkhir(list);
    bool formulaSah = true;
    bool rentangSah = true;
    const Node* p = list.head();
    while (p != nullptr) {
        if (!dekat(p->data.skor_akhir,
                   0.5 * p->data.m1 + 0.5 * p->data.m2, 1e-12)) {
            formulaSah = false;
        }
        if (p->data.skor_akhir < 0.0 || p->data.skor_akhir > 100.0) {
            rentangSah = false;
        }
        p = p->next;
    }
    cek(stats.total == 30 && stats.valid == 30 && stats.dihitung == 30 &&
            stats.adaDataValid && formulaSah && rentangSah,
        "T10-160", "30 record VALID dihitung, S=0.50*M1+0.50*M2, rentang 0-100");

    std::vector<double> sebelum;
    p = list.head();
    while (p != nullptr) {
        sebelum.push_back(p->data.skor_akhir);
        p = p->next;
    }
    hitungSkorAkhir(list);
    bool idempoten = true;
    std::size_t indeks = 0;
    p = list.head();
    while (p != nullptr && indeks < sebelum.size()) {
        if (!dekat(p->data.skor_akhir, sebelum[indeks], 1e-12)) {
            idempoten = false;
        }
        p = p->next;
        ++indeks;
    }
    cek(idempoten, "T10-161", "perhitungan skor akhir idempoten");

    const Node* d1 = cariNode(list, "LAB-001");
    const Node* d2 = cariNode(list, "LAB-002");
    const Node* d3 = cariNode(list, "LAB-003");
    cek(d1 != nullptr && dekat(d1->data.skor_akhir, 98.8833333333333, 1e-6) &&
            d2 != nullptr && dekat(d2->data.skor_akhir, 8.8, 1e-6) &&
            d3 != nullptr && dekat(d3->data.skor_akhir, 63.1474358974359, 1e-6),
        "T10-162", "S dataset: LAB-001=98.8833, LAB-002=8.8, LAB-003=63.1474");

    LinkedList campur;
    campur.insertBack(buat("OK-1", 5, 80.0, 2.0, 70.0, 20, 2));
    campur.insertBack(buat("INC-1", 5, 80.0, 2.0, 70.0, 20, 2));
    campur.insertBack(buat("INV-1", 13, 80.0, 2.0, 70.0, 20, 2));
    Node* incNode = campur.findById("INC-1");
    if (incNode != nullptr) {
        incNode->data.kesesuaian_waktu = kMissingDouble;
        classifyCandidate(incNode->data);
    }
    const ScoringStats statsCampur = hitungSkorAkhir(campur);
    const Node* okNode = cariNode(campur, "OK-1");
    const Node* incCari = cariNode(campur, "INC-1");
    const Node* invCari = cariNode(campur, "INV-1");
    cek(statsCampur.total == 3 && statsCampur.valid == 1 &&
            statsCampur.dihitung == 1 && okNode != nullptr &&
            okNode->data.skor_akhir > 0.0 && incCari != nullptr &&
            dekat(incCari->data.skor_akhir, 0.0) &&
            !incCari->data.alasan_status.empty() && invCari != nullptr &&
            dekat(invCari->data.skor_akhir, 0.0) &&
            !invCari->data.alasan_status.empty(),
        "T10-163", "campuran status: hanya VALID diberi skor, lainnya nol beralasan");

    LinkedList kosong;
    const ScoringStats statsKosong = hitungSkorAkhir(kosong);
    cek(statsKosong.total == 0 && statsKosong.valid == 0 &&
            statsKosong.dihitung == 0 && !statsKosong.adaDataValid,
        "T10-164", "list kosong: skor akhir tidak dihitung dan tidak crash");

    LinkedList seragam;
    const LoadResult muatSeragam = loadCsv("tests/fixtures/csv_uniform_30.csv", seragam);
    hitungSkorAkhir(seragam);
    bool semuaLimaPuluh = muatSeragam.loaded == 30;
    p = seragam.head();
    while (p != nullptr) {
        if (!dekat(p->data.m1, 50.0) || !dekat(p->data.m2, 50.0) ||
            !dekat(p->data.skor_akhir, 50.0)) {
            semuaLimaPuluh = false;
        }
        p = p->next;
    }
    cek(semuaLimaPuluh, "T10-165", "max==min seragam 30 record: M1=M2=S=50");

    LinkedList sisa;
    sisa.insertBack(buat("VALID-1", 6, 50.0, 2.0, 50.0, 20, 2));
    sisa.insertBack(buat("INV-2", 13, 50.0, 2.0, 50.0, 20, 2));
    Node* v = sisa.findById("VALID-1");
    Node* iv = sisa.findById("INV-2");
    if (v != nullptr) {
        v->data.skor_akhir = 999.0;
        v->data.m1 = 999.0;
    }
    if (iv != nullptr) {
        iv->data.skor_akhir = 999.0;
    }
    hitungSkorAkhir(sisa);
    cek(v != nullptr && dekat(v->data.skor_akhir, 50.0) &&
            iv != nullptr && dekat(iv->data.skor_akhir, 0.0),
        "T10-166", "skor lama dibersihkan sebelum perhitungan ulang");
}

void ujiSorting() {
    std::cout << "\n== T10 sorting manual ==\n";
    std::vector<Candidate> kosong;
    selectionSortByScore(kosong);
    std::vector<Candidate> satu;
    satu.push_back(buat("S", 6, 50.0, 2.0, 50.0, 20, 2));
    selectionSortByScore(satu);
    cek(kosong.empty() && satu.size() == 1 && satu[0].id == "S",
        "T10-170", "Selection Sort menangani data kosong dan satu elemen");

    std::vector<Candidate> data;
    Candidate b = buat("B", 6, 50.0, 2.0, 50.0, 20, 2);
    b.skor_akhir = 50.0;
    Candidate c = buat("C", 6, 50.0, 2.0, 50.0, 20, 2);
    c.skor_akhir = 70.0;
    Candidate a = buat("A", 6, 50.0, 2.0, 50.0, 20, 2);
    a.skor_akhir = 70.0;
    Candidate d = buat("D", 6, 50.0, 2.0, 50.0, 20, 2);
    d.skor_akhir = 30.0;
    data.push_back(b);
    data.push_back(c);
    data.push_back(a);
    data.push_back(d);
    selectionSortByScore(data);
    cek(data.size() == 4 && data[0].id == "A" && data[1].id == "C" &&
            data[2].id == "B" && data[3].id == "D",
        "T10-171", "skor menurun dan tie-break ID menaik (A,C,B,D)");

    std::vector<Candidate> utuh;
    Candidate q = buat("Q", 6, 50.0, 2.0, 50.0, 20, 2);
    q.nama_lab = "Nama Q";
    q.skor_akhir = 10.0;
    Candidate r = buat("R", 6, 50.0, 2.0, 50.0, 20, 2);
    r.nama_lab = "Nama R";
    r.skor_akhir = 90.0;
    utuh.push_back(q);
    utuh.push_back(r);
    selectionSortByScore(utuh);
    cek(utuh[0].id == "R" && utuh[0].nama_lab == "Nama R" &&
            utuh[1].id == "Q" && utuh[1].nama_lab == "Nama Q",
        "T10-172", "seluruh record ikut berpindah saat pertukaran");

    std::vector<Candidate> prioritas;
    Candidate p1 = buat("P1", 6, 80.0, 2.0, 50.0, 20, 2);
    Candidate p2 = buat("P2", 6, 10.0, 2.0, 50.0, 20, 4);
    Candidate p3 = buat("P3", 6, 90.0, 2.0, 50.0, 20, 4);
    prioritas.push_back(p1);
    prioritas.push_back(p2);
    prioritas.push_back(p3);
    selectionSortByPriority(prioritas);
    cek(prioritas.size() == 3 && prioritas[0].id == "P3" &&
            prioritas[1].id == "P2" && prioritas[2].id == "P1",
        "T10-173", "sorting prioritas: level turun, waktu turun, ID naik");

    LinkedList list;
    loadCsv("data/dataset_synthetic.csv", list);
    hitungSkorAkhir(list);
    const RankingResult ranking = buildRankingByScore(list);
    bool urut = ranking.adaData && ranking.peringkat.size() == 30;
    for (std::size_t i = 0; i + 1 < ranking.peringkat.size(); ++i) {
        if (ranking.peringkat[i].skor_akhir <
            ranking.peringkat[i + 1].skor_akhir - 1e-9) {
            urut = false;
        }
        if (dekat(ranking.peringkat[i].skor_akhir,
                  ranking.peringkat[i + 1].skor_akhir, 1e-12) &&
            ranking.peringkat[i].id > ranking.peringkat[i + 1].id) {
            urut = false;
        }
    }
    bool tieSah = false;
    int pos28 = -1;
    int pos29 = -1;
    for (std::size_t i = 0; i < ranking.peringkat.size(); ++i) {
        if (ranking.peringkat[i].id == "LAB-028") {
            pos28 = static_cast<int>(i);
        }
        if (ranking.peringkat[i].id == "LAB-029") {
            pos29 = static_cast<int>(i);
        }
    }
    if (pos28 >= 0 && pos29 > pos28) {
        tieSah = true;
    }
    cek(urut && ranking.totalValid == 30 && ranking.totalDiabaikan == 0 &&
            !ranking.peringkat.empty() && ranking.peringkat[0].id == "LAB-001" &&
            tieSah,
        "T10-174", "ranking dataset 30 valid, terurut, LAB-001 teratas, tie 028<029");
}

void ujiSearching() {
    std::cout << "\n== T10 searching manual ==\n";
    LinkedList list;
    list.insertBack(buat("A", 6, 50.0, 2.0, 50.0, 20, 2));
    list.insertBack(buat("B", 6, 50.0, 2.0, 50.0, 20, 2));
    list.insertBack(buat("C", 6, 50.0, 2.0, 50.0, 20, 2));
    const Node* awal = linearSearchById(list, "A");
    const Node* tengah = linearSearchById(list, "B");
    const Node* akhir = linearSearchById(list, "C");
    cek(awal != nullptr && awal->data.id == "A" && tengah != nullptr &&
            tengah->data.id == "B" && akhir != nullptr &&
            akhir->data.id == "C",
        "T10-180", "Linear Search ID menemukan awal, tengah, dan akhir");

    LinkedList kosong;
    cek(linearSearchById(list, "Z") == nullptr &&
            linearSearchById(kosong, "A") == nullptr,
        "T10-181", "Linear Search ID: tidak ditemukan dan list kosong -> nullptr");

    LinkedList listLab;
    listLab.insertBack(buat("L1", 6, 50.0, 2.0, 50.0, 20, 2));
    Node* ubah = listLab.findById("L1");
    if (ubah != nullptr) {
        ubah->data.nama_lab = "Lab Robotika";
    }
    const Node* hasilLab = linearSearchByLab(listLab, "lab robotika");
    cek(hasilLab != nullptr && hasilLab->data.id == "L1",
        "T10-182", "Linear Search nama lab tidak peka huruf besar/kecil");

    cek(linearSearchByLab(listLab, "Lab Tidak Ada") == nullptr &&
            linearSearchByLab(kosong, "Lab Robotika") == nullptr,
        "T10-183", "Linear Search nama lab: tidak ditemukan dan list kosong");

    LinkedList dup;
    Candidate d1 = buat("D1", 6, 50.0, 2.0, 50.0, 20, 2);
    d1.nama_lab = "Lab Sama";
    Candidate d2 = buat("D2", 6, 50.0, 2.0, 50.0, 20, 2);
    d2.nama_lab = "Lab Sama";
    dup.insertBack(d1);
    dup.insertBack(d2);
    const Node* pertama = linearSearchByLab(dup, "Lab Sama");
    cek(pertama != nullptr && pertama->data.id == "D1",
        "T10-184", "nama lab duplikat mengembalikan kemunculan pertama");
}

void ujiPointerList() {
    std::cout << "\n== T10 pointer dan linked list manual ==\n";
    LinkedList list;
    cek(list.empty() && list.count() == 0 && list.head() == nullptr,
        "T10-190", "list kosong: head nullptr dan count 0");

    cek(list.insertBack(buat("A", 6, 50.0, 2.0, 50.0, 20, 2)) &&
            list.insertBack(buat("B", 6, 50.0, 2.0, 50.0, 20, 2)) &&
            list.insertBack(buat("C", 6, 50.0, 2.0, 50.0, 20, 2)) &&
            list.count() == 3,
        "T10-191", "insertBack tiga record menambah count ke 3");

    Node* first = list.head();
    Node* second = first != nullptr ? first->next : nullptr;
    Node* third = second != nullptr ? second->next : nullptr;
    cek(first != nullptr && first->data.id == "A" && second != nullptr &&
            second->data.id == "B" && third != nullptr &&
            third->data.id == "C" && third->next == nullptr &&
            first->next == second && second->next == third,
        "T10-192", "rantai pointer head->next->next->nullptr nyata dan benar");

    LinkedList depan;
    depan.insertFront(buat("F1", 6, 50.0, 2.0, 50.0, 20, 2));
    depan.insertFront(buat("F2", 6, 50.0, 2.0, 50.0, 20, 2));
    cek(depan.count() == 2 && depan.head() != nullptr &&
            depan.head()->data.id == "F2" &&
            depan.head()->next != nullptr &&
            depan.head()->next->data.id == "F1",
        "T10-193", "insertFront menambah di depan dengan urutan benar");

    LinkedList dup;
    const Candidate a = buat("A", 6, 50.0, 2.0, 50.0, 20, 2);
    cek(dup.insertBack(a) && !dup.insertBack(a) && !dup.insertFront(a) &&
            !dup.insertBack(buat("", 6, 50.0, 2.0, 50.0, 20, 2)) &&
            dup.count() == 1,
        "T10-194", "ID duplikat dan ID kosong ditolak");

    Node* found = dup.findById("A");
    cek(found != nullptr && found == dup.head() && dup.containsId("A") &&
            dup.findById("Z") == nullptr && !dup.containsId("Z"),
        "T10-195", "findById mengembalikan pointer node yang sama, missing nullptr");

    Candidate baru = buat("A", 9, 90.0, 1.0, 80.0, 40, 3);
    const bool ubah = dup.updateById("A", baru);
    Candidate idLain = buat("X", 9, 90.0, 1.0, 80.0, 40, 3);
    cek(ubah && dup.head() != nullptr && dup.head()->data.slot_tersedia == 9 &&
            ubah && !dup.updateById("A", idLain) &&
            !dup.updateById("Z", baru),
        "T10-196", "updateById mengubah field, menolak ganti ID dan ID hilang");

    LinkedList hapus;
    hapus.insertBack(buat("A", 6, 50.0, 2.0, 50.0, 20, 2));
    hapus.insertBack(buat("B", 6, 50.0, 2.0, 50.0, 20, 2));
    hapus.insertBack(buat("C", 6, 50.0, 2.0, 50.0, 20, 2));
    const bool hapusDepan = hapus.removeFront();
    const bool hapusTengah = hapus.removeById("B");
    const bool hapusBelakang = hapus.removeBack();
    cek(hapusDepan && hapusTengah && hapusBelakang && hapus.count() == 0 &&
            hapus.empty() && !hapus.removeById("Z") && !hapus.removeFront() &&
            !hapus.removeBack(),
        "T10-197", "hapus depan/tengah/belakang dan operasi pada list kosong");

    LinkedList at;
    at.insertBack(buat("A", 6, 50.0, 2.0, 50.0, 20, 2));
    at.insertBack(buat("C", 6, 50.0, 2.0, 50.0, 20, 2));
    const bool sisip = at.insertAt(1, buat("B", 6, 50.0, 2.0, 50.0, 20, 2));
    cek(sisip && at.count() == 3 && at.indexOf("A") == 0 &&
            at.indexOf("B") == 1 && at.indexOf("C") == 2 && at.indexOf("Z") == -1 &&
            !at.insertAt(99, buat("Z", 6, 50.0, 2.0, 50.0, 20, 2)),
        "T10-198", "insertAt dan indexOf bekerja serta menolak posisi luar batas");

    LinkedList lain;
    lain.insertBack(buat("X", 6, 50.0, 2.0, 50.0, 20, 2));
    at.swap(lain);
    cek(at.count() == 1 && at.head() != nullptr && at.head()->data.id == "X" &&
            lain.count() == 3 && lain.head() != nullptr &&
            lain.head()->data.id == "A",
        "T10-199", "swap menukar kepemilikan list tanpa salinan");

    std::ostringstream jejak;
    LinkedList tiga;
    tiga.insertBack(buat("A", 6, 50.0, 2.0, 50.0, 20, 2));
    tiga.insertBack(buat("B", 6, 50.0, 2.0, 50.0, 20, 2));
    tiga.insertBack(buat("C", 6, 50.0, 2.0, 50.0, 20, 2));
    buildRankingByPriority(tiga, &jejak);
    const std::string logJejak = jejak.str();
    cek(jumlahSub(logJejak, "[masuk ]") == jumlahSub(logJejak, "[keluar]") &&
            memuat(logJejak, "kumpulkanNodeRekursif") &&
            memuat(logJejak, "depth=3"),
        "T10-200", "call stack rekursif tercatat seimbang hingga depth=3");
}

void ujiStack() {
    std::cout << "\n== T10 stack LIFO manual ==\n";
    ActionStack stack;
    Aksi a;
    a.id_target = "A";
    Aksi b;
    b.id_target = "B";
    Aksi c;
    c.id_target = "C";
    cek(stack.kosong() && stack.ukuran() == 0 && stack.peek() == nullptr &&
            stack.dariAtas(0) == nullptr,
        "T10-210", "stack baru kosong, peek dan dariAtas aman");
    cek(!stack.pop(a), "T10-211", "pop pada stack kosong ditolak");

    cek(stack.push(a) && stack.push(b) && stack.push(c),
        "T10-212", "push A, B, C berhasil");
    const Aksi* atas = stack.peek();
    Aksi keluar;
    const bool popC = stack.pop(keluar) && keluar.id_target == "C";
    const bool popB = stack.pop(keluar) && keluar.id_target == "B";
    const bool popA = stack.pop(keluar) && keluar.id_target == "A";
    cek(atas != nullptr && atas->id_target == "C" && stack.kosong() &&
            popC && popB && popA,
        "T10-213", "urutan pop C, B, A membuktikan LIFO");

    ActionStack penuh;
    for (int i = 0; i < ActionStack::kKapasitas; ++i) {
        Aksi isi;
        isi.id_target = "S" + std::to_string(i);
        penuh.push(isi);
    }
    Aksi lebih;
    lebih.id_target = "LEBIH";
    cek(penuh.ukuran() == ActionStack::kKapasitas && penuh.penuh() &&
            !penuh.push(lebih) && penuh.ukuran() == ActionStack::kKapasitas,
        "T10-214", "kapasitas 100 penuh dan push ke-101 ditolak");

    ActionStack urut;
    urut.push(a);
    urut.push(b);
    const Aksi* teratas = urut.dariAtas(0);
    const Aksi* kedua = urut.dariAtas(1);
    urut.clear();
    cek(teratas != nullptr && teratas->id_target == "B" && kedua != nullptr &&
            kedua->id_target == "A" && urut.kosong() && urut.ukuran() == 0,
        "T10-215", "dariAtas menampilkan urutan LIFO dan clear mengosongkan");
}

void ujiFile() {
    std::cout << "\n== T10 simpan/muat CSV ==\n";
    LinkedList asli;
    const LoadResult awal = loadCsv("data/dataset_synthetic.csv", asli);
    const std::string path = "/tmp/opencode/stage10_roundtrip.csv";
    const SaveResult simpan = simpanCsv(path, asli);
    LinkedList hasil;
    const LoadValidResult muat = muatCsvValid(path, hasil, 30);
    cek(awal.loaded == 30 && simpan.berhasil && simpan.barisDitulis == 30 &&
            muat.berhasil && muat.issues.empty() && samaList(asli, hasil),
        "T10-220", "round-trip 30 record: seluruh field identik");

    std::ifstream cekHeader(path);
    std::string header;
    std::getline(cekHeader, header);
    cek(header == kHeader, "T10-221", "header CSV hasil simpan sesuai format 12 kolom");

    LinkedList escapeAsli;
    Candidate esc = buat("ESC-1", 6, 50.0, 2.0, 50.0, 20, 2);
    esc.nama_lab = "Lab, \"Kutip\"";
    esc.pemohon = "Tim, A \"B\"";
    escapeAsli.insertBack(esc);
    const std::string pathEsc = "/tmp/opencode/stage10_escape.csv";
    LinkedList escapeHasil;
    const bool simpanEsc = simpanCsv(pathEsc, escapeAsli).berhasil;
    const LoadValidResult muatEsc = muatCsvValid(pathEsc, escapeHasil, 1);
    cek(simpanEsc && muatEsc.berhasil && escapeHasil.head() != nullptr &&
            escapeHasil.head()->data.nama_lab == esc.nama_lab &&
            escapeHasil.head()->data.pemohon == esc.pemohon,
        "T10-222", "escaping koma dan kutip bolak-balik identik");

    LinkedList aktif;
    aktif.insertBack(buat("AKT-1", 6, 50.0, 2.0, 50.0, 20, 2));
    aktif.insertBack(buat("AKT-2", 6, 50.0, 2.0, 50.0, 20, 2));
    aktif.insertBack(buat("AKT-3", 6, 50.0, 2.0, 50.0, 20, 2));
    const std::string kosongPath = "/tmp/opencode/stage10_kosong.csv";
    tulisFile(kosongPath, "");
    const LoadValidResult tidakAda =
        muatCsvValid("/tmp/opencode/stage10_tidak_ada.csv", aktif, 0);
    const LoadValidResult kosong = muatCsvValid(kosongPath, aktif, 0);
    const LoadValidResult headerBuruk =
        muatCsvValid("tests/fixtures/bad_header.csv", aktif, 0);
    cek(!tidakAda.berhasil && !kosong.berhasil && !headerBuruk.berhasil &&
            aktif.count() == 3 && aktif.head() != nullptr &&
            aktif.head()->data.id == "AKT-1",
        "T10-223", "file tidak ada, kosong, atau header salah bersifat transaksional");

    const LoadValidResult tepi =
        muatCsvValid("tests/fixtures/csv_edge_cases.csv", aktif, 0);
    cek(!tepi.berhasil && tepi.rejected >= 1 && tepi.incomplete == 1 &&
            tepi.invalid == 1 && aktif.count() == 3,
        "T10-224", "baris rusak, ID duplikat, INVALID/INCOMPLETE membatalkan muat");

    LinkedList dua;
    dua.insertBack(buat("DUA-1", 6, 50.0, 2.0, 50.0, 20, 2));
    dua.insertBack(buat("DUA-2", 6, 50.0, 2.0, 50.0, 20, 2));
    const std::string pathDua = "/tmp/opencode/stage10_dua.csv";
    simpanCsv(pathDua, dua);
    LinkedList target;
    const LoadValidResult jumlahSalah = muatCsvValid(pathDua, target, 30);
    const LoadValidResult jumlahBebas = muatCsvValid(pathDua, target, 0);
    cek(!jumlahSalah.berhasil && memuat(jumlahSalah.pesan, "diharapkan 30") &&
            jumlahBebas.berhasil && target.count() == 2,
        "T10-225", "mode utama menolak jumlah bukan 30; API umum menerima");

    const SaveResult gagal =
        simpanCsv("/tmp/opencode/stage10_tidak_ada_dir/keluar.csv", aktif);
    cek(!gagal.berhasil && memuat(gagal.pesan, "tidak dapat"),
        "T10-226", "simpan ke path tak dapat ditulis dilaporkan gagal");

    const std::string pathMissing = "/tmp/opencode/stage10_missing.csv";
    tulisFile(pathMissing,
              std::string(kHeader) + "\n" +
                  "MISS-1,Lab,Tim,,NA,NA,NA,NA,NA,SYNTHETIC,42,DATA_INCOMPLETE\n");
    LinkedList missing;
    const LoadResult muatMissing = loadCsv(pathMissing, missing);
    const Node* miss = cariNode(missing, "MISS-1");
    cek(muatMissing.insertedIncomplete == 1 && miss != nullptr &&
            miss->data.status == DataStatus::DataIncomplete &&
            isMissing(miss->data.slot_tersedia) &&
            isMissing(miss->data.kesesuaian_waktu) &&
            isMissing(miss->data.durasi_jam) &&
            isMissing(miss->data.kesesuaian_fasilitas) &&
            isMissing(miss->data.kapasitas_orang) &&
            isMissing(miss->data.prioritas_level),
        "T10-227", "token kosong menjadi DATA_INCOMPLETE dengan sentinel, bukan nol");

    LinkedList presisi;
    Candidate p = buat("PRE-1", 6, 33.3333333333333, 2.123456789012345,
                       66.6666666666667, 20, 2);
    presisi.insertBack(p);
    const std::string pathPresisi = "/tmp/opencode/stage10_presisi.csv";
    simpanCsv(pathPresisi, presisi);
    LinkedList presisiHasil;
    muatCsvValid(pathPresisi, presisiHasil, 1);
    const Node* ph = presisiHasil.head();
    cek(ph != nullptr &&
            dekat(ph->data.kesesuaian_waktu, p.kesesuaian_waktu, 1e-12) &&
            dekat(ph->data.durasi_jam, p.durasi_jam, 1e-12) &&
            dekat(ph->data.kesesuaian_fasilitas, p.kesesuaian_fasilitas, 1e-12),
        "T10-228", "presisi double dipertahankan saat simpan/muat");

    const std::string pathBatas = "/tmp/opencode/stage10_batas.csv";
    tulisFile(pathBatas,
              std::string(kHeader) + "\n" +
                  "B-0,Lab Nol,Tim Nol,0,0,0.1,0,0,0,SYNTHETIC,42,VALID\n" +
                  "B-12,Lab Max,Tim Max,12,100,8,100,60,4,SYNTHETIC,42,VALID\n");
    LinkedList batas;
    const LoadValidResult muatBatas = muatCsvValid(pathBatas, batas, 2);
    cek(muatBatas.berhasil && batas.count() == 2 &&
            batas.head() != nullptr &&
            batas.head()->data.status == DataStatus::Valid &&
            batas.head()->next != nullptr &&
            batas.head()->next->data.status == DataStatus::Valid,
        "T10-229", "nilai batas CSV yang sah diterima sebagai VALID");
}

void ujiAplikasi() {
    std::cout << "\n== T10 aplikasi console ==\n";
    {
        std::istringstream masukan("0\n");
        std::ostringstream keluaran;
        jalankanAplikasi(masukan, keluaran, "data/dataset_synthetic.csv");
        const std::string log = keluaran.str();
        cek(memuat(log, "1. Tampilkan data") && memuat(log, "2. Tambah data") &&
                memuat(log, "3. Ubah data") && memuat(log, "4. Hapus data") &&
                memuat(log, "5. Cari data (Linear Search)") &&
                memuat(log, "6. Hitung skor (M1, M2, S)") &&
                memuat(log, "7. Ranking skor akhir") &&
                memuat(log, "8. Riwayat/Undo aksi") &&
                memuat(log, "9. Simpan CSV") && memuat(log, "10. Muat CSV") &&
                memuat(log, "0. Keluar"),
            "T10-240", "menu menampilkan seluruh pilihan 0-10");
        cek(memuat(log, "Baris data: 30; dimuat: 30; ditolak: 0") &&
                memuat(log, "Status dimuat: VALID=30") &&
                memuat(log, "Data aktif diganti: 30 record"),
            "T10-241", "aplikasi memuat dataset awal 30 record VALID");
    }

    {
        std::ostringstream skrip;
        skrip << "1\n"
              << "5\n1\nLAB-001\n"
              << "5\n2\nlab robotika\n"
              << "2\nLAB-950\nLab Uji\nTim Uji\n5\n80\n2.5\n70\n20\n2\n"
              << "2\nLAB-950\n"
              << "6\n"
              << "7\n"
              << "3\nLAB-950\nLab Ubah\nTim Ubah\n6\n90\n1.5\n80\n30\n3\n"
              << "5\n1\nLAB-950\n"
              << "4\nLAB-950\n"
              << "5\n1\nLAB-950\n"
              << "9\n/tmp/opencode/stage10_app.csv\n"
              << "0\n";
        std::istringstream masukan(skrip.str());
        std::ostringstream keluaran;
        const int kode = jalankanAplikasi(
            masukan, keluaran, "data/dataset_synthetic.csv");
        const std::string log = keluaran.str();
        cek(kode == 0 && memuat(log, "== Data laboratorium ==") &&
                memuat(log, "LAB-001\tLab Komputasi A"),
            "T10-242", "menu 1 menampilkan data aktif");
        cek(memuat(log, "LAB-001\tLab Komputasi A") &&
                memuat(log, "LAB-002\tLab Robotika"),
            "T10-243", "pencarian ID dan nama lab (case-insensitive) berhasil");
        cek(memuat(log, "Record LAB-950 ditambahkan dengan status VALID."),
            "T10-244", "tambah record VALID berhasil");
        cek(memuat(log, "ID sudah ada: LAB-950; operasi dibatalkan."),
            "T10-245", "tambah ID duplikat ditolak");
        cek(memuat(log, "M1 = 0.50*s_slot + 0.30*s_waktu + 0.20*s_durasi") &&
                memuat(log, "M2 = 0.45*s_fasilitas + 0.35*s_kapasitas + 0.20*s_prioritas") &&
                memuat(log, "S  = 0.50*M1 + 0.50*M2") &&
                memuat(log, "Total: 31; VALID: 31; dihitung: 31; tidak masuk ranking: 0") &&
                memuat(log, "Ranking skor akhir (Selection Sort)") &&
                memuat(log, "LAB-950"),
            "T10-246", "hitung skor dan ranking memuat record baru");
        cek(memuat(log, "Record LAB-950 diubah dengan status VALID.") &&
                memuat(log, "LAB-950\tLab Ubah") &&
                memuat(log, "Tim Ubah"),
            "T10-247", "ubah record dan hasil pencarian ikut berubah");
        cek(memuat(log, "Record LAB-950 dihapus. Jumlah data: 30.") &&
                memuat(log, "Data tidak ditemukan.") &&
                memuat(log, "Simpan CSV berhasil: 30 record"),
            "T10-248", "hapus record, cari ulang gagal, dan simpan 30 record");
    }

    {
        std::ostringstream skrip;
        skrip << "2\nLAB-951\nLab Undo\nTim Undo\n5\n80\n2\n70\n20\n2\n"
              << "8\ny\n"
              << "3\nLAB-002\nLab Ubah\nTim Ubah\n6\n90\n1.5\n80\n30\n3\n"
              << "8\ny\n"
              << "5\n1\nLAB-002\n"
              << "4\nLAB-003\n"
              << "8\ny\n"
              << "5\n1\nLAB-003\n"
              << "0\n";
        std::istringstream masukan(skrip.str());
        std::ostringstream keluaran;
        jalankanAplikasi(masukan, keluaran, "data/dataset_synthetic.csv");
        const std::string log = keluaran.str();
        cek(memuat(log, "Undo TAMBAH: record LAB-951 dihapus kembali.") &&
                memuat(log, "Undo UBAH: record LAB-002 dikembalikan") &&
                memuat(log, "LAB-002\tLab Robotika") &&
                memuat(log, "Undo HAPUS: record LAB-003 dikembalikan pada posisi 2.") &&
                memuat(log, "LAB-003\tLab Multimedia"),
            "T10-249", "undo TAMBAH, UBAH, HAPUS mengembalikan data semula");
    }

    {
        std::ostringstream skrip;
        skrip << "2\nLAB-960\n\n\n5\n50\n2\n60\n20\n2\n"
              << "2\nLAB-961\nLab Invalid\nTim\n13\n50\n2\n60\n20\n2\n"
              << "7\n"
              << "0\n";
        std::istringstream masukan(skrip.str());
        std::ostringstream keluaran;
        jalankanAplikasi(masukan, keluaran, "data/dataset_synthetic.csv");
        const std::string log = keluaran.str();
        cek(memuat(log, "Record LAB-960 ditambahkan dengan status DATA_INCOMPLETE.") &&
                memuat(log, "Record LAB-961 ditambahkan dengan status INVALID.") &&
                memuat(log, "Tidak masuk ranking (bukan VALID):") &&
                memuat(log, "LAB-960 [DATA_INCOMPLETE]") &&
                memuat(log, "LAB-961 [INVALID]"),
            "T10-250", "record INCOMPLETE/INVALID ditampilkan dan tidak masuk ranking");
    }

    {
        std::ostringstream skrip;
        skrip << "99\n"
              << "abc\n"
              << "\n"
              << "2\nLAB-970\nLab\nTim\n5\n80\nabc\n"
              << "5\n9\n"
              << "5\n1\n\n"
              << "0\n";
        std::istringstream masukan(skrip.str());
        std::ostringstream keluaran;
        jalankanAplikasi(masukan, keluaran, "data/dataset_synthetic.csv");
        const std::string log = keluaran.str();
        cek(memuat(log, "Pilihan tidak dikenal. Gunakan 0-10.") &&
                memuat(log, "Pilihan harus berupa angka bulat.") &&
                memuat(log, "Pilihan tidak boleh kosong.") &&
                memuat(log, "Input numerik tidak sah; operasi dibatalkan.") &&
                memuat(log, "Pilihan pencarian tidak dikenal.") &&
                memuat(log, "ID tidak boleh kosong."),
            "T10-251", "input salah, kosong, nonangka, dan EOF ditangani");
    }

    {
        std::istringstream masukan("1\n6\n7\n0\n");
        std::ostringstream keluaran;
        jalankanAplikasi(masukan, keluaran,
                         "/tmp/opencode/stage10_tidak_ada_aplikasi.csv");
        const std::string log = keluaran.str();
        cek(memuat(log, "(list kosong)") &&
                memuat(log, "Tidak ada record VALID; skor tidak dihitung (E002).") &&
                memuat(log, "Tidak ada record VALID; ranking kosong (E002)."),
            "T10-252", "list kosong: tampil, skor, dan ranking ditangani");
    }

    {
        std::istringstream masukan("6\n0\n");
        std::ostringstream keluaran;
        jalankanAplikasi(masukan, keluaran, "tests/fixtures/csv_uniform_30.csv");
        const std::string log = keluaran.str();
        cek(memuat(log, "Catatan: slot_tersedia max==min (4)") &&
                memuat(log, "Catatan: ordinal prioritas max==min (50)") &&
                memuat(log, "50.00\t50.00\t50.00\t50.00"),
            "T10-253", "max==min dijelaskan dan skor indikator/skor akhir 50.00");
    }

    {
        std::istringstream eof("2\nLAB-EOF\n");
        std::ostringstream keluaran;
        const int kode = jalankanAplikasi(
            eof, keluaran, "data/dataset_synthetic.csv");
        cek(kode == 0 &&
                memuat(keluaran.str(), "Input berakhir (EOF); keluar dengan aman."),
            "T10-254", "EOF di tengah operasi keluar dengan aman");
    }
}

} // namespace

int main() {
    std::cout << "== Pengujian tahap 10 (fungsional dan algoritma) ==\n";
    ujiDataset();
    ujiValidasi();
    ujiM1();
    ujiM2();
    ujiSkorAkhir();
    ujiSorting();
    ujiSearching();
    ujiPointerList();
    ujiStack();
    ujiFile();
    ujiAplikasi();

    std::cout << "\nRINGKASAN: " << g_lulus << " PASS, " << g_gagal << " FAIL -> "
              << (g_gagal == 0 ? "SEMUA PASS" : "ADA FAIL") << '\n';
    return g_gagal == 0 ? 0 : 1;
}
