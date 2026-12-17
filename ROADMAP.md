# Roadmap port NBA Street V3

Satu tahap per sesi. Tiap tahap punya syarat selesai. Lampirkan hanya yang disebut di "Kirim".

- [x] **0. Siapkan basis**: salinan proyek, ganti nama/package, buang hook, override, XBE terenkripsi, dan
      repo update FIFA.
- [x] **1. Netralkan kode khusus FIFA**: matikan pemanggil `src/game/*` yang membaca/menulis alamat FIFA
      (fe_probe, hud_text_probe, menu_focus, match_state, possession_log, unlock_all, text_patch, camera_widen,
      fx_cut, obj_guard, movie_debug, scene_state, fifa_stub). Sisakan fungsi kosong. Periksa juga tambalan
      FIFA di `sdk/runtime/cpu/dispatch.cpp` (0x000AB3B4) dan `src/d3d/d3d8.cpp`.
      Selesai: tidak ada akses alamat FIFA yang berjalan. Kirim: StreetV3.zip.
- [ ] **2. Build pertama** (berkas siap, APK belum jadi).
      - [x] 2a. Workflow `.github/workflows/build.yml` (nama APK, secrets, log error) dan `build.bat` menampilkan error.
      - [x] 2b. `ci/default.xbe.enc` dibuat dari `default.xbe` NBA.
      - [ ] 2b-2. Isi 5 secrets di GitHub (keystore dan nilainya sudah dibuat, ada di StreetV3.zip milik pengguna).
      - [ ] 2c. Run workflow sampai APK jadi.
      Selesai: APK jadi. Kirim: `error.txt` dari artifact `log-dan-simbol` bila gagal.
- [ ] **3. Simbol**: cek `[symbols]` hasil xbe_symbols; cari manual yang bernilai 0 (BeginPush, EndPush,
      SetPalette, visibility test, DSOUND). Selesai: tidak ada simbol wajib yang 0.
      Kirim: game.toml hasil build, default.xbe.
- [ ] **4. Boot**: game jalan sampai logo/judul; perbaiki crash dan layar hitam. Kirim: crash log, tangkapan layar.
- [ ] **5. Video dan audio**: film intro, musik, efek suara.
- [ ] **6. Menu dan kontrol**: gamepad/tombol Xbox dulu, sentuh menyusul.
- [ ] **7. Pertandingan**: render lapangan, HUD, kamera, Gamebreaker.
- [ ] **8. Save/load**.
- [ ] **9. Kontrol sentuh khusus NBA** (shoot, pass, trick, turbo).
- [ ] **10. Performa, nama/ikon/gambar aplikasi, dan rilis**.
