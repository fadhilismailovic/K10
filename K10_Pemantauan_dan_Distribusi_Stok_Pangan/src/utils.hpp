#ifndef UTILS_HPP
#define UTILS_HPP

#include "model.hpp"
#include "linked_list.hpp"
#include <string>
#include <vector>

std::string trim(const std::string& s);
bool parseDouble(const std::string& s, double& out);
bool parseInt(const std::string& s, int& out);
std::vector<std::string> splitCSV(const std::string& line);

Candidate makeEmptyCandidate();
std::string validateCandidate(const Candidate& c, std::string& reason);
void computeDerived(Candidate& c);

struct LoadResult {
    bool ok = false;
    std::string message;
    int totalRows = 0;
    int loaded = 0;
    int skipped = 0;
};

LoadResult loadCSV(const std::string& path, Node*& head);
bool saveRankingCSV(const std::string& path, Node* head);
bool appendLog(const std::string& path, const std::string& line);

#endif
