#pragma once

#include "candidate.h"

#include <string>

enum class AksiType {
    Tambah,
    Ubah,
    Hapus
};

const char* aksiTypeToString(AksiType tipe);

struct Aksi {
    AksiType tipe = AksiType::Tambah;
    Candidate snapshot;
    std::string id_target;
    int posisi = -1;
};

class ActionStack {
public:
    static constexpr int kKapasitas = 100;

    bool push(const Aksi& aksi);
    bool pop(Aksi& aksi);
    const Aksi* peek() const;
    const Aksi* dariAtas(int indeks) const;

    bool kosong() const;
    bool penuh() const;
    int ukuran() const;
    void clear();

private:
    Aksi items_[kKapasitas];
    int top_ = -1;
};
