# Catatan bug dan riwayat

## Status
Versi 0.2.7 (tanpa label Beta). Tahap 1 selesai. APK jadi dan berjalan di HP (lihat riwayat). Scoreboard 4:3 (0.1.4) belum diuji di HP. Tab CHEATS 0.2.7 belum dikompilasi/diuji di HP.

## Riwayat
- 2026-12-27 (2.0.7, semula dicatat 0.2.13; permintaan pengguna: kompres ukuran APK, lalu versi 2.0.7): `extractNativeLibs=true` + `useLegacyPackaging`, `--gc-sections`, `--icf=safe`, `--exclude-libs,ALL`, `--pack-dyn-relocs=android`. BELUM DIUKUR dan BELUM DIUJI. Bila build gagal atau game crash saat start, cabut baris linker 0.2.13 di CMakeLists.txt lebih dulu.
- 2026-12-27 (0.2.12, permintaan pengguna: ambil engine PrdnXBE dan pengaturan MORE GAMES dari Street 2): runtime (shaders, threads, xboxkrnl, game_host, vulkan) dan menu dipindah. Guard `dispatch.cpp` 0x000AB3B4 TIDAK dipindah (alamat FIFA, aturan 4). Komentar mods di `files.cpp` dan `NoteMovieRead` FIFA tidak dipindah. BELUM DIKOMPILASI, BELUM DIUJI DI HP. `more_games.json` harus ada di root repo GitHub agar daftar online terbaca.
- 2026-12-22 (0.2.7, permintaan pengguna: "buat pengaturan cheat ambil dari Street2-Android, buat seperti itu termasuk kodenya" + analisis `default.xbe` SHA-1 `d7676ac8f729c056d5b24dfda3a42aec103599f1`):
  Tab **CHEATS** diaktifkan di `src/common/menu.cpp` menyalin alur `Street2-Android` (`kCheatRows`, `BUKA CHEAT`, catatan tautan Telegram `https://t.me/PrdnID`, `kUnlockPassword = "300799"`, `DrawPassword` keypad angka, `cheat_code_ok` disimpan di `nbastreetv3.toml`).
  TIDAK memakai alamat FIFA Street 2 (sesuai `ATURAN_AI.md` aturan 4).
  - TERUKUR di `default.xbe` (`d7676ac8...`):
    1. Gamebreaker (`0x17DF0`, `0x28840`): `S = u32[0x0044CE58]`, aturan `u8[S+0x2D] != 0`, meter tim `float [[S+0x18+tim*4]+0x0C]`, konstanta penuh `0x3AE63C` = `50000.0f`. Tim pengguna = `UserGamebreakerTeam()` (`1 - tabel[slot]` singleton `0x45DC20`).
    2. UnlockManager (`0x14ECF0`, `0x1522FB` `"locked%d"`, `0x153D6A`): `mgr = u32[0x0045F1E4]`, `list = u32[mgr+0x18]`, `count = u32[list+0x4C]`, `arr = u32[list+0x44]`, `entry = u32[arr+i*4]`, `item = u32[entry+0x04]`, byte `[item+0x214] == 0` berarti unlocked (`locked%d = 0`).
  - DUGAAN / BELUM DIUJI DI HP: efek penulisan memori pada **GAMEBREAKER PENUH (TIM)**, **GAMEBREAKER LAWAN 0**, dan **UNLOCK ALL (ITEM/KATALOG)** saat dijalankan di Android. Log perubahan memakai `hudlog::Line` (`hud_diag.log`) dengan versi `APP_VERSION_FULL`.
  - File diubah: `src/common/options.h`, `src/common/game_info.cpp`, `src/game/possession_log.cpp`, `src/game/unlock_all.cpp`, `src/common/menu.cpp`, `src/common/version.h`, `CHANGELOG.md`, `CATATAN_BUG.md`.
- 2026-12-20 (0.2.6, permintaan pengguna: "semua sudah fix, tapi ada kotak hitam transparan di match"; 4 screenshot: Main Menu, User Setup, Choose Team, pertandingan Nuggets vs Celtics, Pixel 7a, FULL SCREEN 2400x1080): TERUKUR dari screenshot pertandingan: area x 480..1920 (1440 px = 4:3 di tengah) lebih gelap, di luarnya terang; menu sudah benar. 480/2400 = 0,2 = (1 - 0,6)/2 dengan k = 0,6, jadi ini kuad layar penuh transparan hitam yang ikut dimampatkan oleh HudSqueeze (k = 0,6). Draw-nya BELUM teridentifikasi (tidak ada hud_diag.log dari pertandingan).
  DUGAAN KUAT (belum dibuktikan dengan log): sama dengan bug video intro 0.2.5. Keputusan per draw untuk program vertex membaca x mentah buffer sebagai piksel layar; kuad layar penuh dengan koordinat mentah satuan (0..1, -1..1, 0..2) tampak sebagai kuad 1-2 px di dalam bingkai, tidak menjangkau kedua tepi, jadi dimampatkan utuh. Aturan lama per vertex (0.2.4 ke bawah) membiarkan vertex di tepi, jadi kuad itu dulu tetap penuh.
  Perubahan (native/vulkan.cpp, blok keputusan per draw): untuk draw program vertex, bila lebar x mentah (maks - min) < 8 px maka tidak diputuskan (zwhy = 5, ext.z = 0, aturan per vertex). Cache shader tidak perlu dibuang (teks shader sama). Log `menuz:` kini memuat `rawx=[..]`, dan why=5 muncul sebagai jenis tersendiri.
  RISIKO (DUGAAN): bila kotak itu bukan dari jalur ini, tidak berubah. Belum dikompilasi (tanpa NDK), belum diuji di HP.
  LANGKAH BERIKUT bila kotak masih ada: nyalakan GENERAL > HUD LOG, mainkan beberapa detik di pertandingan, kirim hud_diag.log (baris `menuz:` dengan blend/kept_whole=0 dan x/rawx yang lebar; juga `hudk:`).
- 2026-12-20 (0.2.5, permintaan pengguna: video intro "terpotong" saat FULL SCREEN; 3 screenshot EA SPORTS BIG, THX, layar kuning; judul MAIN MENU dan Help sudah benar): TERUKUR dari hud_diag.log (baris 230): draw video = YUY2 (fmt 0x24) 640x480, prog=1, vertex mentah x=107..747 y=10..490, jadi program vertex menggeser posisi dan asumsi "x mentah = piksel layar" (perbaikan widescreen 0.2.5) salah untuk draw ini; kuadnya tidak menjangkau kedua tepi menurut x mentah, jadi dimampatkan utuh ke tengah (kotak 480..1920 di screenshot, latar game terlihat di kiri-kanan). Perbaikan: draw dengan tekstur YUY2/UYVY tidak diputuskan, dan draw prog yang x mentahnya di luar -1,05..1,05 (16 px) tidak diputuskan (aturan lama per vertex). DUGAAN: video kembali meregang penuh seperti 0.2.4 (bukan 4:3 di tengah); bila ingin 4:3 dengan bar hitam, kabari. Layar kuning polos dan warna oranye berlebihan di video EA BIG mungkin masalah lain (dekode YUY2 / warna), belum dianalisis. Belum dikompilasi.
- 2026-12-20 (0.2.5, permintaan pengguna: "informasi update tidak muncul, padahal sudah ada update"; screenshot layar awal hanya dengan banner NEXT PROJECT): TERUKUR dari kode: NbaStreetV3Activity.wantedBanner/showStart memilih pengumuman (notice.json, aktif=true) LEBIH DAHULU dan banner update hanya bila pengumuman mati, jadi update tersembunyi. Perubahan (permintaan pengguna): selama ada update hanya banner update yang tampil, pengumuman hanya bila tidak ada update (tanpa banner kedua). DUGAAN lain bila banner update tetap tak muncul: rilis GitHub terbaru tidak lebih tinggi dari versi terpasang (compare di UpdateChecker), atau tag itu pernah di-skip. notice.json masih berisi tautan contoh `https://t.me/GANTI_DENGAN_LINK_KAMU`, ganti dengan tautan Telegram sebenarnya. Belum dikompilasi.
- 2026-12-20 (0.2.5, label Beta dihapus dari chip versi: version.h APP_VERSION_STAGE kosong, menu.cpp hanya menampilkan "(...)" bila tidak kosong; belum dikompilasi)
- 2026-12-20 (0.2.5, permintaan pengguna: "fix widescreen dan buat gpu lebih ringan"; hud_diag.log + gpu_diag.log): TERUKUR dari hud_diag.log: 258 dari 258 baris `menuz:` berisi why=1, prog=1, xrhw=0, kept_whole=0, jadi keputusan per draw 0.2.3/0.2.4 (ext.z) tidak pernah jalan: semua draw menu memakai program vertex dan jatuh ke aturan lama per vertex (tepi 0,4%). Posisi masukan program = piksel layar (menuk: v0=(528,36,0)).
  Perubahan (native/vulkan.cpp): keputusan per draw kini juga untuk program vertex (x mentah dibaca dari buffer; menjangkau kedua tepi = utuh, selain itu dimampatkan utuh; |x| di luar 8 lebar target = tidak diputuskan). menuz: juga ditulis saat pertandingan (maks 4 per jenis). GPU: (a) di bawah GRAPHICS QUALITY MAX tap kotak glow/blur dibatasi 3x3 (FillTexelConstants), (b) present tanpa clear bila gambar menutup seluruh swap image. Belum dikompilasi, belum diuji di HP.
  DUGAAN: posisi mentah = posisi akhir (bila program menambah offset, keputusan bisa meleset); latar menu dari beberapa quad yang masing-masing menyentuh satu tepi kini memampat dan bisa memunculkan celah. Tidak diubah: pass HUD kedua (13-17 draw blend, 1,7-3,7 ms) dan 26 pass sekali frame di transisi menu (80 Mpx); fps 45 di akhir log bukan beban GPU (GPU 9-12 ms), dugaan CPU/pacing. Kirim hud_diag.log lagi: `menuz:` harus why=0.
- 2026-12-20 (0.2.4, permintaan pengguna: "masih bug", screenshot Main Menu FULL SCREEN 2400x1080 + hud_diag.log + gpu_diag.log): TERUKUR dari screenshot: judul MAIN MENU masih melebar (x 860..1870, lebar 1010 px, melewati tepi panel di 1640) dan "Help" masih melebar (x 1725..1955, ~230 px); teks lain (OPTIONS, Select, GAME ON...) normal, jadi pemampatan HUD bekerja untuk sebagian besar draw tapi tidak untuk dua ini. Kiri judul (860) sama dengan posisi di 4:3 (terpampat benar), kanan tidak (dugaan: ujung kanan tidak terpampat). TERUKUR dari log: TIDAK ADA satu pun baris `menuk:`; sebabnya di kode: `hudlog::On()` selalu false di build resmi (hudlog.cpp:140), padahal `menuk:` mensyaratkannya, jadi diagnosis 0.2.3 tidak pernah bisa menghasilkan data (opsi hud_log sendiri aktif: baris lain tertulis). Penyebab melebar BELUM terbukti; hitungan geometri dari screenshot tidak cocok dengan satu aturan sederhana (judul: kanan ~1,17x posisi 4:3 yang diperkirakan, "Help": ~0,76x). Perubahan (native/vulkan.cpp): `menuk:` kini memakai `game::Opt().hud_log`; baris baru `menuz:` per jenis draw menu di target 4:3 (4 pertama): why (0 diputuskan per draw, 1 program vertex, 2 tanpa posisi mentah, 3 vertex tak terbaca, 4 w != 1), rentang x klip, rentang w, kept_whole, ext2, ukuran/format tekstur. Perilaku render TIDAK diubah. Belum dibuild. LANGKAH BERIKUT: pasang, buka Main Menu FULL SCREEN beberapa detik, kirim hud_diag.log (baris `menuk:` dan `menuz:`); dari `why=` dan `tex0=` terlihat jalur draw judul dan "Help", lalu perbaikan ditargetkan ke jalur itu.
- 2026-12-20 (0.2.4, permintaan pengguna: banner "UPDATE TERSEDIA" bisa dipakai untuk pengumuman, mis. "Ada voting game di Telegram", dengan tulisan dan tujuan tombol yang ia tentukan): file baru `NoticeChecker.java` membaca `https://raw.githubusercontent.com/<repo>/HEAD/notice.json` (repo = R.string.github_repo) di thread sendiri tiap peluncuran; kolom `aktif`, `id`, `judul`, `isi`, `tombol`, `tautan` (hanya http/https; tautan kosong = tanpa tombol). `StreetScreen.banner` punya bentuk baru dengan ikon (0 = tanpa ikon) dan tombol opsional. `NbaStreetV3Activity.showStart`: pengumuman didahulukan dari banner update; `bannerShown` jadi String agar banner dibangun ulang bila isi berganti. File contoh `notice.json` di root repo. Belum dibuild. DUGAAN: raw.githubusercontent menyimpan cache sekitar 5 menit, jadi perubahan file tidak langsung terlihat. Hanya tampil di layar awal, bukan notifikasi Android di luar aplikasi.
- 2026-12-20 (permintaan pengguna): nomor versi disatukan jadi 0.2.4 (tetap). Perubahan 0.2.3 sampai 0.2.7 di catatan di bawah (log menuk, pemampatan per draw, teks layar awal, plat path dihapus, banner changelog) semuanya kini berlabel 0.2.4. Bila build lama bernomor 0.2.5-0.2.7 sempat terpasang, versi turun ke 0.2.4: pasang ulang bila Android menolak (versionCode dari run_number workflow, jadi tidak terpengaruh).
- 2026-12-20 (0.2.7, permintaan pengguna: banner update menampilkan changelog dari rilis GitHub): TERUKUR dari kode: UpdateChecker.fetch sudah membaca `body` rilis dan changes() mengambil bullet bagian "## What's Changed" (build.yml membuatnya dari CHANGELOG.md versi itu), tetapi hanya dialog lama yang memakainya; banner memakai kalimat tetap. Perubahan: NbaStreetV3Activity.showStart memakai bannerChanges(r) (maks 5 baris x 110 karakter, sisanya "• …"; tanpa daftar = kalimat lama). Belum dibuild. DUGAAN: banner yang lebih tinggi masih muat di layar landscape; bila menekan LANJUT/GITHUB, kirim screenshot. Catatan: rilis memakai teks CHANGELOG.md apa adanya, jadi tulis butir changelog singkat.
- 2026-12-20 (0.2.6, permintaan pengguna: "hilangkan file patch di bawahnya", ditafsirkan sebagai plat path + SALIN di bawah deskripsi layar awal): NbaStreetV3Activity.showStart, cabang game sudah ada: panggilan .path(...) dihapus. Cabang tanpa game dan dialog akses penyimpanan tetap memakai plat. Belum dibuild. Bila yang dimaksud elemen lain (mis. banner update): kabari.
- 2026-12-20 (0.2.5, permintaan pengguna): teks layar awal. strings.xml (values dan values-in): start_title = "NBA STREET V3 (USA)" (kapital; "(USA)" dipertahankan karena hanya disc USA yang didukung, SHA-1 di README), start_text diganti (tidak resmi, tidak berafiliasi dengan EA/NBA, pakai disc resmi sendiri, tanpa file game). Tidak ada kode diubah; belum dibuild. Bila tata letak layar awal memotong teks yang lebih panjang: kirim screenshot.
- 2026-12-20 (0.2.4, permintaan pengguna: perbandingan 4:3 vs FULL SCREEN Main Menu): TERUKUR dari screenshot: di 4:3 semua normal; di FULL SCREEN panel dan daftar menu benar, tetapi judul MAIN MENU (lebar 685 -> 1010 px, kiri tetap),
  gambar ring/bola di kanan dan "Help" (70 -> 225 px, kiri tetap) melebar, dengan ujung kanan hampir di tepi kanan bingkai 4:3 (x ~1920). Hitung balik: bila quad berakhir di tepi kanan bingkai, vertex kanannya lolos syarat tepi
  (|x| >= 0,992 w) dan tidak dimampatkan, vertex kiri dimampatkan; rasio lebar (1,47 judul, 3,2 Help) cocok dengan lebar quad 73% / ~30% bingkai. Itu kesimpulan DUGAAN KUAT dari hitungan, belum dibuktikan dengan log.
  Perubahan (native/vulkan.cpp): ext.z = 1 berarti pengecualian tepi diputuskan per draw. CPU membaca posisi vertex (fixed-function ortografis lewat c.wvp, atau XYZRHW), bila semua w = 1: draw yang menjangkau kedua tepi (x <= -0,992 dan >= 0,992)
  tidak dimampatkan (ext.x = 1), selain itu dimampatkan utuh. Program vertex dan draw tanpa buffer mentah tetap aturan lama (ext.z = 0). kHudSqueezeSalt dinaikkan (cache shader dibuang). Belum dikompilasi, belum diuji di HP.
  RISIKO (DUGAAN): latar menu yang terdiri dari beberapa quad yang masing-masing hanya menyentuh satu tepi kini memampat dan memunculkan celah hitam di sisi; draw lewat program vertex dengan masalah serupa tidak tersentuh.
  Bila masih ada yang melebar: kirim screenshot + hud_diag.log (HUD LOG, baris `menuk:`).
- 2026-12-20 (0.2.3, permintaan pengguna: "beberapa menu masih bug widescreen"; 3 screenshot: Main Menu, adegan pemain Celtics, layar CONGRATULATIONS; default.xbe dilampirkan):
  TERUKUR dari screenshot (FULL SCREEN, 2400x1080): panel menu dan dialog sudah dimampatkan ke 4:3 (0.2.2 bekerja), tetapi dua teks masih melebar: "Help" di bar bawah Main Menu dan "SP" ketiga
  (EVENT BONUS) di CONGRATULATIONS. Lebar glyph ~2,3-2,5x teks sejenis di sebelahnya (bukan 1,67x = 1/k, jadi bukan sekadar tidak dimampatkan), tingginya hampir sama, dan ujung kanannya keluar dari
  panel/bingkai yang sudah dimampatkan. "SP" pertama dan kedua normal. Kiri teks yang melebar tetap di tempat yang benar.
  TERUKUR dari kode: teks game ini 24-byte (XYZ + warna + UV) lewat jalur fixed-function ortografis (HudSqueezeClip, syarat |cp.w-1|<1e-4 dan |cp.x|<0,992 cp.w per vertex), atau program vertex (HudSqueeze, syarat oPos.w==0 atau ~1).
  Draw yang gagal syarat itu tidak dimampatkan sama sekali, tetapi itu tidak menjelaskan lebar 2,5x dengan sisi kiri benar. Adegan Celtics (screenshot 2): bar sinematik atas-bawah adalah bawaan game (0.2.3 lama: tidak dipotong);
  kamera 3D dipanggil 9 tempat (xref 0x2239F0: 0x109E59, 0x1CE1BA, 0x1CE20A, 0x1CE4A2, 0x1CE540, 0x1CE72F, 0x1E757A, 0x1E7741, 0x22427C); hook NbaProjAspect hanya mengganti aspek 4:3/16:9. 0x1CE710 (slot vtable 0x3D6624) memakai aspek [esi+0x18]/[esi+0x1C]
  (tidak dijamin 4:3), jadi kamera yang aspeknya bukan 4:3/16:9 tidak melebar mengikuti layar. Tidak terbukti bahwa adegan itu salah: wajah dan papan terlihat wajar di screenshot.
  DUGAAN (belum terbukti): (a) "Help"/"SP" ketiga digambar lewat jalur teks lain (strip P8 0x0B atau atlas 0x06) yang tidak lolos syarat pemampatan atau salah ukuran tekstur; (b) bukan masalah widescreen sama sekali. Penentu cepat: coba INTERFACE WIDTH = ORIGINAL (4:3);
  bila "Help" dan "SP" tetap melebar di 4:3, penyebabnya bukan pemampatan.
  Perubahan: native/vulkan.cpp menambah baris log `menuk:` (hanya dengan HUD LOG, di luar pertandingan, target 4:3, k<1): stride, xrhw, prog, topologi, tekstur 0 (format, ukuran), blend/depth, 4 vertex pertama; 3 draw pertama tiap jenis.
  Tampilan TIDAK diubah. Belum dikompilasi (tanpa NDK) dan belum diuji di HP. Langkah berikut: (1) uji ORIGINAL (4:3) dan kirim screenshot; (2) nyalakan GENERAL > HUD LOG, buka Main Menu dan CONGRATULATIONS beberapa detik, kirim hud_diag.log (baris `menuk:`).
- 2026-12-20 (0.2.2 tetap, permintaan pengguna: GPU LOG rinci untuk mencari sebab beban GPU tinggi; Pixel 7a FHD, Gpu 56-64% di 60 fps): TERUKUR dari kode: layar akhir hanya satu blit (tanpa upscale), jadi
  beban utama = piksel 3D (FHD = 1440x1080, 2,25x piksel 720); GRAPHICS QUALITY hanya menggeser ~8 poin (MAX 64% vs LOW 56%). Yang belum diketahui (perlu log): pass mana yang mahal, apakah clock GPU turun (throttling),
  apakah ada hitch pipeline/shader. Perubahan (native/vulkan.cpp, src/common/gpulog.cpp): GPU LOG (developer mode: 10 ketuk "N Yoga P" di CREDITS, lalu GENERAL > GPU LOG) menambah:
  `device:`/`layar:` (sekali), `pass.top1..8`/`pass.all`/`pass.kinds`/`pass.avg` (tiap 300 frame; stamp timestamp per pass + hitungan draw/blend/tanpa_depth/atest/idx/fill; entri `present (blit + UI)` terpisah),
  `gpu_ms:` (min/rata/maks, >16.7 ms, >25 ms, komposisi draw), `hitch:` (pipeline, shader, tekstur, tunggu GPU), `clock:` (devfreq Mali / kgsl Adreno + suhu). `fill` = jumlah luas scissor draw / piksel target, BATAS ATAS overdraw
  (viewport penuh dihitung penuh walau piksel dibuang depth test). Batas file 8 MB. Belum dikompilasi (tanpa NDK/Vulkan) dan belum diuji di HP: lolos hanya pemeriksaan keseimbangan kurung. DUGAAN: sysfs clock GPU ditolak SELinux di Pixel
  (baris `clock: gpu tidak terbaca`); bila begitu, bandingkan `gpu_ms:` rata-rata (ms/frame naik tanpa perubahan `draw`/`Mpx` = clock turun). Cara pakai: main 1-2 menit di pertandingan, kirim gpu_diag.log utuh (+ screenshot overlay).

- 2026-12-20 (0.2.2, permintaan pengguna: menu juga ketarik di FULL SCREEN, screenshot Main Menu 4:3 vs full screen): TERUKUR dari kode: HudSqueezeFactor() mengembalikan 1
  bila !InMatch(), jadi menu tidak pernah dimampatkan. Perubahan: syarat InMatch dibuang dari HudSqueezeFactor (native/vulkan.cpp). Titik dalam 0,4% dari tepi tetap
  dibiarkan, jadi latar/fade/film layar penuh tetap penuh. DUGAAN, belum diuji di HP: (a) latar menu yang tidak menyentuh tepi ikut memampat dan memunculkan celah;
  (b) pemetaan sentuh ke menu (fe_mouse) memakai bingkai diregangkan, jadi ketukan langsung di menu bisa meleset (ketuk baris menu sedang dimatikan, kMenuTouchPromptsOnly).
  Bila ada celah/latar aneh di layar tertentu: kirim screenshot dan nama layarnya.

- 2026-12-20 (0.2.1, permintaan pengguna: widescreen, scoreboard ketarik di FULL SCREEN; screenshot LOW full screen vs MAX 4:3):
  TERUKUR dari screenshot: rasio lebar blok scoreboard kiri full screen / 4:3 = 920/551 px per tinggi sama = 1,67 = (20:9)/(4:3), jadi HUD diregangkan penuh,
  tidak ada penyesuaian widescreen dari game; kamera 3D sudah lebar (camera_widen.cpp). TERUKUR dari kode: HudSqueeze (vulkan.cpp) hanya menganggap w == 1 sebagai HUD
  bila draw tanpa depth test/write (c.ext[1]); hud_diag.log 0.1.5: k=0.600 tetapi tanpa_depth ~340 per 2 detik (~3 per frame), jauh di bawah jumlah draw
  scoreboard. TERUKUR di kode: HUD game ini berlapis dengan depth (pelat depth-only, HudPhase). Kesimpulan (DUGAAN KUAT, belum diuji di HP): draw HUD ber-w=1
  (program ortografis atau fixed-function ortografis) memakai depth, jadi tidak pernah dipampatkan. Hook HudLayerBegin/End kosong (sisa FIFA Street 2), jadi tidak ada
  penanda "sedang menggambar HUD" yang andal.
  Perubahan: native/vulkan.cpp: c.ext[1] = 1 selama squeeze aktif (tidak lagi butuh tanpa depth); program vertex memakai abs(oPos.w - 1) < 0.001; kHudSqueezeSalt dinaikkan
  (cache shader lama dibuang). Titik dalam 0,4% dari tepi target tetap dibiarkan. Log `hudk:` baru: ext1= dan dgn_depth=. Cukup `gradlew assembleRelease`, tanpa rekompilasi.
  Belum dikompilasi, belum diuji di HP. RISIKO (DUGAAN): draw 3D dengan w tepat 1 di target 4:3 ikut memampat (belum pernah terlihat). Bila scoreboard masih lebar:
  kirim hud_diag.log baris `hudk:` (k harus 0.600 di layar 20:9, ext1 > 0). Bila HUD terlalu sempit: naikkan hud_aspect di layout.toml (mis. 1.7778).

- 2026-12-19 (tetap 0.2.0, permintaan pengguna: api di B menyala begitu meter Gamebreaker penuh, bukan kombo dulu baru menyala; dijawab pengguna: "begitu meter penuh, tanpa tekan apa pun"):
  TERUKUR di kode: api di B (touch.cpp, DrawControl) tidak bergantung pada tombol yang ditekan, hanya pada GamebreakerReady(). Namun GamebreakerReady() sebelumnya hanya dipanggil saat B ditekan (Apply) atau B digambar, dan
  bila tim pengguna (g_gb_team) sesaat -1 jawabannya langsung false. Perubahan: possession_log.cpp: UpdateBall memanggil GamebreakerReady() tiap bacaan pad; bila tim/meter tak terbaca, status penuh terakhir
  dipertahankan <= 1,5 detik. touch.cpp TIDAK diubah. Belum dikompilasi, belum diuji di HP. DUGAAN: penyebab sebenarnya (bila api masih baru muncul setelah kombo) adalah pemetaan tim pengguna 1 - tabel[slot] (0.2.1) yang
  belum terbukti; cek hud_diag.log baris `gamebreaker: v2 siap= timku= meter0= meter1=`: bila meter0/meter1 penuh tetapi siap=0, tim pengguna salah (kirim log); bila siap=1 tetapi api tidak tampak, periksa tema (api hanya di tampilan match, bukan XBOX, bukan Edit Layout, bukan saat bertahan).
- 2026-12-19 (tetap 0.2.0, laporan pengguna: Gamebreaker belum aktif dengan L+R+B): DUGAAN KUAT penyebab: GamebreakerReady() (0.1.31) memakai g_gb_team = r.my_team, tim dari objek pemain bernomor sama dengan slot tabel.
  CATATAN 0.1.6 sudah TERUKUR bahwa itu terbalik: tabel[slot] (0x45DC20+0x14+slot*4) menyimpan sisi lawan dan game memberi "pegang bola" bila tim pemegang (+0x28C) != tabel[slot], jadi tim pengguna
  di domain +0x28C = 1 - tabel[slot]. Akibatnya meter yang dibaca (dan api di B) milik lawan. Perbaikan: possession_log.cpp: g_gb_team = 1 - r.tside (bila tside 0/1, selain itu -1). Log baru `gamebreaker: v2 siap= timku= meter0= meter1=`
  (ditulis tiap siap berubah atau meter mana yang penuh berubah). Belum diuji di HP. Bila masih gagal, kirim hud_diag.log: (a) meter0/meter1 tidak pernah mencapai 50000 = alamat meter salah/bukan >= 50000;
  (b) meter timku penuh (siap=1) tetapi Gamebreaker tidak keluar = kombo atau syarat pemain salah: fungsi syarat game 0x2D130 (flag pemain [+0x94], [+0x68] bit 0x40000000 dan 0x40000, [+0x24] > 0, status animasi pemain) dan
  pemicu 0x6A1CE; kombo B + LT + RT (panduan GC/PS2, kontrol Classic) BELUM terukur di XBE. Layout kontrol game disimpan di [0xEC880()+kontroler*0x38+0xB4+i] >> 1 & 3 (bisa memengaruhi kombo; mis. layout V3 vs Classic).
- 2026-12-19 (0.2.0, update besar, permintaan pengguna: animasi tombol B menyala/berapi-api saat Gamebreaker aktif): native/touch.cpp: GamebreakerFlames (halo, 16 lidah api x 3 lapis, 7 bunga api, bergerak dengan ImGui::GetTime())
  dan GamebreakerGlow (cincin dan semburat hangat di atas gambar), dipanggil di DrawControl sekitar DrawArt bila tombol = B, g_look_match, bukan Edit Layout, bukan tema XBOX, tidak bertahan, dan game::GamebreakerReady().
  Memakai kondisi yang SAMA dengan kombo B di Apply (0.1.31), jadi api menyala tepat saat B memicu Gamebreaker. Belum dikompilasi penuh dan belum dilihat di HP. Yang perlu dinilai pengguna: ukuran/kecerahan api,
  kecepatan goyang (konstanta di GamebreakerFlames), dan beban GPU (sekitar 100 segitiga per frame, hanya saat siap). B pad fisik tidak punya gambar, jadi tidak ada api.
- 2026-12-19 (0.1.31, permintaan pengguna: Gamebreaker cukup tekan B; default.xbe USA SHA-1 d7676ac8... dikirim pengguna): B menjadi kombo B + LT + RT saat meter Gamebreaker tim pengguna penuh.
  TERUKUR di default.xbe: 0x28840 (dua tim) dan 0x17DF0 (satu tim) menyatakan penuh bila float [[S+0x18+tim*4]+0xC] >= 50000.0 (konstanta 0x3AE63C), S = u32[0x44CE58],
  dan byte [S+0x2D] != 0 (aturan Gamebreaker menyala). 0x17DF0 dipanggil dengan [pemain+0x28C] di 0x2D1B3, 0x3FC52, 0x511C6, 0x1E354F, jadi indeks tim = field yang sama
  dengan holder_team/my_team di possession_log.cpp. Kode: possession_log.cpp (GamebreakerReady, g_gb_team diisi UpdateBall dari r.my_team), options.h (deklarasi),
  touch.cpp Apply (setelah semua sumber tersusun: bila di match, tidak bertahan, B ditekan dan GamebreakerReady(), LT dan RT ikut 0xFF).
  Kombo B + dua turbo diambil dari panduan GameCube/PS2 NBA Street V3 (almarsguides), BUKAN diukur di XBE. Belum dikompilasi penuh (possession_log.cpp lolos g++ -fsyntax-only) dan belum diuji di HP.
  Cara uji: isi meter sampai penuh, pegang bola, tekan B (sentuh atau pad); hud_diag.log (HUD LOG) menulis `gamebreaker: v1 siap=1 tim=.. meter=..`. Bila siap=1 tetapi Gamebreaker tidak keluar:
  kombo salah (coba turbo lain), atau tim terbalik (lihat tim= dan baris `bola: v5` timku=). Bila siap tetap 0 saat meter penuh: tim pengguna terbalik atau meter bukan di alamat ini.
  DUGAAN: selama Gamebreaker berlangsung meter mungkin tetap penuh, jadi B tetap B + LT + RT sampai meter reset (belum diketahui, lihat log).
- 2026-12-19 (0.1.30): judul layar awal "NBA Street V3 (USA)", deskripsi tinggal Unofficial Recomp by PRDN Studios; build.yml (.github diubah ATAS PERMINTAAN pengguna) ditambah langkah rilis otomatis ke PrdnID/NSV3-Android. Belum dijalankan. Catatan: ekstrak.yml melewati .github/ di zip, jadi build.yml harus dipasang manual (commit langsung). Perlu secret RELEASE_TOKEN bila repo sumber bukan NSV3-Android.
- 2026-12-19 (0.1.29): LANJUT dibesarkan, deskripsi layar awal + path game, repo update PrdnID/NSV3-Android. Belum dibuild/diuji di HP; DUGAAN: region "(USA)" ditulis tetap (belum dibaca dari XBE). Tidak ada file dihapus.
- 2026-12-17 (tahap 0): basis dari FIFA Street 2; ganti nama ke NbaStreetV3; kosongkan hook dan override;
  repo cek pembaruan dikosongkan; XBE terenkripsi FIFA dan dokumen lama dibuang.

- 2026-12-17 (tahap 1): 12 file src/game diganti fungsi kosong; tambalan 0x000AB3B4 di dispatch.cpp dibuang;
  DumpGuest (touch.cpp, F9) tidak lagi membaca rentang image FIFA. d3d8.cpp: tidak ditemukan alamat FIFA literal.
  Terukur: src/game dan dispatch.cpp terkompilasi (g++ x86-64, image_symbols.h kosong); 106 simbol sama dengan
  sebelumnya. Belum: touch.cpp tidak dikompilasi (butuh SDL3), APK belum dibuat.

- 2026-12-17 (tahap 2a): workflow baru (hanya manual, tanpa rilis); build.bat tidak lagi menyembunyikan error,
  output rekompilasi ke recomp.log. Terukur: YAML terbaca; nama JNI cocok dengan package. Belum: workflow dan
  build.bat belum pernah dijalankan.

- 2026-12-17 (tahap 2b): ci/default.xbe.enc dibuat. Terukur: hasil dekripsi SHA-1 d7676ac8... (cocok). Kunci hanya
  diberikan ke pengguna (secret XBE_KEY), tidak disimpan di repo.

- 2026-12-17: zip diganti nama jadi StreetV3.zip; default.xbe.enc dan keystore di luar zip. Workflow mengekstrak zip\n  dan jalan otomatis saat zip diunggah. Belum pernah dijalankan.

- 2026-12-18 (0.1.1 Beta): panel TOUCH CONTROLS tanpa CONTROL TYPE, baris pertama diturunkan, tema LIQUID ORANGE dihapus; menu depan
  memakai D-pad + ABXY skin white line; START selalu di samping gerigi (ikon Xbox di luar match), SELECT lingkaran baru.
  Aturan 8-10 ditambah di ATURAN_AI.md.

- 2026-12-18 (0.1.2 Beta): hud_diag.log (0.1.1) terukur: pemegang bola terbaca (0-5, tim 0/1) tetapi pemainku=-1 dan manusia=0/0
  (daftar kontroler di list+0xDA0 tidak terbaca), jadi pegang=-1 terus dan tombol menyerang/bertahan tidak pernah berganti.
  Perbaikan: tim pengguna cadangan = my_team (layout.toml, bawaan 0). DUGAAN: pengguna ada di tim 0; kalau terbalik set my_team = 1.
  Belum diuji di HP. Langkah berikutnya: cari alamat daftar kontroler (offset 0x21C / 0x290) di XBE NBA agar tim pengguna terbaca.

- 2026-12-18 (0.1.3 Beta): tim pengguna dipelajari otomatis (possession_log.cpp: LearnTick, NotePadA): A ditekan lalu pemegang bola berganti
  ke rekan satu tim dalam 0,8 dtk = satu suara; >= 3 suara dan unggul 2 = tim pengguna. Log baris bola: kolom suara=t0/t1 dan timku_dipakai.
  DUGAAN, belum diuji di HP. Sebelum cukup suara dipakai my_team (bawaan 0).

- 2026-12-18 (0.1.4 Beta, scoreboard masih lebar, permintaan pengguna): pengguna melapor scoreboard belum berubah. Semua perubahan 0.1.1-0.1.3
  (StreetV3.zip) digabung dengan repo yang memuat HUD squeeze; native/vulkan.cpp diubah di atas repo itu.
  Terukur (default.xbe SHA-1 d7676ac8...): game mengisi struktur mode layarnya 640x480 (0x21B158: [+0x40]=0x280, [+0x44]=0x1E0), jadi
  uji target 4:3 di HudSqueeze benar. Terukur: 0x212183 dipanggil di 0xDC2FA, 0x12EF06, 0x13B524, 0x1DDC2F, 0x21A6A3 dan hasilnya dites bit 0;
  string "widescreen" 0x3CC4B4 dipakai 0x12EF1F. DUGAAN (belum dibuktikan): 0x212183 = pembaca bendera video (bit 0 = widescreen);
  0x122320 memanggil virtual [+0x40] tiap objek di daftar dengan argumen (3, bendera, 0), mungkin mengabari tiap paket FNG;
  isi skrip FNG tidak bisa dibaca dari XBE. Game memakai FVF XYZRHW di beberapa tempat
  (0x211028 FVF 0x144, 0x4E55A, 0x15EC3F, ...), jalur mana yang menggambar scoreboard BELUM terukur.
  Terukur dari kode: HudSqueeze hanya menyentuh program vertex (w == 0, atau w == 1 tanpa depth) dan XYZRHW; HUD fixed-function ortografis
  (tanpa XYZRHW) tidak pernah dipampatkan. Perubahan: HudSqueezeClip (native/vulkan.cpp) memampatkan x klip untuk jalur itu
  (tanpa depth, w = 1, target 4:3, bukan di tepi); kHudSqueezeSalt dinaikkan agar cache shader lama dibuang. Baru: `hud_aspect` di
  layout.toml (native/touch.cpp, touch::HudAspect; bawaan 1.3333, batas 1.0-2.5): faktor = hud_aspect / aspek bingkai. Baris `hudk:` memuat hud=.
  DUGAAN, belum dikompilasi (tanpa NDK/Vulkan/glslang) dan belum diuji di HP: apakah scoreboard NBA memakai salah satu jalur itu.
  Bila masih lebar: kirim hud_diag.log (baris `hudk:` saat bertanding: k harus < 1, tanpa_depth > 0; k = 1.000 berarti InMatch() atau aspek
  yang salah). Bila HUD justru terlalu sempit (game sudah menyesuaikan HUD untuk widescreen 16:9 lewat skrip FNG), naikkan hud_aspect
  di layout.toml (coba 1.7778).

- 2026-12-18 (0.1.4, build GitHub gagal, dari log pengguna): `possession_log.cpp:240: use of undeclared identifier 'InMatch'`. Penyebab terukur:
  NotePadA (0.1.3, belum pernah dikompilasi) memanggil InMatch() di namespace game, tetapi file itu tidak meng-include common/options.h.
  Perbaikan: deklarasi `bool InMatch();` di namespace game dalam possession_log.cpp. Terukur: g++ -std=c++20 -fsyntax-only src/game/possession_log.cpp
  lolos. Log hanya memuat error itu; build berhenti di sana, jadi file yang dikompilasi sesudahnya belum tentu bersih. Nomor versi tetap 0.1.4
  (build 0.1.4 pertama tidak menghasilkan APK).

## Perlu diingat untuk tahap berikutnya
- Tahap 4: native/game_files.cpp mencari folder `NFS` di samping default.xbe (warisan basis). Ganti dengan folder
  data asli disc NBA Street V3, kalau tidak game hasil ekstrak tidak terdeteksi.
- Kontrol sentuh: deteksi adegan/pertandingan mati, jadi yang tampil tata letak pad biasa.
- WidenAspect kosong: di layar lebar gambar bisa melebar (tahap 7).

## Terukur
- XBE: title 0x45410058, XDK 5849 (sama dengan FIFA Street 2), D3D8 bukan LTCG, SHA-1 d7676ac8...

## Belum diverifikasi
- Dialog, ikon, gambar tombol, terjemahan, `GameImporter`, dan `UpdateChecker` masih warisan FIFA.

- 2026-12-17 (perbaikan dari hud_diag.log): log menunjukkan m=0 sepanjang 73 detik padahal draw naik ke 30-57 ribu/frame.
  Penyebab terukur: InMatch() stub selalu false (src/game/match_state.cpp). Akibatnya input.cpp:557 memakai pemetaan menu
  saat bermain, kontrol sentuh tidak masuk tampilan pertandingan, overlay FPS mati.
  Perbaikan (DUGAAN, belum dikompilasi penuh/diuji di HP): InMatch() true saat D:\sfx\Enviro.ast dibuka, false saat
  D:\fe\ldscreen.viv dibuka. Hanya match_state.cpp dikompilasi (g++ -fsyntax-only). Kalau m= di log baru tidak cocok
  dengan layar, ganti dua nama file itu.
  Font/teks tidak muncul: Lock2DSurface dengan D3DLOCK_NOOVERWRITE tidak memanggil MarkDirty (hanya BlockOnResource yang
  memanggil), jadi strip teks P8 yang ditulis CPU tidak diunggah ulang tepat waktu. Sekarang MarkDirty dipanggil di sana
  (src/d3d/d3d8.cpp). DUGAAN, belum diuji. Penyebab lain yang belum dicek: tes alpha/blend teks, palet P8.
  Belum diperbaiki: hook HUD dan fe_probe masih stub kosong (butuh alamat XBE NBA, tahap 7); MatchPaused() selalu false.

- 2026-12-17 (tahap 3, simbol): game.toml yang dikirim hanya placeholder (tanpa [symbols]) dan xbe_symbols tidak bisa
  dibangun di sandbox (tanpa Zydis/toml++/jaringan), jadi daftar [symbols] hasil build BELUM diperiksa.
  Terukur (default.xbe SHA-1 d7676ac8... cocok), dicari dengan disassembly (tools/xbe_tool.py):
  - D3D_pDevice = 0x362518.
  - D3DDevice_SetPalette 0x353A60: menyimpan palet ke [pDevice + stage*4 + 0xF98] (cocok dengan layout CDevice_Palettes).
  - D3DDevice_EndPush 0x356ED0: `mov eax,[esp+4]; mov ecx,[pDevice]; mov [ecx],eax; ret 4`.
  - D3DDevice_BeginPush 0x356EB0: `mov ecx,[pDevice]; push 0; call 0x35D780` (flush state), Count+1, `jmp 0x357380`
    (cadangkan dword, MakeSpace 0x357230 bila penuh, kembalikan [pDevice+0]); ret 4. Dipanggil dari kode game (xref 0x21BC51,
    0x22616C, 0x22633D, 0x22644C).
  - Visibility test: SALAH, lihat koreksi di bawah. (Dulu dicatat tidak ada di image; pencarian saya memakai header 0x417C8
    padahal header aslinya 0x817C8.)
  Perubahan: tools/ensure_symbols.py (dua override baru), tools/check_symbols.py (baru), ROADMAP.md.
  DUGAAN, belum diuji di HP: dengan BeginPush/EndPush aktif, HLE `D3DDevice_BeginPush/EndPush` (src/d3d/d3d8.cpp) mulai
  berjalan; sebelumnya primitif inline dari EndPush tidak digambar. Host memberi ScratchPush(a[0]*4), sedangkan aslinya
  mencadangkan Count+1 dword; bila ada tulisan melewati batas, ubah ke (a[0]+1)*4.
  Belum dicek: simbol DSOUND dan sisanya dari xbe_symbols (butuh game.toml hasil build).

- 2026-12-17 (tahap 3c, DSOUND): dicari lewat disassembly default.xbe (tabel .XTLID, vtable stream, thunk this-adjust).
  Terukur:
  - IDirectSoundBuffer_SetEG 0x366049 (id 0xB0067, pemanggil 0x2CC99F) dan IDirectSoundBuffer_Pause 0x3660FD (id 0xB0057,
    pemanggil 0x2CD7E0 dan 0x2CD83D): thunk 0x1C byte, this -= 0x1C, lalu call 0x365E4A / 0x365631. Cocok dengan override
    di tools/ensure_symbols.py.
  - Tidak di-link game: IDirectSoundBuffer_Lock (0xB0056), IDirectSoundBuffer_Unlock (0xB007F),
    IDirectSoundBuffer_SetVolume (0xB007C), IDirectSoundStream_SetEG (0xB008C), CDirectSoundStream_SetVolume dan
    CDirectSoundStream_Pause. Tidak ada id-nya di .XTLID. Dari 263 entri .XTLID, 70 terpetakan ke nama signatures.toml.
  - Vtable stream mulai 0x3ED7A8, 8 slot: AddRef 0x36583C, Release 0x365883, GetInfo 0x3658D1, GetStatus 0x3659D0,
    Process 0x365A21, Discontinuity 0x365938, Flush 0x365985, destruktor 0x36729A. Tanpa slot Pause/SetVolume.
  - Wrapper 0x52 byte hanya 0x365F34, 0x365F86, 0x3665C0 (callee 0x23, 0x1D, 0x1D); CDirectSoundStream_SetVolume
    butuh callee 0x1C (dengan callee 0x98 di bawahnya), tidak ada.
  Perubahan: tools/check_symbols.py (Lock, Unlock, SetVolume, CDirectSoundStream_SetVolume dan _Pause pindah dari WAJIB
  ke DIKETAHUI_ABSEN), ROADMAP.md 3c, CATATAN_BUG.md.
  Batasan / belum diverifikasi: pembagian fungsi memakai linear-sweep, ukuran bisa meleset 1-2 byte (0x1D vs 0x1C),
  jadi cocokkan juga lewat hash signature. Nama di balik stub 0xB0090, 0xB0095, 0xB0096 belum dipetakan. Skrip belum
  dijalankan terhadap game.toml hasil build.

- 2026-12-17 (KOREKSI tahap 3, dari game.toml hasil build + xref di default.xbe):
  Terukur:
  - Visibility test ADA di image. D3DDevice_BeginVisibilityTest 0x353BB0 (menulis header 0x817C8, dua dword bernilai 1),
    EndVisibilityTest 0x353C50, GetVisibilityTestResult 0x352CE0. Dipanggil game di 0x21A179, 0x21A19E, 0x21A1CE.
    Catatan 3b sebelumnya salah: saya mencari header 0x417C8 (count 1), yang benar 0x817C8 (count 2).
  - Build run 50101076053: BUILD SUCCESSFUL, game.toml berisi nilai tak nol untuk ketiganya, dan check_symbols.py pada
    game.toml itu: WAJIB KOSONG tidak ada (259 simbol terbaca, 67 bernilai 0).
  - Lima fungsi DSOUND yang dipindah ke DIKETAHUI_ABSEN memang 0 di game.toml, termasuk CDirectSoundStream_Pause/SetVolume
    dan IDirectSoundStream_SetEG.
  Masalah: game.toml hasil build berisi D3DDevice_BeginPush = 0x357380, sedangkan override di repo ini 0x356EB0 dan
  keempat pemanggil game (0x21BC51, 0x22616C, 0x22633D, 0x22644C) memanggil 0x356EB0. 0x357380 hanya tujuan jmp dari
  0x356EC6 (pembantu cadangan dword), tanpa flush state. Berarti tools/ensure_symbols.py di repo berbeda dari yang saya
  kirim. Perbaikan: ubah ke 0x356EB0 di tools/ensure_symbols.py. Dampak nilai 0x357380 terhadap HLE BeginPush: DUGAAN,
  belum diuji.
  Belum diverifikasi: host stub visibility test kini aktif (sebelumnya 0 = nonaktif), perilakunya belum diuji di HP.
  Perubahan: tools/check_symbols.py (visibility masuk WAJIB, DIKETAHUI_ABSEN hanya DSOUND), CATATAN_BUG.md, ROADMAP.md.

- 2026-12-17 (3c-2): override D3DDevice_BeginPush di tools/ensure_symbols.py diubah 0x357380 -> 0x356EB0.
  Terukur (xref default.xbe): 0x356EB0 dipanggil 4 kali oleh game; 0x357380 dipakai internal D3D (6 call, 1 jmp).
  Belum diverifikasi: build ulang dan uji di HP.

- 2026-12-18 (tahap 5, diagnosis audio): native/audio.cpp menulis `audio: puncak game=.. keluar=..` ke hud_diag.log tiap
  2 detik (perlu HUD LOG aktif). game = campuran dari game sebelum musik aplikasi; keluar = yang diserahkan ke SDL.
  0.000 terus = mixer sunyi; > 0 tapi tidak terdengar = masalah di keluaran/volume HP. Belum dikompilasi, belum diuji di HP.
  Tahap 5 belum dicentang.

- 2026-12-18 (tahap 5 selesai): konfirmasi pengguna: suara sudah keluar dan video aman. ROADMAP.md tahap 5 dicentang.

- 2026-12-18 (tahap 6a, gamepad): pemetaan default warisan FIFA (L1/R1 = LT/RT, L2/R2 = White/Black) diganti mengikuti
  pad Xbox: L2/R2 = LT/RT, L1/R1 = White/Black. Turbo di Xbox ada di trigger (ulasan GameRevolution, bukan diukur di XBE).
  native/input.cpp: Read, LooseKey, MergeLoose, OutputCode, label halaman CONTROLLER, binding trigger tersimpan
  (id lama tetap dipakai). Tambah log `pad:` ke hud_diag.log (perlu HUD LOG aktif).
  Terukur: native/input.cpp lolos g++ -fsyntax-only (header SDL tiruan, bukan SDL asli). Belum diverifikasi: build APK dan uji di HP.

- 2026-12-18 (tahap 6a selesai): pengguna mengonfirmasi gamepad normal dan baik di HP. ROADMAP.md 6a dicentang.
  File terbaru tadinya berada di subfolder StreetV3/; disalin ke root (native/input.cpp, native/audio.cpp).
  Subfolder StreetV3/ boleh dihapus setelah zip ini ditimpakan.
- 2026-12-18 (tahap 6b, analisis hud_diag.log, belum ada kode): pembacaan D:\fe\ovl.viv pos=8889088 muncul sekitar
  50 ms setelah Start di 184.64, 197.97, 221.24 s. DUGAAN itu membuka menu jeda, tetapi tidak muncul pada Start
  lain, jadi tidak cukup andal untuk MatchPaused(). Perlu default.xbe untuk mencari alamat status jeda.

- 2026-12-18 (tahap 6b, analisis statis default.xbe SHA-1 d7676ac8..., belum ada kode):
  Kandidat status jeda: g = u32[0x46701C]; m = u32[g+8]; P = m+0x168; dijeda = u8[P+1] != 0.
  Bila g atau m nol, anggap tidak dijeda.
  Terbaca dari disassembly:
  - 0x12CB5C mengirim u8[P+1] ke menu sebagai "isLocallyPaused".
  - 0x183830 (fungsi 0x1837E0) menulis 1 ke P+1 dan indeks pemain ke P+0xC.
  - P+1 dinolkan di 0x180E6A, 0x180EA6, 0x1815C8, 0x181635, 0x18168E, 0x18378B.
  - 0xFB9C1 membaca u8[m+0x169] (= P+1).
  - u32[0x46701C] diisi di 0x18D8FD dan dinolkan di 0x18D972; u32[g+8] dinolkan di 0x18D94F.
  Belum diverifikasi: nilai saat berjalan di HP, jeda offline lewat 0x1837E0, perilaku saat hitung mundur lanjut.
  Dibutuhkan untuk kode: src/game/possession_log.cpp (tempat MatchPaused) dan cara host membaca memori game.

- 2026-12-18 (tahap 6b, kode): MatchPaused() di src/game/possession_log.cpp membaca u8[[[0x46701C]+8]+0x169]; log
  `jeda: 0/1` ke hud_diag.log tiap berubah. native/input.cpp dan native/audio.cpp disertakan lagi karena versi root repo
  masih lama (yang terbaru ada di subfolder StreetV3/, boleh dihapus).
  Terukur: possession_log.cpp lolos g++ -fsyntax-only. Belum diverifikasi: build APK dan uji di HP.

- 2026-12-18 (tahap 6b, hasil hud_diag.log): pertandingan, Start ditekan berulang (70.6-90.1 s). Terukur: tidak ada satu pun
  baris `jeda:`, dan `menu=0` juga pada baris pad saat Start dilepas. ovl.viv pos=8889088 terbaca ~50 ms setelah sebagian
  Start (DUGAAN: menu jeda terbuka). Belum diketahui apakah APK yang diuji sudah memuat kode 6b.
  Dicek ulang di default.xbe: penulis u8[P+1]=1 (0x1837E0) dipanggil dengan P sebagai this; P = m+0x168.
  Perubahan: src/game/possession_log.cpp menulis `jeda: v2 paused= owner= g= m=` (baris pertama dan tiap perubahan).
  Belum diverifikasi: build APK dan uji di HP. 6b belum dicentang.

- 2026-12-18 (tahap 6c, kontrol sentuh NBA): gambar sepak bola diganti (tools/nba_art.py): A PASS/SWITCH, B SHOOT/BLOCK,
  X TRICK/STEAL, Y PICK/REBOUND, lencana stik kanan TRICK, pil TURBO LT/RT. native/touch.cpp: LT/RT tampil di pertandingan;
  gestur geser Y (kombo FIFA) dan turbo otomatis stik kiri dimatikan. menu.cpp: overlay "FIFA STREET" jadi "NBA STREET".
  Sumber pemetaan tombol: panduan PS2/GameCube di web dipadankan ke pad Xbox (DUGAAN, bukan diukur di XBE).
  Belum dikompilasi (header SDL tidak ada), belum diuji di HP.
- 2026-12-18 (tahap 6b, dugaan): P+1 kemungkinan hanya jeda online (pesan di sekitarnya "You have no pauses left",
  "You must have the ball to pause"). Bila log v2 tetap paused=0, cari jalur jeda offline (CGamePauseTask, 0x6C842).

- 2026-12-18 (tahap 6c, skin pengguna): tombol pertandingan dan cincin stik dipotong dari tools/ref/nba_skin_*.jpg
  (tools/nba_art.py); Y tidak ada di skin, dibuat dengan gaya sama (Pick/Rebound). Tiga tombol turbo di native/touch.cpp:
  hijau = LT (tempat lt), kuning = LT+RT (tempat rt), merah = LT+RT+L3 (tempat l3). kMatchVersion 9 (tata letak
  pertandingan kembali ke bawaan). Gambar bertahan (d_*) hanya tampil bila MATCH BUTTONS = DEFENSE, karena deteksi
  penguasaan bola belum ada. Belum dikompilasi, belum diuji di HP.
- 2026-12-18: skin bertahan baru: Block di Y (d_y), tombol B disembunyikan saat DEFENSE. Belum dikompilasi/diuji.
- 2026-12-18: ROADMAP.md (6d-6h) dan HANDOFF_AI.md dibuat untuk sesi berikutnya. Tidak ada perubahan kode.
- 2026-12-18 (tahap 6g, permintaan pengguna): turbo jadi satu tombol; geser atas = kuning, geser kanan = merah, gambar
  berganti warna. Tombol rt dan l3 disembunyikan di pertandingan. Latch 1,5 detik (dari usulan, belum diuji).
  kMatchVersion 10. Belum dikompilasi, belum diuji di HP.
- 2026-12-18 (6g): panah geser di tombol turbo (atas kuning, kanan merah). Belum dikompilasi/diuji.
- 2026-12-18: APK dengan turbo 1 tombol berhasil dibuild dan tampil di HP (screenshot pengguna, Pixel 7a). Gestur belum
  dikonfirmasi. Tata letak bawaan diambil dari screenshot; Y disembunyikan saat menyerang dan menggantikan B saat
  bertahan; kMatchVersion 11 (belum dibuild). Pergantian otomatis (6h) belum: butuh default.xbe untuk alamat
  penguasaan bola.
- 2026-12-18 (tahap 6h, analisis default.xbe SHA-1 d7676ac8..., DUGAAN): pergantian serang/bertahan otomatis di
  src/game/possession_log.cpp. Terbaca: 0x18FA0 mengembalikan objek [[0x44CE50]+0x15C]+0x104[+0x18C]; pemain +0x284
  nomor, +0x28C (kemungkinan tim; diisi 0x284A0/0x4D368); 0x17BCB0 membaca entri kontroler (+0x288 tim, +0x290 jumlah).
  Belum diverifikasi: apakah objek itu pemegang bola, arti +0x28C, hasil di HP. Kirim hud_diag.log (baris "bola:").
  Kalau terbalik atau salah, pilih ATTACK/DEFENSE di MATCH BUTTONS.

- 2026-12-18 (tahap 6h v2, permintaan pengguna: "tim memegang bola atau tidak", bukan serang/bertahan): ikon tombol tidak berubah
  karena deteksi lama (a) hanya dipanggil lewat MatchPaused(), yang tidak jalan bila InMatch() salah (tebakan nama file), dan
  (b) membandingkan tim pemegang bola dengan +0x288 entri kontroler (arti belum pasti).
  Perubahan: src/game/possession_log.cpp (ReadBall/UpdateBall, PollPossession), native/input.cpp (Poll port 0 memanggil
  PollPossession tanpa InMatch), src/common/options.h, native/touch.cpp dan translations.cpp (label HAS BALL / NO BALL).
  Dasar (terbaca dari default.xbe SHA-1 d7676ac8...): game memeriksa "You must have the ball to pause" di 0x17BF10; pemegang bola =
  objek [[0x44CE50]+0x15C]+0x104[slot=+0x18C], +0x284 nomor pemain, +0x28C tim (ditulis 0x284A0). Tim pengguna diambil dari objek
  pemain bernomor sama dengan pemain pengguna ([G+4]+i*0x21C+0x294). Tim sama = pegang bola. Perubahan dipakai setelah 4 bacaan
  sama. Terukur: possession_log.cpp lolos g++ -fsyntax-only. DUGAAN, belum diuji di HP: arti +0x28C (tim). Kirim hud_diag.log
  (baris "bola: v2 pegang= pemegang= timpemegang= pemainku= timku=") bila ikon masih salah/terbalik.

- 2026-12-18 (ikon turbo, permintaan pengguna): turbo bawaan (tidak disentuh/level 0) harus PUTIH, bukan hijau; geser atas tetap
  kuning, geser kanan merah. Tambah aset app/src/main/assets/touch/t_white.png (t_green.png dengan warna dinetralkan, alfa sama),
  terdaftar di g_art dan dipakai di ArtOf (native/touch.cpp). t_green.png tidak lagi dipakai. Belum dikompilasi/diuji di HP.

- 2026-12-18 (tahap 7, layar penuh gepeng, permintaan pengguna): bingkai game 4:3 diregangkan host ke bentuk layar (FULL SCREEN),
  sedangkan kamera game tetap beraspek 4:3 sehingga lapangan terlihat gepeng. WidenAspect() kosong sejak tahap 1.
  Terukur (default.xbe SHA-1 d7676ac8...): kamera = kelas dengan fov [+8] (45.0), aspek [+0xC] (4:3), flag widescreen [+0x64];
  0x1CE1A0/0x1CE450/0x1CE4E0 memanggil 0x2239F0(fov, aspek, near, far) dengan aspek 0x3FAAAAAB (4:3), atau 0x3FE38E39 (16:9) bila
  flag menyala. Perbaikan: [[hook]] at 0x2239F0 call NbaProjAspect (tools/game_hooks.toml, ditambahkan ke game.toml oleh
  tools/ensure_symbols.py di build.bat) mengganti aspek 4:3/16:9 itu dengan game::Aspect() (src/game/camera_widen.cpp). Aspek lain
  tidak disentuh; HUD 2D tetap meregang. WAJIB rekompilasi penuh (hook baru), bukan hanya gradlew. Belum dikompilasi/diuji di HP.
  Bila lapangan terlalu lebar/sempit atau ada kamera yang tetap gepeng: kirim screenshot dan sebutkan layar/menu-nya (pemanggil
  0x109e59, 0x1E757A, 0x1E7741, 0x22427C belum diperiksa).

- 2026-12-18 (warna, permintaan pengguna): warna bawaan game kekuningan dan gelap. Tambah COLOR STYLE "MODERN" (5) dan baris
  BRIGHTNESS (50-150%, langkah 5, bawaan 100; `Options::brightness`, disimpan `brightness` di nbastreetv3.toml).
  native/vulkan.cpp: shader present (kPresentHlsl) -> Style() kasus 5 (kurangi kuning, angkat bayangan, "definition" dari selisih
  tetangga, kurva S, vibrance) dan gamma lift post.x untuk brightness; post aktif juga bila brightness != 100.
  Juga: src/common/menu.cpp (baris di dua halaman GRAPHICS), options.h, game_info.cpp, translations.cpp, d3d8.cpp (baris log).
  Nilai look-nya perkiraan (DUGAAN selera), mudah disetel di Style() kasus 5. Belum dikompilasi (tanpa NDK/glslang), belum diuji di HP.

- 2026-12-18 (tahap 6h v3, tombol tidak berganti serang/bertahan): analisis disassembly default.xbe SHA-1 d7676ac8...
  Terukur: 0x17BF10 ("You must have the ball to pause"; true = boleh jeda = pegang bola), dipanggil 0x1837F4 dengan arg kontroler
  lokal ci = u32[list+0xD9C] (list = [[0x46701C]+4]). Rumus: mode u32[list+0xDA8]==1 -> ci == u32[mgr+0x44] (mgr = [0x44CE50]);
  selain itu h0/h1 = jumlah pemain manusia di sisi 0/1 (0x17BCB0, sisi = [kontroler+0x288], jumlah = +0x290); slot = [list+ci*0x21C+0x294];
  tabel = u32[0x45DC20+0x14+slot*4] (singleton 0xEC880, bendera dibuat = bit0 u8[0x45DD9C]); pemegang = 0x18FA0(-1).
  Satu manusia di satu sisi (h0==1 atau h1==1): pegang bola = u32[pemegang+0x28C] != tabel. Dua manusia sesisi: slot == u32[pemegang+0x284].
  Terukur: (v2 membandingkan +0x28C dengan +0x28C pemain bernomor sama, tebakan yang bisa salah bila +0x284 bukan nomor global.)
  Perubahan: src/game/possession_log.cpp memakai rumus game itu sebagai penentu utama; perbandingan tim v2 jadi cadangan. Log baru
  `bola: v3 pegang= game= tim= ... ci= mode= manusia=h0/h1 tabel=` (perlu HUD LOG). Lolos g++ -fsyntax-only.
  DUGAAN, belum diuji di HP: nilai saat berjalan (apakah singleton sudah dibuat sebelum jeda pertama; bila `tabel=-99` terus, bendera
  0x45DD9C belum menyala dan yang dipakai cadangan v2). Kirim hud_diag.log (baris "bola: v3") bila ikon masih tidak berganti.

- 2026-12-18 (tahap 6h v4, tombol tidak berganti, permintaan pengguna): v3 (rumus game + tabel 0x45DC20) tidak terbukti benar, jadi
  penentu utama diganti. Terukur (default.xbe SHA-1 d7676ac8..., disassembly 0x284A0-0x284EF): game menyimpan nomor pemain
  (hasil 0x14530) ke +0x284 lalu `idiv 3`; sisa disimpan ke +0x288 (urutan di dalam tim, BUKAN sisi), jadi tim = nomor / 3.
  Terukur (0x17BF10): slot pemain pengguna = u32[list + ci*0x21C + 0x294], dibandingkan dengan u32[pemegang+0x284], jadi slot itu
  juga nomor pemain 0..5. Perubahan: src/game/possession_log.cpp: pegang bola = (nomor pemegang / 3) == (slot pengguna / 3);
  rumus game (v3) dan perbandingan tim (v2) hanya cadangan bila nomor di luar 0..5. Log: `bola: v4 pegang= (dipakai=) nomor= game= ...`.
  Lolos g++ -fsyntax-only. Belum diverifikasi: build APK dan uji di HP. Bila ikon masih tidak berganti, kirim hud_diag.log (baris "bola: v4")
  dan pastikan MATCH BUTTONS = AUTO (bukan ATTACK/DEFENSE).

- 2026-12-18 (HUD tetap 4:3 di layar penuh, permintaan pengguna): game menggambar HUD ke bingkai 640x480 yang diregangkan host ke
  bentuk layar, jadi scoreboard melebar. native/vulkan.cpp: HudSqueeze() menyisipkan ke shader vertex (program vertex game dan
  XYZRHW) baris `q.x *= ext.x` untuk gambar layar-2D (oPos.w == 0, atau XYZRHW) pada target 4:3. ext.x = (4/3) / Aspect()
  (HudSqueezeFactor, hanya saat InMatch() dan aspek > 4:3; selain itu 1 = mati). Titik x dalam 0,4% dari tepi target dibiarkan,
  supaya fade, lapisan layar penuh dan latar tetap menutupi bingkai. kHudSqueezeSalt di VertexKey membuang cache shader lama.
  Akibat yang diketahui (DUGAAN, belum diuji di HP): seluruh HUD pertandingan (bukan hanya scoreboard) memampat ke tengah, menu
  jeda ikut; elemen yang menempel tepat di tepi kiri/kanan tidak ikut memampat (tetap menempel ke tepi). Bergantung pada
  InMatch() (tebakan nama file, lihat match_state.cpp): kalau tidak ada efek, cek `m=` di hud_diag.log.
  Tidak dikompilasi penuh (tanpa NDK/Vulkan/glslang di sandbox): HLSL yang disisipkan belum dikompilasi glslang.

- 2026-12-18 (permintaan pengguna): setelan MATCH BUTTONS dihilangkan dari menu (src/common/menu.cpp: baris enum kMatchRole dan
  case-nya dibuang). Mode peran selalu AUTO (g_role_mode = 0 di native/touch.cpp, tidak ada lagi yang mengubahnya), jadi tombol
  hanya mengikuti deteksi bola v4. Belum dikompilasi, belum diuji di HP.

- 2026-12-18 (ikon, permintaan pengguna): ikon aplikasi diganti gambar "STREETBALL V3" dari pengguna (dipotong ke kotak membulat).
  Ikon adaptif: latar = gambar yang diburamkan, depan = kotak membulat 288 px di tengah kanvas 432 px; ikon lama (mipmap-*) = kotak
  membulat. File: app/src/main/res/drawable-nodpi/ic_launcher_art.png, ic_launcher_fg.png, mipmap-*/ic_launcher.png.
  Belum dibuild, belum dilihat di HP.

- 2026-12-18 (tema pengaturan, permintaan pengguna): panel pengaturan memakai tema gelap seperti screenshot pengguna, digambar lewat kode
  (src/common/menu.cpp), bukan gambar set_bg/set_parts (file itu tidak dipakai lagi tetapi masih ada): panel abu gelap membulat,
  tab dalam pil putih dengan tab terbuka merah, garis tipis antar baris, label abu dan nilai putih, panah kotak membulat, ACCEPT berbingkai,
  DEFAULTS merah, "Port by PrdnID" dengan chip versi merah tua. Baris INSPIRATION dihapus dari CREDITS (nama "Rangga Casper" masih
  ada di kCreditNames tetapi tidak tampil). Belum dikompilasi (tanpa header ImGui di sandbox) dan belum dilihat di HP; ukuran dan
  posisi memakai koordinat gambar lama (1344x756), jadi mungkin perlu penyesuaian halus dari screenshot hasilnya.

- 2026-12-18 (hud_diag.log pengguna: scoreboard dan tombol tidak berubah): Terukur dari log: m=1 benar saat bertanding (22753 baris),
  tetapi TIDAK ada satu pun baris `bola:` atau `jeda:`. Penyebab: hudlog::On() selalu false di build resmi (src/common/hudlog.cpp:140),
  dan kode 6b/6h mengecek On() sebelum menulis, jadi lognya tidak pernah muncul (hudlog::Line sendiri tetap menulis, seperti baris
  `pad:`). Deteksinya sendiri mungkin sudah jalan; tidak bisa diketahui dari log itu. Perbaikan: possession_log.cpp menulis baris
  `bola: v4` dan `jeda:` tanpa cek On(). Belum diketahui apakah APK yang diuji sudah memuat HUD squeeze/v4 (log tidak mencatat versi build).
  HUD squeeze: scr2d sekarang juga true untuk program vertex dengan oPos.w == 1 bila draw tanpa depth test/write (ext.y), karena belum
  terbukti HUD NBA memakai w=0. Baris baru `hudk:` tiap 2 s saat bertanding: k, aspek, jumlah draw, draw di target 4:3, xrhw, tanpa_depth,
  ukuran surf. Kirim log baru: `hudk:` menunjukkan apakah squeeze aktif (k < 1) dan menyentuh draw; `bola:` menunjukkan deteksi bola.

- 2026-12-18 (0.1.5, tahap 6h v5, default.xbe SHA-1 d7676ac8... dari pengguna, disassembly objdump): PENYEBAB pemainku=-1 dan manusia=0/0.
  Terukur: daftar kontroler [[0x46701C]+4] (field +0xD9C/+0xDA0/+0xDA8, entri +0x288/+0x290/+0x294) diisi dari file config oleh
  0x1892A4/0x190202 (jumlah kontroler dari config, +0xD9C = indeks kontroler yang namanya cocok [x+0x1040]+0x310), dan rumus
  0x17BF10 ("You must have the ball to pause") serta 0x17BCB0 hanya memakainya untuk permainan online. Offline daftar itu kosong,
  jadi v3 dan v4 tidak pernah mendapat pemain pengguna dari sana.
  Terukur: penetapan kontroler offline ada di singleton 0x45DC20 (0xEC880, alamat tetap): u8[S+0x54+slot] = slot dipegang manusia
  (ditulis 0xD97C0 dari 0x12CFF4/0x12D029), u32[S+0x14C+slot*4] = indeks kontroler (dibaca 0x14DA90 untuk pad; -1 bila bukan manusia),
  u32[S+0x14+slot*4] = sisi (ditulis 0xDCF20). slot 0..5 = nomor pemain (0x14530: nomor = indeks + 3*tim; 0x284A0 menyimpan nomor ke
  +0x284, sisa bagi 3 ke +0x288, tim ke +0x28C), jadi tim = slot / 3.
  Terukur (0x1837F4-0x183874): 0x17BF10 true = jeda diizinkan (pegang bola); false menampilkan pesan di 0x18388C. Jadi rumus v3
  `tim pemegang != tabel[slot]` = pegang bola memang benar menurut game (tidak terbalik).
  Perubahan: src/game/possession_log.cpp memilih slot dengan u8[S+0x54+i] != 0 dan kontroler 0 (cadangan: slot manusia pertama), lalu
  pegang bola = (nomor pemegang / 3) == (slot / 3). Perbandingan rumus game memakai tabel dicatat sebagai `game2=` (pembanding saja).
  Lolos g++ -fsyntax-only. DUGAAN, belum diuji di HP: u8[S+0x54+slot] sudah terisi saat bertanding offline (diisi dari menu depan lewat
  callback Flash 0x12CF50). Kirim hud_diag.log (baris "bola: v5"): `sumber=1` dan `hum` bukan 00 berarti tabelnya terbaca benar;
  `sumber=0` berarti tabel kosong dan yang dipakai tetap cadangan (tim 0 / belajar dari tombol A).
- 2026-12-18 (scoreboard 4:3, TIDAK diubah di 0.1.5): bukan karena tidak dicoba, tetapi hook yang akurat belum ditemukan secara statis.
  Terukur: HUD pertandingan adalah film Flash (fe/hud.viv 0x143F04 dan fe/chyron.viv 0x1463F9, dimuat lewat 0x2076D0; objek film di
  [[0x45F1A0]+0x5B4]), bukan quad yang digambar game langsung. Game punya mode widescreen sendiri: bendera video EEPROM
  (ExQueryNonVolatileSetting 8, bit 0x10000, dibaca 0x212183) dikirim ke Flash sebagai variabel "widescreen" (0x12EF00) dan ke bendera
  kamera [cam+0x64] (0x1CE2DF). Host sudah melaporkan bendera itu saat Aspect() >= 1.5 (native/main.cpp Widescreen()), jadi tata letak
  widescreen milik HUD sudah aktif; pelebaran yang masih terlihat berasal dari peregangan bingkai 640x480 oleh host, yang hanya bisa
  diperbaiki di pembuatan matriks proyeksi Flash (belum ditemukan, kandidat: objek tampilan [0x44C8D4] dengan lebar [+0x20]=640.0 dan
  tinggi [+0x24]=480.0, ditulis 0x13DAB) atau di HudSqueeze (vulkan.cpp) yang sudah ada. Kirim baris `hudk:` dari hud_diag.log agar
  HudSqueeze bisa dinilai dengan data.

- 2026-12-18 (0.1.6, tombol masih terbalik, hud_diag.log 0.1.5 + screenshot pengguna): Terukur dari log: tabel 0x45DC20 terbaca benar
  (sumber=1 hum=01 kontroler=0 sisitabel=0, slot pemain 0). Terukur: saat pemegang=3..5 (timpemegang=1) numhas=0 tetapi game2=1,
  saat pemegang=0..2 (timpemegang=0) numhas=1 tetapi game2=0; screenshot (lawan memegang bola, tombol serang tampil) cocok dengan
  game2 sebagai kebenaran dan numhas terbalik. Kesimpulan: tim pemain pengguna menurut game = +0x28C pemain yang BERBEDA dari
  tabel[slot] (tabel[slot] menyimpan sisi lawan), jadi nomor/3 tidak bisa dipakai langsung. Perubahan: possession_log.cpp memakai
  game2 sebagai penentu utama; cadangan numhas dibalik bila sumber=1. DUGAAN, belum diuji di HP: berlaku di semua mode offline.
- 2026-12-18 (scoreboard, hud_diag.log 0.1.5): hudk: k=0.600 aspek=2.222 hud=1.333 draw~30000 di4:3=draw tanpa_depth~340 surf=640x480.
  Terukur: HudSqueeze aktif (k<1) tetapi di screenshot scoreboard masih melebar (kiri dan kanan terpisah jauh), jadi pemampatan tidak
  menyentuh draw HUD. di4:3 = draw berarti semua draw (3D juga) menuju target 640x480, jadi penghitung itu tidak membedakan HUD.

- 2026-12-18 (0.1.7, permintaan pengguna: di luar match hanya D-pad + A B X Y, skin white line sama dengan match): native/touch.cpp:
  ButtonShown: START dan SELECT (TopPill) hanya tampil saat g_look_match (di editor tetap lewat cabang editor); MenuStripsShown() selalu false
  (tombol besar A Select dan kodenya di DrawStrip/BigAHit tidak lagi aktif; tidak dihapus). Terukur dari kode: D-pad menu sudah memakai
  wl_dpad lewat SkinArt("md_dpad") dan A B X Y menu memakai wl_a/wl_b/wl_x/wl_y lewat SkinArt (MenuFace), yaitu gambar white line yang sama
  dengan tombol serang di match. Roda gigi pengaturan sengaja dipertahankan (satu-satunya jalan ke pengaturan). Belum dikompilasi
  (tanpa header ImGui/SDL di sandbox), belum dilihat di HP. Bila masih ada tombol lain di luar match, kirim screenshot dan nama layarnya.

- 2026-12-18 (0.1.8, permintaan pengguna: pakai skin Xbox Classic, semua tombolnya, bawaan hanya D-pad + A X Y B + START + BACK, sisanya di Edit Layout):
  Gambar: tools/xbox_classic_art.py memotong tools/ref/xbox_classic_set.jpg (garis putih, 1344x756) menjadi assets/touch/xc_*.png
  (xc_a/b/x/y/white/black, xc_back/start pil, xc_lt/rt pedal tegak, xc_logo, xc_dpad utuh, xc_ls/rs_ring + xc_ls/rs_knob). Terukur: tiap kotak
  tombol di gambar asli 88 px (bulat), 81x51 (pil), 89x132 (trigger), 148 (D-pad), 153 (stik), 243 (logo); lengan D-pad berjarak 0.56 jari-jari
  cakram dari tengah, tepi gambar 1.04 jari-jari (DrawClassicDpad: setengah ukuran gambar = 1.86 langkah).
  Kode (native/touch.cpp): tema kThemeXboxClassic (bawaan, simpan "skin_version"), SkinArt/ClassicArt/ArtOf memetakan semua kontrol ke xc_*;
  D-pad digambar satu cakram di bawah empat bantalan (menu: g_menu, match: tengah empat tempat layout); stik memakai cincin + bola (bola 0.56 dari
  cincin, geser 0.40); LT memberi warna kuning/merah menurut tingkat turbo. kMatch: bawaan D-pad, A, B(Y), X, START, BACK, logo Xbox tampil; LT, RT,
  L3, R3, BLACK, WHITE, kedua stik tersembunyi (kMatchVersion/kOldestMatch 13: tata letak match tersimpan diganti sekali; kXboxVersion 2).
  ButtonShown: START/BACK tampil di match dan di menu (membalik 0.1.7), BLACK/WHITE/RT boleh tampil bila tema XBOX CLASSIC, Edit Layout menampilkan semua
  kontrol skin (kecuali Y, yang berdiri di tempat B, dan L3/R3 yang tidak ada di gambar).
  DAMPAK yang perlu diketahui: stik kiri tersembunyi bawaan, jadi gerak di match lewat D-pad sampai stik dimunculkan di Edit Layout; LT (turbo) juga tersembunyi
  bawaan. RT yang disentuh menekan RT (turbo NBA memakai LT + RT + L3, jadi RT sendirian bisa ikut menyalakan sebagian turbo).
  Belum dikompilasi (tanpa header SDL3/ImGui/toml++ di sandbox; hanya tanda kurung dicek seimbang), belum dilihat di HP. Bila tampilan D-pad/pil meleset, kirim screenshot.
  File folder StreetV3/ dalam zip unggahan adalah salinan lama (0.1.0) dan tidak dipakai.


- 2026-12-18 (0.1.9, koreksi permintaan pengguna: match tidak boleh memakai D-pad/skin Xbox Classic; itu hanya untuk menu, pause, dan selain match): kMatch
  dipulihkan dari tabel float di libmain.so APK lama (05:49, sebelum 0.1.8): A B X Y, LT (0.1392,0.2148), RT, START, BACK, gerigi, L3 (turbo), stik kiri
  dan stik SKILL tampil; D-pad dan R3 tersembunyi; BLACK/WHITE (baru) tersembunyi. Classic() sekarang false saat g_look_match, jadi match memakai
  skin match/white line seperti sebelum 0.1.8 dan Edit Layout match kembali ke daftar lamanya. kMatchVersion/kOldestMatch 14: layout match tersimpan
  (termasuk bawaan 0.1.8 yang salah) diganti sekali. Nilai hidden LT/RT dari tabel lama diambil apa adanya. Belum dikompilasi, belum diuji di HP.

- 2026-12-18 (0.1.10, permintaan pengguna: hapus tema XBOX CLASSIC, sisa WHITE LINE + CUSTOM; menu pause pakai D-pad; Edit Layout D-pad mengatur tombol menu): native/touch.cpp:
  semua kode xc_* (SkinArt, ClassicArt, DrawClassicDpad, stik, tint turbo, kSkinVersion) dihapus; kThemeCount 2. WantMatch() sekarang juga false bila
  game::PauseDepth() > 0 atau game::FeMenuShown() (screenshot Controller Layout dari menu pause masih menampilkan stik dan Turbo karena MatchPaused()
  tidak melihat submenu pause). DUGAAN: FeMenuShown()/PauseDepth() benar untuk layar itu; belum diuji. MenuGroup/ButtonShown halaman D-PAD memuat A B X Y menu
  (kMenuDiamond) selain D-pad. File xc_*.png, tools/xbox_classic_art.py, tools/ref/xbox_classic_set.jpg tidak dipakai lagi dan boleh dihapus. Belum dikompilasi.

- 2026-12-18 (CATATAN pengguna, struktur skin): tema kontrol WHITE LINE punya 3 jenis gambar: (1) MATCH ATTACK (wl_*), (2) MATCH DEFENSE (wld_*),
  (3) MENU (gambar yang dikirim pengguna). BELUM JELAS: apakah "gambar menu" = gambar Xbox Classic (tools/ref/xbox_classic_set.jpg, xc_*.png) atau screenshot
  Controller Layout; sampai dikonfirmasi, JANGAN hapus xc_*.png dan tools/xbox_classic_art.py (HAPUS.txt 0.1.10 ditunda). Kode saat ini: menu memakai md_dpad dan d_*
  (wl_dpad, wld_*); belum ada set gambar menu terpisah.

- 2026-12-18 (0.1.11, konfirmasi pengguna: gambar MENU = gambar Xbox Classic): ArtOf: MenuFace memakai xc_a/b/x/y, D-pad menu satu gambar xc_dpad (setengah lebar 619*u = 0.157
  tinggi layar x skala; dugaan, lengan salib sejajar bantalan, belum dilihat di HP). Hanya xc_a, xc_b, xc_x, xc_y, xc_dpad dipakai; xc_back/start/logo/lt/rt/black/white/ls_*/rs_* boleh dihapus.
  Rencana skin: WHITE LINE = match attack (wl_*), match defense (wld_*), menu (xc_*). Belum dikompilasi.

- 2026-12-18 (0.1.12, screenshot layar NBA logo: D-pad grafiti FIFA Street 2 dan A B X Y kaca berwarna masih tampil; permintaan: ubah semua kecuali gerigi, START, SELECT):
  MenuSkin() = (bukan match, atau halaman D-PAD editor) dan tema bukan CUSTOM. ArtOf: A B X Y -> xc_*, dpad_* -> xc_dpad (FeIcon juga boleh pakai gambar); digambar satu cakram
  tengah empat bantalan, setengah lebar 3.3 x jari-jari bantalan (dugaan; belum dilihat di HP). Belum dikompilasi. Gambar graffiti dp_* dan a/b/x/y.png lama tidak dipakai lagi di luar CUSTOM.

- 2026-12-18 (0.1.12, screenshot halaman D-PAD di Edit Layout: A B X Y masih lingkaran polos berwarna dengan keterangan X/Y/ENTER/CLOSE): halaman itu mengatur tombol MENU (D-pad
  dan berlian A B X Y, g_menu[kMenuDpad]/[kMenuDiamond]), bukan tombol match; tombol ANALOG kembali ke halaman match. Gambar A B X Y di halaman itu Xbox Classic sejak 0.1.12 (ArtOf FeIcon +
  MenuSkin); screenshot kemungkinan dari build 0.1.11. Teks petunjuk diganti: "MENU BUTTONS: DRAG D-PAD OR A B X Y ...". Belum dikompilasi.

- 2026-12-18 (0.1.13, screenshot layar logo NBA: D-pad grafiti dan A B X Y di tempat kRacing (0.079,0.39) dan (0.917,0.507), padahal Edit Layout halaman D-PAD mengatur g_menu): SceneNow()==Off di luar match
  memakai tempat g_layout (kRacing), tidak bisa diedit. FeDpad dan MenuFace sekarang juga benar bila SceneNow()==Off dan !g_look_match, jadi PlaceOf memakai g_menu. DUGAAN: layar logo itu
  Scene::Off (bukan Clean/Skip); bila tombol masih di tempat lama, FrontScene() memberi adegan lain. Belum dikompilasi.

- 2026-12-18 (0.1.14, screenshot menu PAUSE (Resume Game, Trick Book, Options...) masih memakai stik, Turbo, Block, Steal, Switch): MatchPaused(), PauseDepth() dan FeMenuShown() tidak true untuk
  layar pause utama. Komentar di touch.cpp (bar bawah) mencatat menu pause = Scene::Sub, jadi WantMatch() sekarang false bila SceneNow() adalah Menu atau Sub (mode AUTO). DUGAAN: FrontScene()
  memberi Sub untuk layar pause; bila stik/Turbo masih tampil, log scene perlu dilihat (LOGR "scene:"). Belum dikompilasi.

- 2026-12-18 (warna, permintaan pengguna "hilangkan brightness"): baris BRIGHTNESS dan semua kodenya dibuang (versi 0.1.15). native/vulkan.cpp: gamma lift post.x dan
  `bright` di host dihapus, post aktif hanya bila FXAA atau COLOR STYLE. src/common/menu.cpp: kBrightnessLevels, enum, dua baris halaman GRAPHICS, case. options.h: `brightness`.
  game_info.cpp: kunci `brightness` di toml. translations.cpp: "BRIGHTNESS". d3d8.cpp: baris log. COLOR STYLE (0-5, termasuk MODERN) tidak diubah.
  Belum dikompilasi (tanpa NDK), belum diuji di HP. Perilaku kunci `brightness` lama di toml belum diverifikasi (dugaan: diabaikan).

- 2026-12-18 (warna, permintaan pengguna "sisakan Original, Realistis, Modern, Vivid"): versi 0.1.16. Nilai tersimpan `color_style` tetap 0, 4, 5, 6 (1 sampai 3 = SMOOTH/FILM/COLORFUL dibuang) supaya REALISTIC dan MODERN lama tidak bergeser.
  native/vulkan.cpp: Style() kasus 1-3 dibuang, kasus 6 VIVID = MODERN + saturasi/vibrance dan kontras sedikit lebih tinggi; nilai selain 0/4/5/6 dianggap 0. menu.cpp: kColorStyles {0,4,5,6}, nama 4 pilihan, nilai lama dinormalkan ke 0.
  translations.cpp: SMOOTH/COLORFUL dibuang, VIVID "Cerah" ditambah (REALISTIC tetap). options.h: komentar. Nilai VIVID perkiraan (DUGAAN selera), mudah disetel di Style() kasus 6.
  Belum dikompilasi (tanpa NDK), belum diuji di HP. Terjemahan FILM tidak ada di translations.cpp (tidak perlu dibuang).

- 2026-12-18 (konfirmasi pengguna, tanpa perubahan kode): semua item roadmap selesai: 2b-2 (secrets GitHub), 3 dan 3d, tahap 6 (6b-6h), tahap 7 (7c, 7d), 9, 10.
  Tahap 8 (save/load) tidak dipakai (dibatalkan). 7e (scoreboard 4:3) dibuang dari roadmap. Kode `hud_aspect`/HudSqueezeClip (0.1.4) tidak diubah; bila ingin dibuang juga, minta sesi terpisah.
  Terukur: hanya ROADMAP.md dan CATATAN_BUG.md yang berubah; versi tetap 0.1.16. Status hasil uji berasal dari pengguna, belum diperiksa log.

- 2026-12-18 (0.1.17, permintaan pengguna WAJIB: ikon match hanya muncul saat pertandingan; sebelumnya muncul di berbagai tempat kecuali match):
  AKAR MASALAH (terukur dari kode): InMatch() (src/game/match_state.cpp) hanya bendera dari nama file: true saat D:\sfx\Enviro.ast dibuka, false
  HANYA saat D:\fe\ldscreen.viv dibuka. Tidak ada jalur lain yang menurunkannya, dan FrontScene() (scene_state.cpp), PauseDepth() dan FeMenuShown() adalah stub
  (selalu Off/0/false), jadi touch.cpp WantMatch() tidak punya penyeimbang. Bila bendera tetap true di luar pertandingan (keluar dari match tanpa membuka
  ldscreen.viv, atau Enviro.ast dibuka adegan 3D non-match; log boot 73 dtk menunjukkan adegan 3D tanpa pertandingan), SyncLook() memakai tampilan match
  di menu. Penyebab kedua: layout.toml `match_look = "on"` (MATCH LAYOUT ON) memaksa tampilan match di semua layar.
  Perbaikan: (1) InMatch() = bendera file DAN status pertandingan hidup: possession_log.cpp UpdateBall (tiap bacaan pad port 0) memanggil
  game::NoteMatchLive(slot >= 0, pemegang 0..5, tim 0/1 terbaca); bila tak terbaca > 4000 ms InMatch() = false. Enviro.ast mengosongkan bukti hidup
  (match baru harus terbaca hidup dulu), ldscreen.viv tetap mematikan. (2) MATCH LAYOUT: ON dibuang (tinggal AUTO dan OFF); nilai tersimpan "on" dibaca AUTO
  (native/touch.cpp: muat layout dan StepMatchLook). (3) Baris `match: InMatch=.. file=.. umur_bacaan_ms=.. sebab_file=..` di hud_diag.log tiap
  InMatch() berubah (sebab_file 1 = Enviro.ast, 2 = ldscreen.viv).
  Terukur: g++ -std=c++20 -fsyntax-only lolos untuk match_state.cpp dan possession_log.cpp. touch.cpp TIDAK bisa dikompilasi di sini (tanpa SDL3/imgui/toml++);
  perubahannya dua blok kecil. DUGAAN, belum diuji di HP: (a) bacaan pemegang bola ([0x44CE50]) benar-benar tidak valid/nol di menu dan setelah match
  (bila memori lama tetap terbaca, ikon masih bisa bertahan <= sampai ldscreen.viv); (b) pemegang bola valid sepanjang match sehingga tampilan match tidak
  putus (toleransi 4 dtk). Bila ikon match masih muncul di menu: kirim hud_diag.log, lihat baris `match:` (InMatch=1 saat di menu dan umur_bacaan_ms kecil = memori
  lama masih terbaca, perlu bukti hidup lain). Bila ikon match TIDAK muncul saat bertanding: lihat `match:` (file=1 tetapi InMatch=0 = bacaan pemegang bola gagal).

- 2026-12-18 (0.1.18, permintaan pengguna: rampingkan proyek): terukur dari zip repo yang diunggah. (1) Folder `StreetV3-Android-main/` di dalam repo = salinan lama versi 0.1.0 (322 file, 25 MB);
  tidak ada satu pun file yang hanya ada di sana, 15 file yang beda semuanya versi lebih lama dari root. Penyebab: zip repo diekstrak ke folder induk (ekstrak.yml hanya `unzip -o`, tidak menghapus).
  (2) Folder `StreetV3/` = salinan lama CATATAN_BUG, ROADMAP, native/input.cpp (lebih lama dari root), native/audio.cpp (sama dengan root). (3) 11 gambar `xc_*.png` tidak disebut di kode
  mana pun (daftar seni touch.cpp hanya memuat xc_a, xc_b, xc_x, xc_y, xc_dpad); total 137 KB. Daftar hapus lengkap ada di HAPUS.txt; penghapusan harus manual di GitHub karena workflow tidak menghapus.
  Tidak diubah (sengaja): aset lain (semua ada di daftar seni touch.cpp atau dipakai menu.cpp), `tools/ref` (6,6 MB, bahan skrip pembuat gambar, bukan bagian APK), `default.xbe.enc` (wajib),
  stub src/game (masih dipanggil), `.github/`. Belum dikompilasi/diuji; perubahan kode: tidak ada (hanya aset dan dokumen).

- 2026-12-18 (permintaan pengguna: penghapusan otomatis): `.github/workflows/ekstrak.yml` baru (diberikan terpisah, TIDAK ada di StreetV3.zip karena token workflow tidak boleh mengubah workflow; pengguna menempelkannya manual
  lewat GitHub: .github/workflows/ekstrak.yml, ikon pensil). Setelah `unzip` ia membaca HAPUS.txt dan menghapus baris berformat `HAPUS: <path>`; path dilindungi/tidak valid dilewati (kosong, `.`, `/...`, memuat `..`, `.git*`, .github,
  src, native, app, sdk, tools, config, gradle*, build.gradle, settings.gradle, CMakeLists.txt, default.xbe.enc). Terukur di sandbox (git repo tiruan): 13 path terhapus, isi 37,0 MB menjadi 11,8 MB; path terlarang dilewati; YAML terbaca.
  Belum pernah dijalankan di GitHub Actions. Format HAPUS.txt berubah: hanya baris `HAPUS: ` yang diproses; tulis ulang HAPUS.txt tiap perampingan berikutnya.

- 2026-12-19 (0.1.19, permintaan pengguna: tombol bawaan sama dengan screenshot, ukuran dan posisi): TERUKUR dari 3 screenshot 2400x1080 (perkiraan piksel dari gambar, bukan dari layout.toml):
  match: stik kiri (350,793) r195 -> 0.1458/0.7343/0.1806; Turbo (540,440) r78 -> 0.225/0.4074/0.0722 (sebelumnya kanan, 0.775/0.5); A/X/Y(B)/stik SKILL sudah sama, hanya jari-jari A B X Y 0.087 -> 0.0815;
  tombol atas r 0.05 -> 0.0463. menu: D-pad (422,775) -> g_menu x 0.3907 y 0.7176 skala 1.08; berlian tengah (2098,710) langkah 157 px -> x 0.2796 y 0.6574 skala 1.21 (skala dari kFeDpadStep/kFeDiamondStep, DUGAAN +-5%).
  layout.toml lama tetap menang: tekan RESET di Edit Layout. Belum dikompilasi, belum diuji di HP.
  BELUM SELESAI: Options di menu PAUSE dalam match masih memakai tampilan match. FrontScene() stub Off, PauseDepth() 0, FeMenuShown() false, dan u8[m+0x169] (MatchPaused) belum pernah terbukti true.
  Options dari menu utama sudah memakai D-pad (bukan match). Perlu log `jeda:` / `match:` dari hud_diag.log saat di pause->Options, atau analisis XBE untuk flag pause yang benar.

- 2026-12-19 (0.1.20, permintaan pengguna: ganti ikon; cek posisi pause supaya tombol menu, bukan tombol match). TERUKUR dari hud_diag.log 0.1.19 (357 dtk, m=1 sejak 107 dtk):
  (1) `jeda: v2 paused=0` hanya satu baris, tidak pernah berubah, walau Start ditekan di 319,35, 320,28, 324,19 dtk. Jadi u8[[[0x46701C]+8]+0x169] BUKAN flag pause lokal (terbukti salah, bukan lagi dugaan).
  (2) Tiap Start yang membuka pause diikuti `read ovl.viv pos=8889088 len=152` lalu `len=61471` (319,42 dan 324,25 dtk) dan bacaan anims.viv; Start kedua (320,28, menutup) tidak membaca file. Enviro.ast tetap dibaca selama pause, `bola:` pemegang=0 dan audio game turun ke 0.023 (mulai 333 dtk) sepanjang pause kedua.
  Perbaikan: text_patch.cpp (kernel::PatchRead dipanggil SDK pada tiap pembacaan, tanpa syarat HUD LOG) memanggil game::NotePauseOverlay bila nama berakhir ovl.viv dan pos == 8889088; possession_log.cpp menyimpan g_pause_open (buka = itu; tutup = Start, A pada baris Resume tanpa kursor digeser, ldscreen.viv/Enviro.ast baru).
  A/B/atas/bawah dilacak lewat PauseObservePad (input.cpp, port 0): A pada baris lain = submenu (PauseDepth 1+), B turun satu tingkat. MatchPaused() kini true saat g_pause_open, jadi touch.cpp WantMatch() memilih tampilan menu (g_menu: D-pad, A B X Y).
  DUGAAN, belum diuji di HP: (a) B di tingkat atas TIDAK menutup pause (bila ternyata menutup, tampilan menu bertahan sampai Start); (b) "baris Resume = baris pertama dan kursor awal" (bila A pada Resume tidak menutup tampilan, tekan Start); (c) ovl.viv@8889088 hanya dibaca untuk menu pause (Trick Book/Options memakai halaman lain, mungkin membaca ovl.viv di posisi lain; tidak mempengaruhi karena submenu tetap dalam keadaan pause).
  Bila masih salah: kirim hud_diag.log baru, lihat baris `jeda: v3 menu_pause=..` dan `pad:` di sekitarnya.
  Ikon: app/src/main/res/drawable-nodpi/ic_launcher_art.png (latar buram), ic_launcher_fg.png (gambar 70% kanvas, tampak utuh di mask bulat/squircle), mipmap-*/ic_launcher.png (cadangan). Terukur: g++ -fsyntax-only lolos untuk possession_log.cpp, match_state.cpp, text_patch.cpp; input.cpp dan touch.cpp tidak bisa dikompilasi di sini (tanpa SDL3). Belum dibuild/diuji di HP.


- 2026-12-19 (0.1.21, permintaan pengguna 1 dari 4: posisi Turbo): dari screenshot 2400x1080, tombol Turbo (lt, y 0.2148, r 0.0722)
  menimpa angka skor dan bar turbo HUD (HUD sampai y ~0.24). Terukur dari screenshot: bawah angka skor sekitar y 258 px. Perubahan:
  native/touch.cpp kMatch lt y 0.2148 -> 0.34 (tepi atas tombol ~289 px, jarak ~30 px dari scoreboard); kMatchVersion 15 dengan migrasi:
  layout.toml lama yang lt-nya masih di (0.1392, 0.2148) ikut pindah, posisi buatan pengguna tidak disentuh. src/common/version.h 0.1.21, CHANGELOG.md.
  Belum dikompilasi (tanpa SDL/NDK), belum diuji di HP. Tugas berikutnya: 2 (getar), 3 (hapus SKIP MOVIES dan GRAPHICS CUSTOM), 4 (tombol L R L2 R2 L3 R3 + 2 analog di menu).

- 2026-12-19 (0.1.22, permintaan pengguna 2 dari 4: setelan getar): game mengirim getar lewat input::Rumble (native/input.cpp) ke motor HP
  lewat NbaStreetV3Activity.vibrate bila tidak ada stik fisik di port 0. Terukur dari kode: amplitudo = max(kiri,kanan)/257 dikirim apa adanya.
  Perubahan: Options::vibration (0 OFF, 1 VERY LIGHT = bawaan, 2 LIGHT, 3 MEDIUM, 4 STRONG; disimpan `vibration` di nbastreetv3.toml) dan
  game::VibrationPercent() (0, 12, 30, 60, 100 persen). Rumble menskalakan amplitudo (minimal 1); OFF menghentikan getar. Baris VIBRATION
  di GENERAL (menu.cpp, dua daftar baris), terjemahan Indonesia (translations.cpp). Stik fisik tidak diskalakan.
  Terukur: options.h lolos g++ -fsyntax-only. Belum dikompilasi penuh (tanpa SDL/NDK), belum diuji di HP.
  DUGAAN: HP tanpa kontrol amplitudo (hasAmplitudeControl false) memakai amplitudo bawaan, jadi tingkat tidak berpengaruh kecuali OFF.
  DUGAAN: VIBRATION di menu kontrol game harus ON (game hanya mengirim getar saat itu ON); belum dicek nilai bawaannya di game.

- 2026-12-19 (0.1.23, permintaan pengguna 3 dari 4: hapus SKIP MOVIES dan grafik CUSTOM): terukur dengan grep: `skip_movies` hanya dipakai
  menu.cpp, game_info.cpp, options.h (tidak ada kode game yang membacanya, jadi baris itu memang tidak berefek); CUSTOM grafik dipakai
  options.h (CustomQuality, SeedCustom, gfx_*), menu.cpp (baris kGfx*, kGraphicsCustomRows), game_info.cpp (9 binding gfx_*), translations.cpp.
  Semuanya dihapus; fungsi BloomOn, ShadowsOn, ReflectionsOn, WaterDropsOn, TextureDetailSkip, AnisoMode, SecondaryFull, TextureFull,
  QualityFxaa kini hanya membaca level lewat game::Quality(). Angka kualitas > 5 (6 = CUSTOM lama) dibaca ORIGINAL (2), yaitu nilai awal
  CUSTOM. THEME CUSTOM (kontrol sentuh) sengaja tidak disentuh: dibaca sebagai "grafik Custom" = GRAPHICS QUALITY. Bila yang dimaksud juga theme, bilang.
  Terukur: options.h lolos g++ -fsyntax-only; grep tidak menemukan sisa gfx_/skip_movies/CustomQuality/SeedCustom/kQualityCustom di src, native.
  Belum dikompilasi penuh (tanpa SDL/NDK/ImGui), belum diuji di HP.

- 2026-12-19 (0.1.24, permintaan pengguna 4 dari 4: L R L2 R2 L3 R3 dan 2 analog di tombol menu, hidden bawaan): terukur dari kode: tempat
  lt, rt, white, black, l3, r3, stick, rstick sudah ada di kRacing (layout menu) dan hidden, tetapi tidak pernah tampil di menu
  (XboxOnly menolak white/black bila g_xbox false; SceneShown Menu/Sub hanya D-pad dan A B X Y; DrawStick dan FingerDown menolak stik di adegan
  menu; halaman D-PAD editor hanya menampilkan D-pad dan A B X Y). Perubahan native/touch.cpp: MenuExtra, MenuExtraOrStick, MenuExtraOn;
  ButtonShown/SceneShown/Adjustable; DrawStick dan FingerDown memperbolehkan stik di adegan Menu/Sub (bila di-unhide, look menu); halaman D-PAD editor
  kini memakai layout menu (EditDown: SetEditLook saat ganti halaman), menampilkan, memilih, menggeser, mengubah ukuran, HIDE/SHOW dan RESET tombol
  ini; label LT/RT/BLACK/WHITE jadi L2/R2/R/L; FeLabel tidak membuat pil trigger di halaman D-PAD; kRacing: R2, R digeser ke x 0.74, stik ke
  (0.36, 0.76) dan (0.64, 0.76) r 0.15; migrasi `menu_extras_version` memindahkan hanya yang masih hidden.
  Pemetaan (DUGAAN dari catatan 6a, bukan diukur): L = White, R = Black, L2 = LT, R2 = RT, L3/R3 = klik stik.
  Belum dikompilasi (tanpa SDL/NDK/ImGui; hanya cek keseimbangan kurung), belum diuji di HP. Perlu dicek di HP: halaman D-PAD tampil dan SHOW
  bekerja, tombol muncul di menu depan/submenu/pause, stik menggerakkan menu, tombol match tidak berubah, layout.toml lama tidak rusak.

- 2026-12-19 (0.1.25 Beta): tempat bawaan menu: D-pad skala 0.81, A B X Y skala 1.466 dengan jarak dirapatkan (kFeDiamondTight 0.8) di native/touch.cpp. Belum dikompilasi (butuh SDL3) dan belum diuji di HP.

- 2026-12-19 (0.1.26 Beta, tahap 1): layar awal StreetScreen + LANJUT/IMPOR GAME; native menunggu nativeStartGame (native/main.cpp: WaitForStartButton). Belum dikompilasi dan belum diuji di HP. DUGAAN yang perlu dicek: (a) fokus D-pad/controller pada tombol utama, (b) layar tidak muncul dua kali saat app kembali dari pengaturan, (c) banner update muncul saat respons GitHub datang setelah layar tampil. Belum diubah (tahap 2): dialog akses penyimpanan, progres/batal/gagal impor, GameImporter, "data game salah".
- 2026-12-19 (0.1.27 Beta, tahap 2): semua dialog dipindah ke StreetScreen (progres impor, batal, gagal, selesai, akses, update, kredit, laporan bug/macet). DIHAPUS: StreetDialog.java, GlassDialog.java, assets/street/{bg_import,bg_message,bg_street,dlg_access_id}.jpg, import_fill.png, tools/{street_art,message_art,import_art}.py (hapus manual di repo bila zip ditimpa). Belum dikompilasi dan belum diuji di HP. DUGAAN yang perlu dicek: (a) bilah progres bergerak dan BATAL lalu Lanjutkan Impor kembali ke halaman progres, (b) dialog macet menutup sendiri saat game pulih (stuckDialog.dismiss), (c) layar penuh StreetScreen menutupi game saat dialog di dalam game (kredit, cek update), (d) tombol copy path lama hilang (path kini hanya teks). Belum diubah: kotak pesan native "The game failed to start" (native/main.cpp, SDL) masih bawaan sistem.
- 2026-12-19 (0.1.28 Beta): host::Message (native/update.cpp, host.h) memanggil NbaStreetV3Activity.showNativeMessage dan menunggu nativeMessageAnswered; dipakai main.cpp (gagal start) dan game_files.cpp AskOtherRelease (Android; PC tetap SDL). Belum dikompilasi dan belum diuji di HP. DUGAAN: thread game menunggu jawaban dengan benar, jawaban Ya/Tidak tidak terbalik (AskOtherRelease memanggil dengan urutan Tidak, Ya lalu membalik hasil), tombol SALIN menyalin path.

- 0.2.8: perkecil ukuran (gambar saja). TERUKUR: theme_example 2,13 MB -> 0,59 MB (lossy, JPEG 82); PNG lain lossless. Belum di-build/diuji di HP. Lanjutan: ROADMAP_OPTIMASI.md. Tidak ada file dihapus.
- 0.2.9: tools/ref dihapus lewat HAPUS.txt (persetujuan pengguna). Skrip art di tools/ butuh folder itu dikembalikan dari cadangan sebelum dijalankan. Belum di-build.
- 0.2.10: U3, PNG assets/touch dikuantisasi 256 warna (lossy); tombol kaca transparan dibiarkan asli karena banding. Belum di-build; tampilan belum dicek di HP.
- 0.2.11: U4, set_bg, set_parts (DrawPlate tanpa pemanggil), bg_import, import_fill, dlg_access_id dihapus; entri g_art dibuang dari native/touch.cpp. Belum di-build.
