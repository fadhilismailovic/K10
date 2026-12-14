# PROGRESS.md — K10 Pemantauan dan Distribusi Stok Pangan

## Status umum
- Tanggal update: 2026-12-14
- Model: Big Pickle (OpenCode) — sesuai batasan (tanpa fallback)
- Status: Tahap 01-12 selesai (implementasi/dokumen/test lokal). Publikasi GitHub Pages: **NOT VERIFIED** (belum ada persetujuan eksplisit & belum diverifikasi URL tanpa login).

## Tahapan
| Tahap | Deskripsi | Status | Bukti singkat |
|---|---|---|---|
| 01 | Analisis kebutuhan & spesifikasi | DONE | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md` |
| 02 | Desain IPO, pseudocode, flowchart, kompleksitas | DONE | `docs/design.md` |
| 03 | Generator 30 data sintetis C++17 | DONE | `tools/generate_data.cpp`, `data/dataset_synthetic.csv` (30, seed=42), `docs/data_dictionary.md`, `logs/validate_data.txt` |
| 04 | Pointer, linked list manual, CRUD | DONE | `src/model.hpp`, `src/linked_list.*`, `tests/test_manual.cpp` (PASS 36/0) |
| 05 | Sorting/searching manual + call stack | DONE | `src/scoring.cpp` (Selection Sort/Linear Search), call chain di `docs/algorithm_notes.md` |
| 06 | Implementasi M1 | DONE | `src/scoring.cpp` (hitungM1, COST, max==min=50), `docs/m1_method.md`, `tests/test_parity.cpp` |
| 07 | Implementasi M2 | DONE | `src/scoring.cpp` (hitungM2, URGENCY/ordinal), `docs/m2_method.md`, `tests/test_parity.cpp` |
| 08 | Integrasi menu + ranking | DONE | `src/main.cpp`, smoke run `logs/run_smoke.txt`, output `output/hasil_ranking.csv` |
| 09 | Stack LIFO manual + file handling | DONE | `src/stack.*`, undo menu 7/12, load transactional di `src/utils.cpp`, `tests/test_io.cpp` (PASS 15/0), `docs/stack_filehandling.md` |
| 10 | Pengujian | DONE | `docs/test_plan.md`, `logs/build.log`, `logs/test_manual.txt`, `logs/test_parity.txt`, `logs/test_io.txt` |
| 11 | Validasi sensitivitas | DONE | `tools/validate_data.cpp`, `tools/sensitivity.cpp`, `docs/validation_report.md`, `logs/validate_data.txt`, `logs/sensitivity.txt` |
| 12 | Dokumentasi, demo web, audit/publikasi prep | DONE (publikasi NOT VERIFIED) | `README.md`, `docs/laporan_teknis.md`, `docs/demo_guide.md`, `docs/pemetaan_rps.md`, `web/*`, `docs/*` (copy web), `TEST_PARITY.md`, `WEB_DEMO_URL.txt` |

## Bukti build/test aktual
- Build (clean, `-Wall -Wextra -pedantic`): PASS — `logs/build.log` + rebuild manual (app/tests/tools).
- `./tests/test_manual`: PASS (36 PASS, 0 FAIL) — `logs/test_manual.txt`
- `./tests/test_parity`: PASS (28 PASS, 0 FAIL) — `logs/test_parity.txt`
- `./tests/test_io`: PASS (15 PASS, 0 FAIL) — `logs/test_io.txt`
- Smoke app (load/ranking/save/report): PASS — `logs/run_smoke.txt`, `output/hasil_ranking.csv`
- Parity C++ vs JS (5 test vector): PASS (diff identik) — `TEST_PARITY.md`, `logs/parity_vectors.txt`, `logs/parity_node.txt`
- Browser manual UI: NOT RUN (tidak ada GUI browser di environment)

## Publikasi / GitHub
- `git status/remote`: repo lokal ada (`/workspaces/K10/.git`), remote perlu dicek oleh user.
- Persetujuan publikasi public + Pages dari user: **BELUM ADA** (wajib sebelum push/publish).
- Push ke GitHub: NOT RUN (menunggu persetujuan eksplisit & audit final user).
- GitHub Pages: NOT VERIFIED / DEPLOY_BLOCKED (belum dipublish). URL tidak diarang; lihat `WEB_DEMO_URL.txt`.

## Kendala / FULL STOP
- Tidak ada FULL STOP model/biaya. Big Pickle digunakan untuk pekerjaan ini.
- Publikasi ditahan sampai ada persetujuan eksplisit pengguna bahwa repo boleh public dan tidak ada data sensitif.
