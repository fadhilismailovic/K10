#include "linked_list.hpp"
#include <iostream>
#include <iomanip>

Node* createNode(const Candidate& c) {
    return new Node(c);
}

void insertBack(Node*& head, const Candidate& c) {
    Node* n = createNode(c);
    if (head == nullptr) {
        head = n;
        return;
    }
    Node* cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = n;
}

void insertFront(Node*& head, const Candidate& c) {
    Node* n = createNode(c);
    n->next = head;
    head = n;
}

Node* findById(Node* head, const std::string& id) {
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

bool updateById(Node* head, const std::string& id, const Candidate& updated, Candidate& oldOut) {
    Node* target = findById(head, id);
    if (target == nullptr) return false;
    oldOut = target->data;
    target->data = updated;
    return true;
}

bool deleteById(Node*& head, const std::string& id, Candidate& deletedOut) {
    if (head == nullptr) return false;
    Node* cur = head;
    Node* prev = nullptr;
    while (cur != nullptr && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return false;
    deletedOut = cur->data;
    if (prev == nullptr) {
        head = cur->next;
    } else {
        prev->next = cur->next;
    }
    delete cur;
    return true;
}

int countNodes(Node* head) {
    int count = 0;
    Node* cur = head;
    while (cur != nullptr) {
        ++count;
        cur = cur->next;
    }
    return count;
}

void clearList(Node*& head) {
    Node* cur = head;
    while (cur != nullptr) {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    head = nullptr;
}

static std::string trunc(const std::string& s, size_t n) {
    if (s.size() <= n) return s;
    return s.substr(0, n - 1) + "~";
}

void printOne(const Candidate& c, int rank) {
    std::cout << std::fixed << std::setprecision(2);
    if (rank >= 0) std::cout << "Rank: " << rank << "\n";
    std::cout << "ID          : " << c.id << "\n";
    std::cout << "Nama        : " << c.nama << "\n";
    std::cout << "Stok        : " << c.stok << " kg\n";
    std::cout << "Minimum     : " << c.minimum << " kg\n";
    std::cout << "Rasio       : " << c.rasio << "\n";
    std::cout << "Sisa hari   : " << c.sisaHari << " hari\n";
    std::cout << "Kebutuhan   : " << c.kebutuhan << " kg\n";
    std::cout << "Tersedia    : " << c.tersedia << " kg\n";
    std::cout << "Defisit     : " << c.defisit << " kg\n";
    std::cout << "Penerima    : " << c.penerima << " orang\n";
    std::cout << "Urgensi     : " << c.urgensiLevel << " (0-4)\n";
    std::cout << "Status      : " << c.status << "\n";
    if (!c.catatan.empty()) std::cout << "Catatan     : " << c.catatan << "\n";
    if (c.scored) {
        std::cout << "M1          : " << c.m1 << "\n";
        std::cout << "M2          : " << c.m2 << "\n";
        std::cout << "S           : " << c.s << "\n";
        std::cout << "Kategori    : " << c.kategori << "\n";
    } else {
        std::cout << "Skor        : (belum dihitung / tidak termasuk ranking)\n";
    }
}

void printAll(Node* head) {
    if (head == nullptr) {
        std::cout << "(list kosong)\n";
        return;
    }
    std::cout << std::left
              << std::setw(9) << "ID"
              << std::setw(24) << "Nama"
              << std::right
              << std::setw(8) << "Stok"
              << std::setw(8) << "Min"
              << std::setw(8) << "Sisa"
              << std::setw(10) << "Defisit"
              << std::setw(8) << "Pnr"
              << std::setw(5) << "Urg"
              << std::setw(14) << "Status"
              << "\n";
    std::cout << std::string(94, '-') << "\n";
    Node* cur = head;
    std::cout << std::fixed << std::setprecision(1);
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        std::cout << std::left << std::setw(9) << c.id
                  << std::setw(24) << trunc(c.nama, 23)
                  << std::right << std::setw(8) << c.stok
                  << std::setw(8) << c.minimum
                  << std::setw(8) << c.sisaHari
                  << std::setw(10) << c.defisit
                  << std::setw(8) << c.penerima
                  << std::setw(5) << c.urgensiLevel
                  << std::setw(14) << c.status
                  << "\n";
        cur = cur->next;
    }
}

Node* cloneList(Node* head) {
    Node* newHead = nullptr;
    Node* tail = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        Node* n = createNode(cur->data);
        if (newHead == nullptr) {
            newHead = n;
            tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
        cur = cur->next;
    }
    return newHead;
}
