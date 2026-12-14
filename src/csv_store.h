#pragma once

#include "csv_loader.h"
#include "linked_list.h"

#include <string>
#include <vector>

struct SaveResult {
    bool berhasil = false;
    int barisDitulis = 0;
    std::string pesan;
};

struct LoadValidResult {
    bool berhasil = false;
    bool fileOpened = false;
    bool headerValid = false;
    int dataLines = 0;
    int loaded = 0;
    int rejected = 0;
    int incomplete = 0;
    int invalid = 0;
    std::string pesan;
    std::vector<LoadIssue> issues;
};

SaveResult simpanCsv(const std::string& path, const LinkedList& list);

LoadValidResult muatCsvValid(const std::string& path, LinkedList& target,
                             int jumlahDiharapkan = 0);

std::string escapeCsvField(const std::string& field);
