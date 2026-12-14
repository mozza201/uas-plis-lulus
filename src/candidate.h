#pragma once

#include <cmath>
#include <limits>
#include <string>

enum class DataStatus {
    Valid,
    DataIncomplete,
    Invalid
};

inline constexpr int kMissingInt = std::numeric_limits<int>::min();
inline constexpr double kMissingDouble = std::numeric_limits<double>::quiet_NaN();

inline bool isMissing(int value) {
    return value == kMissingInt;
}

inline bool isMissing(double value) {
    return std::isnan(value);
}

inline const char* statusToString(DataStatus status) {
    switch (status) {
        case DataStatus::Valid:
            return "VALID";
        case DataStatus::DataIncomplete:
            return "DATA_INCOMPLETE";
        case DataStatus::Invalid:
            return "INVALID";
    }
    return "INVALID";
}

struct Candidate {
    std::string id;
    std::string nama_lab;
    std::string pemohon;

    int slot_tersedia = 0;
    double kesesuaian_waktu = 0.0;
    double durasi_jam = 0.0;
    double kesesuaian_fasilitas = 0.0;
    int kapasitas_orang = 0;
    int prioritas_level = 0;

    std::string data_origin = "SYNTHETIC";
    int seed = 42;

    DataStatus status = DataStatus::Valid;
    std::string alasan_status;

    double s_slot = 0.0;
    double s_waktu = 0.0;
    double s_durasi = 0.0;
    double s_fasilitas = 0.0;
    double s_kapasitas = 0.0;
    double s_prioritas = 0.0;
    double m1 = 0.0;
    double m2 = 0.0;
    double skor_akhir = 0.0;
};
