// NBA Street V3, tahap 1: log penguasaan bola (hook) dan status jeda.
// Kode FIFA Street 2 dibuang. Selain MatchPaused(), fungsinya kosong supaya pemanggilnya tetap bisa dikompilasi.
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <ctime>
#include <mutex>

#include "common/hudlog.h"
#include "cpu/x86_context.h"
#include "host.h"
#include "kernel/memory.h"

namespace game {
void NoteMatchLive(bool alive);  // src/game/match_state.cpp (0.1.17)
bool InMatchFile();              // src/game/match_state.cpp (0.1.20): bendera file saja, tanpa syarat "hidup"
bool GamebreakerReady();         // di bawah (0.2.2): UpdateBall ikut membaca meter tiap bacaan pad
}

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
    static std::mutex lock;
    static PauseRaw last;
    static bool first = true;
    std::lock_guard guard(lock);
    if (!first && r == last) return;
    first = false;
    last = r;
    hudlog::Line("jeda: v2 paused=%u owner=%d g=%08x m=%08x", unsigned(r.paused), int(r.owner), unsigned(r.g), unsigned(r.m));
}
// tahap 6h (v2): apakah TIM pengguna sedang memegang bola (bukan lagi menebak dari tombol yang ditekan).
// Dasar (analisis statis default.xbe SHA-1 d7676ac8..., cara game memeriksa "You must have the ball to pause", 0x17BF10):
//   pemegang bola = objek aktif [[0x44CE50]+0x15C]: slot = u32[o+0x18C], p = u32[o+0x104+slot*4] (cara 0x18FA0(-1));
//     p+0x284 nomor pemain 0..5, p+0x28C tim 0/1 (ditulis 0x284A0).
//   pemain pengguna = [G+4]+i*0x21C+0x294 untuk entri kontroler pertama yang punya pemain manusia (+0x290 > 0);
//     G = u32[0x46701C]; +0x288 = sisi 0/1 (dihitung 0x17BCB0).
//   tim pengguna = p+0x28C dari objek pemain yang nomornya sama dengan pemain pengguna (sama dengan field pemegang bola);
//     cadangan: +0x288 entri kontroler.
// Tim pengguna memegang bola = tim pemegang bola == tim pengguna. Bola lepas/di udara: pemegang terakhir tetap dipakai.
// DUGAAN yang belum diuji di HP: arti +0x28C sebagai tim dan +0x288 sebagai sisi. Baris "bola: v2" di hud_diag.log memperlihatkan nilainya.
struct BallRaw {
    int32_t slot = -1, holder = -1, holder_team = -1, mine = -1, my_team = -1, side = -1;
    // v3: rumus game sendiri (0x17BF10, "You must have the ball to pause"): ci = kontroler lokal [list+0xD9C], mode [list+0xDA8],
    // h0/h1 = jumlah pemain manusia di sisi 0/1 (0x17BCB0), tabel = u32[0x45DC20+0x14+slot*4] (0xEC880), game = hasil rumus (1 = pegang bola)
    int32_t ci = -1, mode = -1, h0 = -1, h1 = -1, table = -99, game = -1;
    // v4: nomor pemain / 3 = tim (terukur di default.xbe: 0x284B2 dan 0x284DB menyimpan nomor dari 0x14530 ke +0x284, lalu idiv 3,
    // sisa ke +0x288). Pemegang bola dan pemain pengguna (slot [kontroler+0x294], nomor 0..5) dibandingkan timnya. -1 = tak dapat dibaca.
    int32_t numhas = -1;
    // v5 (0.1.5): sumber pemain pengguna yang benar untuk OFFLINE. Daftar kontroler [[0x46701C]+4] hanya terisi untuk main online
    // (dibaca dari file config, jadi offline: ci=-1, manusia=0/0, pemainku=-1 seperti di hud_diag.log). Game menyimpan penetapan
    // kontroler ke slot (nomor pemain 0..5) di singleton 0x45DC20 (0xEC880): u8[S+0x54+slot] = slot dikendalikan manusia,
    // u32[S+0x14C+slot*4] = indeks kontroler, u32[S+0x14+slot*4] = sisi (-1 bila bukan manusia).
    // src: 0 = tak ada, 1 = tabel singleton, 2 = daftar kontroler (online). hum = bitmask slot manusia, hctl = kontroler slot dipakai.
    int32_t src = 0, hum = 0, hctl = -99, tside = -99, game2 = -1;
    bool operator==(const BallRaw&) const = default;
};

uint32_t Word(uint32_t va) {
    uint32_t v = 0;
    GuestRead(va, &v, 4);
    return v;
}

BallRaw ReadBall() {
    BallRaw r;
    uint32_t objs = 0;
    if (const uint32_t mgr = Word(0x0044CE50)) {
        if ((objs = Word(mgr + 0x15C))) {
            const uint32_t slot = Word(objs + 0x18C);
            if (slot < 22) {
                r.slot = int32_t(slot);
                if (const uint32_t p = Word(objs + 0x104 + slot * 4)) {
                    r.holder = int32_t(Word(p + 0x284));
                    r.holder_team = int32_t(Word(p + 0x28C));
                }
            }
        }
    }
    const uint32_t g = Word(kGamePtr);
    const uint32_t list = g ? Word(g + 4) : 0;
    if (list) {
        const uint32_t n = Word(list + 0xDA0);
        r.mode = int32_t(Word(list + 0xDA8));
        r.ci = int32_t(Word(list + 0xD9C));
        int32_t h0 = 0, h1 = 0;
        for (uint32_t i = 0; i < n && i < 8; i++) {  // 0x17BCB0: pemain manusia per sisi
            const uint32_t e = list + i * 0x21C;
            const int32_t cnt = int32_t(Word(e + 0x290));
            if (cnt <= 0) continue;
            (Word(e + 0x288) == 0 ? h0 : h1) += cnt;
        }
        r.h0 = h0;
        r.h1 = h1;
        // kontroler yang dipakai game (0x1837E0 memakai [list+0xD9C]); cadangan: kontroler pertama yang punya pemain manusia
        int32_t use = (r.ci >= 0 && uint32_t(r.ci) < n && n <= 8 && int32_t(Word(list + r.ci * 0x21C + 0x290)) > 0) ? r.ci : -1;
        for (uint32_t i = 0; use < 0 && i < n && i < 4; i++)
            if (int32_t(Word(list + i * 0x21C + 0x290)) > 0) use = int32_t(i);
        if (use >= 0) {
            const uint32_t e = list + uint32_t(use) * 0x21C;
            r.side = int32_t(Word(e + 0x288));
            r.mine = int32_t(Word(e + 0x294));
        }
        // rumus game: izin jeda = pegang bola (0x17BF10)
        const uint32_t mgr = Word(0x0044CE50);
        uint8_t built = 0;
        GuestRead(0x0045DD9C, &built, 1);  // bendera "singleton 0x45DC20 sudah dibuat" (0xEC880)
        if (r.mode == 1) {
            if (mgr && r.ci >= 0) r.game = int32_t(uint32_t(r.ci) == Word(mgr + 0x44));
        } else if (objs && r.holder >= 0 && r.mine >= 0 && (built & 1)) {
            r.table = r.mine < 6 ? int32_t(Word(0x0045DC20 + 0x14 + uint32_t(r.mine) * 4)) : -1;
            if (r.h0 == 1 || r.h1 == 1) r.game = int32_t(r.holder_team != r.table);  // satu manusia di satu sisi
            else r.game = int32_t(r.mine == r.holder || (mgr && Word(mgr + 0x120) == 10));  // dua manusia sesisi: pemain itu sendiri
        }
    }
    {  // v5: tabel penetapan kontroler game (singleton 0x45DC20), sumber utama pemain pengguna
        constexpr uint32_t kS = 0x0045DC20;
        int32_t pick = -1, first = -1;
        for (uint32_t i = 0; i < 6; i++) {
            uint8_t h = 0;
            GuestRead(kS + 0x54 + i, &h, 1);
            if (!h) continue;
            r.hum |= 1 << i;
            if (first < 0) first = int32_t(i);
            if (pick < 0 && Word(kS + 0x14C + i * 4) == 0) pick = int32_t(i);  // kontroler 0 = pad port 0 milik pengguna
        }
        if (pick < 0) pick = first;
        if (pick >= 0) {
            r.mine = pick;
            r.src = 1;
            r.hctl = int32_t(Word(kS + 0x14C + uint32_t(pick) * 4));
            r.tside = int32_t(Word(kS + 0x14 + uint32_t(pick) * 4));
            // rumus game (0x17BF10) dengan tabel ini: izin jeda (pegang bola) = tim pemegang != tabel[slot]. Hanya dicatat sebagai pembanding.
            if ((r.holder_team == 0 || r.holder_team == 1) && (r.tside == 0 || r.tside == 1)) r.game2 = int32_t(r.holder_team != r.tside);
        } else if (r.mine >= 0) {
            r.src = 2;
        }
    }
    if (r.holder >= 0 && r.holder < 6 && r.mine >= 0 && r.mine < 6) r.numhas = int32_t(r.holder / 3 == r.mine / 3);
    if (objs && r.mine >= 0 && r.mine < 6) {  // tim pemain pengguna, dari objek pemain dengan nomor yang sama
        for (uint32_t k = 0; k < 22; k++) {
            const uint32_t q = Word(objs + 0x104 + k * 4);
            if (!q || int32_t(Word(q + 0x284)) != r.mine) continue;
            const int32_t t = int32_t(Word(q + 0x28C));
            if (t == 0 || t == 1) {
                r.my_team = t;
                break;
            }
        }
    }
    if (r.my_team < 0 && (r.side == 0 || r.side == 1)) r.my_team = r.side;
    return r;
}

// 0.1.3: tim pengguna dipelajari sendiri dari tombol A. A = Pass saat tim pengguna memegang bola: sesudah A ditekan, pemegang bola
// berganti ke pemain LAIN di tim yang sama dalam 0,8 detik (umpan). Saat bertahan A = Switch, bola tidak berpindah ke rekan lawan
// karena kita. Tiap umpan seperti itu menjadi satu suara untuk tim pemegang bola; tim dengan >= 3 suara dan unggul >= 2 dianggap tim
// pengguna. (Umpan AI lawan kadang ikut terhitung, tetapi jauh lebih jarang daripada umpan kita.)
bool g_a_edge = false;  // A baru ditekan (diisi NotePadA, dibaca UpdateBall; kedua-duanya dari utas pad port 0)
// 0.1.31: tim pengguna di domain pemain+0x28C (domain yang sama dengan indeks meter Gamebreaker), -1 bila belum terbaca
std::atomic<int> g_gb_team{-1};
struct Learn {
    int votes[2] = {0, 0};
    bool armed = false;
    int num = -1, team = -1;
    int64_t at_ms = 0;
} g_learn;

int64_t NowMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

int LearnedTeam() {
    for (int t = 0; t < 2; t++)
        if (g_learn.votes[t] >= 3 && g_learn.votes[t] >= g_learn.votes[1 - t] + 2) return t;
    return -1;
}

void LearnTick(const BallRaw& r) {
    const bool known = r.holder >= 0 && r.holder < 6;
    const int64_t now = NowMs();
    if (g_a_edge) {
        g_a_edge = false;
        if (known) g_learn = Learn{{g_learn.votes[0], g_learn.votes[1]}, true, r.holder, r.holder / 3, now};
    } else if (g_learn.armed) {
        if (now - g_learn.at_ms > 800) {
            g_learn.armed = false;
        } else if (known && r.holder != g_learn.num) {
            if (r.holder / 3 == g_learn.team) g_learn.votes[g_learn.team]++;  // umpan ke rekan
            g_learn.armed = false;
        }
    }
}

// dipanggil tiap bacaan pad (native/input.cpp), tanpa bergantung pada InMatch(). Hanya berlaku bila MATCH BUTTONS = AUTO.
// Perubahan baru dipakai setelah 4 bacaan berturut-turut sama (menahan kedipan saat bola berpindah).
void UpdateBall() {
    const BallRaw r = ReadBall();
    // 0.1.17: InMatch() butuh bukti "hidup" dari memori game, bukan hanya nama file: pemain dan pemegang bola pertandingan terbaca
    // (terukur di hud_diag.log 0.1.1: pemegang 0..5, tim 0/1 saat bertanding)
    game::NoteMatchLive(r.slot >= 0 && r.holder >= 0 && r.holder < 6 && (r.holder_team == 0 || r.holder_team == 1));
    // 0.2.1: tim pengguna untuk meter = KEBALIKAN tabel[slot] (r.tside), bukan my_team. TERUKUR (CATATAN_BUG 0.1.6, hud_diag.log 0.1.5):
    // rumus pause game (0x17BF10) memberi "pegang bola" bila tim pemegang (+0x28C) != tabel[slot], jadi tabel[slot] menyimpan sisi lawan;
    // my_team (nomor pemain sama dengan slot) ikut terbalik. 0.1.31 memakai my_team dan membaca meter lawan.
    g_gb_team = (r.tside == 0 || r.tside == 1) ? 1 - r.tside : -1;
    // 0.2.2: meter dibaca tiap bacaan pad, bukan hanya saat B ditekan atau tombol digambar; api di B dan log `gamebreaker:` ikut meter,
    // bukan kombo (sebelumnya GamebreakerReady() baru dipanggil bila B ditekan atau B digambar)
    game::GamebreakerReady();
    LearnTick(r);
    static std::mutex lock;
    static BallRaw last;
    static int pending = -1, same = 0, applied = -1;
    static int64_t beat = 0;
    std::lock_guard guard(lock);
    // utama: rumus game sendiri (r.game); cadangan: perbandingan tim lama (v2). Bola lepas (tanpa pemegang) = tidak berubah
    const bool known = (r.holder_team == 0 || r.holder_team == 1) && (r.my_team == 0 || r.my_team == 1);
    // v4: utama = nomor / 3 (terukur di XBE); cadangan = rumus game (v3), lalu perbandingan tim (v2)
    // 0.1.2 (hud_diag.log pengguna: pemainku=-1, manusia=0/0, jadi pegang=-1 terus dan tombol tidak pernah berganti): pemain pengguna
    // tidak terbaca, tetapi pemegang bola terbaca (nomor 0..2 = tim 0, 3..5 = tim 1). Tim pengguna yang tak terbaca dianggap
    // touch::MyTeam() (bawaan tim 0, "my_team" di layout.toml). Pass = tim pengguna memegang bola = tombol menyerang;
    // Switch = lawan memegang bola = tombol bertahan.
    const int holder_tm = (r.holder >= 0 && r.holder < 6) ? r.holder / 3 : (r.holder_team == 0 || r.holder_team == 1) ? r.holder_team : -1;
    const int mine_tm = r.my_team >= 0 ? r.my_team : (r.mine >= 0 && r.mine < 6) ? r.mine / 3 : LearnedTeam() >= 0 ? LearnedTeam() : touch::MyTeam();
    // 0.1.6: rumus game (game2 = tim pemegang != tabel[slot], 0x17BF10) jadi penentu utama; hud_diag.log 0.1.5 + screenshot membuktikan
    // nomor/3 (numhas) terbalik: saat lawan memegang bola numhas=1 padahal tombol harus bertahan, sedangkan game2 benar.
    const int has = r.game2 >= 0 ? r.game2 : r.numhas >= 0 ? (r.src == 1 ? 1 - r.numhas : r.numhas) : holder_tm >= 0 ? int(holder_tm == mine_tm) : r.game >= 0 ? r.game : known ? int(r.holder_team == r.my_team) : -1;
    if (has >= 0) {
        same = has == pending ? same + 1 : 1;
        pending = has;
        if (same >= 4 && has != applied) {
            applied = has;
            touch::SetDefending(has == 0);  // tim tanpa bola = tombol "tanpa bola"
        }
    }
    const int64_t now = int64_t(std::time(nullptr));
    if (r == last && now - beat < 5) return;
    last = r;
    beat = now;
    hudlog::Line("bola: v5 pegang=%d (dipakai=%d) nomor=%d game=%d game2=%d tim=%d pemegang=%d timpemegang=%d slot=%d pemainku=%d timku=%d sisi=%d ci=%d mode=%d manusia=%d/%d tabel=%d timku_dipakai=%d suara=%d/%d sumber=%d hum=%02x kontroler=%d sisitabel=%d",
                 has, applied, r.numhas, r.game, r.game2, known ? int(r.holder_team == r.my_team) : -1, r.holder, r.holder_team, r.slot, r.mine, r.my_team,
                 r.side, r.ci, r.mode, r.h0, r.h1, r.table, mine_tm, g_learn.votes[0], g_learn.votes[1], r.src, unsigned(r.hum), r.hctl, r.tside);
}

// 0.1.20 (permintaan pengguna: di menu PAUSE tombol yang tampil harus tombol menu, bukan tombol match).
// TERUKUR dari hud_diag.log 0.1.19: u8[m+0x169] tetap 0 sepanjang pertandingan (satu baris `jeda:` saja, paused=0) walau Start
// ditekan tiga kali (319,35 dtk, 320,28, 324,19). Pada tiap Start yang MEMBUKA menu pause game membaca D:\fe\ovl.viv di posisi 8889088
// (152 byte, lalu 61471 byte) dan anims.viv; Start yang menutup (320,28) tidak membaca file apa pun. Jadi:
//   buka  = pembacaan ovl.viv@8889088 saat pertandingan (NotePauseOverlay, dipanggil PatchRead di text_patch.cpp)   [TERUKUR 2 kali]
//   tutup = Start (TERUKUR 1 kali), A pada baris pertama "Resume Game" tanpa kursor digeser, ldscreen.viv/Enviro.ast baru   [DUGAAN]
//   submenu: A pada baris lain naik satu tingkat, B turun satu tingkat; B di tingkat atas TIDAK menutup (DUGAAN, aman: Start selalu menutup)
// Setiap perubahan ditulis ke hud_diag.log (baris `jeda: v3`).
std::atomic<bool> g_pause_open{false};
std::atomic<int> g_pause_depth{0};
std::atomic<int> g_pause_net{0};         // geseran kursor atas/bawah di tingkat atas sejak dibuka (0 = baris Resume)
std::atomic<int64_t> g_pause_since{0};   // ms, kapan terbuka
int64_t PauseNowMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
void PauseSet(bool open, const char* why) {
    const bool was = g_pause_open.exchange(open);
    if (open) {
        g_pause_since.store(PauseNowMs());
        g_pause_depth.store(0);
        g_pause_net.store(0);
    } else {
        g_pause_depth.store(0);
        g_pause_net.store(0);
    }
    if (was != open) hudlog::Line("jeda: v3 menu_pause=%d sebab=%s", open ? 1 : 0, why);
}
}  // namespace

namespace game {
bool ReplayHudUp() { return false; }
void SilentMeansAttack(int64_t) {}
bool PlayActive() { return true; }
bool HighlightUp(int64_t) { return false; }
void PauseOff(const char* why) { PauseSet(false, why ? why : "reset"); }
// dipanggil dari kernel::PatchRead (text_patch.cpp) pada tiap pembacaan file; hanya ovl.viv@8889088 di dalam pertandingan membuka pause
void NotePauseOverlay() {
    if (InMatchFile()) PauseSet(true, "ovl.viv@8889088");
}
bool MatchPaused() {
    const PauseRaw r = ReadPause();
    LogPause(r);
    return r.paused == 1 || g_pause_open.load(std::memory_order_relaxed);
}
// tepi Start (native/input.cpp, port 0): menutup menu pause. Start yang MEMBUKA datang sebelum pembacaan ovl.viv (319,35 lalu 319,42), jadi
// bila menu baru terbuka (<250 ms) tepi itu diabaikan.
void PauseNoteStart() {
    if (!g_pause_open.load()) return;
    if (PauseNowMs() - g_pause_since.load() < 250) return;
    PauseSet(false, "start");
}
void PauseObservePad(bool a_down, bool b_down, bool up_down, bool down_down) {
    static bool a_was = false, b_was = false, up_was = false, down_was = false;
    const bool a = a_down && !a_was, b = b_down && !b_was, up = up_down && !up_was, down = down_down && !down_was;
    a_was = a_down; b_was = b_down; up_was = up_down; down_was = down_down;
    if (!g_pause_open.load()) return;
    if (PauseNowMs() - g_pause_since.load() < 250) return;
    const int depth = g_pause_depth.load();
    if (depth == 0) {
        if (up) g_pause_net.fetch_sub(1);
        if (down) g_pause_net.fetch_add(1);
        if (a) {
            if (g_pause_net.load() == 0) PauseSet(false, "A pada Resume");
            else g_pause_depth.store(1);
        }
    } else {
        if (a) g_pause_depth.store(depth + 1);
        if (b) g_pause_depth.store(depth - 1);
    }
}
int PauseDepth() { return g_pause_open.load() ? g_pause_depth.load() : 0; }
void ResetPossessionRole() {}
void PollPossession() { UpdateBall(); }
int UserGamebreakerTeam() { return g_gb_team.load(); }
// 0.1.31 (permintaan pengguna 2026-12-19: Gamebreaker cukup tekan B). TERUKUR di default.xbe (SHA-1 d7676ac8...):
//   0x28840 (kedua tim) dan 0x17DF0 (satu tim) menyatakan meter penuh bila float [[S+0x18+tim*4]+0xC] >= 50000.0 (konstanta 0x3AE63C),
//   S = u32[0x44CE58], dan hanya bila byte [S+0x2D] != 0 (aturan Gamebreaker menyala; mati di mode "No Gamebreakers").
//   Indeks tim = pemain+0x28C: 0x17DF0 dipanggil dengan [pemain+0x28C] di 0x2D1B3, 0x3FC52, 0x511C6, 0x1E354F; itu field yang sama
//   dengan holder_team/my_team di ReadBall. Dipakai native/touch.cpp: B menjadi B+LT+RT saat true (kombo Gamebreaker B + dua turbo).
// DUGAAN (belum diuji di HP): tim pengguna = 1 - tabel[slot] (0.2.1, dulu my_team yang terbalik); kombo B+LT+RT memicu Gamebreaker (panduan GC/PS2: B + dua turbo).
bool GamebreakerReady() {
    const int team = g_gb_team.load();
    bool ready = false;
    bool readable = false;  // 0.2.2: tim dan meter terbaca pada panggilan ini
    float meter[2] = {-1.0f, -1.0f};
    if (const uint32_t st = Word(0x0044CE58)) {
        uint8_t on = 0;
        const bool rule = GuestRead(st + 0x2D, &on, 1) && on;
        for (int i = 0; i < 2; i++)
            if (const uint32_t t = Word(st + 0x18 + uint32_t(i) * 4)) {
                const uint32_t bits = Word(t + 0xC);
                std::memcpy(&meter[i], &bits, 4);
            }
        if (rule && (team == 0 || team == 1)) {
            ready = meter[team] >= 50000.0f;
            readable = true;
        }
    }
    // 0.2.2: tim pengguna sesaat tak terbaca (tabel kontroler, bola lepas, pergantian adegan) tidak boleh memadamkan api atau
    // mematikan kombo: pakai jawaban terakhir paling lama 1,5 detik. Hanya meter penuh yang dipertahankan; meter yang terbaca
    // belum penuh langsung mematikan.
    static std::atomic<int64_t> last_read_ms{0};
    static std::atomic<bool> last_ready{false};
    const int64_t now_ms = NowMs();
    if (readable) {
        last_read_ms = now_ms;
        last_ready = ready;
    } else if (last_ready.load() && now_ms - last_read_ms.load() < 1500) {
        ready = true;
    }
    // 0.2.1: kedua meter ditulis, supaya hud_diag.log menunjukkan tim mana yang penuh (tim pengguna terbalik = meter lawan yang penuh)
    static std::atomic<int> was{-1};
    static std::atomic<int> was_full{-1};
    const int full = (meter[0] >= 50000.0f ? 1 : 0) | (meter[1] >= 50000.0f ? 2 : 0);
    if (was.exchange(int(ready)) != int(ready) || was_full.exchange(full) != full)
        hudlog::Line("gamebreaker: v2 siap=%d timku=%d meter0=%.0f meter1=%.0f", int(ready), team, double(meter[0]), double(meter[1]));
    return ready;
}
bool InMatch();  // src/game/match_state.cpp (common/options.h): tidak ikut di-include di sini; error build 0.1.3 "undeclared identifier InMatch"
void NotePadA(bool a_down) {  // native/input.cpp, utas pad port 0, tiap bacaan: A baru ditekan di dalam pertandingan
    static bool was = false;
    if (a_down && !was && InMatch() && !MatchPaused()) g_a_edge = true;
    was = a_down;
}
}  // namespace game

void PossMoveA(X86Context&, uint8_t*) {}
void PossJuggle(X86Context&, uint8_t*) {}
void PossHudUpdate(X86Context&, uint8_t*) {}
