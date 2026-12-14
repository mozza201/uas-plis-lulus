#include "csv_store.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <string>
#include <vector>

namespace {

const char* kHeader =
    "id,nama_lab,pemohon,slot_tersedia,kesesuaian_waktu,durasi_jam,"
    "kesesuaian_fasilitas,kapasitas_orang,prioritas_level,data_origin,seed,status";

std::string bersihkanTeks(const std::string& teks) {
    std::string hasil = teks;
    for (char& ch : hasil) {
        if (ch == '\r' || ch == '\n') {
            ch = ' ';
        }
    }
    return hasil;
}

std::string formatInt(int nilai) {
    if (isMissing(nilai)) {
        return std::string();
    }
    return std::to_string(nilai);
}

std::string formatDouble(double nilai) {
    if (!std::isfinite(nilai)) {
        return std::string();
    }
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << std::setprecision(std::numeric_limits<double>::max_digits10)
        << std::defaultfloat << nilai;
    return out.str();
}

void tambahField(std::string& baris, const std::string& nilai) {
    if (!baris.empty()) {
        baris += ',';
    }
    baris += escapeCsvField(nilai);
}

} // namespace

std::string escapeCsvField(const std::string& field) {
    const bool perluKutip = field.find(',') != std::string::npos ||
                            field.find('"') != std::string::npos ||
                            field.find('\n') != std::string::npos ||
                            field.find('\r') != std::string::npos;
    if (!perluKutip) {
        return field;
    }

    std::string hasil;
    hasil.reserve(field.size() + 2);
    hasil.push_back('"');
    for (char ch : field) {
        if (ch == '"') {
            hasil += "\"\"";
        } else {
            hasil.push_back(ch);
        }
    }
    hasil.push_back('"');
    return hasil;
}

SaveResult simpanCsv(const std::string& path, const LinkedList& list) {
    SaveResult result;
    if (path.empty()) {
        result.pesan = "path file kosong";
        return result;
    }

    std::ofstream out(path);
    if (!out) {
        result.pesan = "tidak dapat membuka file untuk ditulis: " + path;
        return result;
    }

    out << kHeader << '\n';
    int ditulis = 0;
    for (const Node* p = list.head(); p != nullptr; p = p->next) {
        const Candidate& c = p->data;
        std::string baris;
        tambahField(baris, bersihkanTeks(c.id));
        tambahField(baris, bersihkanTeks(c.nama_lab));
        tambahField(baris, bersihkanTeks(c.pemohon));
        tambahField(baris, formatInt(c.slot_tersedia));
        tambahField(baris, formatDouble(c.kesesuaian_waktu));
        tambahField(baris, formatDouble(c.durasi_jam));
        tambahField(baris, formatDouble(c.kesesuaian_fasilitas));
        tambahField(baris, formatInt(c.kapasitas_orang));
        tambahField(baris, formatInt(c.prioritas_level));
        tambahField(baris, bersihkanTeks(c.data_origin));
        tambahField(baris, isMissing(c.seed) ? std::string("42")
                                             : std::to_string(c.seed));
        tambahField(baris, statusToString(c.status));
        out << baris << '\n';
        ++ditulis;

        if (!out) {
            result.pesan = "gagal menulis file: " + path;
            return result;
        }
    }

    out.flush();
    if (!out) {
        result.pesan = "gagal menyelesaikan penulisan file: " + path;
        return result;
    }
    out.close();
    if (out.fail()) {
        result.pesan = "gagal menutup file setelah menulis: " + path;
        return result;
    }

    result.berhasil = true;
    result.barisDitulis = ditulis;
    result.pesan = "berhasil menyimpan " + std::to_string(ditulis) + " record";
    return result;
}

LoadValidResult muatCsvValid(const std::string& path, LinkedList& target,
                             int jumlahDiharapkan) {
    LoadValidResult hasil;

    LinkedList sementara;
    const LoadResult parsed = loadCsv(path, sementara);

    hasil.fileOpened = parsed.fileOpened;
    hasil.headerValid = parsed.headerValid;
    hasil.dataLines = parsed.dataLines;
    hasil.loaded = parsed.loaded;
    hasil.rejected = parsed.rejected;
    hasil.incomplete = parsed.insertedIncomplete;
    hasil.invalid = parsed.insertedInvalid;
    hasil.issues = parsed.issues;

    if (!parsed.fileOpened) {
        hasil.pesan = "file tidak dapat dibuka";
        return hasil;
    }
    if (!parsed.headerValid) {
        hasil.pesan = "header tidak valid";
        return hasil;
    }
    if (parsed.dataLines == 0) {
        hasil.pesan = "file tidak memiliki baris data";
        return hasil;
    }
    if (parsed.rejected > 0) {
        hasil.pesan = std::to_string(parsed.rejected) + " baris ditolak";
        return hasil;
    }
    if (parsed.loaded != parsed.dataLines) {
        hasil.pesan = "jumlah baris terbaca tidak lengkap";
        return hasil;
    }
    if (parsed.insertedIncomplete > 0 || parsed.insertedInvalid > 0) {
        hasil.pesan = "terdapat record DATA_INCOMPLETE atau INVALID";
        return hasil;
    }
    if (jumlahDiharapkan > 0 && parsed.loaded != jumlahDiharapkan) {
        hasil.pesan = "jumlah record " + std::to_string(parsed.loaded) +
                      ", diharapkan " + std::to_string(jumlahDiharapkan);
        return hasil;
    }

    target.swap(sementara);
    hasil.berhasil = true;
    hasil.pesan = "berhasil memuat " + std::to_string(parsed.loaded) +
                  " record VALID";
    return hasil;
}
