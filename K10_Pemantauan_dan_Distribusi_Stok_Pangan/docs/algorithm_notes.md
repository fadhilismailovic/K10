# Catatan Algoritma — K10

## 1. Selection Sort Manual (Ranking)
- **Lokasi:** `src/scoring.cpp` fungsi `selectionSortRanking(std::vector<Node*>& arr)`
- **Tujuan:** mengurutkan record VALID berdasarkan prioritas (descending).
- **Kunci perbandingan:** `lebihPrioritas(a,b)`:
  1. `S` lebih besar lebih prioritas
  2. jika sama, `M2` lebih besar
  3. jika sama, `M1` lebih besar
  4. jika sama, `id` lebih kecil (asc) — deterministik
- **Cara kerja:** untuk tiap posisi `i`, cari indeks `best` pada sisa array lalu swap pointer.
- **Pseudocode:**
```
for i = 0..n-2:
  best = i
  for j = i+1..n-1:
    if lebihPrioritas(arr[j], arr[best]): best = j
  swap(arr[i], arr[best])
```
- **Kompleksitas:** waktu O(n^2), ruang tambahan O(1) (swap pointer in-place pada array pointer). Array pointer berukuran n (O(n)).
- **Uji:** `tests/test_manual.cpp` (ranking VALID only, urutan benar), `tests/test_parity.cpp` (tie-break V1 sebelum V5).

## 2. Linear Search Manual (Cari ID)
- **Lokasi:** `src/scoring.cpp` fungsi `linearSearchById(Node* head, const std::string& id)`; juga dipakai `findById` di `src/linked_list.cpp`.
- **Cara kerja:** traversal dari head, bandingkan `cur->data.id == id` satu per satu.
- **Pseudocode:**
```
cur = head
while cur != null:
  if cur.data.id == id: return cur
  cur = cur.next
return null
```
- **Kompleksitas:** waktu O(n), ruang O(1).
- **Uji:** ID ditemukan/tidak ditemukan (test_manual, test_parity, smoke run menu 9).

## 3. Call Stack (fungsi bertingkat nyata)
- Rantai perhitungan:
  - `main()` / menu -> `doHitungRanking()`
  - `doHitungRanking()` -> `hitungSemuaSkor(head)`
  - `hitungSemuaSkor()` -> `buildContext()` lalu loop -> `hitungSkorRecord(c, ctx)`
  - `hitungSkorRecord()` -> `hitungM1()` dan `hitungM2()`
  - `hitungM1()/hitungM2()` -> `skorCost()/skorUrgency()/skorOrdinalUrgensi()`
- Ini adalah call stack runtime (bukan struktur data buatan).
- **Bukti lokasi:** `src/main.cpp` (doHitungRanking), `src/scoring.cpp` (hitungSemuaSkor/hitungSkorRecord/hitungM1/hitungM2).

## 4. Linked List Manual
- **Lokasi:** `src/linked_list.cpp/.hpp`, `struct Node` di `src/model.hpp`.
- Operasi: insertBack/Front O(n)/O(1), find O(n), update O(n), delete O(n), traverse O(n), clear O(n).
- Pointer: `Node* head`, `next`, `new/delete`.

## 5. Stack LIFO Manual (Undo)
- **Lokasi:** `src/stack.cpp/.hpp`.
- `pushAction` O(1), `popAction` O(1), `peekAction` O(1), `isEmpty` O(1).
- Menyimpan `Action{type,before,after}` untuk undo ADD/UPDATE/DELETE.

## 6. Catatan
- Tidak menggunakan `std::sort`, `std::find`, `std::list`, `std::stack`.
- Tie-break deterministik mencegah urutan acak saat skor sama.
