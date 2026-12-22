// NBA Street V3: cheat yang sudah diverifikasi alamatnya di default.xbe (SHA-1 d7676ac8f729c056d5b24dfda3a42aec103599f1).
// Mengikuti pola Street2-Android (src/game/unlock_all.cpp), tetapi TIDAK memakai alamat FIFA Street 2.
//
// Alamat TERUKUR di default.xbe:
// 1. Gamebreaker (0x17DF0, 0x28840):
//    S = u32[0x0044CE58], aturan Gamebreaker menyala bila u8[S + 0x2D] != 0.
//    Meter tim = float [[S + 0x18 + tim*4] + 0x0C]; penuh bila >= 50000.0f (konstanta 0x3AE63C terukur = 50000.0f).
//    Tim pengguna = UserGamebreakerTeam() (1 - tabel[slot] dari singleton 0x45DC20).
// 2. Katalog Unlock (0x14ECF0, 0x1522FB "locked%d", 0x153D6A):
//    mgr = u32[0x0045F1E4], list = u32[mgr + 0x18], count = u32[list + 0x4C], arr = u32[list + 0x44].
//    Tiap entry = u32[arr + i*4], item = u32[entry + 0x04]; byte [item + 0x214] == 0 berarti unlocked.
//
// DUGAAN / BELUM DIUJI DI HP: efek penulisan memori pada ketiga cheat saat permainan berjalan di Android.
#include <cstdint>
#include <cstring>

#include "common/hudlog.h"
#include "common/options.h"
#include "common/version.h"
#include "kernel/memory.h"

namespace game {

int UserGamebreakerTeam();  // src/game/possession_log.cpp

namespace {

// Gamebreaker (terukur di 0x17DF0 & 0x28840)
constexpr uint32_t kGbStatePtr = 0x0044CE58;
constexpr uint32_t kGbRuleOffset = 0x2D;
constexpr uint32_t kGbTeamArrayOffset = 0x18;
constexpr uint32_t kGbMeterOffset = 0x0C;
constexpr float kGbFullValue = 50000.0f;

// UnlockManager (terukur di 0x14ECF0, 0x1522FB, 0x153D6A)
constexpr uint32_t kUnlockMgrPtr = 0x0045F1E4;
constexpr uint32_t kUnlockListOffset = 0x18;
constexpr uint32_t kUnlockArrayOffset = 0x44;
constexpr uint32_t kUnlockCountOffset = 0x4C;
constexpr uint32_t kUnlockEntryItemOffset = 0x04;
constexpr uint32_t kUnlockFlagOffset = 0x214;
constexpr uint32_t kUnlockMaxCount = 4096;

bool Readable(uint32_t va, uint32_t size) {
    if (!mem::Base() || va < 0x10000 || va + size < va) return false;
    for (uint32_t p = va & ~(mem::kPage - 1); p < va + size; p += mem::kPage)
        if (!mem::IsCommitted(p)) return false;
    return true;
}

bool GuestRead(uint32_t va, void* out, uint32_t size) {
    if (!Readable(va, size)) return false;
    std::memcpy(out, mem::Base() + va, size);
    return true;
}

bool GuestWrite(uint32_t va, const void* in, uint32_t size) {
    if (!Readable(va, size)) return false;
    std::memcpy(mem::Base() + va, in, size);
    return true;
}

uint32_t GuestWord(uint32_t va) {
    uint32_t v = 0;
    GuestRead(va, &v, 4);
    return v;
}

void KeepGamebreakerMeters() {
    const Options& o = Opt();
    if ((!o.cheat_gamebreaker && !o.cheat_gb_no_opp) || !mem::Base() || !InMatch()) return;
    const int team = UserGamebreakerTeam();
    if (team != 0 && team != 1) return;
    const uint32_t st = GuestWord(kGbStatePtr);
    if (!st) return;
    uint8_t rule_on = 0;
    if (!GuestRead(st + kGbRuleOffset, &rule_on, 1) || !rule_on) return;

    if (o.cheat_gamebreaker) {
        const uint32_t t = GuestWord(st + kGbTeamArrayOffset + uint32_t(team) * 4);
        if (t) {
            uint32_t bits = 0;
            if (GuestRead(t + kGbMeterOffset, &bits, 4)) {
                float meter = 0.0f;
                std::memcpy(&meter, &bits, 4);
                if (meter < kGbFullValue) {
                    const float full = kGbFullValue;
                    if (GuestWrite(t + kGbMeterOffset, &full, 4)) {
                        static bool logged = false;
                        static int last_team = -1;
                        if (!logged || last_team != team) {
                            logged = true;
                            last_team = team;
                            hudlog::Line("cheat: v%s gamebreaker_penuh aktif tim=%d sebelum=%.0f sesudah=%.0f",
                                         APP_VERSION_FULL, team, double(meter), double(full));
                        }
                    }
                }
            }
        }
    }

    if (o.cheat_gb_no_opp) {
        const int opp = 1 - team;
        const uint32_t t = GuestWord(st + kGbTeamArrayOffset + uint32_t(opp) * 4);
        if (t) {
            uint32_t bits = 0;
            if (GuestRead(t + kGbMeterOffset, &bits, 4)) {
                float meter = 0.0f;
                std::memcpy(&meter, &bits, 4);
                if (meter > 0.0f) {
                    const float zero = 0.0f;
                    if (GuestWrite(t + kGbMeterOffset, &zero, 4)) {
                        static bool logged_opp = false;
                        static int last_opp = -1;
                        if (!logged_opp || last_opp != opp) {
                            logged_opp = true;
                            last_opp = opp;
                            hudlog::Line("cheat: v%s gamebreaker_lawan_0 aktif lawan=%d sebelum=%.0f",
                                         APP_VERSION_FULL, opp, double(meter));
                        }
                    }
                }
            }
        }
    }
}

void KeepCatalogUnlocked() {
    if (!Opt().cheat_unlock_all || !mem::Base()) return;
    static uint32_t tick = 0;
    if (tick++ % 2 != 0) return;  // tiap 20 present (ApplyCheats sudah dibagi 10)
    const uint32_t mgr = GuestWord(kUnlockMgrPtr);
    if (!mgr) return;
    const uint32_t list = GuestWord(mgr + kUnlockListOffset);
    if (!list) return;
    const uint32_t count = GuestWord(list + kUnlockCountOffset);
    const uint32_t arr = GuestWord(list + kUnlockArrayOffset);
    if (!arr || count == 0 || count > kUnlockMaxCount) return;

    uint32_t unlocked_now = 0;
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t entry = GuestWord(arr + i * 4);
        if (!entry) continue;
        const uint32_t item = GuestWord(entry + kUnlockEntryItemOffset);
        if (!item) continue;
        uint8_t flag = 0;
        if (!GuestRead(item + kUnlockFlagOffset, &flag, 1) || !flag) continue;
        const uint8_t zero = 0;
        if (GuestWrite(item + kUnlockFlagOffset, &zero, 1)) unlocked_now++;
    }
    if (unlocked_now > 0) {
        static uint32_t last_list = 0;
        static uint32_t last_count = 0;
        if (last_list != list || last_count != unlocked_now) {
            last_list = list;
            last_count = unlocked_now;
            hudlog::Line("cheat: v%s unlock_all dibuka=%u total=%u list=%08X",
                         APP_VERSION_FULL, unsigned(unlocked_now), unsigned(count), unsigned(list));
        }
    }
}

}  // namespace

void ApplyCheats() {
    static uint32_t tick = 0;
    if (tick++ % 10 != 0) return;
    KeepGamebreakerMeters();
    KeepCatalogUnlocked();
}

}  // namespace game
