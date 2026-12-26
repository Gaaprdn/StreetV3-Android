#pragma once
// Satu-satunya sumber nomor versi (dibaca juga oleh app/build.gradle dan workflow rilis lewat baris APP_VERSION di bawah).
// Aturan (permintaan pengguna 2026-12-08): rilis final pertama = 0.1.0; update kecil naik patch (0.1.1, 0.1.2, ...);
// update besar naik minor dan patch kembali 0 (0.2.0). Ubah angka di bawah HANYA di sini, lalu tulis bagian barunya di
// CHANGELOG.md. Workflow GitHub membuat rilis v<APP_VERSION> otomatis bila rilis itu belum ada.
// 2026-12-18 (permintaan pengguna): mulai dari 0.1.0 (Beta), kini 0.1.4; SETIAP update berikutnya menaikkan versi (0.1.1, 0.1.2, ...),
// update besar menaikkan minor (0.2.0). Setiap kenaikan ditulis di CHANGELOG.md.
// 0.2.7 (2026-12-22): tab CHEATS aktif (diambil dari Street2-Android: gerbang kode, tautan Telegram, keypad angka) dengan 3 cheat terverifikasi di default.xbe: GAMEBREAKER PENUH (TIM), GAMEBREAKER LAWAN 0, UNLOCK ALL (ITEM/KATALOG).
// 0.2.6 (2026-12-20): kotak hitam transparan 4:3 di pertandingan: draw layar penuh lewat program vertex dengan x mentah bukan piksel tidak lagi dimampatkan utuh (vulkan.cpp).
// 0.2.12 (2026-12-27): engine PrdnXBE dan tab MORE GAMES dari Street2-Android.
// 2.0.7 (2026-12-27, nomor permintaan pengguna): ukuran APK diperkecil (libmain.so dikompres, opsi linker).
#define APP_VERSION "2.0.7"
// Label tahap yang ditampilkan di chip versi panel pengaturan ("v0.1.0 (Beta)"); kosongkan ("") saat rilis stabil.
#define APP_VERSION_STAGE ""  // 0.2.5 (permintaan pengguna): label (Beta) dihapus dari chip versi
// 0.2.5 (2026-12-20): perbaikan widescreen menu untuk program vertex (judul MAIN MENU, "Help"), GPU lebih ringan (tap glow/blur, present tanpa clear), label (Beta) dihapus (vulkan.cpp, menu.cpp).
// 0.2.2 (2026-12-20, nomor tetap atas permintaan pengguna): GPU LOG lebih rinci (gpu_diag.log: waktu GPU per pass dan isinya, sebaran waktu frame, hitch pipeline/shader/tekstur, clock GPU, info perangkat; vulkan.cpp, gpulog.cpp).
// 0.2.2 (2026-12-20): menu (main menu, dll.) juga tidak ketarik di FULL SCREEN: pemampatan HUD berlaku di luar pertandingan juga (vulkan.cpp: HudSqueezeFactor).
// 0.2.1 (2026-12-20): scoreboard/HUD tidak lagi ketarik di FULL SCREEN: pemampatan HUD (HudSqueeze) tidak lagi mensyaratkan draw tanpa depth, karena HUD game ini digambar dengan depth (vulkan.cpp).
// 0.2.0 (2026-12-19, tetap 0.2.0 atas permintaan pengguna): memuat juga perbaikan Gamebreaker: api di B menyala begitu meter penuh tanpa menunggu kombo (possession_log.cpp: UpdateBall memanggil GamebreakerReady tiap bacaan pad; status siap ditahan 1,5 detik bila tim/meter sesaat tak terbaca) dan tim pengguna = 1 - tabel[slot] (dulu my_team yang terbalik); log `gamebreaker: v2` menulis kedua meter.
// 0.2.0 (2026-12-19, update besar, permintaan pengguna): tombol B berapi-api (halo, lidah api, bunga api) selama meter Gamebreaker penuh; memuat juga 0.1.31 (B = kombo Gamebreaker) (touch.cpp: GamebreakerFlames, GamebreakerGlow).
// 0.1.31 (2026-12-19): Gamebreaker cukup tekan B: saat meter penuh, B (sentuh dan pad fisik) menjadi B + LT + RT, di luar itu B tetap shoot/dunk (touch.cpp: Apply; possession_log.cpp: GamebreakerReady).
// 0.1.30 (2026-12-19): layar awal: judul jadi "NBA Street V3 (USA)", deskripsi tinggal "Unofficial Recomp by PRDN Studios"; build.yml merilis otomatis ke PrdnID/NSV3-Android.
// 0.1.29 (2026-12-19): layar awal: tombol LANJUT lebih besar; deskripsi jadi "NBA Street V3 (USA) / Unofficial Recomp by PRDN Studios" + path game (plat SALIN) juga saat game sudah ada; cek update memakai repo PrdnID/NSV3-Android.
// 0.1.28 (2026-12-19): kotak pesan native (game gagal start, rilis game berbeda) kini StreetScreen lewat host::Message; tombol SALIN path kembali (path plate di StreetScreen).
// 0.1.27 (2026-12-19): tahap 2 layar baru: progres impor, batalkan impor, impor gagal/selesai, data game salah, akses penyimpanan, update, kredit, laporan bug/macet semuanya StreetScreen; StreetDialog dan GlassDialog dihapus.
// 0.1.26 (2026-12-19): LAYAR AWAL baru bergaya screenshot pengguna (StreetScreen.java): LANJUT memulai game (native menunggu nativeStartGame), tanpa game tombolnya IMPORT GAME; GITHUB, DONASI, banner update. Tahap 1 dari 2; dialog impor/gagal/data salah menyusul di tahap 2.
// 0.1.25 (2026-12-19): tempat bawaan menu: D-pad lebih kecil (skala 0.81), A B X Y sedikit lebih besar (1.466) tetapi jaraknya dirapatkan (touch.cpp: kMenuDefaults, kFeDiamondTight); layout lama yang belum diubah ikut pindah.
// 0.1.24 (2026-12-19): tombol menu L, R, L2, R2, L3, R3 dan dua stik (hidden bawaan, di-unhide dari Edit Layout halaman D-PAD) di luar match (native/touch.cpp: MenuExtra, MenuExtraOn, kRacing).
// 0.1.23 (2026-12-19): SKIP MOVIES dan GRAPHICS QUALITY = CUSTOM dihapus beserta kodenya (options.h: skip_movies, gfx_*, CustomQuality, SeedCustom; menu.cpp; game_info.cpp; translations.cpp); angka kualitas 6 lama dibaca ORIGINAL.
// 0.1.22 (2026-12-19): baris VIBRATION di GENERAL (OFF, VERY LIGHT bawaan, LIGHT, MEDIUM, STRONG) menskalakan getar motor HP (options.h: vibration, VibrationPercent; input.cpp: Rumble).
// 0.1.21 (2026-12-19): tombol Turbo match diturunkan ke bawah scoreboard (kMatch lt y 0.2148 -> 0.34; kMatchVersion 15).
// 0.1.20 (2026-12-19): ikon aplikasi diganti (gambar STREET V3 pengguna); menu pause dikenali dari pembacaan ovl.viv@8889088 sehingga memakai tombol menu, bukan tombol match.
// 0.1.19 (2026-12-19): tata letak bawaan match dan menu disamakan dengan screenshot pengguna (ukuran dan posisi).
// 0.1.18 (2026-12-18): perampingan proyek: 11 gambar sentuh xc_* tak terpakai dibuang dari aset (APK lebih kecil); tidak ada perubahan perilaku.
// 0.1.17 (2026-12-18): ikon match hanya saat pertandingan: InMatch() butuh status pertandingan hidup di memori game, bukan hanya nama file; MATCH LAYOUT ON dibuang.
// 0.1.16 (2026-12-18): COLOR STYLE tinggal ORIGINAL, REALISTIC, MODERN, VIVID (SMOOTH, FILM, COLORFUL dihapus; VIVID baru).
// 0.1.15 (2026-12-18): baris BRIGHTNESS dihapus dari menu GRAPHICS (COLOR STYLE tetap).
// 0.1.14 (2026-12-18): menu pause dikenali lewat adegan Sub/Menu, jadi memakai D-pad menu, bukan kontrol match.
// 0.1.13 (2026-12-18): D-pad dan A B X Y di luar match (logo NBA, dll.) memakai tempat MENU (halaman D-PAD Edit Layout), bukan tempat layout bawaan.
// 0.1.12 (2026-12-18): D-pad dan A B X Y Xbox Classic di SEMUA layar di luar match (logo, menu, pause, Edit Layout); gerigi, START, SELECT tetap white line.
// 0.1.11 (2026-12-18): gambar MENU tema WHITE LINE = Xbox Classic (D-pad, A B X Y di menu dan pause); match tetap white line attack/defense.
// 0.1.10 (2026-12-18): tema XBOX CLASSIC dihapus (sisa WHITE LINE dan CUSTOM); menu pause dan submenunya memakai tampilan menu (D-pad); Edit Layout halaman D-PAD mengatur D-pad dan A B X Y menu (native/touch.cpp).
// 0.1.9 (2026-12-18): tata letak dan skin MATCH dikembalikan seperti sebelum 0.1.8; skin XBOX CLASSIC dan bawaan D-pad/A X Y B/START/BACK hanya di luar match (menu, pause, dll.) (native/touch.cpp).
// 0.1.8 (2026-12-18): skin XBOX CLASSIC (gambar pengguna) jadi tema bawaan untuk semua tombol; bawaan hanya D-pad, A X Y B, START, BACK (+ logo Xbox = pengaturan); LT, RT, BLACK, WHITE dan kedua stik ada di Edit Layout (native/touch.cpp, assets/touch/xc_*.png, tools/xbox_classic_art.py).
// 0.1.7 (2026-12-18): di luar match hanya D-pad + A B X Y white line (+ roda gigi); START/SELECT dan tombol besar A Select dibuang.
// 0.1.6 (2026-12-18): serang/bertahan memakai rumus game (game2) sebagai penentu utama; sebelumnya terbalik.
// 0.1.5 (2026-12-18): pemain pengguna dibaca dari tabel penetapan kontroler game (singleton 0x45DC20), bukan daftar kontroler online (possession_log.cpp).
// 0.2.6 (2026-12-16, nomor tetap): THEME CUSTOM menyertakan D-pad (baris UPLOAD D-PAD IMAGE, tile cl_dpad; touch.cpp: SkinArt, LoadArt; NbaStreetV3Activity.importThemeDpad); tile cld_* kini dibaca dari custom_theme/.
// 0.2.6 (2026-12-16, nomor tetap atas permintaan pengguna, isi 0.2.7 dan 0.2.8 digabung; ringankan GPU dengan bantuan CPU): di GPU tanpa DXT (Mali, PowerVR) tekstur DXT1 dipak CPU ke 16 bit (R5G6B5, atau A1R5G5B5 bila memakai alfa 1 bit) alih-alih BGRA 32 bit; MAX tetap BGRA (vulkan.cpp: Tex::pack, Bc1HasAlpha, CreateTexture, UploadTexture).
// 0.2.6 (2026-12-16, nomor tetap atas permintaan pengguna): GRAPHICS QUALITY ditambah MAX. Hanya MAX yang menggambar target non-bentuk-frame (peta bayangan, refleksi) di resolusi penuh; level lain menggambarnya dua tingkat RESOLUTION lebih rendah (options.h: kQualityMax, SecondaryLines; vulkan.cpp: TargetScale, ApplySettings; menu.cpp).
// 0.2.6 (2026-12-16, permintaan pengguna: GPU 100% tapi CPU 15%): FXAA dilewati dan anisotropic ULTRA/HIGH diturunkan (16x -> 4x) bila 3D digambar >= 1,75x tinggi layar (mis. 4K di layar 1080); resolusi TIDAK diubah (options.h: SupersampleLines, AnisoFloor, QualityFxaa; vulkan.cpp).
// 0.2.5 (2026-12-16): A Select kembali mengikuti aturan A Select: letaknya dihitung dari isi bar (fe_probe.cpp: FeBarASlot), tanpa kertas tambahan; hanya bila bar penuh menempel di luar bar kanan (touch.cpp: StripRect/DrawStrip, gambar h_select_bar).
// 0.2.3 (2026-12-16, nomor tetap): tombol A Select besar kini juga tampil di semua submenu yang bar bawah gamenya tanpa tombol A (fe_probe.cpp: FeBarHasA; touch.cpp: MenuStripsShown).
// 0.2.3 (2026-12-16, nomor tetap atas permintaan pengguna): D-pad grafiti kembali di menu depan dan submenu; tombol A Select besar (skin lama) kembali di pojok kanan bawah menu depan (native/touch.cpp: FeDpad, SceneShown, MenuStripsShown).
// 0.2.3 (2026-12-16, permintaan pengguna): menu hanya bisa digeser lewat dpad di layar; sentuhan di layar menu hanya menekan tombol aksi bawah (A, B, X, Y, Start, L, R). Ketuk baris/panah/kartu dimatikan sementara (kMenuTouchPromptsOnly di touch.cpp).
// 0.2.2 (2026-12-15; juga memuat perbaikan crash halaman guest 0 [memory.cpp] dan ketuk panah/daftar btn_N [fe_probe.cpp], nomor sengaja tetap 0.2.2 atas permintaan pengguna agar tidak terunggah otomatis ke repo publik; nomor diturunkan atas permintaan pengguna; memuat isi 0.2.3-0.2.6): Check Update / Report Bug jadi baris di bawah Skip Movies; ikon kiper memegang bola kembali ke attack.
// 0.2.5 (2026-12-15): Edit Layout: game dipause di pertandingan dan latar hitam (native/touch.cpp).
// 0.2.4 (2026-12-15): bar hitam sinematik dipotong (native/vulkan.cpp).
// 0.2.3 (2026-12-15): tombol besar B Back dan A Select di pojok bawah menu dihilangkan.
// 0.2.2 (2026-12-15, nomor tetap): Starting Four tidak lagi macet sesudah ketukan pertama (bit sorotan basi; pelacak baris di fe_probe.cpp).
// 0.2.2 (2026-12-15): ketuk baris bawah Starting Four diperbaiki (fe_probe.cpp, FeScreenTap).
// 0.2.2 (2026-12-15, nomor tetap): keyboard Name Player, My Rules, dan Starting Four (baris aktif dari bit sorotan) bisa diketuk (fe_probe.cpp, touch.cpp).
// 0.2.1 (permintaan pengguna 2026-12-15): versi RESMI, keluar dari build devbug (aturan D7): baris akhiran devbug sudah
// dihapus, jadi app/build.gradle dan workflow memperlakukan build ini sebagai rilis publik.
// Nama di bawah tetap ada karena dipakai UI (menu.cpp, main.cpp); isinya kini sama dengan nomor versi di atas.
#define APP_VERSION_FULL APP_VERSION
