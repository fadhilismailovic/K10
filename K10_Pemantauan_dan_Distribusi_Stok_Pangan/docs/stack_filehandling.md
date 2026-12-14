# Stack & File Handling — K10

## Stack Manual (LIFO) - Aplikasi
- **Lokasi:** `src/stack.hpp`, `src/stack.cpp`
- Struktur:
  - `StackNode { Action data; StackNode* next; }`
  - `UndoStack { StackNode* top; }`
- Operasi:
  - `pushAction` (O(1)): sisip node baru di `top`.
  - `popAction` (O(1)): ambil top, pindah top ke next, delete node.
  - `peekAction` (O(1)): baca top tanpa hapus.
  - `isEmpty` (O(1)).
  - `clearStack` (O(n)): pop sampai kosong.
- Penggunaan: menyimpan aksi CRUD (`ADD`, `UPDATE`, `DELETE`) untuk fitur Undo (menu 7). Undo membalik aksi terakhir (LIFO).

## Perbedaan Stack Data Aplikasi vs Call Stack Runtime
- **Stack data aplikasi (undo):** struktur data yang kita implementasikan manual di heap untuk menyimpan riwayat aksi; kita kendalikan push/pop-nya.
- **Call Stack runtime:** mekanisme internal CPU/runtime saat fungsi memanggil fungsi (mis. `hitungSemuaSkor` -> `hitungSkorRecord` -> `hitungM1` -> `skorCost`); frame otomatis dibuat/dihapus oleh runtime, bukan struktur data buatan kita.

## File Handling
- **Load CSV:** `loadCSV()` di `src/utils.cpp`.
  - Validasi header wajib.
  - Parse per baris; field kosong/NA => `DATA_INCOMPLETE`; gagal parse numerik => baris dilewati (dicatat), tidak memasukkan record parsial.
  - Validasi rentang/status; ID duplikat ditandai INVALID.
  - **Transactional:** baca ke list sementara (`tempHead`), hanya jika proses load selesai list aktif diganti (commit). Gagal buka file => data aktif tidak berubah.
- **Save ranking:** `doSaveRanking()` di `src/main.cpp` menulis CSV dengan header tetap, escaping nama/catatan pakai kutip.
- **Output:** `output/hasil_ranking.csv`.

## Uji
- `tests/test_io.cpp`: load dataset 30 record, round-trip save/load key fields match, file hilang ditangani, baris buruk dilewati, field kosong => DATA_INCOMPLETE.
- Smoke run: `logs/run_smoke.txt`.
