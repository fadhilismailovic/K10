# Desain Sistem — K10 Pemantauan dan Distribusi Stok Pangan

## 1. IPO Keseluruhan
| Input | Proses | Output |
|---|---|---|
| CSV dataset sintetis (30 record, seed 42), pilihan menu, input ID/field CRUD | Load & parse -> validasi status -> normalisasi min-max (VALID saja) -> hitung skor indikator/M1/M2/S -> ranking (Selection Sort) -> cari (Linear Search) -> CRUD+Undo (Stack) -> simpan | Tabel data, ranking prioritas, detail record, laporan ringkas, file hasil CSV/txt |

## 2. IPO per Modul

### M1 — Stok
- **Input:** stok (kg/unit), minimum (kg/unit), sisa masa simpan (hari).
- **Proses:** validasi; hitung rasio = stok/minimum (minimum>0); normalisasi COST min-max pada 30 record VALID; skor indikator = bobot*skor_norm; `M1 = 0.50*skor_stok + 0.30*skor_rasio + 0.20*skor_sisaHari`.
- **Output:** skor indikator M1, nilai M1 (0-100).

### M2 — Distribusi
- **Input:** kebutuhan (kg), stok tersedia (kg), jumlah penerima (orang), urgensi distribusi (level 0-4).
- **Proses:** validasi; defisit = max(0, kebutuhan - tersedia); normalisasi URGENCY (BENEFIT-like) min-max untuk defisit & penerima; urgensi level ordinal 0-4 -> 0,25,50,75,100; `M2 = 0.50*skor_defisit + 0.30*skor_penerima + 0.20*skor_urgensi`.
- **Output:** skor indikator M2, nilai M2 (0-100).

### Skor Akhir
- **Proses:** `S = 0.50*M1 + 0.50*M2` (hanya VALID). Kategori: S>=75 PRIORITAS TINGGI; 50<=S<75 PRIORITAS SEDANG; S<50 PRIORITAS RENDAH.
- **Output:** S, kategori, peringkat.

## 3. Struktur Data

```cpp
struct Candidate {
    std::string id;        // unik, mis. K10-001
    std::string nama;      // nama pos/penerima fiktif
    double stok;           // kg/unit (M1)
    double minimum;        // kg/unit (M1)
    double rasio;          // stok/minimum (M1, dihitung)
    double sisaHari;       // hari (M1)
    double kebutuhan;      // kg (M2)
    double tersedia;       // kg (M2)
    double defisit;        // max(0,kebutuhan-tersedia) (M2, dihitung)
    int penerima;          // orang (M2)
    int urgensiLevel;      // 0-4 (M2)
    std::string status;    // VALID / DATA_INCOMPLETE / INVALID
    std::string catatan;   // alasan status
    double skorStok, skorRasio, skorSisaHari; // 0-100
    double skorDefisit, skorPenerima, skorUrgensi; // 0-100
    double m1, m2, s;      // presisi internal
    std::string kategori;
};

struct Node {
    Candidate data;
    Node* next;            // pointer ke node berikutnya (linked list manual)
};

struct Action {            // untuk undo CRUD
    std::string type;      // "ADD","UPDATE","DELETE"
    Candidate before;      // state sebelum (untuk UPDATE/DELETE)
    Candidate after;       // state sesudah (untuk ADD/UPDATE)
};

struct StackNode {
    Action data;
    StackNode* next;       // pointer (stack manual)
};
```

## 4. Penggunaan Pointer & Linked List
- **Linked list manual**: `Node* head` sebagai head list. Penyimpanan utama semua record.
- **Pointer**: alokasi node dengan `new Node`; traversal dengan `Node* cur = head; while(cur){... cur=cur->next;}`; passing `Node*`/`Node*&` ke fungsi CRUD/sort/search; pointer dipakai untuk swap data/pointer saat sorting dan untuk release memory (`delete`).
- **CRUD**:
  - Tambah: buat `Node` baru, sisipkan (head/tail) — O(1)/O(n).
  - Ubah: cari node by ID (pointer), update field, set status/score perlu hitung ulang.
  - Hapus: cari node prev+cur, unlink, `delete cur`.
- Semua operasi list dilakukan manual (tanpa `std::list`).

## 5. Stack LIFO Manual (Undo)
- `StackNode* top = nullptr`.
- `push(top, action)`: buat node baru, `node->next=top; top=node;` (O(1)).
- `pop(top)`: ambil `top->data`, `tmp=top; top=top->next; delete tmp;` (O(1)).
- `peek/isEmpty`: O(1).
- Setiap aksi CRUD yang berhasil mem-`push` action; menu Undo mem-`pop` dan membalikkan aksi.

## 6. Call Stack (fungsi bertingkat)
Rantai pemanggilan utama perhitungan:
`main()` -> `jalankanMenu()` -> `prosesHitungRanking(head)` -> `hitungSemuaSkor(head)` -> `hitungSkorRecord(rec, ctx)` -> `hitungM1(rec, ctx)` / `hitungM2(rec, ctx)` -> `skorCost()` / `skorUrgency()` / `skorOrdinalUrgensi()`.
Ini menunjukkan call stack bertingkat (fungsi memanggil fungsi lain) saat runtime.

## 7. Pseudocode

### 7.1 Load CSV
```
function loadCSV(path, head):
    buka file; jika gagal -> return error
    baca header
    while getline(row):
        parse kolom -> Candidate c
        c.status = validasi(c)
        if c.status == VALID: hitung field turunan (rasio, defisit)
        appendNode(head, c)
    return jumlah
```

### 7.2 Validasi
```
function validasi(c):
    jika field wajib kosong/NA -> DATA_INCOMPLETE
    jika stok<0 atau minimum<0 atau sisaHari<0 atau kebutuhan<0 atau tersedia<0 atau penerima<0 -> INVALID
    jika minimum == 0 -> INVALID (rasio tidak terdefinisi)
    jika urgensiLevel < 0 atau > 4 -> INVALID
    jika id duplikat -> INVALID
    return VALID
```

### 7.3 Normalisasi & Skor
```
function skorCost(x, min, max):  // COST: lebih rendah = skor lebih tinggi
    if max == min: return 50
    return 100 * (max - x) / (max - min)

function skorUrgency(x, min, max): // URGENCY/BENEFIT-like
    if max == min: return 50
    return 100 * (x - min) / (max - min)

function skorOrdinalUrgensi(level): return level * 25  // 0->0 ... 4->100

function hitungSemuaSkor(head):
    kumpulkan min/max dari record VALID saja untuk tiap indikator numerik
    for cur=head..:
        if cur.data.status != VALID: tandai exclude; continue
        hitung rasio, defisit
        skor indikator COST/URGENCY/ordinal
        M1 = 0.50*skorStok + 0.30*skorRasio + 0.20*skorSisaHari
        M2 = 0.50*skorDefisit + 0.30*skorPenerima + 0.20*skorUrgensi
        S  = 0.50*M1 + 0.50*M2
        kategori(S)
```

### 7.4 Selection Sort (Ranking, descending S)
```
function selectionSortRanking(arrPtrs, n): // arrPtrs = array of Node*
    for i from 0 to n-2:
        best = i
        for j from i+1 to n-1:
            if lebihPrioritas(arrPtrs[j], arrPtrs[best]): best = j
        swap(arrPtrs[i], arrPtrs[best])

function lebihPrioritas(a,b): // tie-break
    if a.S != b.S: return a.S > b.S
    if a.M2 != b.M2: return a.M2 > b.M2
    if a.M1 != b.M1: return a.M1 > b.M1
    return a.id < b.id
```

### 7.5 Linear Search
```
function linearSearchById(head, id):
    cur = head
    while cur != nullptr:
        if cur.data.id == id: return cur
        cur = cur.next
    return nullptr
```

### 7.6 Undo Stack
```
function undo(top, head):
    if isEmpty(top): print "tidak ada aksi"; return
    action = pop(top)
    if action.type == "ADD": hapus node dengan action.after.id
    if action.type == "DELETE": insert kembali action.before
    if action.type == "UPDATE": replace node id dengan action.before
```

## 8. Menu Aplikasi (console)
1. Muat dataset CSV
2. Tampilkan semua data
3. Tampilkan detail (cari by ID)
4. Tambah record (CRUD)
5. Ubah record (CRUD)
6. Hapus record (CRUD)
7. Undo aksi terakhir (Stack)
8. Hitung skor & ranking
9. Cari record by ID (Linear Search)
10. Simpan hasil ranking ke file
11. Laporan ringkas
0. Keluar

## 9. Validasi & Error Handling
- Input menu non-numerik: clear failbit, minta ulang.
- File tidak ditemukan: pesan error, tetap di menu.
- ID duplikat saat tambah: tolak.
- ID tidak ditemukan saat ubah/hapus/cari: pesan jelas.
- Field di luar rentang: set INVALID/DATA_INCOMPLETE, tampilkan alasan.
- Pembagian nol: minimum==0 -> INVALID; max==min -> skor 50.
- Record non-VALID diexclude dari ranking (ditampilkan terpisah).

## 10. Aturan Ranking
- Hanya status VALID masuk normalisasi dan ranking.
- Sort desc S; tie-break: M2 desc, M1 desc, ID asc (deterministik).
- Tampilkan skor 2 desimal; simpan presisi internal (double).

## 11. Kompleksitas
| Operasi | Kompleksitas | Keterangan |
|---|---|---|
| Selection Sort ranking | O(n^2) waktu, O(n) ruang pointer array | dua loop bersarang; swap O(1) |
| Linear Search by ID | O(n) waktu, O(1) ruang | scan satu per satu |
| Traversal linked list | O(n) | kunjungi tiap node |
| Insert node (head/tail diketahui) | O(1) / O(n) | O(n) jika cari tail |
| Delete/Update by ID | O(n) | cari node dulu |
| Push stack | O(1) | sisip di top |
| Pop/Peek/IsEmpty stack | O(1) | akses top |
| Hitung skor semua | O(n) | dua pass: kumpul min/max lalu hitung |

`n` = jumlah record (30 untuk dataset utama).

## 12. Flowchart (Mermaid)

### 12.1 Alur Utama
```mermaid
flowchart TD
    A[Mulai] --> B[Inisialisasi head=null, top=null]
    B --> C[Tampilkan Menu]
    C --> D{Pilih menu}
    D -->|1| E[Load CSV]
    D -->|2| F[Tampil semua data]
    D -->|3| G[Cari & detail by ID]
    D -->|4| H[Tambah record]
    D -->|5| I[Ubah record]
    D -->|6| J[Hapus record]
    D -->|7| K[Undo]
    D -->|8| L[Hitung skor & ranking]
    D -->|9| M[Linear Search by ID]
    D -->|10| N[Simpan hasil ke file]
    D -->|11| O[Laporan ringkas]
    D -->|0| P[Free memory & Keluar]
    D -->|lain| Q[Pesan error input]
    E --> C
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> C
    M --> C
    N --> C
    O --> C
    Q --> C
    P --> Z[Selesai]
```

### 12.2 Input/Validasi Record
```mermaid
flowchart TD
    A[Input/Load record] --> B{Field wajib lengkap?}
    B -->|Tidak| C[Set DATA_INCOMPLETE]
    B -->|Ya| D{Rentang/tipe valid?}
    D -->|Tidak| E[Set INVALID + alasan]
    D -->|Ya| F{minimum > 0?}
    F -->|Tidak| E
    F -->|Ya| G[Set VALID]
    G --> H[Hitung rasio & defisit]
    C --> I[Simpan ke linked list]
    E --> I
    H --> I
    I --> J[Selesai]
```

### 12.3 Hitung Skor & Ranking
```mermaid
flowchart TD
    A[Mulai hitung] --> B[Kumpulkan min/max dari record VALID]
    B --> C{Ada record VALID?}
    C -->|Tidak| D[Pesan: tidak ada data valid]
    C -->|Ya| E[Loop tiap node]
    E --> F{Status VALID?}
    F -->|Tidak| G[Exclude dari ranking]
    F -->|Ya| H[skorCost/Uruguay/Ordinal per indikator]
    H --> I[Hitung M1, M2, S, kategori]
    G --> J{Node berikutnya?}
    I --> J
    J -->|Ya| E
    J -->|Tidak| K[Buat array pointer record VALID]
    K --> L[Selection Sort desc S + tie-break]
    L --> M[Tampilkan ranking]
    D --> N[Selesai]
    M --> N
```

### 12.4 Searching (Linear Search)
```mermaid
flowchart TD
    A[Input ID dicari] --> B[cur = head]
    B --> C{cur == null?}
    C -->|Ya| D[Data tidak ditemukan]
    C -->|Tidak| E{cur.data.id == ID?}
    E -->|Ya| F[Tampilkan detail record]
    E -->|Tidak| G[cur = cur.next]
    G --> C
    D --> H[Selesai]
    F --> H
```

### 12.5 Simpan Hasil
```mermaid
flowchart TD
    A[Pilih simpan] --> B{Ada hasil ranking?}
    B -->|Tidak| C[Pesan: hitung dulu]
    B -->|Ya| D[Buka file output]
    D --> E{File bisa dibuka?}
    E -->|Tidak| F[Pesan error file]
    E -->|Ya| G[Tulis header + data ranking]
    G --> H[Tutup file]
    H --> I[Pesan sukses + path]
    C --> J[Selesai]
    F --> J
    I --> J
```

## 13. Catatan Kepatuhan
- Tidak ada `std::sort`, `std::find`, `std::list`, `std::stack`.
- Formula/bobot sesuai spesifikasi; simulasi UAS, bukan kebijakan resmi.
- Dataset fiktif, 30 record, seed 42.
