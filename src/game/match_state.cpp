// NBA Street V3: deteksi pertandingan dari nama file yang dibuka game (DUGAAN, belum diuji di HP).
// Sebelumnya (tahap 1) InMatch() selalu false, jadi kontrol sentuh, mapping gamepad, overlay FPS dan jalur HUD
// tidak pernah masuk mode pertandingan. Alamat XBE NBA belum diverifikasi, jadi pakai nama file:
//   D:\sfx\Enviro.ast  dibuka saat pertandingan dimuat (log hud_diag 2026-12-17: 42.53 s, lalu draw naik ke 30-57 ribu/frame)
//   D:\fe\ldscreen.viv dibuka tiap layar loading (35.25 s di log), dianggap keluar dari pertandingan
// Kalau m= di log berikutnya tidak cocok dengan layar, ganti dua nama itu di sini saja.
#include <algorithm>
#include <atomic>
#include <cctype>
#include <string>

namespace {
std::atomic<bool> g_match{false};

bool Has(const std::string& name, const char* part) {
    const std::string p(part);
    auto it = std::search(name.begin(), name.end(), p.begin(), p.end(),
                          [](char a, char b) { return std::tolower((unsigned char)a) == std::tolower((unsigned char)b); });
    return it != name.end();
}
}  // namespace

namespace kernel {
void NoteFileOpen(const std::string& name) {
    if (Has(name, "enviro.ast")) g_match.store(true, std::memory_order_relaxed);
    else if (Has(name, "ldscreen.viv")) g_match.store(false, std::memory_order_relaxed);
}
}  // namespace kernel

namespace game {
bool InMatch() { return g_match.load(std::memory_order_relaxed); }
}  // namespace game
