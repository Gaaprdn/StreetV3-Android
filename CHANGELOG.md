## 0.1.8 (Beta, belum dirilis)

- CONTROL TYPE = XBOX di luar match (menu, layar judul, menu jeda): hanya D-pad, A B X Y, START, SELECT (dan roda gigi pengaturan) yang tampil, semuanya skin white line yang sama dengan tombol match. LT, RT, BLACK, WHITE, L3, R3 dan kedua stik tidak tampil dan tidak bisa disentuh. D-pad grafiti (cakram FIFA Street 2) diganti gambar D-pad white line. Di dalam match XBOX tetap memakai pad penuhnya (stik dan pemicu diperlukan untuk bermain).
- START dan SELECT tampil lagi di luar match (semua tipe kontrol), di tempat yang sama dengan di match (kiri roda gigi), skin white line.
- Halaman XBOX di editor tata letak ikut aturan yang sama.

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
