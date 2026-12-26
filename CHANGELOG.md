## 2.0.7 (belum dikompilasi, belum diuji di HP)

- APK diperkecil: `libmain.so` dikompres di dalam APK dan opsi linker penghemat ukuran. Ukuran terpasang di HP bertambah.

## 0.2.12 (belum dikompilasi, belum diuji di HP)

- Engine PrdnXBE (dari Street2-Android): CREDITS menampilkan ENGINE = PrdnXBE.
- GPU Mali: warna pixel combiner dihitung 16-bit.
- Di latar belakang, semua thread game berhenti dan timer diperlambat.
- Pengaturan: tab MORE GAMES (daftar dari `more_games.json`). Tab TOUCH CONTROLS jadi CONTROLS.

## 0.2.11

- Hapus 5 gambar yang tidak digambar di game.

## 0.2.10

- PNG kontrol sentuh yang tidak transparan diperkecil (256 warna).

## 0.2.9

- `tools/ref/` dikeluarkan dari repo (tidak memengaruhi APK).

## 0.2.8

- Ukuran aset diperkecil: 3 gambar contoh tema dikompres ulang (JPEG 82), beberapa PNG dioptimasi tanpa mengubah piksel.

## 0.2.7

- Pengaturan tab **CHEATS** diaktifkan dengan tampilan, keypad kode angka, dan tautan Telegram (`https://t.me/PrdnID`) yang diambil dari `Street2-Android`.
- Menambahkan 3 cheat NBA Street V3 terverifikasi di `default.xbe` (`d7676ac8...`): **GAMEBREAKER PENUH (TIM)**, **GAMEBREAKER LAWAN 0**, dan **UNLOCK ALL (ITEM/KATALOG)**.
- Status pembukaan kode (`cheat_code_ok`) dan opsi `cheat_gamebreaker`, `cheat_gb_no_opp`, serta `cheat_unlock_all` disimpan di `nbastreetv3.toml`.

## 0.2.6

- Perbaikan kotak hitam transparan selebar 4:3 di tengah layar saat pertandingan (FULL SCREEN): kuad layar penuh yang digambar lewat program vertex dengan koordinat mentah bukan piksel (mis. 0..1) dianggap draw kecil di dalam bingkai lalu dimampatkan utuh ke tengah. Draw program vertex dengan lebar x mentah di bawah 8 px kini tidak diputuskan per draw dan memakai aturan per vertex (tepi tetap menutupi bingkai).
- HUD LOG: baris `menuz:` memuat `rawx=[min..max]` dan `why=5` untuk draw jenis ini.

## 0.2.5

- Perbaikan widescreen menu (judul "MAIN MENU", "Help"): keputusan pemampatan HUD per draw kini juga berlaku untuk draw dengan program vertex, yang dipakai semua draw menu (sebelumnya hanya fixed-function, jadi perbaikan 0.2.4 tidak pernah jalan). Draw yang menjangkau kedua tepi tetap penuh, draw lain dimampatkan utuh.
- GPU lebih ringan: di bawah GRAPHICS QUALITY MAX tap kotak glow/blur dibatasi 3x3, dan blit akhir tidak lagi melakukan clear bila gambar menutup seluruh layar.
- Video intro (EA SPORTS BIG, THX, dll.) tidak lagi dimampatkan ke kotak 4:3 di tengah saat FULL SCREEN: draw video (tekstur YUY2/UYVY) dan draw yang posisi mentahnya di luar bingkai tidak diputuskan per draw dan memakai aturan lama.
- HUD LOG: baris `menuz:` kini juga ditulis saat pertandingan.
- Layar awal: selama ada update yang belum dipasang, hanya banner UPDATE yang tampil; pengumuman dari `notice.json` baru muncul bila tidak ada update. Sebelumnya pengumuman aktif menggantikan banner update, jadi update yang sudah ada tidak terlihat (NbaStreetV3Activity.wantedBanner/showStart).
- Label "(Beta)" dihapus dari versi di panel pengaturan: kini tampil "v0.2.5".
- Memuat juga 0.2.4 di bawah.

## 0.2.4 (Beta, belum dirilis, nomor tetap atas permintaan pengguna)

- Perbaikan widescreen menu: judul "MAIN MENU", gambar ring/bola, "Help" di bar bawah, dan "SP" di layar CONGRATULATIONS tidak lagi melebar di FULL SCREEN. Penyebab: pengecualian tepi pemampatan HUD berlaku per vertex, jadi quad yang memanjang sampai tepi kanan bingkai hanya terpampat sisi kirinya. Kini draw yang menjangkau KEDUA tepi (latar, fade) dibiarkan utuh dan draw lain dimampatkan utuh (fixed-function ortografis dan XYZRHW; program vertex tetap aturan lama).
- HUD LOG: baris `menuk:` kini benar-benar keluar (sebelumnya terkunci di `hudlog::On()` yang selalu false di build resmi) dan ada baris baru `menuz:` (keputusan pemampatan, rentang x/w, tekstur) untuk mencari draw menu yang masih melebar.
- HUD LOG menulis baris `menuk:` untuk draw menu di target 4:3 yang kena pemampatan HUD (stride, tekstur, 4 vertex pertama), untuk diagnosis bila masih ada teks yang melebar.
- Layar awal: judul kapital "NBA STREET V3 (USA)" dan deskripsi baru (recomp tidak resmi oleh Prdn. Team, tidak berafiliasi dengan EA/NBA, gunakan disc resmi milikmu, tanpa file game).
- Layar awal (game sudah terpasang): plat path dengan tombol SALIN dihapus; tanpa game plat itu tetap tampil.
- Banner "UPDATE TERSEDIA" menampilkan daftar perubahan dari catatan rilis GitHub (maks 5 baris); tanpa daftar, kalimat lama.
- Banner layar awal kini bisa memuat pengumuman bebas (mis. voting di Telegram): teks, tulisan tombol, dan tautan dibaca dari `notice.json` di root repo GitHub, jadi bisa diganti tanpa build ulang. Pengumuman aktif didahulukan dari banner "UPDATE TERSEDIA"; matikan dengan `"aktif": false`.
- Memuat juga 0.2.2 dan 0.2.1 di bawah.

## 0.2.2 (Beta, belum dirilis)

- Menu (Main Menu, submenu, dll.) tidak lagi ketarik melebar di FULL SCREEN: pemampatan HUD ke bentuk 4:3 kini berlaku di luar pertandingan juga. Latar penuh, fade, dan video yang menyentuh tepi bingkai tetap memenuhi layar.
- GPU LOG (mode developer) jauh lebih rinci untuk mencari sumber beban GPU, nomor versi tetap 0.2.2:
  - `pass.top1..8` / `pass.all`: waktu GPU tiap rendering (pass) beserta isinya: jumlah draw, blend, tanpa depth, alpha test, indeks, dan batas atas overdraw (`fill`). Tiap 5 detik; daftar lengkap sekali semenit.
  - `pass.kinds` (biaya per ukuran target pada frame itu) dan `pass.avg` (rata-rata semua sampel), plus blit akhir dan UI sentuh sebagai entri `present`.
  - `gpu_ms:` tiap 0,5 detik: waktu GPU min/rata-rata/maks per frame, jumlah frame di atas 16,7 ms dan 25 ms, dan komposisi draw per frame.
  - `hitch:` pipeline, shader, dan tekstur baru, serta waktu menunggu GPU. `clock:` clock dan suhu GPU (bila sysfs mengizinkan), supaya beban naik karena throttling bisa dibedakan dari kerja bertambah.
  - `device:` dan `layar:` sekali di awal. Batas file log naik ke 8 MB.
- Memuat juga 0.2.1 di bawah.

## 0.2.1 (Beta, belum dirilis)

- Perbaikan widescreen: scoreboard dan HUD pertandingan tidak lagi ketarik melebar di FULL SCREEN. Pemampatan HUD ke bentuk 4:3 sebelumnya tidak pernah mengenai HUD karena mensyaratkan draw tanpa depth, padahal HUD game ini digambar dengan depth. Kini syarat itu dibuang; lapangan tetap lebar, HUD memampat ke tengah seperti di mode 4:3. Bentuk HUD tetap bisa disetel lewat `hud_aspect` di layout.toml (bawaan 1.3333).
- hud_diag.log: baris `hudk:` kini memuat `ext1=` (draw yang kena pemampatan) dan `dgn_depth=` (draw dengan depth test/write).

## 0.2.0 (Beta, belum dirilis)

- Api di tombol B menyala begitu meter Gamebreaker tim kamu penuh, tanpa perlu menekan kombo dulu. Meter kini dibaca tiap bacaan pad (sebelumnya hanya saat B ditekan atau digambar), sehingga status siap dan log `gamebreaker:` selalu mengikuti meter.
- Bila tim atau meter sesaat tak terbaca (pergantian adegan, bola lepas), status siap terakhir dipertahankan paling lama 1,5 detik, jadi api tidak berkedip dan kombo B tidak terlepas. Meter yang terbaca belum penuh tetap langsung memadamkan api.

- Perbaikan Gamebreaker: B (kombo B + LT + RT) dan api di B membaca meter tim yang salah (tim lawan), jadi tidak aktif saat meter kamu penuh. Kini tim pengguna dihitung dari tabel penetapan kontroler game (kebalikan tabel[slot], cara yang sama dengan rumus pause game), bukan dari nomor pemain.
- hud_diag.log: baris `gamebreaker: v2 siap=.. timku=.. meter0=.. meter1=..` menulis meter kedua tim tiap ada perubahan.

- Tombol B menyala berapi-api selama Gamebreaker siap: halo oranye berdenyut, lidah api tiga lapis (merah, oranye, kuning) yang bergoyang dan menjulang ke atas, bunga api yang naik, serta cincin panas di atas gambar tombol. Api padam saat meter belum penuh, saat bertahan, dan di luar pertandingan. Digambar dengan ImGui saja, tanpa aset baru.
- Memuat juga 0.1.31 di bawah (B = kombo Gamebreaker), yang belum sempat dirilis.

## 0.1.31 (Beta, belum dirilis)

- Gamebreaker cukup tekan B: saat meter Gamebreaker tim kamu penuh, tombol B (di layar sentuh maupun B pad fisik) otomatis menjadi kombo Gamebreaker B + LT + RT; saat meter belum penuh, B tetap shoot/dunk seperti biasa. Hanya berlaku saat menyerang di dalam pertandingan dan bila aturan Gamebreaker menyala (mode "No Gamebreakers" tidak terpengaruh).
- Meter dibaca langsung dari memori game (alamat terukur di default.xbe): float [[[0x44CE58]+0x18+tim*4]+0xC] >= 50000. Log hud_diag.log menulis baris `gamebreaker: v1 siap=... tim=... meter=...` tiap status berubah.

## 0.1.30 (Beta, belum dirilis)

- Layar awal: judul di atas kini "NBA Street V3 (USA)"; deskripsi tinggal "Unofficial Recomp by PRDN Studios" (baris nama game di deskripsi dihapus); path game dan SALIN tetap.
- Rilis otomatis: .github/workflows/build.yml membaca versi dari src/common/version.h, membangun APK dengan versi itu (-PversionName, -PgithubRepo=PrdnID/NSV3-Android), lalu membuat rilis v<versi> di https://github.com/PrdnID/NSV3-Android bila belum ada, berisi NbaStreetV3.apk dan catatan dari CHANGELOG.md.

## 0.1.29 (Beta, belum dirilis)

- Layar awal: tombol utama LANJUT (dan IMPOR GAME) dibesarkan: tulisan 20 -> 30, ikon 26 -> 36, tinggi tombol 62 -> 82.
- Deskripsi layar awal diganti: "NBA Street V3 (USA)" / "Unofficial Recomp by PRDN Studios", lalu path folder game di plat dengan tombol SALIN (kini juga tampil saat game sudah ada, bukan hanya saat game belum ada).
- Link update: cek pembaruan dan tombol UNDUH di banner kini memakai https://github.com/PrdnID/NSV3-Android (bawaan app/build.gradle: defaultGithubRepo; workflow rilis tetap bisa menimpanya lewat -PgithubRepo).

## 0.1.28 (Beta, belum dirilis)

- Pesan dari sisi native (game gagal dimulai; rilis game berbeda dari build, Ya/Tidak) tidak lagi memakai kotak sistem: tampil di skin StreetScreen yang sama (native/update.cpp: host::Message, Activity: showNativeMessage). Pilihan aman (Tidak) jadi tombol utama.
- Path folder game kini di plat gelap dengan tombol SALIN (layar awal tanpa game dan layar akses penyimpanan).

## 0.1.27 (Beta, belum dirilis)

- Semua layar di luar game kini satu skin (StreetScreen, gaya screenshot layar awal): progres impor dengan bilah dan persen, konfirmasi BATAL (Batalkan impor? / Lanjutkan Impor), impor gagal, impor selesai, bukan disc image Xbox (data game salah), akses penyimpanan, update tersedia, tidak ada update, kredit, tawaran laporan bug dan game macet.
- Setelah impor berhasil, layar awal kembali dengan tombol LANJUT (game tidak lagi mulai sendiri).
- Dihapus: StreetDialog, GlassDialog, gambar lama bg_import/bg_message/bg_street/dlg_access_id/import_fill, skrip tools/street_art.py, message_art.py, import_art.py.

## 0.1.26 (Beta, belum dirilis)

- Layar awal baru bergaya screenshot (StreetScreen.java): artwork lapangan penuh, judul NBA Street V3, keterangan port, tombol GITHUB (github.com/PrdnID) dan DONASI (sociabuzz.com/prdnid), banner UPDATE TERSEDIA dengan tombol UNDUH. Tombol utama LANJUT memulai game; native kini menunggu tombol itu (nativeStartGame). Tanpa file game, layar yang sama menampilkan "Letakkan file game (Region) di <folder>" dan tombol utamanya IMPOR GAME.
- Tahap 1 dari 2. Tahap 2: layar impor (progres), batalkan impor, gagal impor, data game salah, dan akses penyimpanan dipindah ke StreetScreen; StreetDialog dan GlassDialog dihapus.

## 0.1.25 (Beta, belum dirilis)

- Tempat dan ukuran bawaan D-pad dan A B X Y menu disamakan dengan screenshot pengguna: D-pad lebih kecil (skala 1.08 -> 0.81), A B X Y sedikit lebih besar (1.21 -> 1.466) dengan jarak antar tombol dirapatkan (x0.8). Tengah keduanya tidak berubah. Layout tersimpan yang masih di tempat bawaan lama ikut pindah; yang sudah kamu atur sendiri tidak diubah (RESET di halaman D-PAD memakai yang baru).

## 0.1.24 (Beta, belum dirilis)

- Layout menu (di luar match) kini punya tombol L, R, L2, R2, L3, R3 dan dua stik analog. Semuanya tersembunyi dari bawaan. Untuk memunculkan: Edit Layout, halaman D-PAD, ketuk tombolnya (tampil samar), tekan SHOW; geser dan ubah ukuran seperti tombol lain. Setelah tampil, ada di menu depan, submenu, menu pause, dan layar logo NBA. L dan R memakai tombol White dan Black, L2 dan R2 memakai LT dan RT, L3 dan R3 klik stik; stik kiri dan kanan bekerja di menu.
- Nama tombol di editor dan pengaturan: LT menjadi L2, RT menjadi R2, WHITE menjadi L, BLACK menjadi R. Tombol Turbo di match tidak berubah (tetap tempat L2 di layout match).
- Tempat bawaan baru (hanya untuk RESET atau yang belum pernah dipakai): R2 dan R digeser ke x 0.74 supaya tidak menimpa SELECT/START/gerigi; stik di tengah bawah. Tombol RESET di halaman D-PAD mengembalikan juga tombol dan stik ini ke hidden.
- Halaman D-PAD Edit Layout kini mengedit layout menu, halaman ANALOG layout match (ganti halaman memindahkan tampilan editor).

## 0.1.23 (Beta, belum dirilis)

- Baris SKIP MOVIES dihapus dari GENERAL, beserta pengaturan `skip_movies` (tidak ada kode lain yang memakainya).
- Pilihan CUSTOM di GRAPHICS QUALITY dihapus beserta semua barisnya (BLOOM, SHADOWS, REFLECTIONS, WATER DROPS, EFFECT DETAIL, TEXTURE DETAIL, TEXTURE COLOR, ANISOTROPIC FILTER, ANTI-ALIASING) dan pengaturan `gfx_*`. Sisa pilihan: LOW, MEDIUM, HIGH, ULTRA, MAX, ORIGINAL. Pengaturan lama CUSTOM dibaca sebagai ORIGINAL. THEME CUSTOM di TOUCH CONTROLS tidak berubah.

## 0.1.22 (Beta, belum dirilis)

- Pengaturan baru GENERAL > VIBRATION: OFF, VERY LIGHT (bawaan), LIGHT, MEDIUM, STRONG. Mengatur kekuatan getar motor HP saat game bergetar (kontrol sentuh); getar sangat pelan jadi bawaan. Getar stik fisik yang tercolok tidak berubah. Opsi VIBRATION di menu kontrol game sendiri tetap harus ON agar game mengirim getar.

## 0.1.21 (Beta, belum dirilis)

- Tombol Turbo di pertandingan dipindah ke bawah scoreboard (sebelumnya menimpa skor dan bar turbo HUD). Layout.toml lama yang Turbo-nya masih di tempat bawaan lama ikut pindah otomatis; posisi yang sudah kamu atur sendiri tidak diubah (RESET di Edit Layout juga memakai posisi baru).

## 0.1.20 (Beta, belum dirilis)

- Ikon aplikasi diganti dengan gambar STREET V3 dari pengguna (adaptive icon: gambar utuh di zona aman, latar buram dari gambar yang sama; PNG lama di mipmap-* ikut diganti).
- Koreksi: menu PAUSE di dalam pertandingan (Resume Game, Trick Book, Options, dst.) kini memakai tombol menu (D-pad, A B X Y), bukan tombol match. Pause dikenali dari game membuka overlay pause (ovl.viv), karena flag pause lama tidak pernah berubah. Start menutup menu pause.
- hud_diag.log mencatat baris `jeda: v3 menu_pause=.. sebab=..` tiap pause dibuka atau ditutup.

## 0.1.19 (Beta, belum dirilis)

- Tata letak bawaan disamakan dengan screenshot pengguna (2400x1080): match (stik kiri, Turbo di kiri atas stik, Steal/Block/Switch, stik SKILL, tiga tombol atas) dan menu (D-pad, berlian A B X Y). Pengguna yang sudah punya layout.toml perlu menekan RESET di Edit Layout.

## 0.1.18 (Beta, belum dirilis)

- Perampingan: 11 gambar sentuh yang tidak dipakai (xc_back, xc_start, xc_logo, xc_lt, xc_rt, xc_black, xc_white, xc_ls_ring, xc_ls_knob, xc_rs_ring, xc_rs_knob) dibuang dari aset APK. Tidak ada perubahan perilaku.

## 0.1.17 (Beta, belum dirilis)

- Koreksi: ikon dan tombol tampilan match (stik, Turbo, Block, Steal, Switch, dll.) muncul di menu dan layar lain di luar pertandingan. Kini tampilan match hanya dipakai saat pertandingan benar-benar berjalan (status pertandingan di game terbaca), bukan hanya karena file pertandingan pernah dibuka.
- Pilihan MATCH LAYOUT ON dibuang (memaksa tampilan match di semua layar); hanya AUTO dan OFF. Pilihan tersimpan ON dibaca sebagai AUTO.
- hud_diag.log mencatat baris `match:` setiap InMatch() berubah (untuk diagnosis).

## 0.1.16 (Beta, belum dirilis)

- COLOR STYLE tinggal empat pilihan: ORIGINAL, REALISTIC, MODERN, VIVID. SMOOTH, FILM, dan COLORFUL dihapus. VIVID baru: MODERN dengan saturasi dan vibrance lebih tinggi. Pilihan lama SMOOTH, FILM, atau COLORFUL yang tersimpan dibaca sebagai ORIGINAL; REALISTIC dan MODERN tetap sama.

## 0.1.15 (Beta, belum dirilis)

- Baris BRIGHTNESS dihapus dari menu GRAPHICS (halaman biasa dan CUSTOM). COLOR STYLE tidak berubah. Nilai "brightness" lama di nbastreetv3.toml diabaikan.

## 0.1.14 (Beta, belum dirilis)

- Koreksi: menu pause masih menampilkan kontrol match (stik, Turbo, Block, Steal, Switch). Menu pause kini dikenali dari adegan menu game (Sub/Menu) sehingga memakai D-pad dan A B X Y menu.

## 0.1.13 (Beta, belum dirilis)

- Koreksi: di layar tanpa adegan khusus di luar match (mis. logo NBA) D-pad dan A B X Y muncul di tempat layout bawaan yang tidak bisa diatur di mana pun. Kini semua layar di luar match memakai tempat menu yang diatur di Edit Layout halaman D-PAD.

## 0.1.12 (Beta, belum dirilis)

- Koreksi 0.1.11: D-pad grafiti lama dan A B X Y berwarna masih tampil di layar logo dan layar lain di luar match. Kini D-pad dan A B X Y memakai gambar Xbox Classic di semua layar di luar match (logo, menu, submenu, pause, Edit Layout). Gerigi, START, SELECT tetap white line. Match tetap white line attack/defense.

## 0.1.11 (Beta, belum dirilis)

- Tema WHITE LINE kini punya 3 jenis gambar: match attack, match defense, dan menu. Gambar menu = Xbox Classic (D-pad utuh dan A B X Y) di menu, submenu, dan pause. Gerigi, START, SELECT tetap white line. CUSTOM tetap memakai gambar pengguna.

## 0.1.10 (Beta, belum dirilis)

- Tema XBOX CLASSIC dihapus. Pilihan tema tinggal WHITE LINE (yang dipakai sekarang) dan CUSTOM; START, BACK, dan gerigi memakai skin white line. Pilihan tersimpan lama "xbox_classic" dibaca sebagai WHITE LINE.
- Menu pause dan semua submenunya (Controller Layout, Options, dst.) kini memakai tampilan menu: D-pad dan A B X Y, bukan kontrol match.
- Edit Layout, halaman D-PAD: mengatur posisi dan ukuran D-pad serta A B X Y yang tampil di menu dan pause.

## 0.1.9 (Beta, belum dirilis)

- Koreksi 0.1.8: skin XBOX CLASSIC dan tombol bawaan (D-pad, A X Y B, START, BACK, logo Xbox) hanya berlaku di luar match: menu, pause, submenu, dll. Saat match, tata letak dan skin match yang lama dipakai lagi (stik kiri, stik SKILL, A B X Y busur, turbo, START, BACK, gerigi; tanpa D-pad).
- Tata letak match tersimpan di HP direset sekali ke bawaan lama yang dipulihkan.

## 0.1.8 (Beta, belum dirilis)

- Skin baru XBOX CLASSIC (dari gambar pengguna) jadi tema bawaan untuk semua tombol sentuh: A, B, X, Y, WHITE, BLACK, BACK, START, D-pad utuh, stik kiri dan kanan, LT, RT, dan logo Xbox sebagai tombol pengaturan (roda gigi). Baris THEME punya pilihan XBOX CLASSIC / WHITE LINE / CUSTOM; tata letak lama yang menyimpan WHITE LINE pindah ke XBOX CLASSIC sekali.
- Bawaan yang tampil hanya D-pad, A X Y B, START dan BACK (di match dan di menu), ditambah logo Xbox. LT, RT, BLACK, WHITE dan kedua stik tersembunyi; Edit Layout menampilkan semuanya (pilih tombol lalu HIDE/SHOW, seret, atau + / -). Tata letak match yang tersimpan sebelum ini diganti satu kali oleh bawaan baru.
- Turbo (LT) di match memakai garis LT yang berubah kuning lalu merah menurut tingkatnya.

## 0.1.7 (Beta, belum dirilis)

- Di luar match tombol sentuh disederhanakan: hanya D-pad dan A B X Y dengan skin white line yang sama dengan tombol match (plus roda gigi pengaturan). START, SELECT, dan tombol besar A Select tidak tampil di luar match.

## 0.1.6 (Beta, belum dirilis)

- Tombol serang/bertahan tidak lagi terbalik: penentu utama kini rumus game sendiri (tim pemegang bola != tabel[slot], 0x17BF10) dengan tabel kontroler 0x45DC20, bukan nomor pemain / 3.

## 0.1.5 (Beta, belum dirilis)

- Tombol serang/bertahan: pemain pengguna kini dibaca dari tabel penetapan kontroler yang dipakai game sendiri (singleton 0x45DC20), bukan daftar kontroler online yang kosong saat offline (penyebab `pemainku=-1`, `manusia=0/0`). Baris log `bola: v5` menambah `sumber=`, `hum=`, `kontroler=`, `sisitabel=`, `game2=`.

## 0.1.4 (Beta, belum dirilis)

- Scoreboard/HUD pertandingan tetap 4:3 saat gambar diregangkan ke layar penuh: pemampatan HUD (HudSqueeze) kini juga menjangkau HUD yang digambar dengan proyeksi ortografis fixed-function (sebelumnya hanya program vertex dan XYZRHW). Bentuk HUD bisa disetel lewat `hud_aspect` di layout.toml (bawaan 1.3333 = 4:3).
- Baris log `hudk:` menampilkan `hud=` (bentuk HUD yang dipakai).

## 0.1.3 (Beta, belum dirilis)

- Tim pengguna dipelajari otomatis dari tombol A (umpan ke rekan), tanpa mengedit layout.toml; `my_team` hanya cadangan sebelum cukup data.

## 0.1.2 (Beta)

- Tombol match berganti otomatis: tim pengguna memegang bola (Pass) = tombol menyerang, lawan memegang bola (Switch) = tombol bertahan. Dibaca dari pemegang bola (nomor 0-2 tim 0, 3-5 tim 1); tim pengguna dianggap tim 0, ubah `my_team = 1` di layout.toml bila terbalik.

## 0.1.1 (Beta)

- 0.1.0 (Beta): proyek awal NBA Street V3, turunan dari basis port FIFA Street 2. Belum dikompilasi dan belum diuji.
- Panel TOUCH CONTROLS: baris CONTROL TYPE dihapus (selalu MODERN); baris pertama diturunkan agar tidak menempel pada tab.
- Tema LIQUID ORANGE dihapus (sisa WHITE LINE dan CUSTOM).
- Menu: D-pad dan A, B, X, Y skin white line tampil di menu depan dan submenu.
- START selalu di samping gerigi (ikon menu Xbox di luar match, bola pause di match); tombol lingkaran SELECT baru di sampingnya.
- Chip versi di panel menampilkan "v0.1.0 (Beta)".
