# Roadmap optimasi Street V3

Satu tahap per sesi. Resolusi (`render_percent`, `RenderScale`) tidak diubah tanpa diminta.

## Ukuran
- [ ] U1. Kompres gambar tanpa risiko (0.2.8, sudah dikerjakan). Selesai: build sukses, contoh tema masih terekspor.
- [x] U2. `tools/ref/` dikeluarkan dari repo (0.2.9). Cadangan disimpan di luar repo.
- [ ] U3. PNG `assets/touch/` sudah diperkecil (0.2.10). Selesai bila tampilan disetujui di HP.
- [x] U4. Aset tak terpakai diaudit dan dihapus (0.2.11).

U1 dan U3 dicentang setelah build dan cek di HP.
- [ ] U5. APK diperkecil lewat kompresi libmain.so dan linker (0.2.13). Selesai: ukuran APK tercatat, game jalan normal di HP.

## Performa
- [ ] P1. Ukur dasar: PERFORMANCE LOG, adegan sama, 10 menit. Catat fps, waktu GPU, spike, suhu.
- [ ] P2. Cari penyebab GPU tinggi dari waktu tiap rendering di log.
- [ ] P3. Perbaiki satu penyebab terbesar, ukur ulang.
- [ ] P4. Coba ThinLTO. Simpan hanya bila fps atau beban CPU membaik.
- [ ] P5. Coba PGO bila CPU masih jadi batas.
