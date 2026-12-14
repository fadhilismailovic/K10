# Metode M2 — Distribusi (K10)

## Definisi
M2 mengukur urgensi distribusi (simulasi UAS, bukan kebijakan nyata).

## Indikator
| Indikator | Bobot | Satuan | Arah | Sumber/rumus |
|---|---:|---|---|---|
| Defisit kebutuhan penerima | 50% | kg | URGENCY | `defisit = max(0, kebutuhan_kg - tersedia_kg)` |
| Jumlah penerima | 30% | orang | URGENCY | `penerima_orang` |
| Urgensi distribusi | 20% | level 0-4 | URGENCY | `urgensi_level` ordinal |

Total bobot M2 = 50 + 30 + 20 = 100%.

## Rumus
- URGENCY (numerik, BENEFIT-like): `score = 100 * (x - min) / (max - min)`
- Ordinal urgensi 0-4: `0->0, 1->25, 2->50, 3->75, 4->100`
- Jika `max == min`: `score = 50`
- `M2 = 0.50*skor_defisit + 0.30*skor_penerima + 0.20*skor_urgensi`

## Contoh (V1)
min/max VALID: defisit 0..150, penerima 50..200.
V1 (kebutuhan=100, tersedia=100, penerima=100, urgensi=2):
- defisit = max(0,100-100)=0
- skor_defisit = 100*(0-0)/(150-0)=0
- skor_penerima = 100*(100-50)/(200-50)=33.333...
- skor_urgensi = 2*25 = 50
- M2 = 0.5*0 + 0.3*33.333... + 0.2*50 = 20

## Validasi
- `tersedia > stok` => INVALID (inkonsisten).
- nilai negatif => INVALID.
- urgensi di luar 0-4 => INVALID.
- field kosong/NA => DATA_INCOMPLETE.

## Asumsi & Keterbatasan
- Defisit besar, penerima banyak, level urgensi tinggi => skor lebih tinggi.
- Data sintetis; tidak menyimpulkan keamanan pangan/kelayakan konsumsi.
