# Serah-terima (2026-12-18)

Baca urut: `ATURAN_AI.md`, `ROADMAP.md`, `CATATAN_BUG.md`, lalu file ini. Balas pengguna dalam bahasa Indonesia.

## Keadaan sekarang
- Terbukti di HP: boot, video, audio, gamepad.
- Sudah diubah, BELUM dibuild/diuji: `native/touch.cpp`, `src/common/menu.cpp`, `src/game/possession_log.cpp`,
  aset `app/src/main/assets/touch/`, `tools/nba_art.py`, `tools/ref/nba_skin_*.jpg`.
- `default.xbe` tidak ada di repo; minta ke pengguna bila perlu disassembly (`tools/xbe_tool.py`).

## Skin pengguna (pakai ini, jangan buat desain sendiri)
- Serang: B Shoot/Dunk, A Pass, X Trick Move, Turbo. Y (Pick) tidak ada di skin, dibuat oleh `nba_art.py`.
- Bertahan: **Y Block**, A Switch, X Steal, Turbo; tombol B disembunyikan.
- Pemetaan selain dari skin pengguna berasal dari panduan PS2/GameCube (DUGAAN).

## Turbo sekarang (6g, belum dikompilasi)
Satu tombol (tempat `lt`): tahan = hijau (LT), geser atas = kuning (LT+RT), geser kanan = merah (LT+RT+L3).
Kuning/merah bertahan 1,5 detik setelah dilepas (`kTurboLatchMs`); sentuhan baru kembali hijau.

## 6f: jeda
Kode membaca u8[[[0x46701C]+8]+0x169]. Log lama (APK belum pasti memuat kode ini) tidak pernah menunjukkan jeda.
DUGAAN: alamat itu hanya untuk jeda online. Bila `jeda: v2` tetap paused=0, telusuri CGamePauseTask (0x6C842).

## 6h: serang/bertahan
`g_defending` di `touch.cpp` belum pernah diisi (hook di `possession_log.cpp` kosong). Skin bertahan hanya tampil bila
MATCH BUTTONS = DEFENSE.
