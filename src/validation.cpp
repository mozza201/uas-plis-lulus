#include "validation.h"

#include <cmath>
#include <sstream>
#include <string>
#include <vector>

namespace {

void tambahUnik(std::vector<std::string>& daftar, const std::string& pesan) {
    for (const std::string& item : daftar) {
        if (item == pesan) {
            return;
        }
    }
    daftar.push_back(pesan);
}

std::string gabung(const std::vector<std::string>& daftar) {
    std::ostringstream os;
    for (std::size_t i = 0; i < daftar.size(); ++i) {
        if (i > 0) {
            os << ", ";
        }
        os << daftar[i];
    }
    return os.str();
}

} // namespace

bool classifyCandidate(Candidate& candidate) {
    std::vector<std::string> kurang;
    std::vector<std::string> tidakSah;

    if (candidate.id.empty()) {
        tambahUnik(kurang, "id kosong");
    }
    if (candidate.nama_lab.empty()) {
        tambahUnik(kurang, "nama_lab kosong");
    }
    if (candidate.pemohon.empty()) {
        tambahUnik(kurang, "pemohon kosong");
    }

    auto cekInt = [&](int nilai, int bawah, int atas, const char* nama) {
        if (isMissing(nilai)) {
            tambahUnik(kurang, std::string(nama) + " tidak diketahui");
        } else if (nilai < bawah || nilai > atas) {
            tambahUnik(tidakSah, std::string(nama) + " di luar rentang");
        }
    };

    auto cekDouble = [&](double nilai, double bawah, double atas, const char* nama) {
        if (isMissing(nilai) || !std::isfinite(nilai)) {
            tambahUnik(kurang, std::string(nama) + " tidak diketahui");
        } else if (nilai < bawah || nilai > atas) {
            tambahUnik(tidakSah, std::string(nama) + " di luar rentang");
        }
    };

    cekInt(candidate.slot_tersedia, 0, 12, "slot_tersedia");
    cekDouble(candidate.kesesuaian_waktu, 0.0, 100.0, "kesesuaian_waktu");
    cekDouble(candidate.kesesuaian_fasilitas, 0.0, 100.0, "kesesuaian_fasilitas");
    cekInt(candidate.kapasitas_orang, 0, 60, "kapasitas_orang");
    cekInt(candidate.prioritas_level, 0, 4, "prioritas_level");

    if (isMissing(candidate.durasi_jam) || !std::isfinite(candidate.durasi_jam)) {
        tambahUnik(kurang, "durasi_jam tidak diketahui");
    } else if (candidate.durasi_jam <= 0.0 || candidate.durasi_jam > 8.0) {
        tambahUnik(tidakSah, "durasi_jam di luar rentang");
    }

    if (!tidakSah.empty()) {
        candidate.status = DataStatus::Invalid;
        std::ostringstream os;
        os << "INVALID: " << gabung(tidakSah);
        if (!kurang.empty()) {
            os << "; DATA_INCOMPLETE: " << gabung(kurang);
        }
        candidate.alasan_status = os.str();
        return false;
    }

    if (!kurang.empty()) {
        candidate.status = DataStatus::DataIncomplete;
        candidate.alasan_status = "DATA_INCOMPLETE: " + gabung(kurang);
        return false;
    }

    candidate.status = DataStatus::Valid;
    candidate.alasan_status.clear();
    return true;
}
