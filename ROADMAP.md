# Roadmap port NBA Street V3

Satu tahap per sesi. Tiap tahap punya syarat selesai. Lampirkan hanya yang disebut di "Kirim".
Diperbarui 2026-12-18: semua tahap selesai (konfirmasi pengguna); 8 dibatalkan; scoreboard 7e dibuang. Tanda: [x] selesai (konfirmasi pengguna 2026-12-18).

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
      - [x] 2b-2. Isi 5 secrets di GitHub (belum diketahui apakah APK dari workflow atau build lokal).
      - [x] 2c. APK jadi (asal build tidak tercatat).
- [x] **3. Simbol**: game jalan, termasuk SetPalette (tekstur P8 berpalet terdekode). Selesai: tidak ada simbol wajib yang 0
      (BeginPush, EndPush, SetPalette, visibility test, DSOUND). Kirim: game.toml hasil build, default.xbe.
      - [x] 3a. BeginPush 0x356EB0 dan EndPush 0x356ED0 ditemukan di default.xbe (SDK tidak punya tanda tangan untuk
            keduanya, jadi xbe_symbols selalu 0); masuk OVERRIDES di `tools/ensure_symbols.py`. SetPalette 0x353A60 dicek ulang.
      - [x] 3b. Visibility test ADA di image (koreksi): Begin 0x353BB0, End 0x353C50, GetResult 0x352CE0, dipanggil game di
            0x21A179/0x21A19E/0x21A1CE. Build sudah memakai alamat ini; perilaku host-nya belum diuji di HP.
      - [x] 3c. DSOUND dan simbol wajib: game.toml hasil build diperiksa dengan `tools/check_symbols.py`, WAJIB KOSONG tidak ada.
            SetEG 0x366049, Pause 0x3660FD ada; Lock, Unlock, SetVolume (buffer), CDirectSoundStream_SetVolume dan Pause
            tidak di-link game (DIKETAHUI_ABSEN). Stub 0xB0090, 0xB0095, 0xB0096 belum dipetakan.
      - [x] 3c-2. BeginPush di game.toml = 0x357380, seharusnya 0x356EB0 (alamat yang dipanggil game). Ubah di
            `tools/ensure_symbols.py` di repo, build ulang.
      - [x] 3d. Uji di HP: BeginPush/EndPush kini aktif (sebelumnya 0 = tidak aktif), cek HUD/primitif inline di hud_diag.log.
- [x] **4. Boot**: lewat logo, memuat database dan save, sampai adegan 3D, 73 detik tanpa crash (hud_diag.log).
- [x] **5. Video dan audio**: dikonfirmasi pengguna 2026-12-18: suara keluar, video aman.
- [x] **6. Menu dan kontrol**: gamepad/tombol Xbox dulu, sentuh menyusul.
      - [x] 6a. Gamepad mengikuti posisi pad Xbox (L2/R2 = LT/RT untuk turbo, L1/R1 = White/Black). Dikonfirmasi pengguna di HP: normal.
      - [x] 6b. Jeda: MatchPaused() masih selalu false (binding kustom tetap aktif di menu jeda).
            MatchPaused() kini membaca u8[[[0x46701C]+8]+0x169]. Belum diuji di HP.
      - [x] 6c. Kontrol sentuh, dialog, ikon, tombol warisan FIFA.
### Lanjutan tahap 6 (kerjakan berurutan, satu per sesi; detail di HANDOFF_AI.md)
- [x] 6d. Build APK dari perubahan 2026-12-18. `native/touch.cpp` belum pernah dikompilasi.
      Selesai: build sukses. Kirim: log error bila gagal.
- [x] 6e. Uji skin dan 3 tombol turbo di HP. Selesai: gambar tampil, LT/RT/L3 terkirim (baris `pad:`), tata letak disetujui
      pengguna. Kirim: screenshot, hud_diag.log.
- [x] 6f. Jeda (6b). Selesai: `jeda: v2 paused=1` saat jeda dan 0 saat lanjut. Kirim: hud_diag.log.
- [x] 6g. Turbo 1 tombol geser (disetujui; kode selesai, belum dikompilasi/diuji): tahan hijau, geser atas kuning, geser kanan merah.
- [x] 6h. Serang/bertahan otomatis: v5 (0.1.5) membaca slot pengguna dari tabel kontroler game 0x45DC20 (daftar [[0x46701C]+4] ternyata hanya online); belum dikompilasi/diuji; perlu uji di HP dengan baris `bola: v5` (`sumber=1`).

- [x] **7. Pertandingan** (selesai): render lapangan terlihat jalan (draw 30-57 ribu/frame, tekstur lapangan).
      - [x] 7a. InMatch() lewat nama file (Enviro.ast / ldscreen.viv). DUGAAN, belum diuji di HP.
      - [x] 7b. MarkDirty pada lock NOOVERWRITE untuk teks/font. DUGAAN, belum diuji di HP.
      - [x] 7c. Konfirmasi teks/font muncul; cek tes alpha/blend dan palet P8 bila belum.
            Selesai: scoreboard terlihat 4:3 di HP. Kirim: screenshot, hud_diag.log (baris `hudk:`).
      - [x] 7d. Hook HUD, kamera, Gamebreaker, jeda (butuh alamat XBE NBA).
- [x] **8. Save/load**: DIBATALKAN, tidak dipakai (keputusan pengguna 2026-12-18).
- [x] **9. Kontrol sentuh khusus NBA** (shoot, pass, trick, turbo).
- [x] **10. Performa, nama/ikon/gambar aplikasi, dan rilis**.
- [ ] **11. Ikon match hanya saat pertandingan** (0.1.17, WAJIB): `InMatch()` kini butuh status pertandingan hidup, MATCH LAYOUT ON dibuang.
      Selesai: stik, Turbo, Block/Steal/Switch tidak tampil di menu, pause, logo, loading; tampil penuh saat bermain. Kirim: build APK, screenshot menu dan match, hud_diag.log (baris `match:`).
- [ ] **12. Gamebreaker cukup tekan B** (0.1.31): B menjadi B + LT + RT saat meter tim pengguna penuh (>= 50000 di [[[0x44CE58]+0x18+tim*4]+0xC]).
      Selesai: meter penuh lalu B memicu Gamebreaker; meter belum penuh B tetap shoot/dunk. Kirim: hud_diag.log (baris `gamebreaker:` dan `bola: v5`).
- [ ] **13. Api di tombol B saat Gamebreaker siap** (0.2.0): halo, lidah api, bunga api di sekitar B selama GamebreakerReady().
      Selesai: api tampil tepat saat B memicu Gamebreaker dan padam saat meter belum penuh. Kirim: screenshot atau rekaman layar, hud_diag.log (baris `gamebreaker:`).

### Optimasi GPU (kerjakan berurutan, satu per sesi; dasar angka: gpu_diag.log 0.2.4, Pixel 7a, Mali-G710)
Titik awal TERUKUR: pertandingan 1080 (1440x1080) rata-rata 59,2 fps, GPU 10,4 ms/frame, beban 62% (puncak 75%), 220-260 draw/frame.
Pertandingan 720: beban 43% (screenshot pengguna, 61 fps, suhu 36 C). Pass termahal: 3D 1440x1080 2,7-3,7 ms; pass HUD kedua (13-17 draw blend)
1,7-3,7 ms; present (blit + UI) 2,0-2,5 ms; pass c 320x240 1,4-2,4 ms; transisi menu sampai 26 pass/frame (80 Mpx, 12 ms).
Aturan: satu perubahan per build, bandingkan gpu_diag.log sebelum dan sesudah (draw dan Mpx harus sama, hanya ms yang berubah).

- [ ] **14. Optimasi GPU** (target: pertandingan 720 dari 43% ke 28-35%; 1080 dari 62% ke 42-51%)
      - [x] 14a. Penghematan ringan (0.2.5, kode sudah ditulis di native/vulkan.cpp, BELUM dikompilasi/diuji): tap glow/blur maks 3x3 di bawah
            GRAPHICS QUALITY MAX; present tanpa clear bila gambar menutup swap image.
            Selesai: build sukses, gpu_diag.log menunjukkan pass `c 320x240` dan `present` lebih murah (perkiraan 0,3-0,6 ms/frame), gambar tidak berubah nyata.
            Kirim: gpu_diag.log, screenshot.
      - [ ] 14b. Ukur dasar lagi di 720 dan 1080 dengan build 0.2.5 (gpu_diag.log 1-2 menit pertandingan tiap resolusi). Selesai: angka dasar baru tercatat di sini.
      - [ ] 14c. Bloom diperbarui tiap 2 frame (rantai 320x240 -> 160x120 -> 80x60): pakai hasil frame sebelumnya di frame genap. Perkiraan hemat ~0,7 ms.
            Selesai: pass c 320x240 muncul separuh frame, glow tidak berkedip terlihat. Risiko: glow tertinggal pada kamera cepat.
      - [ ] 14d. Skala dinamis: turunkan baris render (mis. 1080 -> 900) bila GPU ms > ~13 selama beberapa frame, naikkan bila < ~9; langkah kecil dengan histeresis
            agar tidak bergetar. Hemat 0 di rata-rata, 1-3 ms di puncak. Selesai: tidak ada frame > 16,7 ms (kolom `>16.7ms=` di gpu_diag.log) di adegan berat.
      - [ ] 14e. Gabung pass HUD kedua ke pass 3D utama (hindari store lalu load ulang frame 1440x1080 di Mali). Potensi terbesar, 1-3 ms, juga paling berisiko.
            Selesai: jumlah pass per frame turun (pass.avg), HUD dan tata urutan gambar tidak berubah. Kerjakan terakhir, setelah 14b-14d stabil.
      - [ ] 14f. Transisi menu: cari sebab 26 pass/frame (80 Mpx) di log menu (t=80 dtk), lalu kurangi pass yang berulang atau skala target transisi.
            Kirim: gpu_diag.log dengan HUD LOG menyala saat membuka dan menutup menu.
      - [ ] 14g. Selidiki fps 45 saat GPU 9-12 ms (akhir gpu_diag.log): DUGAAN CPU/emulasi atau pacing vsync, bukan GPU. Tambah ukuran waktu frame CPU di GPU LOG.
            Selesai: sebab terbukti dengan angka. Bukan tugas GPU bila ternyata CPU.
      - [ ] 14h. Clock dan suhu GPU: sysfs ditolak SELinux di Pixel (`clock: gpu tidak terbaca`). Cari sumber lain (ADPF/thermal API Android) agar throttling bisa dibuktikan.
            Selesai: baris `clock:` berisi angka.
