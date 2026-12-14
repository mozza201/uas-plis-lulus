#include "m2.h"

#include <cmath>

namespace {

double normalisasiBenefit(double nilai, double min, double max) {
    if (max == min) {
        return 50.0;
    }
    return 100.0 * (nilai - min) / (max - min);
}

bool layakDihitung(const Candidate& candidate) {
    if (candidate.status != DataStatus::Valid) {
        return false;
    }
    if (isMissing(candidate.kesesuaian_fasilitas) ||
        isMissing(candidate.kapasitas_orang) ||
        isMissing(candidate.prioritas_level)) {
        return false;
    }
    if (!std::isfinite(candidate.kesesuaian_fasilitas)) {
        return false;
    }
    return ordinalPrioritas(candidate.prioritas_level) != kMissingInt;
}

} // namespace

int ordinalPrioritas(int level) {
    switch (level) {
        case 0:
            return 0;
        case 1:
            return 25;
        case 2:
            return 50;
        case 3:
            return 75;
        case 4:
            return 100;
        default:
            return kMissingInt;
    }
}

double konversiFasilitasBenefit(double fasilitas, double min, double max) {
    return normalisasiBenefit(fasilitas, min, max);
}

double konversiKapasitasBenefit(int kapasitas, int min, int max) {
    return normalisasiBenefit(static_cast<double>(kapasitas),
                              static_cast<double>(min),
                              static_cast<double>(max));
}

double konversiPrioritasUrgency(int level, int minOrdinal, int maxOrdinal) {
    const int ordinal = ordinalPrioritas(level);
    if (ordinal == kMissingInt) {
        return 0.0;
    }
    return normalisasiBenefit(static_cast<double>(ordinal),
                              static_cast<double>(minOrdinal),
                              static_cast<double>(maxOrdinal));
}

M2Bounds hitungBatasM2(const std::vector<Candidate>& data) {
    M2Bounds hasil;

    for (const Candidate& c : data) {
        if (!layakDihitung(c)) {
            continue;
        }

        const int ordinal = ordinalPrioritas(c.prioritas_level);

        if (!hasil.adaData) {
            hasil.adaData = true;
            hasil.fasilitasMin = c.kesesuaian_fasilitas;
            hasil.fasilitasMax = c.kesesuaian_fasilitas;
            hasil.kapasitasMin = c.kapasitas_orang;
            hasil.kapasitasMax = c.kapasitas_orang;
            hasil.prioritasOrdinalMin = ordinal;
            hasil.prioritasOrdinalMax = ordinal;
            continue;
        }

        if (c.kesesuaian_fasilitas < hasil.fasilitasMin) {
            hasil.fasilitasMin = c.kesesuaian_fasilitas;
        }
        if (c.kesesuaian_fasilitas > hasil.fasilitasMax) {
            hasil.fasilitasMax = c.kesesuaian_fasilitas;
        }
        if (c.kapasitas_orang < hasil.kapasitasMin) {
            hasil.kapasitasMin = c.kapasitas_orang;
        }
        if (c.kapasitas_orang > hasil.kapasitasMax) {
            hasil.kapasitasMax = c.kapasitas_orang;
        }
        if (ordinal < hasil.prioritasOrdinalMin) {
            hasil.prioritasOrdinalMin = ordinal;
        }
        if (ordinal > hasil.prioritasOrdinalMax) {
            hasil.prioritasOrdinalMax = ordinal;
        }
    }

    return hasil;
}

double hitungM2(Candidate& candidate, const M2Bounds& bounds) {
    if (!layakDihitung(candidate) || !bounds.adaData) {
        return 0.0;
    }

    candidate.s_fasilitas = konversiFasilitasBenefit(
        candidate.kesesuaian_fasilitas, bounds.fasilitasMin, bounds.fasilitasMax);
    candidate.s_kapasitas = konversiKapasitasBenefit(
        candidate.kapasitas_orang, bounds.kapasitasMin, bounds.kapasitasMax);
    candidate.s_prioritas = konversiPrioritasUrgency(
        candidate.prioritas_level,
        bounds.prioritasOrdinalMin,
        bounds.prioritasOrdinalMax);

    candidate.m2 = kBobotM2Fasilitas * candidate.s_fasilitas +
                   kBobotM2Kapasitas * candidate.s_kapasitas +
                   kBobotM2Prioritas * candidate.s_prioritas;

    return candidate.m2;
}

int hitungM2Semua(std::vector<Candidate>& data, M2Bounds* boundsOut) {
    const M2Bounds bounds = hitungBatasM2(data);
    if (boundsOut != nullptr) {
        *boundsOut = bounds;
    }

    if (!bounds.adaData) {
        return 0;
    }

    int jumlah = 0;
    for (Candidate& c : data) {
        if (layakDihitung(c)) {
            hitungM2(c, bounds);
            ++jumlah;
        }
    }
    return jumlah;
}
