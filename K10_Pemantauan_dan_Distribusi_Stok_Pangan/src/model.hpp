#ifndef MODEL_HPP
#define MODEL_HPP

#include <string>

struct Candidate {
    std::string id;
    std::string nama;
    double stok = 0.0;        // kg
    double minimum = 0.0;     // kg
    double rasio = 0.0;       // stok/minimum
    double sisaHari = 0.0;    // hari
    double kebutuhan = 0.0;   // kg
    double tersedia = 0.0;    // kg
    double defisit = 0.0;     // max(0, kebutuhan-tersedia)
    int penerima = 0;         // orang
    int urgensiLevel = 0;     // 0-4
    std::string status = "DATA_INCOMPLETE"; // VALID/DATA_INCOMPLETE/INVALID
    std::string catatan;
    std::string dataOrigin = "SYNTHETIC";
    int seed = 42;

    // scores (0-100), internal precision double
    double skorStok = 0.0;
    double skorRasio = 0.0;
    double skorSisaHari = 0.0;
    double skorDefisit = 0.0;
    double skorPenerima = 0.0;
    double skorUrgensi = 0.0;
    double m1 = 0.0;
    double m2 = 0.0;
    double s = 0.0;
    std::string kategori = "-";
    bool scored = false;
};

struct Node {
    Candidate data;
    Node* next;
    Node(const Candidate& c) : data(c), next(nullptr) {}
};

struct Action {
    std::string type; // ADD, UPDATE, DELETE
    Candidate before;
    Candidate after;
};

struct StackNode {
    Action data;
    StackNode* next;
    StackNode(const Action& a) : data(a), next(nullptr) {}
};

#endif
