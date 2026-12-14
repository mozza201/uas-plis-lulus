#pragma once

#include "linked_list.h"

#include <string>
#include <vector>

struct LoadIssue {
    int line = 0;
    std::string message;
};

struct LoadResult {
    bool fileOpened = false;
    bool headerValid = false;
    int dataLines = 0;
    int loaded = 0;
    int rejected = 0;
    int insertedValid = 0;
    int insertedIncomplete = 0;
    int insertedInvalid = 0;
    std::vector<LoadIssue> issues;
};

LoadResult loadCsv(const std::string& path, LinkedList& list);
