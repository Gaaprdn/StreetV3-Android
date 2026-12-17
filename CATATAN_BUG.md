# Catatan bug dan riwayat

## Status
Tahap 1 selesai. Tahap 2: berkas build siap (2a, 2b), APK belum dibuat, belum diuji di HP.

## Riwayat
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

- 2026-12-17: zip diganti nama jadi StreetV3.zip; default.xbe.enc dan keystore di luar zip. Workflow mengekstrak zip\n  dan jalan otomatis saat zip diunggah. Belum pernah dijalankan.\n\n## Perlu diingat untuk tahap berikutnya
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

- 2026-12-17 (tahap 3, simbol): xbe_symbols tidak bisa dijalankan di sesi ini (tanpa Zydis/toml++/jaringan), jadi
  game.toml hasil build belum diperiksa. Lima simbol tanpa signature di sdk/xdk/5849 (BeginPush, EndPush,
  BeginVisibilityTest, EndVisibilityTest, GetVisibilityTestResult) dicari tangan lewat objdump seksi D3D
  default.xbe dan ditambahkan ke OVERRIDES di tools/ensure_symbols.py. Terukur (dari bytes): ukuran argumen
  (ret 4 / tanpa argumen / ret 0xC), D3D__pDevice = [0x362518], metode push 0x17C8/0x17CC/0x17D0 (clear report,
  zpass enable, get report), kode galat 0x88760828 di GetVisibilityTestResult. Simulasi ensure_symbols.py pada
  toml contoh: nilai 0 diganti, nama yang hilang ditambah. DUGAAN: BeginPush sama bentuknya dengan XDK 5849
  umum (belum ada penelepon yang dilacak). Belum diverifikasi: SetEG vs Pause (dua thunk IDirectSoundBuffer
  berurutan, dipakai apa adanya dari sesi sebelumnya), dan sisa simbol bernilai 0 di game.toml.
  Lanjutan tahap 3: D3D_FvfShader = 0x364BB0 (Direct3D_CreateDevice 0x35914B menulis ke CDevice+0x794; tanpa ini
  CDevice_VertexShader bernilai 0). IsBusy 0x353B80 DUGAAN. LoadVertexShaderProgram: tidak ada fungsi dua argumen
  yang membaca header>>16 plus Address; yang ada hanya LoadVertexShader 0x356040 (Handle, Address) dan pembantu
  0x356260/0x355930 (program di slot 0), jadi simbolnya dibiarkan 0. D3DDevice_Reset: tidak ditemukan; 0 seperti
  saat game boot 73 detik. Selesaikan dengan build: cek config/game.toml.

