# Data Dictionary — Dataset Sintetis K10

## Metadata
- File: `data/dataset_synthetic.csv`
- Jumlah record: **30** (tepat)
- Jenis: **SYNTHETIC** (fiktif, bukan data nyata)
- Seed default: **42** (reproducible)
- Generator: `tools/generate_data.cpp` (C++17, `<random>`)
- Perintah:
  - `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o tools/generate_data`
  - `./tools/generate_data data/dataset_synthetic.csv 42`

## Kolom

| Kolom | Tipe | Satuan/Rentang | Wajib | Keterangan |
|---|---|---|---|---|
| `id` | string | `K10-001`..`K10-030` | Ya | ID unik record |
| `nama` | string | teks | Ya | Nama pos/gudang/titik distribusi fiktif |
| `stok_kg` | double | kg, >=0 | Ya | Jumlah persediaan (M1, COST) |
| `minimum_kg` | double | kg, >0 | Ya | Batas minimum stok (M1) |
| `sisa_hari` | double | hari, >=0 | Ya | Sisa masa simpan (M1, COST) |
| `kebutuhan_kg` | double | kg, >=0 | Ya | Kebutuhan total penerima (M2) |
| `tersedia_kg` | double | kg, >=0 dan <= stok_kg | Ya | Stok tersedia untuk distribusi (M2) |
| `penerima_orang` | int | orang, >=0 | Ya | Jumlah penerima (M2, URGENCY) |
| `urgensi_level` | int | 0-4 | Ya | Level urgensi distribusi (M2, ordinal) |
| `status` | enum string | VALID/DATA_INCOMPLETE/INVALID | Ya | Status kelayakan hitung |
| `data_origin` | string | `SYNTHETIC` | Ya | Penanda data fiktif |
| `seed` | int | 42 | Ya | Seed generator |

## Field turunan (dihitung saat load/hitung, bukan disimpan di CSV)
- `rasio` = `stok_kg / minimum_kg` (rasio, COST). INVALID jika `minimum_kg <= 0`.
- `defisit_kg` = `max(0, kebutuhan_kg - tersedia_kg)` (kg, URGENCY).
- `skor_*`, `m1`, `m2`, `s`, `kategori`.

## Distribusi & Hubungan yang Dibangun (simulasi, bukan kausalitas empiris)
- `stok_kg`: uniform 20–500 kg.
- `minimum_kg`: proporsional terhadap stok (faktor 0.3–1.5), minimum dijaga >=10 kg.
- `sisa_hari`: uniform 1–60 hari.
- `penerima_orang`: uniform 20–500 orang.
- `kebutuhan_kg`: ~ `penerima_orang * (0.5–2.5 kg/orang) * noise`, mencerminkan hubungan kebutuhan dengan jumlah penerima.
- `tersedia_kg`: proporsi dari kebutuhan (faktor 0.2–1.3) dibatasi oleh `stok_kg`, sehingga defisit bisa muncul.
- `urgensi_level` (0-4): dipengaruhi secara probabilistik oleh rasio defisit dan sisa masa simpan, dengan noise kecil dan sedikit override acak (15%) agar bervariasi.
- Beberapa baris disetel manual untuk edge case (stok sangat rendah, stok tinggi, defisit nol, penerima besar, batas stok==minimum) namun tetap dalam rentang valid.

## Aturan Validasi
- `DATA_INCOMPLETE`: field wajib kosong/NA/tidak diketahui.
- `INVALID`: nilai negatif tidak sah, `minimum_kg <= 0`, `urgensi_level` di luar 0-4, format salah, ID duplikat.
- Record VALID saja yang masuk normalisasi min-max dan ranking.

## Keterbatasan
- Data sepenuhnya fiktif untuk simulasi UAS; tidak merepresentasikan kondisi pangan nyata.
- Distribusi/hubungan adalah asumsi desain, bukan bukti empiris.
- Tidak digunakan untuk menyimpulkan keamanan pangan atau kelayakan konsumsi.
