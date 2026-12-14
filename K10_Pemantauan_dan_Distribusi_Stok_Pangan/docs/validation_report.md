# Laporan Validasi Data — K10

## Sumber & Metode
- Data: `data/dataset_synthetic.csv` (SYNTHETIC, seed=42, 30 record)
- Validator: `tools/validate_data.cpp` (C++17) — hasil: `logs/validate_data.txt`
- Sensitivitas (WHAT-IF, terpisah dari baseline): `tools/sensitivity.cpp` — hasil: `logs/sensitivity.txt`
- Build validator: PASS (lihat `logs/build.log` penambahan manual saat run).

## Hasil Validasi Aktual
- rows=30
- status: VALID=30, DATA_INCOMPLETE=0, INVALID=0
- origin SYNTHETIC=30, seed 42=30
- ID duplikat: 0
- Batas/rentang: bad_min=0, bad_neg=0, bad_urg_range=0, bad_tersedia_gt_stok=0

## Statistik Deskriptif (aktual)
| Field | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|
| stok_kg | 25.0000 | 498.2000 | 293.0700 | 322.5500 |
| minimum_kg | 45.4000 | 726.6000 | 282.6467 | 254.1000 |
| sisa_hari | 2.0000 | 57.8000 | 28.3300 | 31.4000 |
| kebutuhan_kg | 20.8000 | 1075.3000 | 324.2000 | 224.0500 |
| tersedia_kg | 18.7000 | 452.3000 | 161.2767 | 127.7000 |
| defisit_kg | 0.0000 | 784.2000 | 164.6800 | 98.9500 |
| rasio | 0.2500 | 4.0000 | 1.1697 | 1.0728 |
| penerima_orang | 22 | 500 | 210.6333 | 177 |
| urgensi_level | 0 | 4 | 1.8333 | 2 |

Distribusi urgensi: 0=3, 1=9, 2=11, 3=4, 4=3.

## Pemeriksaan Konsistensi
- `defisit = max(0, kebutuhan-tersedia)` konsisten (dihitung ulang).
- `rasio = stok/minimum` terdefinisi untuk semua record (minimum>0).
- `tersedia <= stok` untuk semua record.
- Tidak ada nilai negatif/urgensi di luar 0-4.

## Karakteristik Data Sintetis (bukan bukti empiris/kausal)
- Kebutuhan cenderung mengikuti jumlah penerima (dibangun oleh generator).
- Tersedia dibatasi oleh stok dan proporsi kebutuhan (memunculkan defisit).
- Urgensi level dipengaruhi probabilistik oleh defisit/sisa hari + noise.
- Edge case disisipkan (stok rendah/sisa pendek/defisit besar, stok tinggi/defisit nol, rasio=1).

## Sensitivitas Bobot (WHAT-IF, tidak mengubah baseline)
Baseline: M1=0.50*stok+0.30*rasio+0.20*sisa; M2=0.50*defisit+0.30*penerima+0.20*urgensi; S=0.50*M1+0.50*M2.

Ringkasan top-10 vs baseline (dari `logs/sensitivity.txt`):
- M1_sisa_lebih_berat: same_position=6/10, overlap=9/10
- M1_stok_lebih_berat: same_position=10/10, overlap=10/10
- M2_defisit_lebih_berat: same_position=7/10, overlap=9/10
- M2_penerima_lebih_berat: same_position=8/10, overlap=9/10
- Final_M1_lebih_berat: same_position=2/10, overlap=9/10
- Final_M2_lebih_berat: same_position=2/10, overlap=9/10

Observasi: Top-1 (K10-004) stabil di semua skenario. Perubahan bobot final (M1 vs M2) paling mempengaruhi urutan tengah.

## Keterbatasan
- Data fiktif; tidak untuk keputusan nyata/keamanan pangan/kelayakan konsumsi.
- Normalisasi min-max bergantung pada komposisi dataset (30 record ini).
- Sensitivitas terbatas pada beberapa skenario; bukan analisis ketidakpastian penuh.

## Rekomendasi
- Pertahankan baseline sesuai data dictionary.
- Tampilkan status DATA_INCOMPLETE/INVALID secara eksplisit.
- Sertakan uji parity C++ vs web sebelum klaim deploy.
