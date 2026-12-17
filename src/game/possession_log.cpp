// NBA Street V3, tahap 1: log penguasaan bola (hook) dan status jeda.
// Kode FIFA Street 2 dibuang. Selain MatchPaused(), fungsinya kosong supaya pemanggilnya tetap bisa dikompilasi.
#include <atomic>
#include <cstdint>
#include <cstring>

#include "common/hudlog.h"
#include "cpu/x86_context.h"
#include "kernel/memory.h"

namespace {
// tahap 6b: status jeda dari XBE NBA (analisis statis, belum diuji di HP).
// g = u32[0x46701C]; m = u32[g+8]; dijeda lokal = u8[m+0x169] (dikirim game ke menunya sebagai "isLocallyPaused").
constexpr uint32_t kGamePtr = 0x0046701C;

bool GuestRead(uint32_t va, void* out, uint32_t size) {
    if (!mem::Base() || !mem::IsCommitted(va) || !mem::IsCommitted(va + size - 1)) return false;
    std::memcpy(out, mem::Base() + va, size);
    return true;
}

bool ReadPaused() {
    uint32_t g = 0, m = 0;
    uint8_t paused = 0;
    if (!GuestRead(kGamePtr, &g, 4) || !g) return false;
    if (!GuestRead(g + 8, &m, 4) || !m) return false;
    return GuestRead(m + 0x169, &paused, 1) && paused == 1;
}
}  // namespace

namespace game {
bool ReplayHudUp() { return false; }
void SilentMeansAttack(int64_t) {}
bool PlayActive() { return true; }
bool HighlightUp(int64_t) { return false; }
void PauseOff(const char*) {}
bool MatchPaused() {
    const bool now = ReadPaused();
    static std::atomic<bool> last{false};
    if (last.exchange(now) != now) hudlog::Line("jeda: %d", int(now));  // perlu HUD LOG aktif
    return now;
}
void PauseNoteStart() {}
void PauseObservePad(bool, bool, bool, bool) {}
int PauseDepth() { return 0; }
void ResetPossessionRole() {}
}  // namespace game

void PossMoveA(X86Context&, uint8_t*) {}
void PossJuggle(X86Context&, uint8_t*) {}
void PossHudUpdate(X86Context&, uint8_t*) {}
