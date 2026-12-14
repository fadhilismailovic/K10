# TEST_PARITY.md — C++17 vs Demo Web (JS)

## Tujuan
Memastikan logika/r formula demo web (JS) mencerminkan implementasi C++17 untuk test vector yang sama.

## Metode
- C++17: `tools/print_parity.cpp` (menggunakan fungsi `hitungSemuaSkor`, `selectionSortRanking` dari source utama) -> `logs/parity_vectors.txt`
- JS: script Node ekuivalen logika web (`/tmp/parity_node.js`, rumus/aturan sama dengan `web/app.js`) -> `logs/parity_node.txt`
- Perbandingan: `diff -u logs/parity_vectors.txt logs/parity_node.txt` => **DIFF_OK** (identik)

## Test Vectors (5)
Input sama untuk C++ dan JS:

| ID | stok | min | sisa_hari | kebutuhan | tersedia | penerima | urgensi |
|---|---:|---:|---:|---:|---:|---:|---:|
| V1 | 100 | 100 | 10 | 100 | 100 | 100 | 2 |
| V2 | 50  | 100 | 5  | 200 | 50  | 200 | 4 |
| V3 | 200 | 100 | 20 | 50  | 50  | 50  | 0 |
| V4 | 0   | 100 | 1  | 100 | 0   | 150 | 3 |
| V5 | 100 | 100 | 10 | 100 | 100 | 100 | 2 |

## Hasil (identik C++ & JS)
| ID | Status | M1 | M2 | S | Kategori |
|---|---|---:|---:|---:|---|
| V1 | VALID | 50.526316 | 20.000000 | 35.263158 | PRIORITAS RENDAH |
| V2 | VALID | 75.789474 | 100.000000 | 87.894737 | PRIORITAS TINGGI |
| V3 | VALID | 0.000000 | 0.000000 | 0.000000 | PRIORITAS RENDAH |
| V4 | VALID | 100.000000 | 68.333333 | 84.166667 | PRIORITAS TINGGI |
| V5 | VALID | 50.526316 | 20.000000 | 35.263158 | PRIORITAS RENDAH |

Ranking (tie-break S desc, M2 desc, M1 desc, ID asc): **V2 > V4 > V1 > V5 > V3**

## Cakupan aturan yang diverifikasi
- COST/BENEFIT-like (URGENCY) min-max, `max==min` => 50 (tercakup oleh unit test), ordinal urgensi 0-4.
- Rumus: `M1=0.50*stok + 0.30*rasio + 0.20*sisaHari`; `M2=0.50*defisit + 0.30*penerima + 0.20*urgensi`; `S=0.50*M1+0.50*M2`.
- Tie-break deterministik (V1 sebelum V5).
- Status VALID/DATA_INCOMPLETE/INVALID: logika sama di kode (diverifikasi oleh `tests/test_parity.cpp` untuk invalid/incomplete exclusion; web memakai fungsi validasi setara).

## Status
- Parity numerik test vector: **PASS** (C++ == JS, diff identik).
- Uji browser manual (klik UI): **NOT RUN** di environment ini (tidak ada browser GUI). Demo web dapat dibuka lokal via server statis / GitHub Pages.
