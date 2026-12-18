# Aturan kerja

Baca urut: file ini, `ROADMAP.md`, `CATATAN_BUG.md`. Jangan baca seluruh repo; buka hanya file untuk tahap aktif.

1. Kerjakan SATU tahap (atau satu sub-langkah) per sesi, simpan hasilnya sebelum lanjut.
2. Akhir sesi: centang `ROADMAP.md`, catat di `CATATAN_BUG.md`, kirim `StreetV3.zip` (nama selalu itu; tanpa `default.xbe`, `default.xbe.enc`, dan keystore).
   **WAJIB isi zip:** `StreetV3.zip` HANYA berisi file yang diubah/ditambah sesi itu (termasuk `CATATAN_BUG.md`,
   dan `ROADMAP.md` bila dicentang), bukan seluruh repo. Path di dalam zip relatif ke root repo, tanpa folder induk
   (contoh `src/game/match_state.cpp`, bukan `StreetV3-Android-main/src/...`), supaya pengguna bisa extract di root repo
   dan menimpa file lama otomatis. File yang dihapus disebut di `CATATAN_BUG.md`.
3. Bedakan: terukur, dugaan, belum diverifikasi.
4. Alamat FIFA Street 2 tidak berlaku. Setiap alamat harus diverifikasi di XBE NBA Street V3.
5. Jangan masukkan `default.xbe` ke repo atau zip. Jangan ubah `.github/` tanpa diminta.
6. Package: `Recomp.PrdnID.NbaStreetV3`.
7. Jangan ubah resolusi (`render_percent`, `RenderScale`) kecuali diminta.
