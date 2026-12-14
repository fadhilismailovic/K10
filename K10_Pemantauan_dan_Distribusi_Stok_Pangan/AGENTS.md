# AGENTS.md — Aturan Kerja OpenCode (K10)

## Lingkup
- Proyek: K10 Pemantauan dan Distribusi Stok Pangan (UAS).
- Kerja hanya di folder proyek ini: `/workspaces/K10/K10_Pemantauan_dan_Distribusi_Stok_Pangan`.

## Batas AI & Biaya (WAJIB)
- Gunakan **hanya Big Pickle melalui OpenCode**. Dilarang model/provider lain, fallback, atau auto-switch.
- Semua kerja online di GitHub Codespaces dengan kuota gratis. Dilarang billing/kartu kredit/API berbayar/upgrade.
- Jika Big Pickle limit/rate-limit/tidak tersedia/minta bayar atau status gratis tidak jelas: **FULL STOP**. Jangan retry berulang. Catat di `PROGRESS.md` dan laporkan.
- Jika kuota Codespaces/Pages berisiko biaya: **FULL STOP**.

## Batas Teknis
- Implementasi utama: **C++17** (`g++`, standard library). Python bukan implementasi utama/generator/validator utama.
- Dataset sintetis: **tepat 30 record**, fiktif, seed default `42`, reproduksibel.
- 6 materi wajib terintegrasi nyata: Sorting manual (Selection Sort), Searching manual (Linear Search), Pointer, Linked List manual, Stack LIFO manual, Call Stack (fungsi bertingkat).
- Dilarang: `std::sort` sebagai pengganti sorting manual, `std::find` sebagai pengganti searching manual, `std::list`, `std::stack`.
- Simpan presisi internal; tampilkan skor 2 desimal. Jangan bulatkan indikator sebelum agregasi.
- Data kosong/tidak diketahui = `DATA_INCOMPLETE` (bukan 0). Di luar rentang = `INVALID`. Record invalid/incomplete tidak masuk ranking akhir.
- Formula/bobot/rubrik adalah simulasi UAS; bukan kebijakan resmi/standar keselamatan/bukti empiris.

## Alur Kerja
- Jalankan prompt 01–12 berurutan, satu tahap selesai & diverifikasi sebelum lanjut.
- Baca file proyek sebelum mengubah. Jangan menimpa tanpa memeriksa.
- Jangan mengarang hasil build/test. Status hanya `PASS`, `FAIL`, atau `NOT RUN` dengan bukti.
- Ubah hanya file yang diperlukan per tahap. Jangan cetak seluruh dataset/source ke chat.
- Perbarui `PROGRESS.md` setelah setiap tahap berdasarkan bukti aktual.

## Keamanan & Publikasi
- Jangan taruh token/password/API key/secret/kredensial di source, config, README, commit, atau repo.
- Jangan `git push`/publikasi Pages tanpa persetujuan eksplisit pengguna bahwa repo boleh publik dan tidak ada data sensitif.
- Jangan ubah visibility/permission/billing tanpa kewenangan. Jika publikasi terhalang, catat `PUBLISH_BLOCKED`/`DEPLOY_BLOCKED`.
- GitHub Pages hanya untuk demo web statis (HTML/CSS/JS); C++17 tetap implementasi utama.
