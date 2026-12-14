# Panduan Demo (8–12 menit) — K10

## Persiapan
```bash
cd /workspaces/K10/K10_Pemantauan_dan_Distribusi_Stok_Pangan
g++ -std=c++17 -Wall -Wextra -pedantic -o app src/main.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/scoring.cpp
./app
```

## Alur Demo
1. **Build** (tunjukkan command & berhasil tanpa error).
2. **Muat data**: menu `1` (path default `data/dataset_synthetic.csv`) — tampil “30 record dimuat”.
3. **Tampil data**: menu `2` — lihat 30 record (linked list traversal).
4. **Cari (Linear Search)**: menu `9` masukkan `K10-001` — tampil detail.
5. **CRUD**:
   - Tambah: menu `4` masukkan ID baru (contoh `K10-031`) + field valid.
   - Ubah: menu `5` ubah record.
   - Hapus: menu `6` hapus ID.
6. **Undo (Stack LIFO)**: menu `7` dua kali — tunjukkan aksi terakhir dibatalkan; menu `12` lihat riwayat stack.
7. **Hitung skor & ranking**: menu `8` — tampil M1/M2/S, ranking (Selection Sort), tie-break.
8. **Laporan**: menu `11` — jumlah VALID/INCOMPLETE/INVALID, top 3.
9. **Simpan**: menu `10` simpan ke `output/hasil_ranking.csv`.
10. **Tunjukkan bukti materi**:
    - Pointer/Linked list: `src/linked_list.cpp` (`Node*`, `new/delete`, traversal).
    - Selection Sort: `src/scoring.cpp::selectionSortRanking`.
    - Linear Search: `src/scoring.cpp::linearSearchById`.
    - Stack: `src/stack.cpp` (push/pop LIFO).
    - Call stack: `doHitungRanking -> hitungSemuaSkor -> hitungSkorRecord -> hitungM1/hitungM2 -> skorCost/skorUrgency`.
11. **Tutup**: menu `0` (memori dibebaskan).

## Catatan
- Data sintetis, simulasi UAS. Record non-VALID tidak masuk ranking.
