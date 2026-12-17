# Roadmap port NBA Street V3

Satu tahap per sesi. Tiap tahap punya syarat selesai. Lampirkan hanya yang disebut di "Kirim".
Diperbarui 2026-12-17 dari hud_diag.log (73 detik, tanpa crash). Tanda: [x] terbukti, [ ] belum/tidak terverifikasi.

- [x] **0. Siapkan basis**: salinan proyek, ganti nama/package, buang hook, override, XBE terenkripsi, dan
      repo update FIFA.
- [x] **1. Netralkan kode khusus FIFA**: matikan pemanggil `src/game/*` yang membaca/menulis alamat FIFA
      (fe_probe, hud_text_probe, menu_focus, match_state, possession_log, unlock_all, text_patch, camera_widen,
      fx_cut, obj_guard, movie_debug, scene_state, fifa_stub). Sisakan fungsi kosong. Periksa juga tambalan
      FIFA di `sdk/runtime/cpu/dispatch.cpp` (0x000AB3B4) dan `src/d3d/d3d8.cpp`.
      Selesai: tidak ada akses alamat FIFA yang berjalan. Kirim: StreetV3.zip.
- [x] **2. Build pertama**: APK jadi dan berjalan di HP (terbukti: hud_diag.log).
      - [x] 2a. Workflow `.github/workflows/build.yml` (nama APK, secrets, log error) dan `build.bat` menampilkan error.
      - [x] 2b. `ci/default.xbe.enc` dibuat dari `default.xbe` NBA.
      - [ ] 2b-2. Isi 5 secrets di GitHub (belum diketahui apakah APK dari workflow atau build lokal).
      - [x] 2c. APK jadi (asal build tidak tercatat).
- [ ] **3. Simbol**: game jalan, termasuk SetPalette (tekstur P8 berpalet terdekode).
      - [x] 3a. Lima simbol D3D yang tidak punya signature dicari tangan di XBE NBA dan dimasukkan ke OVERRIDES
            `tools/ensure_symbols.py`: BeginPush 0x357380, EndPush 0x356ED0, BeginVisibilityTest 0x353BB0,
            EndVisibilityTest 0x353C50, GetVisibilityTestResult 0x352CE0 (dasar: disassembly, bukan uji di HP).
      - [x] 3b. SetPalette 0x353A60, DSOUND SetEG 0x366049 dan Pause 0x3660FD sudah ada (terbukti jalan di HP).
      - [x] 3a-2. Tambahan: D3D_FvfShader 0x364BB0 (data), IsBusy 0x353B80 (dugaan). LoadVertexShaderProgram dan
            Reset tidak ditemukan sebagai fungsi tersendiri di D3D XBE ini; dibiarkan 0 (host menjaganya dengan HAS_,
            dan game sudah jalan 73 detik tanpa keduanya).
      - [ ] 3c. Bukti akhir: jalankan build (xbe_symbols belum dijalankan di sesi ini) dan cek `config/game.toml`
            hasil build: lima nama 3a harus bernilai di atas, bukan 0. Daftar nilai 0 sisanya belum diperiksa.
            Kirim: game.toml hasil build.
- [x] **4. Boot**: lewat logo, memuat database dan save, sampai adegan 3D, 73 detik tanpa crash (hud_diag.log).
- [ ] **5. Video dan audio**: file film, musik dan SFX terbaca (fevids, s3main.mus, Sfx.big, Enviro.ast), tapi belum
      diketahui apakah gambar/suara keluar. Perlu konfirmasi pengguna.
- [ ] **6. Menu dan kontrol**: gamepad/tombol Xbox dulu, sentuh menyusul. Belum diverifikasi; kontrol sentuh masih
      tata letak pad biasa, dialog/ikon/tombol warisan FIFA.
- [ ] **7. Pertandingan** (SEDANG DIKERJAKAN): render lapangan terlihat jalan (draw 30-57 ribu/frame, tekstur lapangan).
      - [x] 7a. InMatch() lewat nama file (Enviro.ast / ldscreen.viv). DUGAAN, belum diuji di HP.
      - [x] 7b. MarkDirty pada lock NOOVERWRITE untuk teks/font. DUGAAN, belum diuji di HP.
      - [ ] 7c. Konfirmasi teks/font muncul; cek tes alpha/blend dan palet P8 bila belum.
      - [ ] 7d. Hook HUD, kamera, Gamebreaker, jeda (butuh alamat XBE NBA).
- [ ] **8. Save/load**: `Saved Game` terbaca di log, penulisan save belum terlihat.
- [ ] **9. Kontrol sentuh khusus NBA** (shoot, pass, trick, turbo).
- [ ] **10. Performa, nama/ikon/gambar aplikasi, dan rilis**.
