#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <system_error>
#include <vector>

namespace {

struct LabProfile {
    std::string nama;
    std::string spesialisasi;
    int kapasitasDasar;
    int slotDasar;
};

struct Skenario {
    std::string nama;
    double durasiDasar;
    int prioritasDasar;
    double modifierFasilitas;
    std::vector<std::string> pemohon;
};

struct Record {
    std::string id;
    std::string namaLab;
    std::string pemohon;
    int slotTersedia;
    double kesesuaianWaktu;
    double durasiJam;
    double kesesuaianFasilitas;
    int kapasitasOrang;
    int prioritasLevel;
    std::string dataOrigin;
    int seed;
    std::string status;
};

int clampInt(int nilai, int bawah, int atas) {
    if (nilai < bawah) return bawah;
    if (nilai > atas) return atas;
    return nilai;
}

double clampDouble(double nilai, double bawah, double atas) {
    if (nilai < bawah) return bawah;
    if (nilai > atas) return atas;
    return nilai;
}

double bulat1(double nilai) {
    return std::round(nilai * 10.0) / 10.0;
}

std::string makeId(int index) {
    std::ostringstream os;
    os << "LAB-" << std::setw(3) << std::setfill('0') << (index + 1);
    return os.str();
}

const std::vector<LabProfile>& daftarLab() {
    static const std::vector<LabProfile> data{
        {"Lab Komputasi A", "komputasi", 56, 10},
        {"Lab Komputasi B", "komputasi", 36, 7},
        {"Lab Jaringan", "jaringan", 24, 5},
        {"Lab Multimedia", "multimedia", 28, 6},
        {"Lab Elektronika", "elektronika", 18, 3},
        {"Lab Robotika", "robotika", 16, 2},
        {"Lab Kimia Dasar", "kimia", 24, 4},
        {"Lab Fisika Terapan", "fisika", 20, 3},
    };
    return data;
}

const std::vector<Skenario>& daftarSkenario() {
    static const std::vector<Skenario> data{
        {"Praktikum Rutin", 2.0, 1, 0.0,
         {"Kelas IF-2A", "Kelas SI-1B", "Kelas Teknik Komputer 3"}},
        {"Praktikum Ujian", 1.5, 4, 4.0,
         {"Ujian Praktikum Basis Data", "Ujian Praktikum Jaringan"}},
        {"Proyek Mahasiswa", 4.0, 2, -3.0,
         {"Tim Proyek Capstone", "Kelompok Tugas Akhir", "Tim Lomba Robotik"}},
        {"Pelatihan", 3.0, 2, 2.0,
         {"Pelatihan Git Dasar", "Workshop IoT"}},
        {"Riset Terjadwal", 5.5, 3, -5.0,
         {"Unit Riset Embedded", "Kelompok Studi Sistem Cerdas"}},
    };
    return data;
}

const std::vector<std::string>& daftarSpesialisasi() {
    static const std::vector<std::string> data{
        "komputasi", "jaringan", "multimedia", "elektronika", "robotika", "kimia", "fisika"};
    return data;
}

Record buatRekaman(int index,
                   const std::string& namaLab,
                   const std::string& pemohon,
                   int slot,
                   double waktu,
                   double durasi,
                   double fasilitas,
                   int kapasitas,
                   int prioritas,
                   int seed) {
    Record r;
    r.id = makeId(index);
    r.namaLab = namaLab;
    r.pemohon = pemohon;
    r.slotTersedia = slot;
    r.kesesuaianWaktu = waktu;
    r.durasiJam = durasi;
    r.kesesuaianFasilitas = fasilitas;
    r.kapasitasOrang = kapasitas;
    r.prioritasLevel = prioritas;
    r.dataOrigin = "SYNTHETIC";
    r.seed = seed;
    r.status = "VALID";
    return r;
}

Record buatAcak(int index, std::mt19937& rng, int seed) {
    const auto& labs = daftarLab();
    const auto& skenarioList = daftarSkenario();
    const auto& spesialisasi = daftarSpesialisasi();

    std::uniform_int_distribution<int> pilihLab(0, static_cast<int>(labs.size()) - 1);
    std::uniform_int_distribution<int> pilihSkenario(0, static_cast<int>(skenarioList.size()) - 1);
    std::uniform_int_distribution<int> pilihSpesialisasi(0, static_cast<int>(spesialisasi.size()) - 1);
    std::uniform_real_distribution<double> peluang(0.0, 1.0);
    std::normal_distribution<double> noise(0.0, 1.0);

    const LabProfile& lab = labs[pilihLab(rng)];
    const Skenario& skenario = skenarioList[pilihSkenario(rng)];

    std::string kebutuhan = spesialisasi[pilihSpesialisasi(rng)];
    bool cocok = (kebutuhan == lab.spesialisasi);
    if (!cocok && peluang(rng) < 0.65) {
        kebutuhan = lab.spesialisasi;
        cocok = true;
    }

    const int prioritas = clampInt(
        skenario.prioritasDasar + static_cast<int>(std::lround(noise(rng) * 0.8)), 0, 4);
    const int slot = clampInt(
        lab.slotDasar + static_cast<int>(std::lround(noise(rng) * 1.2)), 0, 12);
    const int kapasitas = clampInt(
        lab.kapasitasDasar + static_cast<int>(std::lround(noise(rng) * 3.0)), 8, 60);

    const double durasi = clampDouble(skenario.durasiDasar + noise(rng) * 0.8, 0.5, 8.0);

    double dasarFasilitas = 0.0;
    if (cocok) {
        dasarFasilitas = 78.0 + peluang(rng) * 18.0;
    } else {
        dasarFasilitas = 38.0 + peluang(rng) * 30.0;
    }
    const double fasilitas = clampDouble(
        dasarFasilitas + skenario.modifierFasilitas + noise(rng) * 2.0, 0.0, 100.0);

    const double waktu = clampDouble(
        48.0 + slot * 3.2 + prioritas * 2.5 + noise(rng) * 6.0, 0.0, 100.0);

    const auto& poolPemohon = skenario.pemohon;
    std::uniform_int_distribution<int> pilihPemohon(0, static_cast<int>(poolPemohon.size()) - 1);

    return buatRekaman(index,
                       lab.nama,
                       poolPemohon[pilihPemohon(rng)],
                       slot,
                       bulat1(waktu),
                       bulat1(durasi),
                       bulat1(fasilitas),
                       kapasitas,
                       prioritas,
                       seed);
}

bool validasiData(const std::vector<Record>& records, int seed) {
    bool ok = true;
    std::ostringstream masalah;

    if (records.size() != 30) {
        masalah << "jumlah record bukan 30: " << records.size() << "\n";
        ok = false;
    }

    std::set<std::string> ids;
    std::set<std::string> profil;
    bool adaTie = false;

    bool slotMin = false;
    bool slotMax = false;
    bool waktuMin = false;
    bool waktuMax = false;
    bool durasiMin = false;
    bool durasiMax = false;
    bool fasilitasMin = false;
    bool fasilitasMax = false;
    bool kapasitasMin = false;
    bool kapasitasMax = false;
    bool prioritas[5] = {false, false, false, false, false};

    for (std::size_t i = 0; i < records.size(); ++i) {
        const Record& r = records[i];

        if (!ids.insert(r.id).second) {
            masalah << "duplikasi ID: " << r.id << "\n";
            ok = false;
        }
        if (r.id != makeId(static_cast<int>(i))) {
            masalah << "ID tidak berurutan: " << r.id << "\n";
            ok = false;
        }
        if (r.namaLab.empty() || r.pemohon.empty()) {
            masalah << "nama lab/pemohon kosong: " << r.id << "\n";
            ok = false;
        }
        if (r.slotTersedia < 0 || r.slotTersedia > 12) {
            masalah << "slot di luar rentang: " << r.id << "\n";
            ok = false;
        }
        if (r.kesesuaianWaktu < 0.0 || r.kesesuaianWaktu > 100.0) {
            masalah << "kesesuaian waktu di luar rentang: " << r.id << "\n";
            ok = false;
        }
        if (r.durasiJam <= 0.0 || r.durasiJam > 8.0) {
            masalah << "durasi di luar rentang: " << r.id << "\n";
            ok = false;
        }
        if (r.kesesuaianFasilitas < 0.0 || r.kesesuaianFasilitas > 100.0) {
            masalah << "kesesuaian fasilitas di luar rentang: " << r.id << "\n";
            ok = false;
        }
        if (r.kapasitasOrang < 0 || r.kapasitasOrang > 60) {
            masalah << "kapasitas di luar rentang: " << r.id << "\n";
            ok = false;
        }
        if (r.prioritasLevel < 0 || r.prioritasLevel > 4) {
            masalah << "prioritas di luar rentang: " << r.id << "\n";
            ok = false;
        }
        if (r.status != "VALID") {
            masalah << "status bukan VALID: " << r.id << "\n";
            ok = false;
        }
        if (r.dataOrigin != "SYNTHETIC" || r.seed != seed) {
            masalah << "metadata tidak konsisten: " << r.id << "\n";
            ok = false;
        }

        if (r.slotTersedia == 0) slotMin = true;
        if (r.slotTersedia == 12) slotMax = true;
        if (r.kesesuaianWaktu == 0.0) waktuMin = true;
        if (r.kesesuaianWaktu == 100.0) waktuMax = true;
        if (r.durasiJam == 0.5) durasiMin = true;
        if (r.durasiJam == 8.0) durasiMax = true;
        if (r.kesesuaianFasilitas == 0.0) fasilitasMin = true;
        if (r.kesesuaianFasilitas == 100.0) fasilitasMax = true;
        if (r.kapasitasOrang == 8) kapasitasMin = true;
        if (r.kapasitasOrang == 60) kapasitasMax = true;
        prioritas[r.prioritasLevel] = true;

        std::ostringstream kunci;
        kunci << r.slotTersedia << '|'
              << std::fixed << std::setprecision(1)
              << r.kesesuaianWaktu << '|'
              << r.durasiJam << '|'
              << r.kesesuaianFasilitas << '|'
              << r.kapasitasOrang << '|'
              << r.prioritasLevel;
        if (!profil.insert(kunci.str()).second) {
            adaTie = true;
        }
    }

    if (!slotMin || !slotMax) {
        masalah << "batas slot 0/12 tidak lengkap\n";
        ok = false;
    }
    if (!waktuMin || !waktuMax) {
        masalah << "batas waktu 0/100 tidak lengkap\n";
        ok = false;
    }
    if (!durasiMin || !durasiMax) {
        masalah << "batas durasi 0.5/8.0 tidak lengkap\n";
        ok = false;
    }
    if (!fasilitasMin || !fasilitasMax) {
        masalah << "batas fasilitas 0/100 tidak lengkap\n";
        ok = false;
    }
    if (!kapasitasMin || !kapasitasMax) {
        masalah << "batas kapasitas 8/60 tidak lengkap\n";
        ok = false;
    }
    for (int level = 0; level <= 4; ++level) {
        if (!prioritas[level]) {
            masalah << "level prioritas " << level << " tidak ada\n";
            ok = false;
        }
    }
    if (!adaTie) {
        masalah << "tidak ada pasangan tie untuk uji tie-break\n";
        ok = false;
    }

    if (!ok) {
        std::cerr << "FAIL validasi dataset:\n" << masalah.str();
    } else {
        std::cout << "PASS  proses validasi internal\n";
        std::cout << "PASS  30 record, ID unik, rentang & metadata valid\n";
        std::cout << "PASS  edge case lengkap (slot 0/12, waktu 0/100, durasi 0.5/8.0,\n";
        std::cout << "      fasilitas 0/100, kapasitas 8/60, prioritas 0-4)\n";
        std::cout << "PASS  tie-break fixture tersedia (2 record dengan profil indikator sama)\n";
    }
    return ok;
}

void tulisCsv(const std::string& path, const std::vector<Record>& records) {
    std::ofstream out(path);
    if (!out) {
        std::cerr << "FAIL tidak dapat membuka file output: " << path << "\n";
        return;
    }

    out << "id,nama_lab,pemohon,slot_tersedia,kesesuaian_waktu,durasi_jam,"
           "kesesuaian_fasilitas,kapasitas_orang,prioritas_level,"
           "data_origin,seed,status\n";

    for (const Record& r : records) {
        out << r.id << ','
            << r.namaLab << ','
            << r.pemohon << ','
            << r.slotTersedia << ','
            << std::fixed << std::setprecision(1)
            << r.kesesuaianWaktu << ','
            << r.durasiJam << ','
            << r.kesesuaianFasilitas << ','
            << r.kapasitasOrang << ','
            << r.prioritasLevel << ','
            << r.dataOrigin << ','
            << r.seed << ','
            << r.status << '\n';
    }
}

void tampilkanRingkasan(const std::vector<Record>& records, int seed, const std::string& path) {
    int minSlot = 999;
    int maxSlot = -1;
    double minWaktu = 1e9;
    double maxWaktu = -1e9;
    double minDurasi = 1e9;
    double maxDurasi = -1e9;
    double minFasilitas = 1e9;
    double maxFasilitas = -1e9;
    int minKapasitas = 999;
    int maxKapasitas = -1;
    int minPrioritas = 999;
    int maxPrioritas = -1;

    for (const Record& r : records) {
        if (r.slotTersedia < minSlot) minSlot = r.slotTersedia;
        if (r.slotTersedia > maxSlot) maxSlot = r.slotTersedia;
        if (r.kesesuaianWaktu < minWaktu) minWaktu = r.kesesuaianWaktu;
        if (r.kesesuaianWaktu > maxWaktu) maxWaktu = r.kesesuaianWaktu;
        if (r.durasiJam < minDurasi) minDurasi = r.durasiJam;
        if (r.durasiJam > maxDurasi) maxDurasi = r.durasiJam;
        if (r.kesesuaianFasilitas < minFasilitas) minFasilitas = r.kesesuaianFasilitas;
        if (r.kesesuaianFasilitas > maxFasilitas) maxFasilitas = r.kesesuaianFasilitas;
        if (r.kapasitasOrang < minKapasitas) minKapasitas = r.kapasitasOrang;
        if (r.kapasitasOrang > maxKapasitas) maxKapasitas = r.kapasitasOrang;
        if (r.prioritasLevel < minPrioritas) minPrioritas = r.prioritasLevel;
        if (r.prioritasLevel > maxPrioritas) maxPrioritas = r.prioritasLevel;
    }

    std::cout << "PASS  output: " << path << "\n";
    std::cout << "seed=" << seed << " records=" << records.size()
              << " data_origin=SYNTHETIC\n";
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "rentang slot=" << minSlot << ".." << maxSlot
              << " waktu=" << minWaktu << ".." << maxWaktu
              << " durasi=" << minDurasi << ".." << maxDurasi << "\n";
    std::cout << "rentang fasilitas=" << minFasilitas << ".." << maxFasilitas
              << " kapasitas=" << minKapasitas << ".." << maxKapasitas
              << " prioritas=" << minPrioritas << ".." << maxPrioritas << "\n";
}

} // namespace

int main(int argc, char** argv) {
    int seed = 42;
    if (argc > 1) {
        try {
            std::size_t posisi = 0;
            const std::string argumen = argv[1];
            seed = std::stoi(argumen, &posisi);
            if (posisi != argumen.size()) {
                std::cerr << "FAIL argumen seed tidak valid: " << argumen << "\n";
                return 1;
            }
        } catch (const std::exception&) {
            std::cerr << "FAIL argumen seed tidak valid\n";
            return 1;
        }
    }
    if (seed < 0) {
        std::cerr << "FAIL seed harus >= 0\n";
        return 1;
    }

    std::mt19937 rng(static_cast<std::mt19937::result_type>(seed));
    std::vector<Record> records;
    records.reserve(30);

    records.push_back(buatRekaman(0, "Lab Komputasi A", "Ujian Praktikum Basis Data",
                                  12, 100.0, 1.0, 98.0, 60, 4, seed));
    records.push_back(buatRekaman(1, "Lab Robotika", "Tim Proyek Capstone",
                                  0, 12.0, 8.0, 20.0, 8, 1, seed));
    records.push_back(buatRekaman(2, "Lab Multimedia", "Workshop IoT",
                                  6, 65.0, 3.0, 100.0, 28, 2, seed));
    records.push_back(buatRekaman(3, "Lab Kimia Dasar", "Kelas IF-2A",
                                  4, 48.0, 0.5, 0.0, 24, 0, seed));
    records.push_back(buatRekaman(4, "Lab Jaringan", "Unit Riset Embedded",
                                  5, 0.0, 6.5, 55.0, 24, 3, seed));
    records.push_back(buatRekaman(5, "Lab Fisika Terapan", "Kelas SI-1B",
                                  3, 70.0, 2.0, 72.0, 20, 1, seed));

    for (int i = 6; i < 28; ++i) {
        records.push_back(buatAcak(i, rng, seed));
    }

    Record tie = records.back();
    tie.id = makeId(28);
    records.push_back(tie);

    records.push_back(buatAcak(29, rng, seed));

    if (records.size() != 30) {
        std::cerr << "FAIL jumlah record tidak tepat 30\n";
        return 1;
    }

    if (!validasiData(records, seed)) {
        return 1;
    }

    std::error_code ec;
    std::filesystem::create_directories("data", ec);
    if (ec) {
        std::cerr << "FAIL tidak dapat membuat folder data: " << ec.message() << "\n";
        return 1;
    }

    const std::string outputPath = "data/dataset_synthetic.csv";
    tulisCsv(outputPath, records);
    tampilkanRingkasan(records, seed, outputPath);
    return 0;
}
