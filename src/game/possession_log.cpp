// NBA Street V3, tahap 1: log penguasaan bola (hook) dan status jeda.
// Kode FIFA Street 2 dibuang. Selain MatchPaused(), fungsinya kosong supaya pemanggilnya tetap bisa dikompilasi.
#include <cstdint>
#include <cstring>
#include <mutex>

#include "common/hudlog.h"
#include "cpu/x86_context.h"
#include "host.h"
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

// nilai mentah rantai status jeda, supaya hud_diag.log menunjukkan mata rantai mana yang salah.
struct PauseRaw {
    uint32_t g = 0, m = 0, owner = 0;  // owner = u32[P+0xC], -1 bila tidak ada yang menjeda (dibaca dari 0x184AB0)
    uint8_t paused = 0;                // u8[P+1], P = m+0x168
    bool operator==(const PauseRaw&) const = default;
};

PauseRaw ReadPause() {
    PauseRaw r;
    if (!GuestRead(kGamePtr, &r.g, 4) || !r.g) return r;
    if (!GuestRead(r.g + 8, &r.m, 4) || !r.m) return r;
    GuestRead(r.m + 0x169, &r.paused, 1);
    GuestRead(r.m + 0x174, &r.owner, 4);
    return r;
}

// baris "jeda:" pertama dan setiap perubahan (perlu HUD LOG aktif). Tanpa baris ini di log = APK belum memuat kode ini.
void LogPause(const PauseRaw& r) {
    if (!hudlog::On()) return;
    static std::mutex lock;
    static PauseRaw last;
    static bool first = true;
    std::lock_guard guard(lock);
    if (!first && r == last) return;
    first = false;
    last = r;
    hudlog::Line("jeda: v2 paused=%u owner=%d g=%08x m=%08x", unsigned(r.paused), int(r.owner), unsigned(r.g), unsigned(r.m));
}
// tahap 6h (DUGAAN dari analisis statis, belum diuji di HP): siapa pegang bola.
// pemain = objek "aktif" milik [[0x44CE50]+0x15C] (cara 0x18FA0); +0x284 nomor 0..5, +0x28C tim 0/1.
// G = [[0x46701C]+4]; [G+0xDA0] jumlah entri kontroler, tiap 0x21C: +0x288 tim, +0x290 jumlah, +0x294 pemain (0x17BCB0).
struct RoleRaw {
    int32_t slot = -1, player = -1, team = -1, side = -1, mine = -1;
    bool operator==(const RoleRaw&) const = default;
};

uint32_t Word(uint32_t va) {
    uint32_t v = 0;
    GuestRead(va, &v, 4);
    return v;
}

RoleRaw ReadRole() {
    RoleRaw r;
    if (const uint32_t mgr = Word(0x0044CE50)) {
        if (const uint32_t o = Word(mgr + 0x15C)) {
            const uint32_t slot = Word(o + 0x18C);
            if (slot < 23) {
                r.slot = int32_t(slot);
                if (const uint32_t p = Word(o + 0x104 + slot * 4)) {
                    r.player = int32_t(Word(p + 0x284));
                    r.team = int32_t(Word(p + 0x28C));
                }
            }
        }
    }
    const uint32_t g = Word(kGamePtr);
    if (const uint32_t list = g ? Word(g + 4) : 0) {
        const uint32_t n = Word(list + 0xDA0);
        for (uint32_t i = 0; i < n && i < 4; i++) {
            const uint32_t e = list + i * 0x21C;
            if (int32_t(Word(e + 0x290)) <= 0) continue;
            r.side = int32_t(Word(e + 0x288));
            r.mine = int32_t(Word(e + 0x294));
            break;
        }
    }
    return r;
}

// atur tombol serang/bertahan (hanya berlaku bila MATCH BUTTONS = AUTO); baris "bola:" tiap berubah
void UpdateRole() {
    const RoleRaw r = ReadRole();
    static std::mutex lock;
    static RoleRaw last;
    std::lock_guard guard(lock);
    if (r == last) return;
    last = r;
    const bool known = (r.team == 0 || r.team == 1) && (r.side == 0 || r.side == 1);
    if (known) touch::SetDefending(r.team != r.side);
    if (hudlog::On())
        hudlog::Line("bola: v1 slot=%d pemain=%d tim=%d timku=%d pemainku=%d bertahan=%d", r.slot, r.player, r.team, r.side,
                     r.mine, known ? int(r.team != r.side) : -1);
}
}  // namespace

namespace game {
bool ReplayHudUp() { return false; }
void SilentMeansAttack(int64_t) {}
bool PlayActive() { return true; }
bool HighlightUp(int64_t) { return false; }
void PauseOff(const char*) {}
bool MatchPaused() {
    const PauseRaw r = ReadPause();
    LogPause(r);
    UpdateRole();  // dipanggil tiap bacaan pad selama pertandingan
    return r.paused == 1;
}
void PauseNoteStart() {}
void PauseObservePad(bool, bool, bool, bool) {}
int PauseDepth() { return 0; }
void ResetPossessionRole() {}
}  // namespace game

void PossMoveA(X86Context&, uint8_t*) {}
void PossJuggle(X86Context&, uint8_t*) {}
void PossHudUpdate(X86Context&, uint8_t*) {}
