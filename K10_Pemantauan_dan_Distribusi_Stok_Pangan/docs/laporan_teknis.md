# Laporan Teknis — K10 Pemantauan dan Distribusi Stok Pangan

## 1. Masalah
Penentuan prioritas distribusi stok pangan memerlukan pemantauan stok dan kebutuhan secara konsisten. Tanpa alat bantu, penilaian rawan tidak transparan dan sulit diaudit. Proyek ini membangun simulasi console C++17 untuk menghitung skor prioritas dari data sintetis.

## 2. Kebutuhan
- Fungsional: load/tampil/CRUD data, validasi, hitung M1/M2/S, ranking, cari ID, undo, simpan/muat, laporan.
- Nonfungsional: C++17, reproducible (seed 42), transparan, tanpa library terlarang, tanpa data nyata/secret.

## 3. Desain
- IPO & flowchart: `docs/design.md` (Mermaid).
- Struktur data: `Candidate`, `Node` (singly linked list), `Action`/`StackNode` (stack undo).
- Menu console: 1-12,0 (lihat `src/main.cpp`).

## 4. Formula
- M1 (COST, bobot 50/30/20): `M1 = 0.50*skor_stok + 0.30*skor_rasio + 0.20*skor_sisa_hari`
  - rasio = stok/minimum. COST: `100*(max-x)/(max-min)`, max==min => 50.
- M2 (URGENCY, bobot 50/30/20): `M2 = 0.50*skor_defisit + 0.30*skor_penerima + 0.20*skor_urgensi`
  - defisit = max(0, kebutuhan-tersedia). URGENCY numerik: `100*(x-min)/(max-min)`. Ordinal urgensi 0-4: 0,25,50,75,100.
- Final: `S = 0.50*M1 + 0.50*M2`
- Kategori: S>=75 PRIORITAS TINGGI; 50<=S<75 PRIORITAS SEDANG; S<50 PRIORITAS RENDAH.
- Hanya VALID yang dinormalisasi/dihitung/diranking. DATA_INCOMPLETE/INVALID diexclude.

## 5. Generator Data
- `tools/generate_data.cpp` (C++17, mt19937, seed 42), menghasilkan `data/dataset_synthetic.csv` tepat 30 record, `SYNTHETIC`.
- Relasi dibangun (kebutuhan~penerima, tersedia~stok/kebutuhan, urgensi~defisit/sisa hari) + noise; edge cases disisipkan. Bukan kausalitas empiris.

## 6. Enam Materi RPS
| Materi | Implementasi | Bukti |
|---|---|---|
| Selection Sort manual | `selectionSortRanking()` ranking S desc + tie-break | `src/scoring.cpp`, test |
| Linear Search manual | `linearSearchById()` | `src/scoring.cpp`, menu 9 |
| Pointer | `Node*`, `new/delete`, traversal, swap pointer | `src/linked_list.cpp` |
| Linked List manual | singly linked list + CRUD | `src/linked_list.cpp` |
| Stack LIFO manual | push/pop/peek undo CRUD | `src/stack.cpp` |
| Call Stack | `doHitungRanking->hitungSemuaSkor->hitungSkorRecord->hitungM1/M2->skor*` | `src/main.cpp`,`src/scoring.cpp` |

## 7. Implementasi
- `src/model.hpp` (struct), `linked_list.*`, `stack.*`, `scoring.*`, `utils.*` (load/validasi/save), `main.cpp` (menu).
- Normalisasi min-max dari record VALID saja; presisi internal double; tampil 2 desimal.

## 8. Pengujian (aktual)
- Build: PASS (`g++ -std=c++17 -Wall -Wextra -pedantic`, log `logs/build.log`).
- Unit/manual: `tests/test_manual` PASS=36 FAIL=0.
- Parity/skor: `tests/test_parity` PASS=28 FAIL=0.
- I/O round-trip: `tests/test_io` PASS=14 FAIL=0.
- Smoke run: `logs/run_smoke.txt` (load 30, ranking, save, report).
- Web parity (test vector C++ vs JS): PASS identik (`TEST_PARITY.md`).
- Browser manual UI: NOT RUN (tanpa GUI browser di env).

## 9. Validasi Data
- Validator `tools/validate_data.cpp`: 30 rows, VALID=30, INCOMPLETE=0, INVALID=0, ID unik, rentang aman (`logs/validate_data.txt`).
- Sensitivitas WHAT-IF (tidak ubah baseline): `logs/sensitivity.txt`, top-1 stabil.

## 10. Keterbatasan
- Data sintetis/simulasi; bukan kebijakan resmi/keamanan pangan/kelayakan konsumsi.
- Normalisasi min-max bergantung dataset.
- Demo web statis (JS) bukan eksekusi binary C++; parity dibuktikan pada test vector.
- Publikasi GitHub Pages butuh persetujuan eksplisit & verifikasi URL tanpa login.

## 11. Cara Reproduksi
Lihat `README.md` untuk build/run/test dan demo web lokal.
