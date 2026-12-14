#pragma once

#include "candidate.h"
#include "linked_list.h"

#include <iosfwd>
#include <ostream>
#include <vector>

struct RankingResult {
    std::vector<Candidate> peringkat;
    int totalValid = 0;
    int totalDiabaikan = 0;
    bool adaData = false;
};

RankingResult buildRankingByPriority(const LinkedList& list, std::ostream* jejak = nullptr);
RankingResult buildRankingByScore(const LinkedList& list, std::ostream* jejak = nullptr);

void showRankingByPriority(std::ostream& os, const LinkedList& list, bool tampilkanJejak = false);
void showRankingByScore(std::ostream& os, const LinkedList& list, bool tampilkanJejak = false);
