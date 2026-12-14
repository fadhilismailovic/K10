# PROJECT_SPEC.md — K10 Pemantauan dan Distribusi Stok Pangan

## 1. Identitas
- **Kelompok:** K10
- **Studi kasus:** Pemantauan dan Distribusi Stok Pangan
- **Modul:** M1-Stok, M2-Distribusi
- **Formula skor akhir:** `S = 0.50*M1 + 0.50*M2`
- **Jenis aplikasi:** Console/menu teks C++17 (implementasi utama). Demo web statis (HTML/CSS/JS) hanya untuk antarmuka uji parity.
- **Data:** Tepat 30 record sintetis, fiktif, seed default `42`, reproduksibel.

## 2. Masalah
Pengelola bantuan pangan perlu memantau kondisi stok dan menentukan prioritas distribusi secara konsisten. Tanpa sistem sederhana, keputusan dapat tidak transparan, sulit diaudit, dan sulit diuji ulang. Aplikasi ini mensimulasikan pemantauan stok dan penentuan prioritas distribusi berbasis indikator terdefinisi (bukan kebijakan resmi).

## 3. Tujuan
1. Mengelola 30 data sintetis stok/distribusi pangan secara terstruktur.
2. Menghitung skor M1 (kondisi stok) dan M2 (urgensi distribusi) secara transparan dan reproducible.
3. Menghasilkan ranking prioritas distribusi berdasarkan skor akhir `S`.
4. Mendemonstrasikan 6 materi algoritma/struktur data secara nyata dalam satu aplikasi.

## 4. Aktor
- **Operator/Administrator (pengguna console):** memuat data, melihat data, melakukan CRUD, menjalankan perhitungan, sorting, searching, undo, simpan/muat file.
- **Dosen/Penguji:** menjalankan program/demo, memverifikasi hasil, parity, dan bukti.

## 5. Ruang lingkup
### Termasuk
- Dataset sintetis 30 record (CSV) dengan `data_origin=SYNTHETIC`, `seed=42`.
- Validasi data (rentang/satuan/kelengkapan) dan status record.
- Perhitungan skor indikator, M1, M2, S, kategori, dan ranking.
- Menu console untuk load/generate, tampil, CRUD, hitung, sort, search, undo, simpan/muat.
- Laporan ringkas dan file output.
- Demo web statis yang meniru logika/perhitungan C++ untuk pengujian.

### Tidak termasuk (non-fitur)
- Database/server/backend nyata, login multi-user, jaringan.
- Integrasi data nyata/real-time, GPS, notifikasi.
- Klaim keamanan pangan, kelayakan konsumsi, atau rekomendasi kebijakan nyata.
- Optimasi produksi/ML.

## 6. Kebutuhan fungsional
- **F1 Load/Generate data:** memuat `data/dataset_synthetic.csv` atau menghasilkan ulang 30 record (seed 42) via tool C++.
- **F2 Tampil data:** menampilkan daftar record (tabel ringkas) dan detail per ID.
- **F3 Validasi:** memeriksa kelengkapan/rentang; menetapkan status `VALID`, `DATA_INCOMPLETE`, `INVALID`.
- **F4 Hitung skor:** menghitung skor indikator (0–100), M1, M2, S untuk record VALID.
- **F5 Ranking:** mengurutkan record VALID berdasarkan S desc (tie-break: M2 desc, M1 desc, ID asc) memakai Selection Sort manual.
- **F6 Pencarian:** mencari record berdasarkan ID (Linear Search manual).
- **F7 CRUD:** tambah/ubah/hapus record pada linked list manual (dengan validasi).
- **F8 Undo:** membatalkan aksi CRUD terakhir menggunakan Stack LIFO manual.
- **F9 Simpan/Muat:** menyimpan hasil/ranking ke file teks/CSV dan memuat dataset.
- **F10 Laporan:** menampilkan ringkas (jumlah valid/incomplete/invalid, top prioritas, catatan).

## 7. Kebutuhan nonfungsional
- **Korektitas:** rumus/bobot sesuai spesifikasi; presisi internal disimpan, tampilan 2 desimal.
- **Reproducibility:** seed 42 + algoritma sama => dataset sama.
- **Transparansi:** status data dan alasan exclude terlihat.
- **Portabilitas:** build dengan `g++ -std=c++17 -Wall -Wextra -pedantic`.
- **Sederhana & auditable:** modular, tanpa library terlarang untuk materi wajib.

## 8. Input — Proses — Output
### Input
- File CSV dataset sintetis (30 record).
- Input menu pengguna (pilihan, ID, field CRUD).
- Parameter tetap: bobot, seed 42.

### Proses
1. Baca/parse CSV -> buat objek `Candidate` -> simpan di linked list manual.
2. Validasi tiap record -> set status.
3. Normalisasi min-max antar 30 record (dataset/skenario sama) untuk indikator numerik; konversi ordinal sesuai rubrik.
4. Hitung M1, M2, S (hanya VALID).
5. Selection Sort manual untuk ranking; Linear Search manual untuk cari ID.
6. Stack LIFO manual untuk riwayat undo CRUD.
7. Tulis output ke layar/file.

### Output
- Tabel data & skor (2 desimal), ranking prioritas.
- Laporan ringkas (count status, top-N).
- File hasil (mis. `output/hasil_ranking.csv` / laporan teks).

## 9. Spesifikasi indikator (WAJIB, tidak diubah)

| Modul | Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---|---:|---|---|---|
| M1 | Jumlah persediaan | 50% | kg/unit | COST | Stok lebih rendah mendapat skor kekurangan lebih tinggi |
| M1 | Rasio stok terhadap minimum | 30% | rasio | COST | Stok/batas minimum; rasio lebih rendah mendapat skor kekurangan lebih tinggi |
| M1 | Sisa masa simpan | 20% | hari | COST | Sisa masa simpan lebih pendek mendapat skor urgensi lebih tinggi |
| M2 | Defisit kebutuhan penerima | 50% | kg | URGENCY | max(0,kebutuhan total-stok tersedia); defisit lebih besar mendapat skor lebih tinggi |
| M2 | Jumlah penerima | 30% | orang | URGENCY | Jumlah penerima lebih besar mendapat skor lebih tinggi |
| M2 | Urgensi distribusi | 20% | level 0–4 | URGENCY | Level 0–4 = 0,25,50,75,100 |

- **Catatan domain khusus:** Dataset fiktif. Gunakan satuan, periode, dan satuan unit distribusi konsisten; jangan menyimpulkan keamanan pangan atau kelayakan konsumsi.
- **Agregasi:** `M = Σ((bobot indikator/100) × skor indikator 0–100)`. Jumlah bobot per modul = 100%. `S = 0.50*M1 + 0.50*M2`.

## 10. Aturan konversi skor
- BENEFIT: `score = 100 * (x - min) / (max - min)`.
- COST: `score = 100 * (max - x) / (max - min)`.
- URGENCY: diperlakukan seperti BENEFIT (nilai lebih besar = prioritas lebih tinggi).
- Jika `max == min`, skor = 50 untuk seluruh record indikator tersebut (dicatat).
- Ordinal urgency level 0–4: 0,25,50,75,100. Ordinal cost level 0–4: 100,75,50,25,0.
- Normalisasi min–maks dilakukan di antara 30 record dalam satu dataset/skenario yang sama. Jangan bandingkan lintas kelompok.
- Kategori (rubrik eksplisit, asumsi simulasi):
  - `S >= 75` : PRIORITAS TINGGI
  - `50 <= S < 75` : PRIORITAS SEDANG
  - `S < 50` : PRIORITAS RENDAH
  Kategori hanya untuk record VALID yang punya S.

## 11. Status data & validasi
- `VALID`: semua field yang dibutuhkan ada, tipe/rentang/satuan valid.
- `DATA_INCOMPLETE`: ada field wajib kosong/tidak diketahui/NA. Bukan skor 0. Tidak masuk perhitungan/ranking.
- `INVALID`: di luar rentang, negatif tidak sah, format salah, atau inkonsisten (mis. rasio/minimum tidak sah). Tidak masuk perhitungan/ranking.
- Aturan umum: ID unik; nilai numerik >= 0; level urgensi integer 0–4; rasio = stok/minimum (minimum > 0).
- Record invalid/incomplete tetap disimpan/dilaporkan, tetapi diexclude dari normalisasi min-max dan ranking akhir (kecuali dinyatakan eksplisit sebagai fixture terpisah).

## 12. Pemetaan 6 materi wajib ke fungsi aplikasi

| Materi | Wujud di aplikasi | Fungsi/komponen (rencana) |
|---|---|---|
| Sorting manual (Selection Sort) | Urutkan ranking berdasarkan S desc (tie-break M2,M1,ID) | `selectionSortRanking(Node* head)` / operasi pada array pointer node saat sort |
| Searching manual (Linear Search) | Cari record berdasarkan ID | `linearSearchById(head, id)` |
| Pointer | Alokasi node dinamis, traversal, passing by pointer/reference, swap pointer saat sort | `Node*`, `Candidate*`, parameter fungsi pointer |
| Linked List manual | Penyimpanan utama record; insert/update/delete/traverse | `struct Node { Candidate data; Node* next; }`, CRUD fungsi |
| Stack LIFO manual | Riwayat aksi CRUD untuk undo | `struct ActionStack { Action* top; }`, `push/pop/peek/isEmpty` |
| Call Stack (fungsi bertingkat) | Rantai pemanggilan perhitungan | `hitungRanking()` -> `hitungSkorRecord()` -> `hitungM1()/hitungM2()` -> `normalisasi()/skorIndikator()` |

## 13. Struktur data rencana
- `struct Candidate { string id; string nama; double stok; double minimum; double rasio; double sisaHari; double kebutuhan; double tersedia; double defisit; int penerima; int urgensiLevel; string status; double m1; double m2; double s; string kategori; }`
- `struct Node { Candidate data; Node* next; };`
- `struct Action { string type; Candidate before; Candidate after; };` (untuk undo)
- `struct StackNode { Action data; StackNode* next; };` + `top` pointer.

## 14. Risiko & mitigasi
- **Salah normalisasi (include invalid):** pisahkan filter VALID sebelum min-max.
- **Pembagian nol (max==min / minimum==0):** aturan max==min => 50; minimum 0 => INVALID.
- **Data kosong dianggap 0:** larang; set `DATA_INCOMPLETE`.
- **Ketidakkonsisten C++ vs web:** gunakan test vector parity (`TEST_PARITY.md`).
- **Batasan tool/biaya:** patuhi FULL STOP; jangan retry/pindah model.

## 15. Batasan
- C++17 standard library saja; tanpa DB/framework berat.
- Lingkungan gratis (Codespaces/Pages); tidak ada biaya.
- Tidak ada data nyata/PII.

## 16. Acceptance criteria
- [ ] Build C++17 bersih (`-Wall -Wextra -pedantic`).
- [ ] Tepat 30 record sintetis, seed 42, reproducible.
- [ ] Validasi status VALID/DATA_INCOMPLETE/INVALID benar.
- [ ] Rumus M1/M2/S dan bobot sesuai spesifikasi.
- [ ] Selection Sort & Linear Search manual terverifikasi.
- [ ] Linked list manual dipakai untuk CRUD; pointer terlihat jelas.
- [ ] Stack LIFO manual untuk undo CRUD berfungsi.
- [ ] Call stack fungsi bertingkat terlihat di kode.
- [ ] Output skor 2 desimal; presisi internal tidak dibulatkan sebelum agregasi.
- [ ] `TEST_PARITY.md` punya >=5 test vector dengan hasil aktual.
- [ ] Tidak ada secret/data pribadi di repo.

## 17. Status data
- Saat tahap 01: dataset belum dibuat (akan dibuat tahap 03).
- Sumber: generator C++17 (`tools/generate_data.cpp`) dengan seed 42.
- Label wajib: `data_origin=SYNTHETIC`.
