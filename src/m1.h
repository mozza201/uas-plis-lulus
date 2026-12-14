#pragma once

#include "candidate.h"

#include <vector>

inline constexpr double kBobotM1Slot = 0.50;
inline constexpr double kBobotM1Waktu = 0.30;
inline constexpr double kBobotM1Durasi = 0.20;

struct M1Bounds {
    bool adaData = false;
    int slotMin = 0;
    int slotMax = 0;
    double waktuMin = 0.0;
    double waktuMax = 0.0;
    double durasiMin = 0.0;
    double durasiMax = 0.0;
};

double konversiSlotBenefit(int slot, int min, int max);
double konversiWaktuBenefit(double waktu, double min, double max);
double konversiDurasiCost(double durasi, double min, double max);

M1Bounds hitungBatasM1(const std::vector<Candidate>& data);
double hitungM1(Candidate& candidate, const M1Bounds& bounds);
int hitungM1Semua(std::vector<Candidate>& data, M1Bounds* boundsOut = nullptr);
