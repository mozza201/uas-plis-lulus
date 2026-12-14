#include "ranking.h"

#include "algorithms.h"

#include <iomanip>
#include <ostream>
#include <string>
#include <vector>

namespace {

class Jejak {
public:
    Jejak(std::ostream* os, const char* nama, const void* alamat)
        : os_(os), nama_(nama), alamat_(alamat) {
        ++kedalaman();
        if (os_ != nullptr) {
            *os_ << "[masuk ] " << nama_ << " depth=" << kedalaman()
                 << " frame=" << alamat_ << '\n';
        }
    }

    ~Jejak() {
        if (os_ != nullptr) {
            *os_ << "[keluar] " << nama_ << " depth=" << kedalaman()
                 << " frame=" << alamat_ << '\n';
        }
        --kedalaman();
    }

    Jejak(const Jejak&) = delete;
    Jejak& operator=(const Jejak&) = delete;

    static int& kedalaman() {
        static int nilai = 0;
        return nilai;
    }

private:
    std::ostream* os_;
    const char* nama_;
    const void* alamat_;
};

void kumpulkanNodeRekursif(const Node* node,
                           std::ostream* jejak,
                           std::vector<Candidate>& hasil,
                           int& valid,
                           int& diabaikan) {
    int penanda = 0;
    Jejak catatan(jejak, "kumpulkanNodeRekursif", &penanda);

    if (node == nullptr) {
        return;
    }

    if (node->data.status == DataStatus::Valid) {
        ++valid;
        hasil.push_back(node->data);
    } else {
        ++diabaikan;
    }

    kumpulkanNodeRekursif(node->next, jejak, hasil, valid, diabaikan);
}

void kumpulkanValid(std::ostream* jejak,
                    const LinkedList& list,
                    std::vector<Candidate>& hasil,
                    int& valid,
                    int& diabaikan) {
    int penanda = 0;
    Jejak catatan(jejak, "kumpulkanValid", &penanda);
    kumpulkanNodeRekursif(list.head(), jejak, hasil, valid, diabaikan);
}

RankingResult bangunRanking(const LinkedList& list, bool pakaiSkor, std::ostream* jejak) {
    int penanda = 0;
    Jejak catatan(jejak,
                  pakaiSkor ? "buildRankingByScore" : "buildRankingByPriority",
                  &penanda);

    std::vector<Candidate> data;
    int valid = 0;
    int diabaikan = 0;
    kumpulkanValid(jejak, list, data, valid, diabaikan);

    if (pakaiSkor) {
        selectionSortByScore(data);
    } else {
        selectionSortByPriority(data);
    }

    RankingResult hasil;
    hasil.peringkat = data;
    hasil.totalValid = valid;
    hasil.totalDiabaikan = diabaikan;
    hasil.adaData = !data.empty();
    return hasil;
}

void tampilkanRanking(std::ostream& os,
                      const LinkedList& list,
                      bool pakaiSkor,
                      bool tampilkanJejak) {
    int penanda = 0;
    Jejak catatan(tampilkanJejak ? &os : nullptr,
                  pakaiSkor ? "showRankingByScore" : "showRankingByPriority",
                  &penanda);

    const RankingResult hasil =
        bangunRanking(list, pakaiSkor, tampilkanJejak ? &os : nullptr);

    os << (pakaiSkor ? "=== Ranking skor akhir ===\n"
                     : "=== Ranking prioritas (tahap 05) ===\n");

    if (!hasil.adaData) {
        os << "(tidak ada record VALID)\n";
    } else {
        const std::ios::fmtflags flags = os.flags();
        const std::streamsize presisi = os.precision();
        os << std::fixed << std::setprecision(2);

        if (pakaiSkor) {
            os << "Peringkat\tID\tNamaLab\tM1\tM2\tS\tStatus\n";
        } else {
            os << "Peringkat\tID\tNamaLab\tPrioritas\tWaktu\tStatus\n";
        }

        for (std::size_t i = 0; i < hasil.peringkat.size(); ++i) {
            const Candidate& c = hasil.peringkat[i];
            os << (i + 1) << '\t' << c.id << '\t' << c.nama_lab << '\t';
            if (pakaiSkor) {
                os << c.m1 << '\t' << c.m2 << '\t' << c.skor_akhir << '\t';
            } else {
                os << c.prioritas_level << '\t' << c.kesesuaian_waktu << '\t';
            }
            os << statusToString(c.status) << '\n';
        }

        os.flags(flags);
        os.precision(presisi);
    }

    os << "Total VALID: " << hasil.totalValid
       << "; diabaikan (tidak valid): " << hasil.totalDiabaikan << '\n';
}

} // namespace

RankingResult buildRankingByPriority(const LinkedList& list, std::ostream* jejak) {
    return bangunRanking(list, false, jejak);
}

RankingResult buildRankingByScore(const LinkedList& list, std::ostream* jejak) {
    return bangunRanking(list, true, jejak);
}

void showRankingByPriority(std::ostream& os, const LinkedList& list, bool tampilkanJejak) {
    tampilkanRanking(os, list, false, tampilkanJejak);
}

void showRankingByScore(std::ostream& os, const LinkedList& list, bool tampilkanJejak) {
    tampilkanRanking(os, list, true, tampilkanJejak);
}
