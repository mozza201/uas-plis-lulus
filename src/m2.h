#pragma once

#include "candidate.h"

#include <vector>

inline constexpr double kBobotM2Fasilitas = 0.45;
inline constexpr double kBobotM2Kapasitas = 0.35;
inline constexpr double kBobotM2Prioritas = 0.20;

struct M2Bounds {
    bool adaData = false;
    double fasilitasMin = 0.0;
    double fasilitasMax = 0.0;
    int kapasitasMin = 0;
    int kapasitasMax = 0;
    int prioritasOrdinalMin = 0;
    int prioritasOrdinalMax = 0;
};

int ordinalPrioritas(int level);
double konversiFasilitasBenefit(double fasilitas, double min, double max);
double konversiKapasitasBenefit(int kapasitas, int min, int max);
double konversiPrioritasUrgency(int level, int minOrdinal, int maxOrdinal);

M2Bounds hitungBatasM2(const std::vector<Candidate>& data);
double hitungM2(Candidate& candidate, const M2Bounds& bounds);
int hitungM2Semua(std::vector<Candidate>& data, M2Bounds* boundsOut = nullptr);
