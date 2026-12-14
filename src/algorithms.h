#pragma once

#include "candidate.h"
#include "linked_list.h"

#include <string>
#include <vector>

using PembandingCandidate = bool (*)(const Candidate&, const Candidate&);

bool lebihDuluSkor(const Candidate& a, const Candidate& b);
bool lebihDuluPrioritas(const Candidate& a, const Candidate& b);

void selectionSortByScore(std::vector<Candidate>& data);
void selectionSortByPriority(std::vector<Candidate>& data);

const Node* linearSearchById(const LinkedList& list, const std::string& id);
const Node* linearSearchByLab(const LinkedList& list, const std::string& namaLab);
