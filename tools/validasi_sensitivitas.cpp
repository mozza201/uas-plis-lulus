#include "candidate.h"
#include "linked_list.h"
#include "m1.h"
#include "m2.h"
#include "scoring.h"
#include "validation.h"

#include <cmath>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr int kExpectedRecords = 30;
constexpr int kExpectedSeed = 42;

const std::vector<std::string>& headerWajib() {
    static const std::vector<std::string> header{
        "id", "nama_lab", "pemohon", "slot_tersedia", "kesesuaian_waktu",
        "durasi_jam", "kesesuaian_fasilitas", "kapasitas_orang",
        "prioritas_level", "data_origin", "seed", "status"};
    return header;
}

const std::vector<std::string>& labDikenal() {
    static const std::vector<std::string> labs{
        "Lab Komputasi A", "Lab Komputasi B", "Lab Jaringan", "Lab Multimedia",
        "Lab Elektronika", "Lab Robotika", "Lab Kimia Dasar", "Lab Fisika Terapan"};
    return labs;
}

std::string trim(const std::string& text) {
    std::size_t awal = 0;
    while (awal < text.size()) {
        const char ch = text[awal];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        ++awal;
    }
    std::size_t akhir = text.size();
    while (akhir > awal) {
        const char ch = text[akhir - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        --akhir;
    }
    return text.substr(awal, akhir - awal);
}

std::vector<std::string> pecahCsv(const std::string& line) {
    std::vector<std::string> hasil;
    std::string field;
    bool dalamKutip = false;
    for (char ch : line) {
        if (ch == '"') {
            dalamKutip = !dalamKutip;
            continue;
        }
        if (ch == ',' && !dalamKutip) {
            hasil.push_back(trim(field));
            field.clear();
            continue;
        }
        field.push_back(ch);
    }
    hasil.push_back(trim(field));
    return hasil;
}

bool parseInteger(const std::string& text, int& nilai) {
    if (text.empty()) {
        return false;
    }
    try {
        std::size_t posisi = 0;
        const long long angka = std::stoll(text, &posisi);
        if (posisi != text.size()) {
            return false;
        }
        if (angka < std::numeric_limits<int>::min() ||
            angka > std::numeric_limits<int>::max()) {
            return false;
        }
        nilai = static_cast<int>(angka);
        return true;
    } catch (...) {
        return false;
    }
}

bool parseDouble(const std::string& text, double& nilai) {
    if (text.empty()) {
        return false;
    }
    try {
        std::size_t posisi = 0;
        const double angka = std::stod(text, &posisi);
        if (posisi != text.size() || !std::isfinite(angka)) {
            return false;
        }
        nilai = angka;
        return true;
    } catch (...) {
        return false;
    }
}

std::string formatId(int index) {
    std::ostringstream os;
    os << "LAB-" << std::setw(3) << std::setfill('0') << (index + 1);
    return os.str();
}

std::string formatAngka(double nilai, int presisi) {
    if (!std::isfinite(nilai)) {
        return "n/a";
    }
    std::ostringstream os;
    os << std::fixed << std::setprecision(presisi) << nilai;
    return os.str();
}

bool labValid(const std::string& nama) {
    const auto& labs = labDikenal();
    for (const std::string& lab : labs) {
        if (lab == nama) {
            return true;
        }
    }
    return false;
}

struct ValidationReport {
    bool ok = true;
    int dataLines = 0;
    std::vector<Candidate> records;
    std::vector<std::string> errors;

    void gagal(const std::string& pesan) {
        ok = false;
        errors.push_back(pesan);
    }
};

ValidationReport validasiBerkas(const std::string& path) {
    ValidationReport hasil;
    std::ifstream masuk(path);
    if (!masuk) {
        hasil.gagal("berkas tidak dapat dibuka: " + path);
        return hasil;
    }

    std::string baris;
    if (!std::getline(masuk, baris)) {
        hasil.gagal("berkas kosong atau tidak memiliki header");
        return hasil;
    }

    const std::vector<std::string> header = pecahCsv(trim(baris));
    const auto& wajib = headerWajib();
    if (header.size() != wajib.size()) {
        hasil.gagal("header memiliki " + std::to_string(header.size()) +
                    " kolom; seharusnya " + std::to_string(wajib.size()));
        return hasil;
    }
    for (std::size_t i = 0; i < wajib.size(); ++i) {
        if (header[i] != wajib[i]) {
            hasil.gagal("header kolom " + std::to_string(i + 1) +
                        " adalah '" + header[i] + "'; seharusnya '" + wajib[i] + "'");
        }
    }
    if (!hasil.ok) {
        return hasil;
    }

    int nomorBaris = 1;
    while (std::getline(masuk, baris)) {
        ++nomorBaris;
        baris = trim(baris);
        if (baris.empty()) {
            hasil.gagal("baris " + std::to_string(nomorBaris) + " kosong");
            continue;
        }
        ++hasil.dataLines;

        const std::vector<std::string> field = pecahCsv(baris);
        if (field.size() != wajib.size()) {
            hasil.gagal("baris " + std::to_string(nomorBaris) + " memiliki " +
                        std::to_string(field.size()) + " kolom; seharusnya " +
                        std::to_string(wajib.size()));
            continue;
        }

        Candidate c;
        c.id = field[0];
        c.nama_lab = field[1];
        c.pemohon = field[2];
        c.data_origin = field[9];
        const std::string statusCsv = field[11];

        if (field[3].empty()) {
            c.slot_tersedia = kMissingInt;
        } else if (!parseInteger(field[3], c.slot_tersedia)) {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " slot_tersedia bukan bilangan bulat: '" + field[3] + "'");
            c.slot_tersedia = kMissingInt;
        }

        if (field[4].empty()) {
            c.kesesuaian_waktu = kMissingDouble;
        } else if (!parseDouble(field[4], c.kesesuaian_waktu)) {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " kesesuaian_waktu bukan angka: '" + field[4] + "'");
            c.kesesuaian_waktu = kMissingDouble;
        }

        if (field[5].empty()) {
            c.durasi_jam = kMissingDouble;
        } else if (!parseDouble(field[5], c.durasi_jam)) {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " durasi_jam bukan angka: '" + field[5] + "'");
            c.durasi_jam = kMissingDouble;
        }

        if (field[6].empty()) {
            c.kesesuaian_fasilitas = kMissingDouble;
        } else if (!parseDouble(field[6], c.kesesuaian_fasilitas)) {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " kesesuaian_fasilitas bukan angka: '" + field[6] + "'");
            c.kesesuaian_fasilitas = kMissingDouble;
        }

        if (field[7].empty()) {
            c.kapasitas_orang = kMissingInt;
        } else if (!parseInteger(field[7], c.kapasitas_orang)) {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " kapasitas_orang bukan bilangan bulat: '" + field[7] + "'");
            c.kapasitas_orang = kMissingInt;
        }

        if (field[8].empty()) {
            c.prioritas_level = kMissingInt;
        } else if (!parseInteger(field[8], c.prioritas_level)) {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " prioritas_level bukan bilangan bulat: '" + field[8] + "'");
            c.prioritas_level = kMissingInt;
        }

        if (field[10].empty()) {
            c.seed = kMissingInt;
        } else if (!parseInteger(field[10], c.seed)) {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " seed bukan bilangan bulat: '" + field[10] + "'");
            c.seed = kMissingInt;
        }

        if (!c.nama_lab.empty() && !labValid(c.nama_lab)) {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " nama_lab tidak termasuk 8 profil: '" + c.nama_lab + "'");
        }
        if (statusCsv != "VALID" && statusCsv != "DATA_INCOMPLETE" &&
            statusCsv != "INVALID") {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " status bukan kategori yang dikenal: '" + statusCsv + "'");
        }
        if (c.data_origin != "SYNTHETIC") {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " data_origin bukan SYNTHETIC");
        }
        if (c.seed != kExpectedSeed) {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " seed bukan 42");
        }

        classifyCandidate(c);
        const std::string statusTurunan = statusToString(c.status);
        if (statusTurunan != statusCsv) {
            hasil.gagal("baris " + std::to_string(nomorBaris) +
                        " status CSV '" + statusCsv + "' tidak sama dengan status turunan '" +
                        statusTurunan + "'");
        }
        if (c.status != DataStatus::Valid) {
            hasil.gagal("baris " + std::to_string(nomorBaris) + " berstatus " +
                        statusTurunan + " (" + c.alasan_status + ")");
        }

        hasil.records.push_back(c);
    }

    if (hasil.records.size() != static_cast<std::size_t>(kExpectedRecords)) {
        hasil.gagal("jumlah record " + std::to_string(hasil.records.size()) +
                    "; seharusnya tepat 30");
    }
    if (hasil.dataLines != kExpectedRecords) {
        hasil.gagal("jumlah baris data " + std::to_string(hasil.dataLines) +
                    "; seharusnya tepat 30");
    }

    std::map<std::string, int> frekuensiId;
    for (const Candidate& c : hasil.records) {
        ++frekuensiId[c.id];
    }
    for (const auto& pasangan : frekuensiId) {
        if (pasangan.second > 1) {
            hasil.gagal("ID duplikat: " + pasangan.first + " muncul " +
                        std::to_string(pasangan.second) + " kali");
        }
    }
    for (std::size_t i = 0; i < hasil.records.size(); ++i) {
        const std::string diharapkan = formatId(static_cast<int>(i));
        if (hasil.records[i].id != diharapkan) {
            hasil.gagal("ID tidak berurutan pada posisi " + std::to_string(i + 1) +
                        ": '" + hasil.records[i].id + "'; seharusnya '" +
                        diharapkan + "'");
        }
    }

    return hasil;
}

void cetakValidasi(const ValidationReport& laporan, std::ostream& keluar) {
    keluar << "=== VALIDASI DATASET ===\n";
    keluar << "baris data: " << laporan.dataLines << "\n";
    keluar << "record terbaca: " << laporan.records.size() << "\n";
    if (laporan.ok) {
        keluar << "header 12 kolom: PASS\n";
        keluar << "tepat 30 record: PASS\n";
        keluar << "ID unik dan berurutan LAB-001..LAB-030: PASS\n";
        keluar << "tipe, rentang, kategori, status, metadata: PASS\n";
        keluar << "konsistensi status turunan: PASS\n";
        keluar << "STATUS VALIDASI: PASS\n";
        return;
    }

    keluar << "STATUS VALIDASI: FAIL (" << laporan.errors.size() << " temuan)\n";
    for (const std::string& pesan : laporan.errors) {
        keluar << " - " << pesan << "\n";
    }
}

void insertionSort(std::vector<double>& nilai) {
    for (std::size_t i = 1; i < nilai.size(); ++i) {
        const double kunci = nilai[i];
        std::size_t j = i;
        while (j > 0 && nilai[j - 1] > kunci) {
            nilai[j] = nilai[j - 1];
            --j;
        }
        nilai[j] = kunci;
    }
}

double medianRentang(const std::vector<double>& nilai, std::size_t awal, std::size_t akhir) {
    if (awal >= akhir) {
        return 0.0;
    }
    const std::size_t n = akhir - awal;
    if (n % 2 == 1) {
        return nilai[awal + n / 2];
    }
    return 0.5 * (nilai[awal + n / 2 - 1] + nilai[awal + n / 2]);
}

struct Statistik {
    double min = 0.0;
    double max = 0.0;
    double mean = 0.0;
    double median = 0.0;
    double q1 = 0.0;
    double q3 = 0.0;
    std::vector<std::string> outlier;
};

template <typename Pengambil>
Statistik hitungStatistik(const std::vector<Candidate>& data, Pengambil ambil) {
    Statistik hasil;
    if (data.empty()) {
        return hasil;
    }

    std::vector<double> nilai;
    nilai.reserve(data.size());
    double jumlah = 0.0;
    hasil.min = ambil(data.front());
    hasil.max = hasil.min;
    for (const Candidate& c : data) {
        const double v = ambil(c);
        nilai.push_back(v);
        jumlah += v;
        if (v < hasil.min) {
            hasil.min = v;
        }
        if (v > hasil.max) {
            hasil.max = v;
        }
    }

    hasil.mean = jumlah / static_cast<double>(nilai.size());
    insertionSort(nilai);
    hasil.median = medianRentang(nilai, 0, nilai.size());

    const std::size_t n = nilai.size();
    hasil.q1 = medianRentang(nilai, 0, n / 2);
    if (n % 2 == 0) {
        hasil.q3 = medianRentang(nilai, n / 2, n);
    } else {
        hasil.q3 = medianRentang(nilai, n / 2 + 1, n);
    }

    const double iqr = hasil.q3 - hasil.q1;
    const double batasBawah = hasil.q1 - 1.5 * iqr;
    const double batasAtas = hasil.q3 + 1.5 * iqr;
    for (const Candidate& c : data) {
        const double v = ambil(c);
        if (v < batasBawah || v > batasAtas) {
            hasil.outlier.push_back(c.id);
        }
    }
    return hasil;
}

void cetakBarisStatistik(std::ostream& keluar,
                         const std::string& nama,
                         const std::string& satuan,
                         const Statistik& s) {
    keluar << std::left << std::setw(24) << nama << std::right
           << std::setw(6) << satuan
           << std::setw(12) << formatAngka(s.min, 4)
           << std::setw(12) << formatAngka(s.max, 4)
           << std::setw(12) << formatAngka(s.mean, 4)
           << std::setw(12) << formatAngka(s.median, 4)
           << std::setw(12) << formatAngka(s.q1, 4)
           << std::setw(12) << formatAngka(s.q3, 4)
           << std::setw(8) << s.outlier.size() << "\n";
}

void cetakOutlier(std::ostream& keluar,
                  const std::string& nama,
                  const Statistik& s) {
    if (s.outlier.empty()) {
        return;
    }
    keluar << "outlier " << nama << " (IQR 1,5): ";
    for (std::size_t i = 0; i < s.outlier.size(); ++i) {
        if (i > 0) {
            keluar << ", ";
        }
        keluar << s.outlier[i];
    }
    keluar << "\n";
}

void cetakFrekuensiLab(std::ostream& keluar, const std::vector<Candidate>& data) {
    std::map<std::string, int> frekuensi;
    for (const Candidate& c : data) {
        ++frekuensi[c.nama_lab];
    }
    keluar << "frekuensi nama_lab:\n";
    for (const auto& pasangan : frekuensi) {
        keluar << " - " << pasangan.first << ": " << pasangan.second << "\n";
    }
}

void cetakFrekuensiPrioritas(std::ostream& keluar, const std::vector<Candidate>& data) {
    std::map<int, int> frekuensi;
    for (const Candidate& c : data) {
        ++frekuensi[c.prioritas_level];
    }
    keluar << "frekuensi prioritas_level:";
    for (const auto& pasangan : frekuensi) {
        keluar << " level " << pasangan.first << "=" << pasangan.second;
    }
    keluar << "\n";
}

void cetakFrekuensiStatus(std::ostream& keluar, const std::vector<Candidate>& data) {
    std::map<std::string, int> frekuensi;
    for (const Candidate& c : data) {
        ++frekuensi[statusToString(c.status)];
    }
    keluar << "frekuensi status:";
    for (const auto& pasangan : frekuensi) {
        keluar << " " << pasangan.first << "=" << pasangan.second;
    }
    keluar << "\n";
}

void cetakFrekuensiPemohon(std::ostream& keluar, const std::vector<Candidate>& data) {
    std::map<std::string, int> frekuensi;
    for (const Candidate& c : data) {
        ++frekuensi[c.pemohon];
    }
    keluar << "frekuensi pemohon:\n";
    for (const auto& pasangan : frekuensi) {
        keluar << " - " << pasangan.first << ": " << pasangan.second << "\n";
    }
}

template <typename PengambilX, typename PengambilY>
double korelasiPearson(const std::vector<Candidate>& data,
                       PengambilX ambilX,
                       PengambilY ambilY) {
    if (data.empty()) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    const double n = static_cast<double>(data.size());
    double sx = 0.0;
    double sy = 0.0;
    double sxy = 0.0;
    double sxx = 0.0;
    double syy = 0.0;
    for (const Candidate& c : data) {
        const double x = ambilX(c);
        const double y = ambilY(c);
        sx += x;
        sy += y;
        sxy += x * y;
        sxx += x * x;
        syy += y * y;
    }
    const double pembilang = n * sxy - sx * sy;
    const double penyebut = std::sqrt((n * sxx - sx * sx) * (n * syy - sy * sy));
    if (penyebut <= 0.0) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return pembilang / penyebut;
}

void cetakKorelasi(std::ostream& keluar,
                   const std::string& nama,
                   double r) {
    keluar << std::left << std::setw(38) << nama << std::right
           << std::setw(10) << formatAngka(r, 4) << "\n";
}

void cetakPemeriksaanUnit(const std::vector<Candidate>& data, std::ostream& keluar) {
    struct Unit {
        const char* nama;
        const char* satuan;
        double bawah;
        double atas;
        int desimal;
    };
    const std::vector<Unit> unit{
        {"slot_tersedia", "slot", 0.0, 12.0, 0},
        {"kesesuaian_waktu", "skor", 0.0, 100.0, 1},
        {"durasi_jam", "jam", 0.0001, 8.0, 1},
        {"kesesuaian_fasilitas", "skor", 0.0, 100.0, 1},
        {"kapasitas_orang", "orang", 0.0, 60.0, 0},
        {"prioritas_level", "level", 0.0, 4.0, 0}};

    keluar << "pemeriksaan unit/rentang:\n";
    bool semuaBaik = true;
    for (const Unit& u : unit) {
        bool baik = true;
        for (const Candidate& c : data) {
            double nilai = 0.0;
            if (std::string(u.nama) == "slot_tersedia") {
                nilai = c.slot_tersedia;
            } else if (std::string(u.nama) == "kesesuaian_waktu") {
                nilai = c.kesesuaian_waktu;
            } else if (std::string(u.nama) == "durasi_jam") {
                nilai = c.durasi_jam;
            } else if (std::string(u.nama) == "kesesuaian_fasilitas") {
                nilai = c.kesesuaian_fasilitas;
            } else if (std::string(u.nama) == "kapasitas_orang") {
                nilai = c.kapasitas_orang;
            } else {
                nilai = c.prioritas_level;
            }
            if (!std::isfinite(nilai) || nilai < u.bawah || nilai > u.atas) {
                baik = false;
            }
            if (u.desimal == 1 && std::fabs(nilai * 10.0 - std::round(nilai * 10.0)) > 1e-9) {
                baik = false;
            }
        }
        keluar << " - " << u.nama << " (" << u.satuan << ") rentang " << u.bawah
               << ".." << u.atas << ": " << (baik ? "PASS" : "FAIL") << "\n";
        if (!baik) {
            semuaBaik = false;
        }
    }
    keluar << "status unit/rentang: " << (semuaBaik ? "PASS" : "FAIL") << "\n";
    keluar << "catatan: satuan mentah berbeda; agregasi hanya dilakukan setelah normalisasi 0-100 per indikator.\n";
}

bool dekat(double a, double b) {
    return std::fabs(a - b) <= 1e-9;
}

struct Entry {
    std::string id;
    double skor = 0.0;
    double m1 = 0.0;
    double m2 = 0.0;
};

struct SkenarioBobot {
    std::string nama;
    double m1Slot;
    double m1Waktu;
    double m1Durasi;
    double m2Fasilitas;
    double m2Kapasitas;
    double m2Prioritas;
    double finalM1;
    double finalM2;
};

void urutkanEntry(std::vector<Entry>& entries) {
    for (std::size_t i = 0; i + 1 < entries.size(); ++i) {
        std::size_t terbaik = i;
        for (std::size_t j = i + 1; j < entries.size(); ++j) {
            if (entries[j].skor > entries[terbaik].skor) {
                terbaik = j;
            } else if (dekat(entries[j].skor, entries[terbaik].skor) &&
                       entries[j].id < entries[terbaik].id) {
                terbaik = j;
            }
        }
        if (terbaik != i) {
            const Entry sementara = entries[i];
            entries[i] = entries[terbaik];
            entries[terbaik] = sementara;
        }
    }
}

std::vector<Entry> buatEntry(const std::vector<Candidate>& data,
                             const SkenarioBobot& skenario) {
    std::vector<Entry> entries;
    entries.reserve(data.size());
    for (const Candidate& c : data) {
        Entry e;
        e.id = c.id;
        e.m1 = skenario.m1Slot * c.s_slot +
               skenario.m1Waktu * c.s_waktu +
               skenario.m1Durasi * c.s_durasi;
        e.m2 = skenario.m2Fasilitas * c.s_fasilitas +
               skenario.m2Kapasitas * c.s_kapasitas +
               skenario.m2Prioritas * c.s_prioritas;
        e.skor = skenario.finalM1 * e.m1 + skenario.finalM2 * e.m2;
        entries.push_back(e);
    }
    return entries;
}

std::map<std::string, double> peringkatRataRata(const std::vector<Entry>& entries) {
    std::map<std::string, double> hasil;
    std::size_t i = 0;
    while (i < entries.size()) {
        std::size_t j = i + 1;
        while (j < entries.size() && dekat(entries[j].skor, entries[i].skor)) {
            ++j;
        }
        const double rata = 0.5 * (static_cast<double>(i + 1) + static_cast<double>(j));
        for (std::size_t k = i; k < j; ++k) {
            hasil[entries[k].id] = rata;
        }
        i = j;
    }
    return hasil;
}

double korelasiPeringkat(const std::vector<Candidate>& data,
                         const std::map<std::string, double>& a,
                         const std::map<std::string, double>& b) {
    const double n = static_cast<double>(data.size());
    double sx = 0.0;
    double sy = 0.0;
    double sxy = 0.0;
    double sxx = 0.0;
    double syy = 0.0;
    for (const Candidate& c : data) {
        const double x = a.at(c.id);
        const double y = b.at(c.id);
        sx += x;
        sy += y;
        sxy += x * y;
        sxx += x * x;
        syy += y * y;
    }
    const double pembilang = n * sxy - sx * sy;
    const double penyebut = std::sqrt((n * sxx - sx * sx) * (n * syy - sy * sy));
    if (penyebut <= 0.0) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return pembilang / penyebut;
}

void cetakSensitivitas(const std::vector<Candidate>& data, std::ostream& keluar) {
    const std::vector<SkenarioBobot> skenario{
        {"Baseline", 0.50, 0.30, 0.20, 0.45, 0.35, 0.20, 0.50, 0.50},
        {"Final M1 70 / M2 30", 0.50, 0.30, 0.20, 0.45, 0.35, 0.20, 0.70, 0.30},
        {"Final M1 30 / M2 70", 0.50, 0.30, 0.20, 0.45, 0.35, 0.20, 0.30, 0.70},
        {"M1 fokus slot 60/25/15", 0.60, 0.25, 0.15, 0.45, 0.35, 0.20, 0.50, 0.50},
        {"M1 fokus waktu 35/50/15", 0.35, 0.50, 0.15, 0.45, 0.35, 0.20, 0.50, 0.50},
        {"M1 fokus durasi 35/25/40", 0.35, 0.25, 0.40, 0.45, 0.35, 0.20, 0.50, 0.50},
        {"M2 fokus fasilitas 60/25/15", 0.50, 0.30, 0.20, 0.60, 0.25, 0.15, 0.50, 0.50},
        {"M2 fokus kapasitas 30/55/15", 0.50, 0.30, 0.20, 0.30, 0.55, 0.15, 0.50, 0.50},
        {"M2 fokus prioritas 35/25/40", 0.50, 0.30, 0.20, 0.35, 0.25, 0.40, 0.50, 0.50}};

    keluar << "\n=== SENSITIVITAS BOBOT (WHAT-IF TERPISAH) ===\n";
    keluar << "bobot baseline tidak diubah; tabel ini hanya perhitungan ulang di tool.\n";

    std::vector<Entry> baseline;
    std::map<std::string, double> peringkatBaseline;
    for (std::size_t s = 0; s < skenario.size(); ++s) {
        const SkenarioBobot& bobot = skenario[s];
        const double jumlahM1 = bobot.m1Slot + bobot.m1Waktu + bobot.m1Durasi;
        const double jumlahM2 = bobot.m2Fasilitas + bobot.m2Kapasitas + bobot.m2Prioritas;
        const double jumlahFinal = bobot.finalM1 + bobot.finalM2;
        keluar << "\n[" << bobot.nama << "]\n";
        keluar << "M1=" << formatAngka(bobot.m1Slot, 2) << "/"
               << formatAngka(bobot.m1Waktu, 2) << "/"
               << formatAngka(bobot.m1Durasi, 2)
               << " M2=" << formatAngka(bobot.m2Fasilitas, 2) << "/"
               << formatAngka(bobot.m2Kapasitas, 2) << "/"
               << formatAngka(bobot.m2Prioritas, 2)
               << " final=" << formatAngka(bobot.finalM1, 2) << "/"
               << formatAngka(bobot.finalM2, 2) << "\n";
        if (!dekat(jumlahM1, 1.0) || !dekat(jumlahM2, 1.0) || !dekat(jumlahFinal, 1.0)) {
            keluar << "STATUS BOBOT: FAIL (jumlah bobot bukan 100%)\n";
            continue;
        }

        std::vector<Entry> entries = buatEntry(data, bobot);
        urutkanEntry(entries);
        const std::map<std::string, double> peringkat = peringkatRataRata(entries);
        if (s == 0) {
            baseline = entries;
            peringkatBaseline = peringkat;
        }

        keluar << "top5:";
        for (std::size_t i = 0; i < entries.size() && i < 5; ++i) {
            keluar << " " << (i + 1) << "." << entries[i].id
                   << "=" << formatAngka(entries[i].skor, 2);
        }
        keluar << "\n";

        int overlap = 0;
        for (std::size_t i = 0; i < baseline.size() && i < 5; ++i) {
            for (std::size_t j = 0; j < entries.size() && j < 5; ++j) {
                if (baseline[i].id == entries[j].id) {
                    ++overlap;
                    break;
                }
            }
        }
        double geserMaks = 0.0;
        for (const Candidate& c : data) {
            const double geser = std::fabs(peringkatBaseline.at(c.id) - peringkat.at(c.id));
            if (geser > geserMaks) {
                geserMaks = geser;
            }
        }
        const double rho = korelasiPeringkat(data, peringkatBaseline, peringkat);
        keluar << "overlap_top5=" << overlap << "/5"
               << " pergeseran_maks=" << formatAngka(geserMaks, 1)
               << " rho_spearman=" << formatAngka(rho, 4) << "\n";
        keluar << "posisi kunci:";
        const std::vector<std::string> kunci{
            "LAB-001", "LAB-020", "LAB-003", "LAB-028", "LAB-029", "LAB-002"};
        for (const std::string& id : kunci) {
            keluar << " " << id << ":" << formatAngka(peringkatBaseline.at(id), 1)
                   << "->" << formatAngka(peringkat.at(id), 1);
        }
        keluar << "\n";
    }
}

bool analisisDataset(const std::string& path, std::ostream& keluar) {
    const ValidationReport laporan = validasiBerkas(path);
    cetakValidasi(laporan, keluar);
    if (!laporan.ok) {
        return false;
    }

    LinkedList list;
    for (const Candidate& c : laporan.records) {
        if (!list.insertBack(c)) {
            keluar << "GAGAL menambahkan record " << c.id << " ke linked list\n";
            return false;
        }
    }

    const ScoringStats stat = hitungSkorAkhir(list);
    std::vector<Candidate> data;
    const Node* node = list.head();
    while (node != nullptr) {
        data.push_back(node->data);
        node = node->next;
    }

    keluar << "\n=== SKOR ===\n";
    keluar << "total=" << stat.total << " valid=" << stat.valid
           << " dihitung=" << stat.dihitung << "\n";
    bool skorOk = true;
    if (stat.dihitung != kExpectedRecords) {
        keluar << "GAGAL: jumlah record dihitung bukan 30\n";
        skorOk = false;
    }

    for (const Candidate& c : data) {
        const double m1 = 0.50 * c.s_slot + 0.30 * c.s_waktu + 0.20 * c.s_durasi;
        const double m2 = 0.45 * c.s_fasilitas + 0.35 * c.s_kapasitas + 0.20 * c.s_prioritas;
        const double akhir = 0.50 * c.m1 + 0.50 * c.m2;
        if (!dekat(m1, c.m1) || !dekat(m2, c.m2) || !dekat(akhir, c.skor_akhir)) {
            keluar << "GAGAL: formula turunan tidak konsisten pada " << c.id << "\n";
            skorOk = false;
        }
        if (c.s_slot < 0.0 || c.s_slot > 100.0 ||
            c.s_waktu < 0.0 || c.s_waktu > 100.0 ||
            c.s_durasi < 0.0 || c.s_durasi > 100.0 ||
            c.s_fasilitas < 0.0 || c.s_fasilitas > 100.0 ||
            c.s_kapasitas < 0.0 || c.s_kapasitas > 100.0 ||
            c.s_prioritas < 0.0 || c.s_prioritas > 100.0 ||
            c.m1 < 0.0 || c.m1 > 100.0 || c.m2 < 0.0 || c.m2 > 100.0 ||
            c.skor_akhir < 0.0 || c.skor_akhir > 100.0) {
            keluar << "GAGAL: skor di luar 0..100 pada " << c.id << "\n";
            skorOk = false;
        }
    }
    if (skorOk) {
        keluar << "formula M1/M2/S dan rentang skor: PASS\n";
    }

    keluar << "\n=== STATISTIK DESKRIPTIF (30 VALID) ===\n";
    keluar << std::left << std::setw(24) << "field" << std::right
           << std::setw(6) << "unit"
           << std::setw(12) << "min"
           << std::setw(12) << "max"
           << std::setw(12) << "mean"
           << std::setw(12) << "median"
           << std::setw(12) << "Q1"
           << std::setw(12) << "Q3"
           << std::setw(8) << "outlier" << "\n";

    const Statistik slot = hitungStatistik(data, [](const Candidate& c) {
        return static_cast<double>(c.slot_tersedia);
    });
    const Statistik waktu = hitungStatistik(data, [](const Candidate& c) {
        return c.kesesuaian_waktu;
    });
    const Statistik durasi = hitungStatistik(data, [](const Candidate& c) {
        return c.durasi_jam;
    });
    const Statistik fasilitas = hitungStatistik(data, [](const Candidate& c) {
        return c.kesesuaian_fasilitas;
    });
    const Statistik kapasitas = hitungStatistik(data, [](const Candidate& c) {
        return static_cast<double>(c.kapasitas_orang);
    });
    const Statistik prioritas = hitungStatistik(data, [](const Candidate& c) {
        return static_cast<double>(c.prioritas_level);
    });
    const Statistik m1 = hitungStatistik(data, [](const Candidate& c) {
        return c.m1;
    });
    const Statistik m2 = hitungStatistik(data, [](const Candidate& c) {
        return c.m2;
    });
    const Statistik akhir = hitungStatistik(data, [](const Candidate& c) {
        return c.skor_akhir;
    });

    cetakBarisStatistik(keluar, "slot_tersedia", "slot", slot);
    cetakBarisStatistik(keluar, "kesesuaian_waktu", "skor", waktu);
    cetakBarisStatistik(keluar, "durasi_jam", "jam", durasi);
    cetakBarisStatistik(keluar, "kesesuaian_fasilitas", "skor", fasilitas);
    cetakBarisStatistik(keluar, "kapasitas_orang", "orang", kapasitas);
    cetakBarisStatistik(keluar, "prioritas_level", "level", prioritas);
    cetakBarisStatistik(keluar, "M1", "skor", m1);
    cetakBarisStatistik(keluar, "M2", "skor", m2);
    cetakBarisStatistik(keluar, "S", "skor", akhir);

    cetakOutlier(keluar, "slot_tersedia", slot);
    cetakOutlier(keluar, "kesesuaian_waktu", waktu);
    cetakOutlier(keluar, "durasi_jam", durasi);
    cetakOutlier(keluar, "kesesuaian_fasilitas", fasilitas);
    cetakOutlier(keluar, "kapasitas_orang", kapasitas);
    cetakOutlier(keluar, "prioritas_level", prioritas);
    cetakOutlier(keluar, "M1", m1);
    cetakOutlier(keluar, "M2", m2);
    cetakOutlier(keluar, "S", akhir);

    keluar << "\n=== FREKUENSI KATEGORI ===\n";
    cetakFrekuensiStatus(keluar, data);
    cetakFrekuensiPrioritas(keluar, data);
    cetakFrekuensiLab(keluar, data);
    cetakFrekuensiPemohon(keluar, data);

    keluar << "\n=== KORELASI PEARSON (KARAKTERISTIK SINTETIS) ===\n";
    cetakKorelasi(keluar, "slot_tersedia vs kesesuaian_waktu",
                  korelasiPearson(data,
                                  [](const Candidate& c) { return static_cast<double>(c.slot_tersedia); },
                                  [](const Candidate& c) { return c.kesesuaian_waktu; }));
    cetakKorelasi(keluar, "slot_tersedia vs kapasitas_orang",
                  korelasiPearson(data,
                                  [](const Candidate& c) { return static_cast<double>(c.slot_tersedia); },
                                  [](const Candidate& c) { return static_cast<double>(c.kapasitas_orang); }));
    cetakKorelasi(keluar, "prioritas_level vs kesesuaian_waktu",
                  korelasiPearson(data,
                                  [](const Candidate& c) { return static_cast<double>(c.prioritas_level); },
                                  [](const Candidate& c) { return c.kesesuaian_waktu; }));
    cetakKorelasi(keluar, "prioritas_level vs durasi_jam",
                  korelasiPearson(data,
                                  [](const Candidate& c) { return static_cast<double>(c.prioritas_level); },
                                  [](const Candidate& c) { return c.durasi_jam; }));
    keluar << "catatan: nilai ini adalah karakteristik data sintetis, bukan bukti empiris atau kausal.\n";

    keluar << "\n=== NORMALISASI DAN PEMBAGIAN NOL ===\n";
    keluar << "M1 slot: min=" << stat.m1.slotMin << " max=" << stat.m1.slotMax
           << " delta=" << (stat.m1.slotMax - stat.m1.slotMin) << "\n";
    keluar << "M1 waktu: min=" << formatAngka(stat.m1.waktuMin, 4)
           << " max=" << formatAngka(stat.m1.waktuMax, 4)
           << " delta=" << formatAngka(stat.m1.waktuMax - stat.m1.waktuMin, 4) << "\n";
    keluar << "M1 durasi: min=" << formatAngka(stat.m1.durasiMin, 4)
           << " max=" << formatAngka(stat.m1.durasiMax, 4)
           << " delta=" << formatAngka(stat.m1.durasiMax - stat.m1.durasiMin, 4) << "\n";
    keluar << "M2 fasilitas: min=" << formatAngka(stat.m2.fasilitasMin, 4)
           << " max=" << formatAngka(stat.m2.fasilitasMax, 4)
           << " delta=" << formatAngka(stat.m2.fasilitasMax - stat.m2.fasilitasMin, 4) << "\n";
    keluar << "M2 kapasitas: min=" << stat.m2.kapasitasMin << " max=" << stat.m2.kapasitasMax
           << " delta=" << (stat.m2.kapasitasMax - stat.m2.kapasitasMin) << "\n";
    keluar << "M2 prioritas ordinal: min=" << stat.m2.prioritasOrdinalMin
           << " max=" << stat.m2.prioritasOrdinalMax
           << " delta=" << (stat.m2.prioritasOrdinalMax - stat.m2.prioritasOrdinalMin) << "\n";

    const bool denomNol =
        stat.m1.slotMax == stat.m1.slotMin ||
        stat.m1.waktuMax == stat.m1.waktuMin ||
        stat.m1.durasiMax == stat.m1.durasiMin ||
        stat.m2.fasilitasMax == stat.m2.fasilitasMin ||
        stat.m2.kapasitasMax == stat.m2.kapasitasMin ||
        stat.m2.prioritasOrdinalMax == stat.m2.prioritasOrdinalMin;
    keluar << "pembagian nol pada dataset baseline: "
           << (denomNol ? "ADA (fallback 50)" : "TIDAK ADA") << "\n";

    std::vector<Candidate> seragam(30);
    for (int i = 0; i < 30; ++i) {
        Candidate c;
        c.id = formatId(i);
        c.nama_lab = "Lab Komputasi A";
        c.pemohon = "Uji Seragam";
        c.slot_tersedia = 4;
        c.kesesuaian_waktu = 50.0;
        c.durasi_jam = 2.0;
        c.kesesuaian_fasilitas = 60.0;
        c.kapasitas_orang = 20;
        c.prioritas_level = 2;
        c.status = DataStatus::Valid;
        seragam[i] = c;
    }
    M1Bounds batasSeragamM1;
    M2Bounds batasSeragamM2;
    hitungM1Semua(seragam, &batasSeragamM1);
    hitungM2Semua(seragam, &batasSeragamM2);
    bool seragamOk = true;
    for (const Candidate& c : seragam) {
        if (!dekat(c.s_slot, 50.0) || !dekat(c.s_waktu, 50.0) ||
            !dekat(c.s_durasi, 50.0) || !dekat(c.s_fasilitas, 50.0) ||
            !dekat(c.s_kapasitas, 50.0) || !dekat(c.s_prioritas, 50.0) ||
            !dekat(c.m1, 50.0) || !dekat(c.m2, 50.0) ||
            !dekat(0.5 * c.m1 + 0.5 * c.m2, 50.0)) {
            seragamOk = false;
        }
    }
    const bool batasSeragam =
        batasSeragamM1.slotMin == batasSeragamM1.slotMax &&
        batasSeragamM1.waktuMin == batasSeragamM1.waktuMax &&
        batasSeragamM1.durasiMin == batasSeragamM1.durasiMax &&
        batasSeragamM2.fasilitasMin == batasSeragamM2.fasilitasMax &&
        batasSeragamM2.kapasitasMin == batasSeragamM2.kapasitasMax &&
        batasSeragamM2.prioritasOrdinalMin == batasSeragamM2.prioritasOrdinalMax;
    keluar << "uji max==min 30 record seragam: "
           << ((seragamOk && batasSeragam) ? "PASS" : "FAIL")
           << " (indikator/M1/M2/S=50, tanpa NaN/div0)\n";

    cetakPemeriksaanUnit(data, keluar);
    cetakSensitivitas(data, keluar);

    return skorOk && (seragamOk && batasSeragam);
}

void cetakPemakaian(const char* program) {
    std::cerr << "Pemakaian: " << program << " validate <csv>\n";
    std::cerr << "           " << program << " analyze <csv>\n";
}

} // namespace

int main(int argc, char** argv) {
    if (argc != 3) {
        cetakPemakaian(argv[0]);
        return 2;
    }

    const std::string mode = argv[1];
    const std::string path = argv[2];
    if (mode == "validate") {
        const ValidationReport laporan = validasiBerkas(path);
        cetakValidasi(laporan, std::cout);
        return laporan.ok ? 0 : 1;
    }
    if (mode == "analyze") {
        const bool ok = analisisDataset(path, std::cout);
        return ok ? 0 : 1;
    }

    cetakPemakaian(argv[0]);
    return 2;
}
