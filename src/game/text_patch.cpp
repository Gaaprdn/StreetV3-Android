// NBA Street V3, tahap 1: ganti teks judul.
// Kode FIFA Street 2 dibuang; fungsi kosong supaya pemanggilnya tetap bisa dikompilasi.
#include <cstdint>
#include <string>

namespace game {
void NotePauseOverlay();  // src/game/possession_log.cpp (0.1.20)
}

namespace kernel {
// dipanggil SDK pada tiap NtReadFile game (tanpa syarat HUD LOG). 0.1.20: pembacaan D:\fe\ovl.viv di posisi 8889088 = game membuka
// menu pause (TERUKUR di hud_diag.log 0.1.19, dua kali: 319,42 dan 324,25 dtk). Isi buffer tidak diubah.
void PatchRead(const std::string& name, uint8_t*, uint32_t, uint64_t pos) {
    if (pos != 8889088) return;
    static const char kKey[] = "ovl.viv";
    const size_t n = sizeof(kKey) - 1;
    if (name.size() < n) return;
    for (size_t i = name.size() - n, j = 0; j < n; j++)
        if ((name[i + j] | 0x20) != kKey[j]) return;
    game::NotePauseOverlay();
}
}  // namespace kernel

namespace game {
bool TitleTextPatched() { return false; }
}  // namespace game
