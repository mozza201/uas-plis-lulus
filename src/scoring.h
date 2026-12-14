#pragma once

#include "candidate.h"
#include "linked_list.h"
#include "m1.h"
#include "m2.h"

inline constexpr double kBobotFinalM1 = 0.50;
inline constexpr double kBobotFinalM2 = 0.50;

struct ScoringStats {
    int total = 0;
    int valid = 0;
    int dihitung = 0;
    bool adaDataValid = false;
    M1Bounds m1;
    M2Bounds m2;
};

void bersihkanSkor(Candidate& candidate);
void bersihkanSkor(LinkedList& list);
ScoringStats hitungSkorAkhir(LinkedList& list);
