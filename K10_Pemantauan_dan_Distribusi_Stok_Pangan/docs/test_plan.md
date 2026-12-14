# Test Plan — K10

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| T01 | Build bersih C++17 | g++ ada | compile generator/app/tests | exit 0, tanpa error | exit 0, warning none | PASS |
| T02 | Generator 30 record | build generator | `./tools/generate_data data/dataset_synthetic.csv 42` | 30 baris data, header benar, seed=42 | 30 records, OK | PASS |
| T03 | Validasi jumlah/unik/origin | dataset ada | cek baris/ID unik/status/origin/seed | 31 baris, 30 ID unik, VALID, SYNTHETIC, 42 | sesuai | PASS |
| T04 | Load CSV ke linked list | app build | menu 1 load dataset | 30 node dimuat | 30 node dimuat | PASS |
| T05 | Hitung skor & ranking | data loaded | menu 8 | ranking tampil, 30 VALID | 30 VALID diranking, top K10-004 S=85.75 | PASS |
| T06 | Save hasil ranking | sudah hitung | menu 10 | file output dibuat | `output/hasil_ranking.csv` dibuat | PASS |
| T07 | Laporan ringkas | sudah hitung | menu 11 | count status & top 3 | VALID=30, top3 tampil | PASS |
| T08 | Linear search ditemukan | loaded | menu 9 ID=K10-010 | detail tampil | ditemukan (smoke) | PASS |
| T09 | Linear search tidak ditemukan | loaded | cari ID fiktif | pesan tidak ditemukan | PASS di unit test | PASS |
| T10 | CRUD add + undo | loaded | add K10-031 lalu undo | record ditambah lalu dibatalkan | PASS di smoke CRUD | PASS |
| T11 | Linked list empty/single/multi/delete posisi | build tests | `./tests/test_manual` | semua PASS | PASS=36 FAIL=0 | PASS |
| T12 | Stack LIFO push/pop/peek/empty | build tests | `./tests/test_manual` | LIFO benar | PASS | PASS |
| T13 | Skor M1/M2/S formula & max==min | build tests | `./tests/test_parity` | nilai sesuai manual | PASS=28 FAIL=0 | PASS |
| T14 | Tie-break deterministik | build tests | `./tests/test_parity` | V1 sebelum V5 saat S sama | PASS | PASS |
| T15 | DATA_INCOMPLETE/INVALID excluded | build tests | `./tests/test_parity` | tidak masuk ranking | PASS | PASS |
| T16 | File handling: missing/bad/incomplete/round-trip | build tests | `./tests/test_io` | ditangani benar | PASS=14 FAIL=0 | PASS |
| T17 | Input menu tidak valid | app | pilihan salah | pesan error, tidak crash | terlihat di smoke (menu loop) | PASS (observasi) |
| T18 | Web demo parity | web dibuat | buka browser, bandingkan test vector | sama dengan C++ | belum dibuka browser di env ini | NOT RUN |

## Catatan
- Pengujian dijalankan di Codespace Linux (g++). 
- T18 butuh verifikasi manual browser; nilai test vector C++ disediakan di `TEST_PARITY.md`.
