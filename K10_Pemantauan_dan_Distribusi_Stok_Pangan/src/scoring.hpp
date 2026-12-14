#ifndef SCORING_HPP
#define SCORING_HPP

#include "model.hpp"
#include "linked_list.hpp"
#include <vector>

struct MinMax {
    double minVal = 0.0;
    double maxVal = 0.0;
    bool initialized = false;
};

struct ScoreContext {
    MinMax stok;
    MinMax rasio;
    MinMax sisaHari;
    MinMax defisit;
    MinMax penerima;
    bool hasValid = false;
    int validCount = 0;
};

double skorCost(double x, const MinMax& mm);
double skorUrgency(double x, const MinMax& mm);
double skorOrdinalUrgensi(int level);
std::string kategoriDariS(double s);

void buildContext(Node* head, ScoreContext& ctx);
void hitungSkorRecord(Candidate& c, const ScoreContext& ctx); // call-stack level
void hitungM1(Candidate& c, const ScoreContext& ctx);
void hitungM2(Candidate& c, const ScoreContext& ctx);
void hitungSemuaSkor(Node* head);

std::vector<Node*> collectValidNodes(Node* head);
void selectionSortRanking(std::vector<Node*>& arr);
Node* linearSearchById(Node* head, const std::string& id);

#endif
