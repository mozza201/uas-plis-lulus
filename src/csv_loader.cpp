#include "csv_loader.h"

#include "validation.h"

#include <cctype>
#include <cmath>
#include <fstream>
#include <string>
#include <vector>

namespace {

const char* kHeader =
    "id,nama_lab,pemohon,slot_tersedia,kesesuaian_waktu,durasi_jam,"
    "kesesuaian_fasilitas,kapasitas_orang,prioritas_level,data_origin,seed,status";

std::string trim(const std::string& text) {
    std::size_t awal = 0;
    while (awal < text.size() &&
           std::isspace(static_cast<unsigned char>(text[awal])) != 0) {
        ++awal;
    }
    std::size_t akhir = text.size();
    while (akhir > awal &&
           std::isspace(static_cast<unsigned char>(text[akhir - 1])) != 0) {
        --akhir;
    }
    return text.substr(awal, akhir - awal);
}

bool splitCsvLine(const std::string& line, std::vector<std::string>& fields) {
    fields.clear();
    std::string field;
    bool dalamKutip = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];
        if (dalamKutip) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    field.push_back('"');
                    ++i;
                } else {
                    dalamKutip = false;
                }
            } else {
                field.push_back(ch);
            }
        } else {
            if (ch == '"') {
                dalamKutip = true;
            } else if (ch == ',') {
                fields.push_back(field);
                field.clear();
            } else {
                field.push_back(ch);
            }
        }
    }

    if (dalamKutip) {
        return false;
    }

    fields.push_back(field);
    return true;
}

bool isEmptyToken(const std::string& text) {
    return text.empty() || text == "-" || text == "NA" || text == "N/A" ||
           text == "null" || text == "NULL";
}

bool parseIntToken(const std::string& text, int& out) {
    const std::string bersih = trim(text);
    if (isEmptyToken(bersih)) {
        out = kMissingInt;
        return true;
    }

    try {
        std::size_t pos = 0;
        const int nilai = std::stoi(bersih, &pos);
        if (pos != bersih.size()) {
            return false;
        }
        out = nilai;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parseDoubleToken(const std::string& text, double& out) {
    const std::string bersih = trim(text);
    if (isEmptyToken(bersih)) {
        out = kMissingDouble;
        return true;
    }

    try {
        std::size_t pos = 0;
        const double nilai = std::stod(bersih, &pos);
        if (pos != bersih.size() || !std::isfinite(nilai)) {
            return false;
        }
        out = nilai;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parseDataStatus(const std::string& text, DataStatus& out) {
    const std::string bersih = trim(text);
    if (bersih == "VALID") {
        out = DataStatus::Valid;
        return true;
    }
    if (bersih == "DATA_INCOMPLETE") {
        out = DataStatus::DataIncomplete;
        return true;
    }
    if (bersih == "INVALID") {
        out = DataStatus::Invalid;
        return true;
    }
    return false;
}

void tambahIssue(LoadResult& result, int line, const std::string& message) {
    result.issues.push_back(LoadIssue{line, message});
}

void tambahAlasan(Candidate& candidate, const std::string& alasan) {
    if (!candidate.alasan_status.empty()) {
        candidate.alasan_status += "; ";
    }
    candidate.alasan_status += alasan;
}

} // namespace

LoadResult loadCsv(const std::string& path, LinkedList& list) {
    LoadResult result;

    std::ifstream in(path);
    if (!in) {
        tambahIssue(result, 0, "tidak dapat membuka file: " + path);
        return result;
    }
    result.fileOpened = true;

    std::string header;
    if (!std::getline(in, header)) {
        tambahIssue(result, 1, "header tidak ditemukan");
        return result;
    }
    if (trim(header) != kHeader) {
        tambahIssue(result, 1, "header tidak sesuai format");
        return result;
    }
    result.headerValid = true;

    list.clear();

    int nomorBaris = 1;
    std::string baris;
    while (std::getline(in, baris)) {
        ++nomorBaris;
        if (trim(baris).empty()) {
            continue;
        }
        ++result.dataLines;

        std::vector<std::string> fields;
        if (!splitCsvLine(baris, fields)) {
            tambahIssue(result, nomorBaris, "format kutip CSV tidak valid");
            ++result.rejected;
            continue;
        }
        if (fields.size() != 12) {
            tambahIssue(result, nomorBaris,
                        "jumlah kolom " + std::to_string(fields.size()) +
                            ", diharapkan 12");
            ++result.rejected;
            continue;
        }

        const std::string id = trim(fields[0]);
        if (id.empty()) {
            tambahIssue(result, nomorBaris, "id kosong");
            ++result.rejected;
            continue;
        }
        if (list.containsId(id)) {
            tambahIssue(result, nomorBaris, "ID duplikat: " + id);
            ++result.rejected;
            continue;
        }

        int slot = 0;
        double waktu = 0.0;
        double durasi = 0.0;
        double fasilitas = 0.0;
        int kapasitas = 0;
        int prioritas = 0;
        int nilaiSeed = 42;

        if (!parseIntToken(fields[3], slot)) {
            tambahIssue(result, nomorBaris, "field slot_tersedia bukan angka sah");
            ++result.rejected;
            continue;
        }
        if (!parseDoubleToken(fields[4], waktu)) {
            tambahIssue(result, nomorBaris, "field kesesuaian_waktu bukan angka sah");
            ++result.rejected;
            continue;
        }
        if (!parseDoubleToken(fields[5], durasi)) {
            tambahIssue(result, nomorBaris, "field durasi_jam bukan angka sah");
            ++result.rejected;
            continue;
        }
        if (!parseDoubleToken(fields[6], fasilitas)) {
            tambahIssue(result, nomorBaris, "field kesesuaian_fasilitas bukan angka sah");
            ++result.rejected;
            continue;
        }
        if (!parseIntToken(fields[7], kapasitas)) {
            tambahIssue(result, nomorBaris, "field kapasitas_orang bukan angka sah");
            ++result.rejected;
            continue;
        }
        if (!parseIntToken(fields[8], prioritas)) {
            tambahIssue(result, nomorBaris, "field prioritas_level bukan angka sah");
            ++result.rejected;
            continue;
        }
        if (!parseIntToken(fields[10], nilaiSeed)) {
            tambahIssue(result, nomorBaris, "field seed bukan angka sah");
            ++result.rejected;
            continue;
        }
        if (isMissing(nilaiSeed)) {
            nilaiSeed = 42;
        } else if (nilaiSeed < 0) {
            tambahIssue(result, nomorBaris, "seed negatif");
            ++result.rejected;
            continue;
        }

        DataStatus petunjuk = DataStatus::Valid;
        bool adaPetunjuk = false;
        const std::string teksStatus = trim(fields[11]);
        if (!teksStatus.empty()) {
            if (!parseDataStatus(teksStatus, petunjuk)) {
                tambahIssue(result, nomorBaris, "status tidak dikenal: " + teksStatus);
                ++result.rejected;
                continue;
            }
            adaPetunjuk = true;
        }

        Candidate candidate;
        candidate.id = id;
        candidate.nama_lab = trim(fields[1]);
        candidate.pemohon = trim(fields[2]);
        candidate.slot_tersedia = slot;
        candidate.kesesuaian_waktu = waktu;
        candidate.durasi_jam = durasi;
        candidate.kesesuaian_fasilitas = fasilitas;
        candidate.kapasitas_orang = kapasitas;
        candidate.prioritas_level = prioritas;
        candidate.data_origin = trim(fields[9]);
        if (candidate.data_origin.empty()) {
            candidate.data_origin = "SYNTHETIC";
        }
        candidate.seed = nilaiSeed;

        classifyCandidate(candidate);

        if (adaPetunjuk) {
            if (petunjuk == DataStatus::Invalid &&
                candidate.status != DataStatus::Invalid) {
                candidate.status = DataStatus::Invalid;
                tambahAlasan(candidate, "ditandai INVALID pada file");
            } else if (petunjuk == DataStatus::DataIncomplete &&
                       candidate.status == DataStatus::Valid) {
                candidate.status = DataStatus::DataIncomplete;
                tambahAlasan(candidate, "ditandai DATA_INCOMPLETE pada file");
            }
        }

        if (!list.insertBack(candidate)) {
            tambahIssue(result, nomorBaris,
                        "gagal menambah node (duplikat atau memori)");
            ++result.rejected;
            continue;
        }

        ++result.loaded;
        switch (candidate.status) {
            case DataStatus::Valid:
                ++result.insertedValid;
                break;
            case DataStatus::DataIncomplete:
                ++result.insertedIncomplete;
                break;
            case DataStatus::Invalid:
                ++result.insertedInvalid;
                break;
        }
    }

    if (result.dataLines == 0) {
        tambahIssue(result, 1, "tidak ada baris data");
    }

    return result;
}
