#include "linked_list.h"

#include <iomanip>
#include <new>
#include <ostream>
#include <sstream>
#include <string>

LinkedList::~LinkedList() {
    clear();
}

bool LinkedList::containsId(const std::string& id) const {
    const Node* p = head_;
    while (p != nullptr) {
        if (p->data.id == id) {
            return true;
        }
        p = p->next;
    }
    return false;
}

bool LinkedList::insertBack(const Candidate& candidate) {
    if (candidate.id.empty() || containsId(candidate.id)) {
        return false;
    }

    Node* node = new (std::nothrow) Node(candidate);
    if (node == nullptr) {
        return false;
    }

    if (head_ == nullptr) {
        head_ = node;
    } else {
        Node* p = head_;
        while (p->next != nullptr) {
            p = p->next;
        }
        p->next = node;
    }
    ++size_;
    return true;
}

bool LinkedList::insertFront(const Candidate& candidate) {
    if (candidate.id.empty() || containsId(candidate.id)) {
        return false;
    }

    Node* node = new (std::nothrow) Node(candidate);
    if (node == nullptr) {
        return false;
    }

    node->next = head_;
    head_ = node;
    ++size_;
    return true;
}

bool LinkedList::insertAt(int posisi, const Candidate& candidate) {
    if (candidate.id.empty() || containsId(candidate.id)) {
        return false;
    }
    if (posisi < 0 || posisi > static_cast<int>(size_)) {
        return false;
    }

    Node* node = new (std::nothrow) Node(candidate);
    if (node == nullptr) {
        return false;
    }

    if (posisi == 0) {
        node->next = head_;
        head_ = node;
    } else {
        Node* prev = head_;
        for (int i = 1; i < posisi && prev != nullptr; ++i) {
            prev = prev->next;
        }
        if (prev == nullptr) {
            delete node;
            return false;
        }
        node->next = prev->next;
        prev->next = node;
    }
    ++size_;
    return true;
}

Node* LinkedList::findById(const std::string& id) {
    Node* p = head_;
    while (p != nullptr) {
        if (p->data.id == id) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

const Node* LinkedList::findById(const std::string& id) const {
    const Node* p = head_;
    while (p != nullptr) {
        if (p->data.id == id) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

int LinkedList::indexOf(const std::string& id) const {
    int index = 0;
    const Node* p = head_;
    while (p != nullptr) {
        if (p->data.id == id) {
            return index;
        }
        p = p->next;
        ++index;
    }
    return -1;
}

bool LinkedList::updateById(const std::string& id, const Candidate& updated) {
    if (updated.id != id) {
        return false;
    }

    Node* p = findById(id);
    if (p == nullptr) {
        return false;
    }

    const std::string idAsli = p->data.id;
    p->data = updated;
    p->data.id = idAsli;
    return true;
}

bool LinkedList::removeById(const std::string& id) {
    if (head_ == nullptr) {
        return false;
    }

    if (head_->data.id == id) {
        Node* victim = head_;
        head_ = head_->next;
        delete victim;
        --size_;
        return true;
    }

    Node* prev = head_;
    Node* cur = head_->next;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            prev->next = cur->next;
            delete cur;
            --size_;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

bool LinkedList::removeFront() {
    if (head_ == nullptr) {
        return false;
    }

    Node* victim = head_;
    head_ = head_->next;
    delete victim;
    --size_;
    return true;
}

bool LinkedList::removeBack() {
    if (head_ == nullptr) {
        return false;
    }

    if (head_->next == nullptr) {
        delete head_;
        head_ = nullptr;
        --size_;
        return true;
    }

    Node* prev = head_;
    Node* cur = head_->next;
    while (cur->next != nullptr) {
        prev = cur;
        cur = cur->next;
    }
    prev->next = nullptr;
    delete cur;
    --size_;
    return true;
}

void LinkedList::clear() {
    Node* p = head_;
    while (p != nullptr) {
        Node* next = p->next;
        delete p;
        p = next;
    }
    head_ = nullptr;
    size_ = 0;
}

void LinkedList::swap(LinkedList& other) noexcept {
    Node* tmpHead = head_;
    head_ = other.head_;
    other.head_ = tmpHead;

    int tmpSize = size_;
    size_ = other.size_;
    other.size_ = tmpSize;
}

void LinkedList::display(std::ostream& os, std::size_t maxRows) const {
    auto formatInt = [](int value) {
        if (isMissing(value)) {
            return std::string("NA");
        }
        return std::to_string(value);
    };

    auto formatDouble = [](double value) {
        if (isMissing(value)) {
            return std::string("NA");
        }
        std::ostringstream out;
        out << std::fixed << std::setprecision(1) << value;
        return out.str();
    };

    os << "ID\tNamaLab\tPemohon\tSlot\tWaktu\tDurasi\tFasilitas\tKapasitas\tPrioritas\tStatus\n";

    const Node* p = head_;
    std::size_t ditampilkan = 0;
    while (p != nullptr) {
        if (maxRows != 0 && ditampilkan >= maxRows) {
            os << "... (" << (static_cast<int>(size_) - static_cast<int>(ditampilkan))
               << " record lagi)\n";
            break;
        }

        const Candidate& c = p->data;
        os << c.id << '\t'
           << c.nama_lab << '\t'
           << c.pemohon << '\t'
           << formatInt(c.slot_tersedia) << '\t'
           << formatDouble(c.kesesuaian_waktu) << '\t'
           << formatDouble(c.durasi_jam) << '\t'
           << formatDouble(c.kesesuaian_fasilitas) << '\t'
           << formatInt(c.kapasitas_orang) << '\t'
           << formatInt(c.prioritas_level) << '\t'
           << statusToString(c.status);
        if (c.status != DataStatus::Valid && !c.alasan_status.empty()) {
            os << " (" << c.alasan_status << ')';
        }
        os << '\n';

        p = p->next;
        ++ditampilkan;
    }
}
