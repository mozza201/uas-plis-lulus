#pragma once

#include "candidate.h"

#include <cstddef>
#include <iosfwd>
#include <string>

struct Node {
    Candidate data;
    Node* next = nullptr;

    Node() = default;
    explicit Node(const Candidate& nilai) : data(nilai), next(nullptr) {}
};

class LinkedList {
public:
    LinkedList() = default;
    ~LinkedList();

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;
    LinkedList(LinkedList&&) = delete;
    LinkedList& operator=(LinkedList&&) = delete;

    bool insertBack(const Candidate& candidate);
    bool insertFront(const Candidate& candidate);
    bool insertAt(int posisi, const Candidate& candidate);

    Node* findById(const std::string& id);
    const Node* findById(const std::string& id) const;
    bool containsId(const std::string& id) const;
    int indexOf(const std::string& id) const;

    bool updateById(const std::string& id, const Candidate& updated);
    bool removeById(const std::string& id);
    bool removeFront();
    bool removeBack();

    int count() const { return size_; }
    bool empty() const { return head_ == nullptr; }
    Node* head() { return head_; }
    const Node* head() const { return head_; }

    void clear();
    void swap(LinkedList& other) noexcept;
    void display(std::ostream& os, std::size_t maxRows = 0) const;

private:
    Node* head_ = nullptr;
    int size_ = 0;
};
