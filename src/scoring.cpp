#include "scoring.h"

#include <vector>

void bersihkanSkor(Candidate& candidate) {
    candidate.s_slot = 0.0;
    candidate.s_waktu = 0.0;
    candidate.s_durasi = 0.0;
    candidate.s_fasilitas = 0.0;
    candidate.s_kapasitas = 0.0;
    candidate.s_prioritas = 0.0;
    candidate.m1 = 0.0;
    candidate.m2 = 0.0;
    candidate.skor_akhir = 0.0;
}

void bersihkanSkor(LinkedList& list) {
    Node* node = list.head();
    while (node != nullptr) {
        bersihkanSkor(node->data);
        node = node->next;
    }
}

ScoringStats hitungSkorAkhir(LinkedList& list) {
    ScoringStats stats;
    stats.total = list.count();
    bersihkanSkor(list);

    std::vector<Candidate> dataValid;
    Node* node = list.head();
    while (node != nullptr) {
        if (node->data.status == DataStatus::Valid) {
            dataValid.push_back(node->data);
        }
        node = node->next;
    }

    stats.valid = static_cast<int>(dataValid.size());
    stats.adaDataValid = !dataValid.empty();
    if (!stats.adaDataValid) {
        return stats;
    }

    const int jumlahM1 = hitungM1Semua(dataValid, &stats.m1);
    const int jumlahM2 = hitungM2Semua(dataValid, &stats.m2);
    if (jumlahM1 == 0 || jumlahM2 == 0) {
        return stats;
    }

    for (Candidate& candidate : dataValid) {
        candidate.skor_akhir =
            kBobotFinalM1 * candidate.m1 + kBobotFinalM2 * candidate.m2;
        ++stats.dihitung;

        Node* target = list.findById(candidate.id);
        if (target != nullptr) {
            target->data = candidate;
        }
    }

    return stats;
}
