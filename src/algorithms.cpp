#include "algorithms.h"

#include <cctype>
#include <cstddef>
#include <string>
#include <vector>

namespace {

void selectionSort(std::vector<Candidate>& data, PembandingCandidate lebihDulu) {
    const std::size_t n = data.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        std::size_t terbaik = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (lebihDulu(data[j], data[terbaik])) {
                terbaik = j;
            }
        }
        if (terbaik != i) {
            Candidate sementara = data[i];
            data[i] = data[terbaik];
            data[terbaik] = sementara;
        }
    }
}

std::string hurufKecil(const std::string& teks) {
    std::string hasil = teks;
    for (char& ch : hasil) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return hasil;
}

} // namespace

bool lebihDuluSkor(const Candidate& a, const Candidate& b) {
    if (a.skor_akhir != b.skor_akhir) {
        return a.skor_akhir > b.skor_akhir;
    }
    return a.id < b.id;
}

bool lebihDuluPrioritas(const Candidate& a, const Candidate& b) {
    if (a.prioritas_level != b.prioritas_level) {
        return a.prioritas_level > b.prioritas_level;
    }
    if (a.kesesuaian_waktu != b.kesesuaian_waktu) {
        return a.kesesuaian_waktu > b.kesesuaian_waktu;
    }
    return a.id < b.id;
}

void selectionSortByScore(std::vector<Candidate>& data) {
    selectionSort(data, lebihDuluSkor);
}

void selectionSortByPriority(std::vector<Candidate>& data) {
    selectionSort(data, lebihDuluPrioritas);
}

const Node* linearSearchById(const LinkedList& list, const std::string& id) {
    const Node* p = list.head();
    while (p != nullptr) {
        if (p->data.id == id) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

const Node* linearSearchByLab(const LinkedList& list, const std::string& namaLab) {
    const std::string target = hurufKecil(namaLab);
    const Node* p = list.head();
    while (p != nullptr) {
        if (hurufKecil(p->data.nama_lab) == target) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}
