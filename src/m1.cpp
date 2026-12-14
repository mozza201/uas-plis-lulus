#include "m1.h"

#include <cmath>

namespace {

double normalisasiBenefit(double nilai, double min, double max) {
    if (max == min) {
        return 50.0;
    }
    return 100.0 * (nilai - min) / (max - min);
}

double normalisasiCost(double nilai, double min, double max) {
    if (max == min) {
        return 50.0;
    }
    return 100.0 * (max - nilai) / (max - min);
}

bool layakDihitung(const Candidate& candidate) {
    if (candidate.status != DataStatus::Valid) {
        return false;
    }
    if (isMissing(candidate.slot_tersedia) ||
        isMissing(candidate.kesesuaian_waktu) ||
        isMissing(candidate.durasi_jam)) {
        return false;
    }
    return std::isfinite(candidate.kesesuaian_waktu) &&
           std::isfinite(candidate.durasi_jam);
}

} // namespace

double konversiSlotBenefit(int slot, int min, int max) {
    return normalisasiBenefit(static_cast<double>(slot),
                              static_cast<double>(min),
                              static_cast<double>(max));
}

double konversiWaktuBenefit(double waktu, double min, double max) {
    return normalisasiBenefit(waktu, min, max);
}

double konversiDurasiCost(double durasi, double min, double max) {
    return normalisasiCost(durasi, min, max);
}

M1Bounds hitungBatasM1(const std::vector<Candidate>& data) {
    M1Bounds hasil;

    for (const Candidate& c : data) {
        if (!layakDihitung(c)) {
            continue;
        }

        if (!hasil.adaData) {
            hasil.adaData = true;
            hasil.slotMin = c.slot_tersedia;
            hasil.slotMax = c.slot_tersedia;
            hasil.waktuMin = c.kesesuaian_waktu;
            hasil.waktuMax = c.kesesuaian_waktu;
            hasil.durasiMin = c.durasi_jam;
            hasil.durasiMax = c.durasi_jam;
            continue;
        }

        if (c.slot_tersedia < hasil.slotMin) {
            hasil.slotMin = c.slot_tersedia;
        }
        if (c.slot_tersedia > hasil.slotMax) {
            hasil.slotMax = c.slot_tersedia;
        }
        if (c.kesesuaian_waktu < hasil.waktuMin) {
            hasil.waktuMin = c.kesesuaian_waktu;
        }
        if (c.kesesuaian_waktu > hasil.waktuMax) {
            hasil.waktuMax = c.kesesuaian_waktu;
        }
        if (c.durasi_jam < hasil.durasiMin) {
            hasil.durasiMin = c.durasi_jam;
        }
        if (c.durasi_jam > hasil.durasiMax) {
            hasil.durasiMax = c.durasi_jam;
        }
    }

    return hasil;
}

double hitungM1(Candidate& candidate, const M1Bounds& bounds) {
    if (!layakDihitung(candidate) || !bounds.adaData) {
        return 0.0;
    }

    candidate.s_slot =
        konversiSlotBenefit(candidate.slot_tersedia, bounds.slotMin, bounds.slotMax);
    candidate.s_waktu = konversiWaktuBenefit(
        candidate.kesesuaian_waktu, bounds.waktuMin, bounds.waktuMax);
    candidate.s_durasi = konversiDurasiCost(
        candidate.durasi_jam, bounds.durasiMin, bounds.durasiMax);

    candidate.m1 = kBobotM1Slot * candidate.s_slot +
                   kBobotM1Waktu * candidate.s_waktu +
                   kBobotM1Durasi * candidate.s_durasi;

    return candidate.m1;
}

int hitungM1Semua(std::vector<Candidate>& data, M1Bounds* boundsOut) {
    const M1Bounds bounds = hitungBatasM1(data);
    if (boundsOut != nullptr) {
        *boundsOut = bounds;
    }

    if (!bounds.adaData) {
        return 0;
    }

    int jumlah = 0;
    for (Candidate& c : data) {
        if (layakDihitung(c)) {
            hitungM1(c, bounds);
            ++jumlah;
        }
    }
    return jumlah;
}
