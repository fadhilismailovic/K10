#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <fstream>
#include "model.hpp"
#include "linked_list.hpp"
#include "utils.hpp"
#include "stack.hpp"
#include "scoring.hpp"

static std::string promptLine(const std::string& label) {
    std::cout << label;
    std::string s;
    std::getline(std::cin, s);
    return trim(s);
}

static void showMenu() {
    std::cout << "\n=== K10 - Pemantauan & Distribusi Stok Pangan ===\n";
    std::cout << "1. Muat dataset CSV\n";
    std::cout << "2. Tampilkan semua data\n";
    std::cout << "3. Tampilkan detail (cari by ID)\n";
    std::cout << "4. Tambah record (CRUD)\n";
    std::cout << "5. Ubah record (CRUD)\n";
    std::cout << "6. Hapus record (CRUD)\n";
    std::cout << "7. Undo aksi terakhir (Stack)\n";
    std::cout << "8. Hitung skor & ranking\n";
    std::cout << "9. Cari record by ID (Linear Search)\n";
    std::cout << "10. Simpan hasil ranking ke file\n";
    std::cout << "11. Laporan ringkas\n";
    std::cout << "12. Tampilkan riwayat aksi (Stack)\n";
    std::cout << "0. Keluar\n";
    std::cout << "Pilih: ";
}

static void setDerivedAndValidate(Candidate& c) {
    computeDerived(c);
    std::string reason;
    c.status = validateCandidate(c, reason);
    c.catatan = reason;
    c.scored = false;
    c.kategori = "-";
}

static bool inputCandidate(Candidate& c, bool isNew) {
    std::cout << "(kosongkan field numerik untuk menandai DATA_INCOMPLETE)\n";
    std::string id = promptLine("ID: ");
    if (id.empty()) { std::cout << "ID wajib diisi.\n"; return false; }
    c.id = id;
    c.nama = promptLine("Nama: ");
    if (c.nama.empty()) { std::cout << "Nama wajib diisi.\n"; return false; }

    std::string sStok = promptLine("Stok (kg): ");
    std::string sMin = promptLine("Minimum (kg): ");
    std::string sSisa = promptLine("Sisa hari: ");
    std::string sKeb = promptLine("Kebutuhan (kg): ");
    std::string sTer = promptLine("Tersedia (kg): ");
    std::string sPen = promptLine("Penerima (orang): ");
    std::string sUrg = promptLine("Urgensi level (0-4): ");

    bool missing = sStok.empty() || sMin.empty() || sSisa.empty() || sKeb.empty() || sTer.empty() || sPen.empty() || sUrg.empty();
    if (missing) {
        // mark incomplete but keep what is parseable
        parseDouble(sStok, c.stok);
        parseDouble(sMin, c.minimum);
        parseDouble(sSisa, c.sisaHari);
        parseDouble(sKeb, c.kebutuhan);
        parseDouble(sTer, c.tersedia);
        parseInt(sPen, c.penerima);
        parseInt(sUrg, c.urgensiLevel);
        computeDerived(c);
        c.status = "DATA_INCOMPLETE";
        c.catatan = "Field wajib kosong";
        c.dataOrigin = "SYNTHETIC";
        c.seed = 42;
        c.scored = false;
        return true;
    }

    double v;
    int iv;
    if (!parseDouble(sStok, v)) { std::cout << "Stok tidak valid.\n"; return false; } c.stok = v;
    if (!parseDouble(sMin, v)) { std::cout << "Minimum tidak valid.\n"; return false; } c.minimum = v;
    if (!parseDouble(sSisa, v)) { std::cout << "Sisa hari tidak valid.\n"; return false; } c.sisaHari = v;
    if (!parseDouble(sKeb, v)) { std::cout << "Kebutuhan tidak valid.\n"; return false; } c.kebutuhan = v;
    if (!parseDouble(sTer, v)) { std::cout << "Tersedia tidak valid.\n"; return false; } c.tersedia = v;
    if (!parseInt(sPen, iv)) { std::cout << "Penerima tidak valid.\n"; return false; } c.penerima = iv;
    if (!parseInt(sUrg, iv)) { std::cout << "Urgensi tidak valid.\n"; return false; } c.urgensiLevel = iv;
    c.dataOrigin = "SYNTHETIC";
    c.seed = 42;
    setDerivedAndValidate(c);
    (void)isNew;
    return true;
}

static void doLoad(Node*& head, UndoStack& st, bool& scoredFlag) {
    std::string path = promptLine("Path CSV [data/dataset_synthetic.csv]: ");
    if (path.empty()) path = "data/dataset_synthetic.csv";
    clearList(head);
    clearStack(st);
    scoredFlag = false;
    LoadResult r = loadCSV(path, head);
    std::cout << r.message << "\n";
    if (r.ok) {
        std::cout << "Total node di list: " << countNodes(head) << "\n";
    }
}

static void doShowAll(Node* head) {
    std::cout << "\n-- Daftar Data (" << countNodes(head) << " record) --\n";
    printAll(head);
}

static void doShowDetail(Node* head) {
    std::string id = promptLine("Masukkan ID: ");
    Node* n = linearSearchById(head, id);
    if (n == nullptr) {
        std::cout << "Data dengan ID '" << id << "' tidak ditemukan.\n";
        return;
    }
    printOne(n->data);
}

static void doAdd(Node*& head, UndoStack& st, bool& scoredFlag) {
    Candidate c;
    if (!inputCandidate(c, true)) return;
    if (findById(head, c.id) != nullptr) {
        std::cout << "Gagal: ID sudah ada.\n";
        return;
    }
    insertBack(head, c);
    Action a; a.type = "ADD"; a.after = c;
    pushAction(st, a);
    scoredFlag = false; // data changed
    std::cout << "Record ditambahkan. Status=" << c.status << "\n";
}

static void doUpdate(Node* head, UndoStack& st, bool& scoredFlag) {
    std::string id = promptLine("ID yang akan diubah: ");
    Node* target = findById(head, id);
    if (target == nullptr) {
        std::cout << "ID tidak ditemukan.\n";
        return;
    }
    std::cout << "Data lama:\n";
    printOne(target->data);
    std::cout << "Masukkan data baru:\n";
    Candidate c = target->data; // keep some defaults
    Candidate input;
    if (!inputCandidate(input, false)) return;
    // enforce ID consistency
    if (input.id != id) {
        // allow changing ID only if not duplicate
        if (findById(head, input.id) != nullptr) {
            std::cout << "Gagal: ID baru sudah digunakan.\n";
            return;
        }
    }
    c = input;
    Candidate old;
    if (updateById(head, id, c, old)) {
        Action a; a.type = "UPDATE"; a.before = old; a.after = c;
        pushAction(st, a);
        scoredFlag = false;
        std::cout << "Record diubah. Status=" << c.status << "\n";
    } else {
        std::cout << "Gagal mengubah record.\n";
    }
}

static void doDelete(Node*& head, UndoStack& st, bool& scoredFlag) {
    std::string id = promptLine("ID yang akan dihapus: ");
    Candidate deleted;
    if (deleteById(head, id, deleted)) {
        Action a; a.type = "DELETE"; a.before = deleted;
        pushAction(st, a);
        scoredFlag = false;
        std::cout << "Record " << id << " dihapus.\n";
    } else {
        std::cout << "ID tidak ditemukan.\n";
    }
}

static void doUndo(Node*& head, UndoStack& st, bool& scoredFlag) {
    Action a;
    if (!popAction(st, a)) {
        std::cout << "Tidak ada aksi untuk di-undo.\n";
        return;
    }
    if (a.type == "ADD") {
        Candidate dummy;
        if (deleteById(head, a.after.id, dummy)) {
            std::cout << "Undo ADD: record " << a.after.id << " dihapus kembali.\n";
        } else {
            std::cout << "Undo ADD gagal: record tidak ditemukan.\n";
        }
    } else if (a.type == "DELETE") {
        if (findById(head, a.before.id) != nullptr) {
            std::cout << "Undo DELETE gagal: ID sudah ada.\n";
        } else {
            insertBack(head, a.before);
            std::cout << "Undo DELETE: record " << a.before.id << " dipulihkan.\n";
        }
    } else if (a.type == "UPDATE") {
        Candidate old;
        // update by after.id (current) back to before
        std::string key = a.after.id;
        Node* target = findById(head, key);
        if (target == nullptr) {
            // maybe ID was changed; try before.id
            target = findById(head, a.before.id);
            key = a.before.id;
        }
        if (target == nullptr) {
            std::cout << "Undo UPDATE gagal: record tidak ditemukan.\n";
        } else {
            if (updateById(head, key, a.before, old)) {
                std::cout << "Undo UPDATE: record " << a.before.id << " dipulihkan.\n";
            } else {
                std::cout << "Undo UPDATE gagal.\n";
            }
        }
    } else {
        std::cout << "Aksi undo tidak dikenal.\n";
    }
    scoredFlag = false;
}

static void printRanking(const std::vector<Node*>& ranking) {
    std::cout << "\n-- Ranking Prioritas (VALID saja) --\n";
    std::cout << std::left << std::setw(5) << "Rank"
              << std::setw(9) << "ID"
              << std::setw(24) << "Nama"
              << std::right << std::setw(8) << "M1"
              << std::setw(8) << "M2"
              << std::setw(8) << "S"
              << "  " << std::left << std::setw(18) << "Kategori" << "\n";
    std::cout << std::string(84, '-') << "\n";
    std::cout << std::fixed << std::setprecision(2);
    int rank = 0;
    for (size_t i = 0; i < ranking.size(); ++i) {
        const Candidate& c = ranking[i]->data;
        ++rank;
        std::cout << std::left << std::setw(5) << rank
                  << std::setw(9) << c.id
                  << std::setw(24) << (c.nama.size() > 23 ? c.nama.substr(0,22)+"~" : c.nama)
                  << std::right << std::setw(8) << c.m1
                  << std::setw(8) << c.m2
                  << std::setw(8) << c.s
                  << "  " << std::left << std::setw(18) << c.kategori << "\n";
    }
    if (ranking.empty()) std::cout << "(tidak ada record VALID untuk diranking)\n";
}

static void doHitungRanking(Node* head, std::vector<Node*>& ranking, bool& scoredFlag) {
    hitungSemuaSkor(head);
    ranking = collectValidNodes(head);
    selectionSortRanking(ranking);
    scoredFlag = true;
    printRanking(ranking);
    std::cout << "Total VALID diranking: " << ranking.size() << "\n";
}

static void doSaveRanking(Node* head, std::vector<Node*>& ranking, bool scoredFlag) {
    if (!scoredFlag) {
        std::cout << "Belum ada hasil ranking. Jalankan menu 8 dulu.\n";
        return;
    }
    std::string path = promptLine("Path output [output/hasil_ranking.csv]: ");
    if (path.empty()) path = "output/hasil_ranking.csv";
    // save ranking order (VALID) followed by non-valid
    std::ofstream out(path);
    if (!out) {
        std::cout << "Gagal membuka file output: " << path << "\n";
        return;
    }
    out << std::fixed << std::setprecision(6);
    out << "rank,id,nama,stok_kg,minimum_kg,rasio,sisa_hari,kebutuhan_kg,tersedia_kg,defisit_kg,penerima_orang,urgensi_level,status,m1,m2,s,kategori,catatan\n";
    int rank = 0;
    for (size_t i = 0; i < ranking.size(); ++i) {
        const Candidate& c = ranking[i]->data;
        ++rank;
        out << rank << ",\"" << c.nama << "\","; // placeholder, fix below
    }
    // easier: rewrite properly
    out.close();
    std::ofstream out2(path);
    if (!out2) { std::cout << "Gagal membuka file output.\n"; return; }
    out2 << std::fixed << std::setprecision(6);
    out2 << "rank,id,nama,stok_kg,minimum_kg,rasio,sisa_hari,kebutuhan_kg,tersedia_kg,defisit_kg,penerima_orang,urgensi_level,status,m1,m2,s,kategori,catatan\n";
    rank = 0;
    for (size_t i = 0; i < ranking.size(); ++i) {
        const Candidate& c = ranking[i]->data;
        ++rank;
        out2 << rank << "," << c.id << ",\"" << c.nama << "\","
             << c.stok << "," << c.minimum << "," << c.rasio << "," << c.sisaHari << ","
             << c.kebutuhan << "," << c.tersedia << "," << c.defisit << ","
             << c.penerima << "," << c.urgensiLevel << "," << c.status << ","
             << c.m1 << "," << c.m2 << "," << c.s << "," << c.kategori << ",\"" << c.catatan << "\"\n";
    }
    // append non-valid
    Node* cur = head;
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        if (!(c.status == "VALID" && c.scored)) {
            out2 << "," << c.id << ",\"" << c.nama << "\","
                 << c.stok << "," << c.minimum << "," << c.rasio << "," << c.sisaHari << ","
                 << c.kebutuhan << "," << c.tersedia << "," << c.defisit << ","
                 << c.penerima << "," << c.urgensiLevel << "," << c.status << ","
                 << c.m1 << "," << c.m2 << "," << c.s << "," << c.kategori << ",\"" << c.catatan << "\"\n";
        }
        cur = cur->next;
    }
    out2.close();
    std::cout << "Hasil ranking disimpan ke: " << path << "\n";
}

static void doReport(Node* head, std::vector<Node*>& ranking, bool scoredFlag) {
    int total = countNodes(head);
    int valid = 0, incomplete = 0, invalid = 0;
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.status == "VALID") ++valid;
        else if (cur->data.status == "DATA_INCOMPLETE") ++incomplete;
        else if (cur->data.status == "INVALID") ++invalid;
        cur = cur->next;
    }
    std::cout << "\n-- Laporan Ringkas --\n";
    std::cout << "Total record   : " << total << "\n";
    std::cout << "VALID          : " << valid << "\n";
    std::cout << "DATA_INCOMPLETE: " << incomplete << "\n";
    std::cout << "INVALID        : " << invalid << "\n";
    if (scoredFlag) {
        std::cout << "Ranked (VALID) : " << ranking.size() << "\n";
        if (!ranking.empty()) {
            std::cout << "Top 3 prioritas:\n";
            for (size_t i = 0; i < ranking.size() && i < 3; ++i) {
                const Candidate& c = ranking[i]->data;
                std::cout << "  " << (i+1) << ". " << c.id << " " << c.nama
                          << " | S=" << std::fixed << std::setprecision(2) << c.s
                          << " | " << c.kategori << "\n";
            }
        }
    } else {
        std::cout << "Ranking belum dihitung (menu 8).\n";
    }
    std::cout << "Catatan: Skor adalah simulasi UAS berbasis data sintetis; bukan kebijakan resmi.\n";
}

int main() {
    Node* head = nullptr;
    UndoStack undoSt;
    std::vector<Node*> ranking;
    bool scoredFlag = false;

    bool running = true;
    while (running) {
        showMenu();
        std::string choice;
        if (!std::getline(std::cin, choice)) break;
        choice = trim(choice);

        if (choice == "1") {
            doLoad(head, undoSt, scoredFlag);
            ranking.clear();
        } else if (choice == "2") {
            doShowAll(head);
        } else if (choice == "3") {
            doShowDetail(head);
        } else if (choice == "4") {
            doAdd(head, undoSt, scoredFlag);
            ranking.clear();
        } else if (choice == "5") {
            doUpdate(head, undoSt, scoredFlag);
            ranking.clear();
        } else if (choice == "6") {
            doDelete(head, undoSt, scoredFlag);
            ranking.clear();
        } else if (choice == "7") {
            doUndo(head, undoSt, scoredFlag);
            ranking.clear();
        } else if (choice == "8") {
            doHitungRanking(head, ranking, scoredFlag);
        } else if (choice == "9") {
            std::string id = promptLine("ID yang dicari: ");
            Node* found = linearSearchById(head, id);
            if (found) {
                std::cout << "Ditemukan:\n";
                printOne(found->data);
            } else {
                std::cout << "ID '" << id << "' tidak ditemukan.\n";
            }
        } else if (choice == "10") {
            doSaveRanking(head, ranking, scoredFlag);
        } else if (choice == "11") {
            doReport(head, ranking, scoredFlag);
        } else if (choice == "12") {
            std::cout << "\n-- Riwayat Aksi (top = terbaru) --\n";
            if (isEmpty(undoSt)) {
                std::cout << "(kosong)\n";
            } else {
                // tampilkan tanpa pop (peek traversal)
                StackNode* cur = undoSt.top;
                int i = 1;
                while (cur != nullptr) {
                    std::cout << i << ". " << cur->data.type << " | before=" << cur->data.before.id << " | after=" << cur->data.after.id << "\n";
                    cur = cur->next;
                    ++i;
                }
                std::cout << "Total aksi: " << stackSize(undoSt) << "\n";
            }
        } else if (choice == "0") {
            running = false;
        } else {
            std::cout << "Pilihan tidak valid.\n";
        }
    }

    clearList(head);
    clearStack(undoSt);
    std::cout << "Keluar. Semua memori dibebaskan.\n";
    return 0;
}
