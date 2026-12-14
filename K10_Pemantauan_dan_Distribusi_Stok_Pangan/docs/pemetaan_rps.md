# Pemetaan 6 Materi RPS — K10

| Materi RPS | Wujud di Aplikasi | File/Fungsi | Bukti |
|---|---|---|---|
| Sorting manual (Selection Sort) | Ranking prioritas S desc, tie-break M2 desc, M1 desc, ID asc | `src/scoring.cpp` `selectionSortRanking()`, `lebihPrioritas()` | `tests/test_manual.cpp`, `tests/test_parity.cpp`, menu 8 |
| Searching manual (Linear Search) | Cari record by ID | `src/scoring.cpp` `linearSearchById()`; `src/linked_list.cpp` `findById()` | menu 9, `tests/test_manual.cpp` |
| Pointer | Node dinamis, traversal, parameter pointer, swap pointer | `src/model.hpp` (`Node* next`), `src/linked_list.cpp` (`new/delete`, `Node*`), `src/scoring.cpp` (vector<Node*>) | build+run, kode |
| Linked List manual | Penyimpanan utama + CRUD | `src/linked_list.cpp/.hpp` (`insertBack/Front`, `findById`, `updateById`, `deleteById`, `clearList`) | menu 2/4/5/6, `tests/test_manual.cpp` |
| Stack LIFO manual | Undo aksi CRUD | `src/stack.cpp/.hpp` (`pushAction/popAction/peekAction/clearStack`) | menu 7/12, `tests/test_manual.cpp` |
| Call Stack (fungsi bertingkat) | Rantai hitung skor | `main.cpp:doHitungRanking` -> `scoring.cpp:hitungSemuaSkor` -> `hitungSkorRecord` -> `hitungM1/hitungM2` -> `skorCost/skorUrgency/skorOrdinalUrgensi` | kode, `docs/algorithm_notes.md` |

Semua algoritma/struktur data materi wajib diimplementasi manual (tanpa `std::sort`, `std::find`, `std::list`, `std::stack`).
