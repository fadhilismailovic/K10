# K10 — Pemantauan dan Distribusi Stok Pangan

Aplikasi simulasi UAS (C++17, console) untuk memantau stok pangan dan menentukan prioritas distribusi berbasis indikator M1 (Stok) dan M2 (Distribusi). Data **sintetis** (30 record, seed 42), bukan data nyata.

## Fitur
- Load dataset CSV (`data/dataset_synthetic.csv`, 30 record)
- Validasi status: `VALID` / `DATA_INCOMPLETE` / `INVALID`
- Hitung skor M1, M2, S dan ranking prioritas
- Sorting manual (Selection Sort) & Searching manual (Linear Search)
- CRUD berbasis Linked List manual + Undo (Stack LIFO manual)
- Simpan hasil ranking ke CSV
- Demo web statis (`web/` / `docs/`) untuk uji antarmuka (JS mencerminkan logika C++)

## Formula (baseline, sesuai spesifikasi)
- `M1 = 0.50*skor_stok + 0.30*skor_rasio_stok_minimum + 0.20*skor_sisa_masa_simpan` (COST)
- `M2 = 0.50*skor_defisit + 0.30*skor_jumlah_penerima + 0.20*skor_urgensi_level` (URGENCY)
- `S  = 0.50*M1 + 0.50*M2`
- Normalisasi min-max pada record VALID (dataset/skenario sama). `max==min => skor 50`.
- Ordinal urgensi 0-4: 0,25,50,75,100. Kategori: S>=75 TINGGI; 50<=S<75 SEDANG; <50 RENDAH.

## Build & Run (GitHub Codespaces / Linux, g++)
```bash
# build aplikasi
g++ -std=c++17 -Wall -Wextra -pedantic -o app src/main.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/scoring.cpp

# jalankan
./app
```

Menu: 1 muat CSV, 2 tampil, 3/9 cari ID, 4-6 CRUD, 7 undo, 8 hitung+ranking, 10 simpan, 11 laporan, 12 riwayat stack.

## Generate & Validasi Data (C++17)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o tools/generate_data
./tools/generate_data data/dataset_synthetic.csv 42

g++ -std=c++17 -Wall -Wextra -pedantic -o tools/validate_data tools/validate_data.cpp
./tools/validate_data data/dataset_synthetic.csv
```

## Test
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -o tests/test_manual tests/test_manual.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/scoring.cpp
./tests/test_manual

g++ -std=c++17 -Wall -Wextra -pedantic -o tests/test_parity tests/test_parity.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/scoring.cpp
./tests/test_parity

g++ -std=c++17 -Wall -Wextra -pedantic -o tests/test_io tests/test_io.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/scoring.cpp
./tests/test_io
```
Hasil aktual tercatat di `docs/test_plan.md` dan log `logs/`.

## Demo Web (statis)
- Lokasi: `web/` (sumber) dan `docs/` (salinan untuk GitHub Pages).
- Jalankan lokal: `cd web && python3 -m http.server 8000` lalu buka `http://localhost:8000`.
- Fitur: muat 30 data, hitung/ranking, cari ID, tambah/ubah/hapus, undo, tampil status DATA_INCOMPLETE/INVALID.
- Batasan: GitHub Pages hanya statis; JS bukan eksekusi binary C++. C++17 tetap implementasi utama.
- URL Pages: lihat `WEB_DEMO_URL.txt` (NOT VERIFIED jika belum dipublikasikan/diuji tanpa login).

## Struktur Folder
```
src/        kode C++17 (model, linked list, stack, scoring, utils, main)
tools/      generator/validator/export C++17
data/       dataset_synthetic.csv
docs/       desain, metode, validasi, test plan + salinan web untuk Pages
web/        demo web statis
tests/      test C++
output/     hasil ranking
logs/       log build/test
```

## Catatan Kepatuhan
- Tidak pakai `std::sort`/`std::find`/`std::list`/`std::stack` untuk materi wajib.
- Data sintetis, bukan rekomendasi kebijakan/keamanan pangan.
- Tidak ada secret/token di repo. Jangan publish/push tanpa persetujuan eksplisit.

## Troubleshooting
- Build gagal: pastikan `g++ --version` mendukung C++17.
- CSV tidak termuat: jalankan dari root proyek agar path `data/...` benar.
- Web tidak memuat `data.json` saat dibuka sebagai file: gunakan server lokal atau Pages.
