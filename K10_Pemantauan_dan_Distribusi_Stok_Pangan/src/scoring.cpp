#include "scoring.hpp"
#include <iostream>
#include <limits>

static void updateMinMax(MinMax& mm, double v) {
    if (!mm.initialized) {
        mm.minVal = v;
        mm.maxVal = v;
        mm.initialized = true;
        return;
    }
    if (v < mm.minVal) mm.minVal = v;
    if (v > mm.maxVal) mm.maxVal = v;
}

double skorCost(double x, const MinMax& mm) {
    if (!mm.initialized) return 0.0;
    if (mm.maxVal == mm.minVal) return 50.0;
    return 100.0 * (mm.maxVal - x) / (mm.maxVal - mm.minVal);
}

double skorUrgency(double x, const MinMax& mm) {
    if (!mm.initialized) return 0.0;
    if (mm.maxVal == mm.minVal) return 50.0;
    return 100.0 * (x - mm.minVal) / (mm.maxVal - mm.minVal);
}

double skorOrdinalUrgensi(int level) {
    if (level <= 0) return 0.0;
    if (level >= 4) return 100.0;
    return static_cast<double>(level) * 25.0;
}

std::string kategoriDariS(double s) {
    if (s >= 75.0) return "PRIORITAS TINGGI";
    if (s >= 50.0) return "PRIORITAS SEDANG";
    return "PRIORITAS RENDAH";
}

void buildContext(Node* head, ScoreContext& ctx) {
    ctx = ScoreContext();
    Node* cur = head;
    while (cur != nullptr) {
        Candidate& c = cur->data;
        if (c.status == "VALID") {
            // ensure derived fields
            if (c.minimum > 0.0) c.rasio = c.stok / c.minimum;
            c.defisit = c.kebutuhan - c.tersedia;
            if (c.defisit < 0.0) c.defisit = 0.0;
            updateMinMax(ctx.stok, c.stok);
            updateMinMax(ctx.rasio, c.rasio);
            updateMinMax(ctx.sisaHari, c.sisaHari);
            updateMinMax(ctx.defisit, c.defisit);
            updateMinMax(ctx.penerima, static_cast<double>(c.penerima));
            ctx.hasValid = true;
            ctx.validCount++;
        }
        cur = cur->next;
    }
}

void hitungM1(Candidate& c, const ScoreContext& ctx) {
    c.skorStok = skorCost(c.stok, ctx.stok);
    c.skorRasio = skorCost(c.rasio, ctx.rasio);
    c.skorSisaHari = skorCost(c.sisaHari, ctx.sisaHari);
    c.m1 = 0.50 * c.skorStok + 0.30 * c.skorRasio + 0.20 * c.skorSisaHari;
}

void hitungM2(Candidate& c, const ScoreContext& ctx) {
    c.skorDefisit = skorUrgency(c.defisit, ctx.defisit);
    c.skorPenerima = skorUrgency(static_cast<double>(c.penerima), ctx.penerima);
    c.skorUrgensi = skorOrdinalUrgensi(c.urgensiLevel);
    c.m2 = 0.50 * c.skorDefisit + 0.30 * c.skorPenerima + 0.20 * c.skorUrgensi;
}

void hitungSkorRecord(Candidate& c, const ScoreContext& ctx) {
    // call stack: hitungSemuaSkor -> hitungSkorRecord -> hitungM1/hitungM2 -> skor*
    if (c.status != "VALID") {
        c.scored = false;
        c.kategori = "-";
        return;
    }
    if (c.minimum > 0.0) c.rasio = c.stok / c.minimum;
    c.defisit = c.kebutuhan - c.tersedia;
    if (c.defisit < 0.0) c.defisit = 0.0;
    hitungM1(c, ctx);
    hitungM2(c, ctx);
    c.s = 0.50 * c.m1 + 0.50 * c.m2;
    c.kategori = kategoriDariS(c.s);
    c.scored = true;
}

void hitungSemuaSkor(Node* head) {
    ScoreContext ctx;
    buildContext(head, ctx);
    if (!ctx.hasValid) {
        // mark all as not scored
        Node* cur = head;
        while (cur != nullptr) {
            cur->data.scored = false;
            cur = cur->next;
        }
        return;
    }
    Node* cur = head;
    while (cur != nullptr) {
        hitungSkorRecord(cur->data, ctx);
        cur = cur->next;
    }
}

std::vector<Node*> collectValidNodes(Node* head) {
    std::vector<Node*> arr;
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.status == "VALID" && cur->data.scored) {
            arr.push_back(cur);
        }
        cur = cur->next;
    }
    return arr;
}

static bool lebihPrioritas(const Node* a, const Node* b) {
    // desc S, desc M2, desc M1, asc ID
    if (a->data.s != b->data.s) return a->data.s > b->data.s;
    if (a->data.m2 != b->data.m2) return a->data.m2 > b->data.m2;
    if (a->data.m1 != b->data.m1) return a->data.m1 > b->data.m1;
    return a->data.id < b->data.id;
}

void selectionSortRanking(std::vector<Node*>& arr) {
    // Manual Selection Sort (tanpa algoritma sort STL)
    size_t n = arr.size();
    for (size_t i = 0; i + 1 < n; ++i) {
        size_t best = i;
        for (size_t j = i + 1; j < n; ++j) {
            if (lebihPrioritas(arr[j], arr[best])) {
                best = j;
            }
        }
        if (best != i) {
            Node* tmp = arr[i];
            arr[i] = arr[best];
            arr[best] = tmp;
        }
    }
}

Node* linearSearchById(Node* head, const std::string& id) {
    // Manual Linear Search (tanpa algoritma find STL)
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}
