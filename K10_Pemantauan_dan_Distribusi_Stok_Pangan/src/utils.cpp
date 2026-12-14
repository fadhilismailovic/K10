#include "utils.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <cctype>
#include <algorithm>

std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    return s.substr(start, end - start);
}

bool parseDouble(const std::string& s, double& out) {
    std::string t = trim(s);
    if (t.empty()) return false;
    try {
        size_t idx = 0;
        double v = std::stod(t, &idx);
        if (idx != t.size()) return false;
        out = v;
        return true;
    } catch (...) {
        return false;
    }
}

bool parseInt(const std::string& s, int& out) {
    std::string t = trim(s);
    if (t.empty()) return false;
    try {
        size_t idx = 0;
        long v = std::stol(t, &idx);
        if (idx != t.size()) return false;
        out = static_cast<int>(v);
        return true;
    } catch (...) {
        return false;
    }
}

std::vector<std::string> splitCSV(const std::string& line) {
    std::vector<std::string> out;
    std::string cur;
    bool inQuote = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == '"') {
            inQuote = !inQuote;
        } else if (ch == ',' && !inQuote) {
            out.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(ch);
        }
    }
    out.push_back(cur);
    return out;
}

Candidate makeEmptyCandidate() {
    return Candidate();
}

void computeDerived(Candidate& c) {
    if (c.minimum > 0.0) {
        c.rasio = c.stok / c.minimum;
    } else {
        c.rasio = 0.0;
    }
    c.defisit = c.kebutuhan - c.tersedia;
    if (c.defisit < 0.0) c.defisit = 0.0;
}

std::string validateCandidate(const Candidate& c, std::string& reason) {
    reason.clear();
    // completeness checks for required numeric fields are represented by sentinel? 
    // In our model we parse into values; DATA_INCOMPLETE is used when fields missing during load.
    if (c.id.empty() || c.nama.empty()) {
        reason = "ID/nama kosong";
        return "DATA_INCOMPLETE";
    }
    if (c.minimum <= 0.0) {
        reason = "minimum <= 0 (rasio tidak terdefinisi)";
        return "INVALID";
    }
    if (c.stok < 0.0 || c.sisaHari < 0.0 || c.kebutuhan < 0.0 || c.tersedia < 0.0 || c.penerima < 0) {
        reason = "nilai numerik negatif tidak sah";
        return "INVALID";
    }
    if (c.urgensiLevel < 0 || c.urgensiLevel > 4) {
        reason = "urgensi_level di luar rentang 0-4";
        return "INVALID";
    }
    if (c.tersedia > c.stok + 1e-9) {
        // tersedia should not exceed stok
        reason = "tersedia melebihi stok";
        return "INVALID";
    }
    return "VALID";
}

static int colIndex(const std::vector<std::string>& header, const std::string& name) {
    for (size_t i = 0; i < header.size(); ++i) {
        if (trim(header[i]) == name) return static_cast<int>(i);
    }
    return -1;
}

LoadResult loadCSV(const std::string& path, Node*& head) {
    LoadResult res;
    std::ifstream in(path);
    if (!in) {
        res.ok = false;
        res.message = "Gagal membuka file: " + path;
        return res;
    }
    std::string line;
    if (!std::getline(in, line)) {
        res.ok = false;
        res.message = "File CSV kosong";
        return res;
    }
    std::vector<std::string> header = splitCSV(line);
    for (auto& h : header) h = trim(h);
    int iId = colIndex(header, "id");
    int iNama = colIndex(header, "nama");
    int iStok = colIndex(header, "stok_kg");
    int iMin = colIndex(header, "minimum_kg");
    int iSisa = colIndex(header, "sisa_hari");
    int iKeb = colIndex(header, "kebutuhan_kg");
    int iTer = colIndex(header, "tersedia_kg");
    int iPen = colIndex(header, "penerima_orang");
    int iUrg = colIndex(header, "urgensi_level");
    int iStatus = colIndex(header, "status");
    int iOrigin = colIndex(header, "data_origin");
    int iSeed = colIndex(header, "seed");

    if (iId < 0 || iNama < 0 || iStok < 0 || iMin < 0 || iSisa < 0 || iKeb < 0 || iTer < 0 || iPen < 0 || iUrg < 0) {
        res.ok = false;
        res.message = "Header CSV tidak lengkap untuk kolom wajib";
        return res;
    }

    // Transactional: build into temp list first
    Node* tempHead = nullptr;
    int lineNo = 1; // header
    while (std::getline(in, line)) {
        ++lineNo;
        std::string trimmedLine = trim(line);
        if (trimmedLine.empty()) continue;
        std::vector<std::string> cols = splitCSV(line);
        res.totalRows++;
        auto get = [&](int idx) -> std::string {
            if (idx < 0 || idx >= static_cast<int>(cols.size())) return "";
            return trim(cols[idx]);
        };

        Candidate c;
        c.id = get(iId);
        c.nama = get(iNama);
        c.dataOrigin = iOrigin >= 0 ? get(iOrigin) : "SYNTHETIC";
        c.seed = 42;
        if (iSeed >= 0) {
            int sv = 42; if (parseInt(get(iSeed), sv)) c.seed = sv;
        }

        std::string sStok = get(iStok), sMin = get(iMin), sSisa = get(iSisa), sKeb = get(iKeb), sTer = get(iTer), sPen = get(iPen), sUrg = get(iUrg);
        bool missing = c.id.empty() || c.nama.empty() || sStok.empty() || sMin.empty() || sSisa.empty() || sKeb.empty() || sTer.empty() || sPen.empty() || sUrg.empty();
        bool hasNA = false;
        for (const std::string& sv : {sStok,sMin,sSisa,sKeb,sTer,sPen,sUrg}) {
            std::string t = sv; for (auto& ch: t) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            if (t == "na" || t == "n/a" || t == "null" || t == "-" || t == "none") hasNA = true;
        }
        if (missing || hasNA) {
            c.status = "DATA_INCOMPLETE";
            c.catatan = "Field wajib kosong/NA (baris " + std::to_string(lineNo) + ")";
            parseDouble(sStok, c.stok); parseDouble(sMin, c.minimum); parseDouble(sSisa, c.sisaHari);
            parseDouble(sKeb, c.kebutuhan); parseDouble(sTer, c.tersedia); parseInt(sPen, c.penerima); parseInt(sUrg, c.urgensiLevel);
            computeDerived(c);
            if (!c.id.empty() && findById(tempHead, c.id) != nullptr) {
                c.status = "INVALID";
                c.catatan = "ID duplikat (baris " + std::to_string(lineNo) + ")";
            }
            insertBack(tempHead, c);
            res.loaded++;
            continue;
        }

        bool okParse = true;
        okParse = okParse && parseDouble(sStok, c.stok);
        okParse = okParse && parseDouble(sMin, c.minimum);
        okParse = okParse && parseDouble(sSisa, c.sisaHari);
        okParse = okParse && parseDouble(sKeb, c.kebutuhan);
        okParse = okParse && parseDouble(sTer, c.tersedia);
        okParse = okParse && parseInt(sPen, c.penerima);
        okParse = okParse && parseInt(sUrg, c.urgensiLevel);
        if (!okParse) {
            std::cerr << "[WARN] Baris " << lineNo << " gagal parse, record dilewati.\n";
            res.skipped++;
            continue;
        }

        computeDerived(c);
        std::string reason;
        c.status = validateCandidate(c, reason);
        c.catatan = reason;
        if (iStatus >= 0) {
            std::string fs = get(iStatus);
            if (fs == "DATA_INCOMPLETE") { c.status = "DATA_INCOMPLETE"; if (c.catatan.empty()) c.catatan = "Ditandai DATA_INCOMPLETE oleh sumber"; }
            else if (fs == "INVALID") { c.status = "INVALID"; if (c.catatan.empty()) c.catatan = "Ditandai INVALID oleh sumber"; }
        }
        if (findById(tempHead, c.id) != nullptr) {
            c.status = "INVALID";
            c.catatan = "ID duplikat (baris " + std::to_string(lineNo) + ")";
        }
        insertBack(tempHead, c);
        res.loaded++;
    }

    // commit: transactional - only replace if no parse errors
    if (res.skipped > 0) {
        clearList(tempHead);
        res.ok = false;
        res.message = "Load dibatalkan (transactional): ada " + std::to_string(res.skipped) + " baris gagal parse. Data aktif tidak diubah.";
        return res;
    }
    clearList(head);
    head = tempHead;
    res.ok = true;
    res.message = "Load selesai: " + std::to_string(res.loaded) + " record dimuat, " + std::to_string(res.skipped) + " baris gagal parse.";
    return res;
}

bool saveRankingCSV(const std::string& path, Node* head) {
    std::ofstream out(path);
    if (!out) return false;
    out << std::fixed << std::setprecision(6);
    out << "rank,id,nama,stok_kg,minimum_kg,rasio,sisa_hari,kebutuhan_kg,tersedia_kg,defisit_kg,penerima_orang,urgensi_level,status,m1,m2,s,kategori\n";
    // we expect head to be a ranking list in order (or we will print as-is)
    int rank = 0;
    Node* cur = head;
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        if (c.status == "VALID" && c.scored) {
            ++rank;
            out << rank << ",";
        } else {
            out << "" << ",";
        }
        out << c.id << ","
            << '"' << c.nama << '"' << ","
            << c.stok << ","
            << c.minimum << ","
            << c.rasio << ","
            << c.sisaHari << ","
            << c.kebutuhan << ","
            << c.tersedia << ","
            << c.defisit << ","
            << c.penerima << ","
            << c.urgensiLevel << ","
            << c.status << ","
            << c.m1 << ","
            << c.m2 << ","
            << c.s << ","
            << c.kategori << "\n";
        cur = cur->next;
    }
    return true;
}

bool appendLog(const std::string& path, const std::string& line) {
    std::ofstream out(path, std::ios::app);
    if (!out) return false;
    out << line << "\n";
    return true;
}
