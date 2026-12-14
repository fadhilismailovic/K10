# Metode M1 — Stok (K10)

## Definisi
M1 mengukur urgensi/kekurangan stok (simulasi UAS, bukan kebijakan nyata).

## Indikator
| Indikator | Bobot | Satuan | Arah | Sumber |
|---|---:|---|---|---|
| Jumlah persediaan | 50% | kg/unit | COST | `stok_kg` |
| Rasio stok terhadap minimum | 30% | rasio | COST | `rasio = stok_kg / minimum_kg` |
| Sisa masa simpan | 20% | hari | COST | `sisa_hari` |

Total bobot M1 = 50 + 30 + 20 = 100%.

## Rumus
- COST: `score = 100 * (max - x) / (max - min)`
- Jika `max == min`: `score = 50` (untuk seluruh record pada indikator tersebut)
- `M1 = 0.50*skor_stok + 0.30*skor_rasio + 0.20*skor_sisaHari`

Normalisasi min-max dihitung dari record **VALID** dalam dataset/skenario yang sama.

## Contoh (dari test vector V1-V5)
Misal min/max VALID: stok 0..200, rasio 0..2, sisa 1..20.
V1 (stok=100, minimum=100, sisa=10, rasio=1):
- skor_stok = 100*(200-100)/(200-0)=50
- skor_rasio = 100*(2-1)/(2-0)=50
- skor_sisa = 100*(20-10)/(20-1)=52.6315789...
- M1 = 0.5*50 + 0.3*50 + 0.2*52.6315789 = 50.5263158

## Validasi
- `minimum_kg <= 0` => INVALID (rasio tidak terdefinisi).
- nilai negatif => INVALID.
- field kosong/NA => DATA_INCOMPLETE.
- Record non-VALID tidak dihitung dan tidak masuk ranking.

## Asumsi & Keterbatasan
- Semakin rendah stok/rasio/sisa hari, semakin tinggi skor urgensi (COST).
- Data sintetis; tidak menyimpulkan keamanan pangan/kelayakan konsumsi.
