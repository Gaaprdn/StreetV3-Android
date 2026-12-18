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
8. Setiap update menaikkan versi di `src/common/version.h` (0.1.0 Beta, lalu 0.1.1, 0.1.2, ...; update besar naik minor) dan ditulis di `CHANGELOG.md`.
9. Zip hasil kerja: nama wajib `StreetV3.zip`, isi HANYA file yang diubah/ditambah (path relatif root repo, tanpa folder induk). Perubahan sesi sebelumnya yang belum dipasang pengguna ikut digabung.
10. Setiap log (hud_diag.log, gpu_diag.log, crash.log, log baru apa pun) WAJIB memuat versi game (`APP_VERSION_FULL`, di Java `versionName`) pada baris pertamanya, supaya log bisa dicocokkan dengan build. Log baru tanpa versi tidak boleh ditambahkan.
11. **SKIN DIALOG TUNGGAL (permintaan pengguna 2026-12-19):** semua layar di luar game (layar awal LANJUT/IMPOR GAME, progres impor, batalkan impor, gagal impor, data game salah, akses penyimpanan, banner update) memakai SATU tampilan: `StreetScreen.java` (artwork `assets/street/bg_start.jpg`, ikon `res/drawable/ic_*.xml`). Jika tampilan ini diubah, SEMUA layar/tema yang memakainya harus ikut diubah dan diperiksa satu per satu. Dilarang membuat dialog baru dengan gaya lain; `StreetDialog`/`GlassDialog` adalah gaya lama yang sedang dihapus. Teks harus lewat `strings.xml` (values dan values-in), bukan digambar ke gambar.
