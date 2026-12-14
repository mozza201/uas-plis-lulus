#include "stack_history.h"

const char* aksiTypeToString(AksiType tipe) {
    switch (tipe) {
        case AksiType::Tambah:
            return "TAMBAH";
        case AksiType::Ubah:
            return "UBAH";
        case AksiType::Hapus:
            return "HAPUS";
    }
    return "TIDAK_DIKENAL";
}

bool ActionStack::push(const Aksi& aksi) {
    if (penuh()) {
        return false;
    }
    ++top_;
    items_[top_] = aksi;
    return true;
}

bool ActionStack::pop(Aksi& aksi) {
    if (kosong()) {
        return false;
    }
    aksi = items_[top_];
    --top_;
    return true;
}

const Aksi* ActionStack::peek() const {
    if (kosong()) {
        return nullptr;
    }
    return &items_[top_];
}

const Aksi* ActionStack::dariAtas(int indeks) const {
    if (indeks < 0 || indeks > top_) {
        return nullptr;
    }
    return &items_[top_ - indeks];
}

bool ActionStack::kosong() const {
    return top_ < 0;
}

bool ActionStack::penuh() const {
    return top_ >= kKapasitas - 1;
}

int ActionStack::ukuran() const {
    return top_ + 1;
}

void ActionStack::clear() {
    top_ = -1;
}
