#include "app.h"

#include "algorithms.h"
#include "csv_store.h"
#include "linked_list.h"
#include "ranking.h"
#include "scoring.h"
#include "stack_history.h"
#include "validation.h"

#include <cctype>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

enum class InputStatus {
    Ok,
    Eof,
    TidakValid
};

std::string trim(const std::string& teks) {
    std::size_t awal = 0;
    while (awal < teks.size() &&
           std::isspace(static_cast<unsigned char>(teks[awal])) != 0) {
        ++awal;
    }
    std::size_t akhir = teks.size();
    while (akhir > awal &&
           std::isspace(static_cast<unsigned char>(teks[akhir - 1])) != 0) {
        --akhir;
    }
    return teks.substr(awal, akhir - awal);
}

bool tokenKosong(const std::string& teks) {
    return teks.empty() || teks == "-" || teks == "NA" || teks == "N/A" ||
           teks == "null" || teks == "NULL";
}

std::string teksOpsional(const std::string& teks) {
    return tokenKosong(teks) ? std::string() : teks;
}

std::string formatAngka(double nilai, int desimal) {
    if (!std::isfinite(nilai)) {
        return "NA";
    }
    std::ostringstream os;
    os << std::fixed << std::setprecision(desimal) << nilai;
    return os.str();
}

InputStatus bacaBaris(std::istream& masukan,
                      std::ostream& keluaran,
                      const std::string& prompt,
                      std::string& baris) {
    keluaran << prompt;
    if (!std::getline(masukan, baris)) {
        keluaran << '\n';
        return InputStatus::Eof;
    }
    baris = trim(baris);
    return InputStatus::Ok;
}

InputStatus bacaTeks(std::istream& masukan,
                     std::ostream& keluaran,
                     const std::string& prompt,
                     std::string& nilai) {
    std::string baris;
    const InputStatus status = bacaBaris(masukan, keluaran, prompt, baris);
    if (status != InputStatus::Ok) {
        return status;
    }
    nilai = baris;
    return InputStatus::Ok;
}

InputStatus bacaInt(std::istream& masukan,
                    std::ostream& keluaran,
                    const std::string& prompt,
                    int& nilai) {
    std::string baris;
    const InputStatus status = bacaBaris(masukan, keluaran, prompt, baris);
    if (status != InputStatus::Ok) {
        return status;
    }
    if (tokenKosong(baris)) {
        nilai = kMissingInt;
        return InputStatus::Ok;
    }

    try {
        std::size_t pos = 0;
        const int hasil = std::stoi(baris, &pos);
        if (pos != baris.size()) {
            return InputStatus::TidakValid;
        }
        nilai = hasil;
        return InputStatus::Ok;
    } catch (const std::exception&) {
        return InputStatus::TidakValid;
    }
}

InputStatus bacaDouble(std::istream& masukan,
                       std::ostream& keluaran,
                       const std::string& prompt,
                       double& nilai) {
    std::string baris;
    const InputStatus status = bacaBaris(masukan, keluaran, prompt, baris);
    if (status != InputStatus::Ok) {
        return status;
    }
    if (tokenKosong(baris)) {
        nilai = kMissingDouble;
        return InputStatus::Ok;
    }

    try {
        std::size_t pos = 0;
        const double hasil = std::stod(baris, &pos);
        if (pos != baris.size() || !std::isfinite(hasil)) {
            return InputStatus::TidakValid;
        }
        nilai = hasil;
        return InputStatus::Ok;
    } catch (const std::exception&) {
        return InputStatus::TidakValid;
    }
}

bool inputAngkaGagal(InputStatus status, std::ostream& keluaran) {
    if (status == InputStatus::TidakValid) {
        keluaran << "Input numerik tidak sah; operasi dibatalkan.\n";
        return true;
    }
    return status == InputStatus::Eof;
}

void tampilkanMenu(std::ostream& keluaran, int jumlahData) {
    keluaran << "\n=== Menu K12 - data aktif: " << jumlahData << " record ===\n"
             << "1. Tampilkan data\n"
             << "2. Tambah data\n"
             << "3. Ubah data\n"
             << "4. Hapus data\n"
             << "5. Cari data (Linear Search)\n"
             << "6. Hitung skor (M1, M2, S)\n"
             << "7. Ranking skor akhir\n"
             << "8. Riwayat/Undo aksi\n"
             << "9. Simpan CSV\n"
             << "10. Muat CSV\n"
             << "0. Keluar\n";
}

void tampilkanSatu(std::ostream& keluaran, const Candidate& c) {
    keluaran << "ID\tNamaLab\tPemohon\tSlot\tWaktu\tDurasi\tFasilitas\t"
                "Kapasitas\tPrioritas\tStatus\n";
    keluaran << c.id << '\t' << c.nama_lab << '\t' << c.pemohon << '\t'
             << (isMissing(c.slot_tersedia) ? std::string("NA")
                                            : std::to_string(c.slot_tersedia))
             << '\t' << formatAngka(c.kesesuaian_waktu, 1) << '\t'
             << formatAngka(c.durasi_jam, 1) << '\t'
             << formatAngka(c.kesesuaian_fasilitas, 1) << '\t'
             << (isMissing(c.kapasitas_orang) ? std::string("NA")
                                              : std::to_string(c.kapasitas_orang))
             << '\t'
             << (isMissing(c.prioritas_level) ? std::string("NA")
                                              : std::to_string(c.prioritas_level))
             << '\t' << statusToString(c.status) << '\n';
    if (c.status != DataStatus::Valid && !c.alasan_status.empty()) {
        keluaran << "Alasan: " << c.alasan_status << '\n';
    }
}

bool bacaSemuaField(std::istream& masukan,
                    std::ostream& keluaran,
                    Candidate& candidate) {
    std::string nama;
    std::string pemohon;
    if (bacaTeks(masukan, keluaran, "nama_lab (kosong/- = tidak diketahui): ", nama) !=
        InputStatus::Ok) {
        return false;
    }
    if (bacaTeks(masukan, keluaran, "pemohon (kosong/- = tidak diketahui): ", pemohon) !=
        InputStatus::Ok) {
        return false;
    }
    candidate.nama_lab = teksOpsional(nama);
    candidate.pemohon = teksOpsional(pemohon);

    int slot = 0;
    InputStatus status = bacaInt(
        masukan, keluaran, "slot_tersedia (0-12, kosong/- = NA): ", slot);
    if (inputAngkaGagal(status, keluaran)) {
        return false;
    }
    candidate.slot_tersedia = slot;

    double waktu = 0.0;
    status = bacaDouble(
        masukan, keluaran, "kesesuaian_waktu (0-100, kosong/- = NA): ", waktu);
    if (inputAngkaGagal(status, keluaran)) {
        return false;
    }
    candidate.kesesuaian_waktu = waktu;

    double durasi = 0.0;
    status = bacaDouble(
        masukan, keluaran, "durasi_jam (>0-8, kosong/- = NA): ", durasi);
    if (inputAngkaGagal(status, keluaran)) {
        return false;
    }
    candidate.durasi_jam = durasi;

    double fasilitas = 0.0;
    status = bacaDouble(
        masukan, keluaran, "kesesuaian_fasilitas (0-100, kosong/- = NA): ", fasilitas);
    if (inputAngkaGagal(status, keluaran)) {
        return false;
    }
    candidate.kesesuaian_fasilitas = fasilitas;

    int kapasitas = 0;
    status = bacaInt(
        masukan, keluaran, "kapasitas_orang (0-60, kosong/- = NA): ", kapasitas);
    if (inputAngkaGagal(status, keluaran)) {
        return false;
    }
    candidate.kapasitas_orang = kapasitas;

    int prioritas = 0;
    status = bacaInt(
        masukan, keluaran, "prioritas_level (0-4, kosong/- = NA): ", prioritas);
    if (inputAngkaGagal(status, keluaran)) {
        return false;
    }
    candidate.prioritas_level = prioritas;

    return true;
}

void catatAksi(std::ostream& keluaran,
               ActionStack& riwayat,
               const Aksi& aksi) {
    if (!riwayat.push(aksi)) {
        keluaran << "Peringatan: riwayat penuh (" << ActionStack::kKapasitas
                 << " aksi); aksi ini tidak dapat di-undo.\n";
    }
}

void tambahData(std::istream& masukan,
                std::ostream& keluaran,
                LinkedList& list,
                ActionStack& riwayat,
                bool& skorAktual) {
    keluaran << "\n== Tambah data ==\n";
    std::string id;
    if (bacaTeks(masukan, keluaran, "ID baru: ", id) != InputStatus::Ok) {
        return;
    }
    id = trim(id);
    if (id.empty()) {
        keluaran << "ID tidak boleh kosong; operasi dibatalkan.\n";
        return;
    }
    if (list.containsId(id)) {
        keluaran << "ID sudah ada: " << id << "; operasi dibatalkan.\n";
        return;
    }

    Candidate candidate;
    candidate.id = id;
    if (!bacaSemuaField(masukan, keluaran, candidate)) {
        return;
    }
    candidate.data_origin = "SYNTHETIC";
    candidate.seed = 42;

    classifyCandidate(candidate);
    if (!list.insertBack(candidate)) {
        keluaran << "Gagal menambah record (duplikat atau memori tidak cukup).\n";
        return;
    }

    Aksi aksi;
    aksi.tipe = AksiType::Tambah;
    aksi.snapshot = candidate;
    aksi.id_target = candidate.id;
    aksi.posisi = list.count() - 1;
    catatAksi(keluaran, riwayat, aksi);

    skorAktual = false;
    keluaran << "Record " << candidate.id << " ditambahkan dengan status "
             << statusToString(candidate.status) << ".\n";
    if (candidate.status != DataStatus::Valid && !candidate.alasan_status.empty()) {
        keluaran << "Alasan: " << candidate.alasan_status << '\n';
    }
}

void ubahData(std::istream& masukan,
              std::ostream& keluaran,
              LinkedList& list,
              ActionStack& riwayat,
              bool& skorAktual) {
    keluaran << "\n== Ubah data ==\n";
    std::string id;
    if (bacaTeks(masukan, keluaran, "ID yang diubah: ", id) != InputStatus::Ok) {
        return;
    }
    id = trim(id);
    if (id.empty()) {
        keluaran << "ID tidak boleh kosong; operasi dibatalkan.\n";
        return;
    }

    const Node* node = linearSearchById(list, id);
    if (node == nullptr) {
        keluaran << "Data dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    const Candidate lama = node->data;
    keluaran << "Data lama:\n";
    tampilkanSatu(keluaran, lama);
    keluaran << "Masukkan nilai baru (ID tetap).\n";

    Candidate baru = lama;
    if (!bacaSemuaField(masukan, keluaran, baru)) {
        return;
    }
    baru.id = id;

    classifyCandidate(baru);
    if (!list.updateById(id, baru)) {
        keluaran << "Gagal mengubah record.\n";
        return;
    }

    Aksi aksi;
    aksi.tipe = AksiType::Ubah;
    aksi.snapshot = lama;
    aksi.id_target = id;
    aksi.posisi = list.indexOf(id);
    catatAksi(keluaran, riwayat, aksi);

    skorAktual = false;
    keluaran << "Record " << id << " diubah dengan status "
             << statusToString(baru.status) << ".\n";
    if (baru.status != DataStatus::Valid && !baru.alasan_status.empty()) {
        keluaran << "Alasan: " << baru.alasan_status << '\n';
    }
}

void hapusData(std::istream& masukan,
               std::ostream& keluaran,
               LinkedList& list,
               ActionStack& riwayat,
               bool& skorAktual) {
    keluaran << "\n== Hapus data ==\n";
    std::string id;
    if (bacaTeks(masukan, keluaran, "ID yang dihapus: ", id) != InputStatus::Ok) {
        return;
    }
    id = trim(id);
    if (id.empty()) {
        keluaran << "ID tidak boleh kosong; operasi dibatalkan.\n";
        return;
    }

    const Node* node = linearSearchById(list, id);
    if (node == nullptr) {
        keluaran << "Data dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    const Candidate lama = node->data;
    const int posisi = list.indexOf(id);
    if (posisi < 0 || !list.removeById(id)) {
        keluaran << "Gagal menghapus record.\n";
        return;
    }

    Aksi aksi;
    aksi.tipe = AksiType::Hapus;
    aksi.snapshot = lama;
    aksi.id_target = id;
    aksi.posisi = posisi;
    catatAksi(keluaran, riwayat, aksi);

    skorAktual = false;
    keluaran << "Record " << id << " dihapus. Jumlah data: " << list.count()
             << ".\n";
}

void cariData(std::istream& masukan,
              std::ostream& keluaran,
              const LinkedList& list) {
    keluaran << "\n== Cari data ==\n"
             << "1. Berdasarkan ID\n"
             << "2. Berdasarkan nama lab\n"
             << "0. Batal\n";

    int pilihan = 0;
    const InputStatus status = bacaInt(masukan, keluaran, "Pilihan: ", pilihan);
    if (inputAngkaGagal(status, keluaran)) {
        return;
    }

    const Node* hasil = nullptr;
    if (pilihan == 0) {
        keluaran << "Pencarian dibatalkan.\n";
        return;
    }
    if (pilihan == 1) {
        std::string id;
        if (bacaTeks(masukan, keluaran, "ID: ", id) != InputStatus::Ok) {
            return;
        }
        id = trim(id);
        if (id.empty()) {
            keluaran << "ID tidak boleh kosong.\n";
            return;
        }
        hasil = linearSearchById(list, id);
    } else if (pilihan == 2) {
        std::string nama;
        if (bacaTeks(masukan, keluaran, "Nama lab: ", nama) != InputStatus::Ok) {
            return;
        }
        nama = trim(nama);
        if (nama.empty()) {
            keluaran << "Nama lab tidak boleh kosong.\n";
            return;
        }
        hasil = linearSearchByLab(list, nama);
    } else {
        keluaran << "Pilihan pencarian tidak dikenal.\n";
        return;
    }

    if (hasil == nullptr) {
        keluaran << "Data tidak ditemukan.\n";
        return;
    }
    keluaran << "Hasil pencarian:\n";
    tampilkanSatu(keluaran, hasil->data);
}

ScoringStats hitungSkor(std::ostream& keluaran, LinkedList& list) {
    const ScoringStats stats = hitungSkorAkhir(list);
    keluaran << "\n== Skor M1, M2, dan S ==\n"
             << "M1 = 0.50*s_slot + 0.30*s_waktu + 0.20*s_durasi\n"
             << "M2 = 0.45*s_fasilitas + 0.35*s_kapasitas + 0.20*s_prioritas\n"
             << "S  = 0.50*M1 + 0.50*M2\n";

    if (!stats.adaDataValid) {
        keluaran << "Tidak ada record VALID; skor tidak dihitung (E002).\n";
        return stats;
    }

    keluaran << "Batas M1: slot " << stats.m1.slotMin << ".." << stats.m1.slotMax
             << ", waktu " << formatAngka(stats.m1.waktuMin, 2) << ".."
             << formatAngka(stats.m1.waktuMax, 2) << ", durasi "
             << formatAngka(stats.m1.durasiMin, 2) << ".."
             << formatAngka(stats.m1.durasiMax, 2) << '\n';
    keluaran << "Batas M2: fasilitas " << formatAngka(stats.m2.fasilitasMin, 2)
             << ".." << formatAngka(stats.m2.fasilitasMax, 2) << ", kapasitas "
             << stats.m2.kapasitasMin << ".." << stats.m2.kapasitasMax
             << ", ordinal prioritas " << stats.m2.prioritasOrdinalMin << ".."
             << stats.m2.prioritasOrdinalMax << '\n';

    if (stats.m1.slotMin == stats.m1.slotMax) {
        keluaran << "Catatan: slot_tersedia max==min ("
                 << stats.m1.slotMin << ") -> skor indikator 50.\n";
    }
    if (stats.m1.waktuMin == stats.m1.waktuMax) {
        keluaran << "Catatan: kesesuaian_waktu max==min ("
                 << formatAngka(stats.m1.waktuMin, 2)
                 << ") -> skor indikator 50.\n";
    }
    if (stats.m1.durasiMin == stats.m1.durasiMax) {
        keluaran << "Catatan: durasi_jam max==min ("
                 << formatAngka(stats.m1.durasiMin, 2)
                 << ") -> skor indikator 50.\n";
    }
    if (stats.m2.fasilitasMin == stats.m2.fasilitasMax) {
        keluaran << "Catatan: kesesuaian_fasilitas max==min ("
                 << formatAngka(stats.m2.fasilitasMin, 2)
                 << ") -> skor indikator 50.\n";
    }
    if (stats.m2.kapasitasMin == stats.m2.kapasitasMax) {
        keluaran << "Catatan: kapasitas_orang max==min ("
                 << stats.m2.kapasitasMin << ") -> skor indikator 50.\n";
    }
    if (stats.m2.prioritasOrdinalMin == stats.m2.prioritasOrdinalMax) {
        keluaran << "Catatan: ordinal prioritas max==min ("
                 << stats.m2.prioritasOrdinalMin
                 << ") -> skor indikator 50.\n";
    }

    keluaran << "ID\ts_slot\ts_waktu\ts_durasi\tM1\ts_fasilitas\ts_kapasitas\t"
                "s_prioritas\tM2\tS\tStatus\n";

    const Node* node = list.head();
    while (node != nullptr) {
        const Candidate& c = node->data;
        if (c.status == DataStatus::Valid) {
            keluaran << c.id << '\t' << formatAngka(c.s_slot, 2) << '\t'
                     << formatAngka(c.s_waktu, 2) << '\t'
                     << formatAngka(c.s_durasi, 2) << '\t'
                     << formatAngka(c.m1, 2) << '\t'
                     << formatAngka(c.s_fasilitas, 2) << '\t'
                     << formatAngka(c.s_kapasitas, 2) << '\t'
                     << formatAngka(c.s_prioritas, 2) << '\t'
                     << formatAngka(c.m2, 2) << '\t'
                     << formatAngka(c.skor_akhir, 2) << '\t'
                     << statusToString(c.status) << '\n';
        } else {
            keluaran << c.id << "\tNA\tNA\tNA\tNA\tNA\tNA\tNA\tNA\tNA\t"
                     << statusToString(c.status);
            if (!c.alasan_status.empty()) {
                keluaran << " (" << c.alasan_status << ')';
            }
            keluaran << '\n';
        }
        node = node->next;
    }

    keluaran << "Total: " << stats.total << "; VALID: " << stats.valid
             << "; dihitung: " << stats.dihitung << "; tidak masuk ranking: "
             << (stats.total - stats.dihitung) << '\n';
    return stats;
}

void tampilkanRanking(std::ostream& keluaran, LinkedList& list, bool& skorAktual) {
    if (!skorAktual) {
        keluaran << "Skor belum aktual; menghitung ulang sebelum ranking.\n";
        hitungSkor(keluaran, list);
        skorAktual = true;
    }

    const RankingResult hasil = buildRankingByScore(list);
    keluaran << "\n== Ranking skor akhir (Selection Sort) ==\n";
    if (!hasil.adaData) {
        keluaran << "Tidak ada record VALID; ranking kosong (E002).\n";
        return;
    }

    keluaran << "Peringkat\tID\tNamaLab\tM1\tM2\tS\tStatus\n";
    for (std::size_t i = 0; i < hasil.peringkat.size(); ++i) {
        const Candidate& c = hasil.peringkat[i];
        keluaran << (i + 1) << '\t' << c.id << '\t' << c.nama_lab << '\t'
                 << formatAngka(c.m1, 2) << '\t' << formatAngka(c.m2, 2) << '\t'
                 << formatAngka(c.skor_akhir, 2) << '\t'
                 << statusToString(c.status) << '\n';
    }

    keluaran << "\nTidak masuk ranking (bukan VALID):\n";
    bool adaDiabaikan = false;
    const Node* node = list.head();
    while (node != nullptr) {
        const Candidate& c = node->data;
        if (c.status != DataStatus::Valid) {
            adaDiabaikan = true;
            keluaran << "- " << c.id << " [" << statusToString(c.status) << "]";
            if (!c.alasan_status.empty()) {
                keluaran << " " << c.alasan_status;
            }
            keluaran << '\n';
        }
        node = node->next;
    }
    if (!adaDiabaikan) {
        keluaran << "(tidak ada; seluruh record VALID)\n";
    }
    keluaran << "Total VALID: " << hasil.totalValid
             << "; diabaikan: " << hasil.totalDiabaikan << '\n';
}

bool terapkanUndo(std::ostream& keluaran,
                  LinkedList& list,
                  const Aksi& aksi) {
    switch (aksi.tipe) {
        case AksiType::Tambah:
            if (!list.removeById(aksi.id_target)) {
                keluaran << "Undo TAMBAH gagal: record " << aksi.id_target
                         << " tidak ditemukan.\n";
                return false;
            }
            keluaran << "Undo TAMBAH: record " << aksi.id_target
                     << " dihapus kembali.\n";
            return true;
        case AksiType::Ubah:
            if (!list.updateById(aksi.id_target, aksi.snapshot)) {
                keluaran << "Undo UBAH gagal: record " << aksi.id_target
                         << " tidak dapat dikembalikan.\n";
                return false;
            }
            keluaran << "Undo UBAH: record " << aksi.id_target
                     << " dikembalikan ke nilai sebelum perubahan.\n";
            return true;
        case AksiType::Hapus:
            if (aksi.posisi < 0 ||
                !list.insertAt(aksi.posisi, aksi.snapshot)) {
                keluaran << "Undo HAPUS gagal: record " << aksi.id_target
                         << " tidak dapat dikembalikan pada posisi "
                         << aksi.posisi << ".\n";
                return false;
            }
            keluaran << "Undo HAPUS: record " << aksi.id_target
                     << " dikembalikan pada posisi " << aksi.posisi << ".\n";
            return true;
    }
    return false;
}

void tampilkanRiwayat(std::istream& masukan,
                      std::ostream& keluaran,
                      LinkedList& list,
                      ActionStack& riwayat,
                      bool& skorAktual) {
    keluaran << "\n== Riwayat aksi (Stack LIFO) ==\n";
    if (riwayat.kosong()) {
        keluaran << "Riwayat kosong (E006). Tidak ada aksi untuk di-undo.\n";
        return;
    }

    keluaran << "Aksi tercatat: " << riwayat.ukuran() << '/'
             << ActionStack::kKapasitas << "; terbaru di atas.\n";
    for (int i = 0; i < riwayat.ukuran(); ++i) {
        const Aksi* aksi = riwayat.dariAtas(i);
        if (aksi == nullptr) {
            break;
        }
        keluaran << "  [" << (i + 1) << "] "
                 << aksiTypeToString(aksi->tipe) << ' '
                 << aksi->id_target;
        if (aksi->tipe == AksiType::Hapus) {
            keluaran << " (posisi " << aksi->posisi << ')';
        }
        keluaran << '\n';
    }

    std::string jawab;
    if (bacaTeks(masukan,
                 keluaran,
                 "Undo aksi terakhir? (y/n): ",
                 jawab) != InputStatus::Ok) {
        return;
    }
    if (jawab != "y" && jawab != "Y" && jawab != "ya" && jawab != "YA" &&
        jawab != "yes" && jawab != "YES") {
        keluaran << "Undo dibatalkan.\n";
        return;
    }

    const Aksi* teratas = riwayat.peek();
    if (teratas == nullptr) {
        keluaran << "Riwayat kosong (E006).\n";
        return;
    }
    const Aksi salinan = *teratas;
    if (!terapkanUndo(keluaran, list, salinan)) {
        keluaran << "Undo gagal; riwayat dipertahankan.\n";
        return;
    }

    Aksi dihapus;
    riwayat.pop(dihapus);
    skorAktual = false;
    keluaran << "Undo berhasil. Sisa riwayat: " << riwayat.ukuran() << ".\n";
}

void simpanData(std::istream& masukan,
                std::ostream& keluaran,
                const LinkedList& list,
                const std::string& pathDefault) {
    keluaran << "\n== Simpan CSV ==\n";
    std::string path;
    if (bacaTeks(masukan,
                 keluaran,
                 "Path CSV tujuan (kosong = " + pathDefault + "): ",
                 path) != InputStatus::Ok) {
        return;
    }
    if (path.empty()) {
        path = pathDefault;
    }

    const SaveResult hasil = simpanCsv(path, list);
    if (hasil.berhasil) {
        keluaran << "Simpan CSV berhasil: " << hasil.barisDitulis
                 << " record ke " << path << ".\n";
    } else {
        keluaran << "Simpan CSV gagal: " << hasil.pesan << ".\n";
    }
}

bool muatPath(std::ostream& keluaran,
              LinkedList& list,
              const std::string& path,
              ActionStack& riwayat,
              bool& skorAktual,
              int jumlahDiharapkan) {
    const LoadValidResult hasil =
        muatCsvValid(path, list, jumlahDiharapkan);

    keluaran << "File: " << path << '\n';
    if (!hasil.fileOpened) {
        keluaran << "Gagal membuka file; data aktif tidak diubah.\n";
    } else if (!hasil.headerValid) {
        keluaran << "Header tidak valid; data aktif tidak diubah.\n";
    } else {
        keluaran << "Baris data: " << hasil.dataLines
                 << "; dimuat: " << hasil.loaded
                 << "; ditolak: " << hasil.rejected << '\n';
        keluaran << "Status dimuat: VALID=" << hasil.loaded
                 << ", DATA_INCOMPLETE=" << hasil.incomplete
                 << ", INVALID=" << hasil.invalid << '\n';
    }

    for (const LoadIssue& issue : hasil.issues) {
        keluaran << "  baris " << issue.line << ": " << issue.message << '\n';
    }

    if (!hasil.berhasil) {
        keluaran << "Alasan: " << hasil.pesan << ".\n"
                 << "Data aktif tidak diganti.\n";
        return false;
    }

    riwayat.clear();
    skorAktual = false;
    keluaran << "Data aktif diganti: " << list.count()
             << " record; riwayat aksi dikosongkan.\n";
    return true;
}

void muatData(std::istream& masukan,
              std::ostream& keluaran,
              LinkedList& list,
              const std::string& pathDefault,
              ActionStack& riwayat,
              bool& skorAktual) {
    keluaran << "\n== Muat CSV ==\n";
    std::string path;
    if (bacaTeks(masukan,
                 keluaran,
                 "Path CSV (kosong = " + pathDefault + "): ",
                 path) != InputStatus::Ok) {
        return;
    }
    if (path.empty()) {
        path = pathDefault;
    }

    if (muatPath(keluaran, list, path, riwayat, skorAktual, 30)) {
        keluaran << "Muat berhasil.\n";
    } else {
        keluaran << "Muat gagal; data aktif dipertahankan.\n";
    }
}

} // namespace

int jalankanAplikasi(std::istream& masukan,
                     std::ostream& keluaran,
                     const std::string& pathAwal) {
    LinkedList list;
    ActionStack riwayat;
    bool skorAktual = false;

    keluaran << "=== K12 - Pengelolaan Penggunaan Laboratorium ===\n"
             << "Aplikasi console simulasi UAS; data fiktif.\n"
             << "Memuat data awal:\n";
    muatPath(keluaran, list, pathAwal, riwayat, skorAktual, 30);

    while (true) {
        tampilkanMenu(keluaran, list.count());

        std::string baris;
        const InputStatus status = bacaBaris(masukan, keluaran, "Pilihan: ", baris);
        if (status == InputStatus::Eof) {
            keluaran << "Input berakhir (EOF); keluar dengan aman.\n";
            break;
        }
        if (baris.empty()) {
            keluaran << "Pilihan tidak boleh kosong.\n";
            continue;
        }

        int pilihan = -1;
        try {
            std::size_t pos = 0;
            pilihan = std::stoi(baris, &pos);
            if (pos != baris.size()) {
                keluaran << "Pilihan harus berupa angka bulat.\n";
                continue;
            }
        } catch (const std::exception&) {
            keluaran << "Pilihan harus berupa angka bulat.\n";
            continue;
        }

        switch (pilihan) {
            case 1:
                keluaran << "\n== Data laboratorium ==\n";
                if (list.empty()) {
                    keluaran << "(list kosong)\n";
                } else {
                    list.display(keluaran);
                }
                break;
            case 2:
                tambahData(masukan, keluaran, list, riwayat, skorAktual);
                break;
            case 3:
                ubahData(masukan, keluaran, list, riwayat, skorAktual);
                break;
            case 4:
                hapusData(masukan, keluaran, list, riwayat, skorAktual);
                break;
            case 5:
                cariData(masukan, keluaran, list);
                break;
            case 6:
                hitungSkor(keluaran, list);
                skorAktual = true;
                break;
            case 7:
                tampilkanRanking(keluaran, list, skorAktual);
                break;
            case 8:
                tampilkanRiwayat(masukan, keluaran, list, riwayat, skorAktual);
                break;
            case 9:
                simpanData(masukan, keluaran, list, pathAwal);
                break;
            case 10:
                muatData(masukan, keluaran, list, pathAwal, riwayat,
                         skorAktual);
                break;
            case 0:
                keluaran << "Keluar. Data linked list dibersihkan.\n";
                list.clear();
                return 0;
            default:
                keluaran << "Pilihan tidak dikenal. Gunakan 0-10.\n";
                break;
        }
    }

    list.clear();
    return 0;
}
