// NBA Street V3: deteksi pertandingan.
// 0.1.17 (permintaan pengguna: ikon match hanya boleh tampil saat pertandingan). AKAR MASALAH sebelum 0.1.17: InMatch() hanya
// menebak dari nama file yang dibuka game. true saat D:\sfx\Enviro.ast dibuka, false HANYA bila D:\fe\ldscreen.viv dibuka lagi.
// Akibatnya bendera itu bisa tetap true di luar pertandingan (menu, pause, layar lain yang tidak lewat ldscreen.viv; Enviro.ast juga
// bisa dibuka oleh adegan 3D non-pertandingan, mis. latar menu), sehingga kontrol sentuh memakai tampilan MATCH di mana-mana.
// Sekarang InMatch() = bendera file DAN "hidup": status pertandingan di memori game (pemain dan pemegang bola terbaca, dihitung
// PollPossession -> NoteMatchLive di possession_log.cpp) baru saja terbaca. Bila tidak terbaca > kAliveHoldMs, InMatch() = false
// walau bendera file masih true. Bendera file tetap perlu (syarat masuk) dan ldscreen.viv tetap mematikan.
// Tiap perubahan InMatch() ditulis ke hud_diag.log (baris `match:`) supaya salahnya bisa dilihat dari log.
#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <string>

#include "common/hudlog.h"

namespace {
std::atomic<bool> g_match{false};      // bendera dari nama file (syarat masuk)
std::atomic<int64_t> g_alive_ms{0};    // kapan status pertandingan di memori terakhir terbaca (0 = belum)
std::atomic<int> g_last{-1};           // nilai InMatch() terakhir yang dicatat di log
std::atomic<uint32_t> g_why{0};        // 1 = Enviro.ast, 2 = ldscreen.viv (sebab terakhir bendera file berubah)
constexpr int64_t kAliveHoldMs = 4000;  // toleransi bacaan hilang sebentar (replay, adegan, bola lepas)

int64_t NowMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

bool Has(const std::string& name, const char* part) {
    const std::string p(part);
    auto it = std::search(name.begin(), name.end(), p.begin(), p.end(),
                          [](char a, char b) { return std::tolower((unsigned char)a) == std::tolower((unsigned char)b); });
    return it != name.end();
}

void LogChange(bool now, bool file, int64_t age) {
    const int v = now ? 1 : 0;
    if (g_last.exchange(v) == v) return;
    hudlog::Line("match: InMatch=%d file=%d umur_bacaan_ms=%lld sebab_file=%u", v, file ? 1 : 0, (long long)age, unsigned(g_why.load()));
}
}  // namespace

namespace game {
void PauseOff(const char* why);  // src/game/possession_log.cpp (0.1.20)
}

namespace kernel {
void NoteFileOpen(const std::string& name) {
    if (Has(name, "enviro.ast")) {
        g_alive_ms.store(0, std::memory_order_relaxed);  // pertandingan baru harus terbaca hidup dulu
        g_why.store(1, std::memory_order_relaxed);
        g_match.store(true, std::memory_order_relaxed);
        game::PauseOff("Enviro.ast baru");  // 0.1.20: pertandingan baru tidak mewarisi menu pause lama
    } else if (Has(name, "ldscreen.viv")) {
        g_why.store(2, std::memory_order_relaxed);
        g_match.store(false, std::memory_order_relaxed);
        g_alive_ms.store(0, std::memory_order_relaxed);
        game::PauseOff("ldscreen.viv");
    }
}
}  // namespace kernel

namespace game {
// dipanggil possession_log.cpp tiap bacaan pad port 0: true bila pemain dan pemegang bola pertandingan terbaca dari memori game
void NoteMatchLive(bool alive) {
    if (alive) g_alive_ms.store(NowMs(), std::memory_order_relaxed);
}

// 0.1.20: bendera file saja (pertandingan dimuat); dipakai pendeteksi menu pause, yang tidak boleh menunggu bacaan "hidup"
bool InMatchFile() { return g_match.load(std::memory_order_relaxed); }

bool InMatch() {
    const bool file = g_match.load(std::memory_order_relaxed);
    const int64_t t = g_alive_ms.load(std::memory_order_relaxed);
    const int64_t age = t ? NowMs() - t : -1;
    const bool live = t != 0 && age < kAliveHoldMs;
    const bool now = file && live;
    LogChange(now, file, age);
    return now;
}
}  // namespace game
