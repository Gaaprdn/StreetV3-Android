// NBA Street V3, tahap 7: pelebaran kamera supaya layar penuh tidak gepeng.
// Game menggambar ke bingkai 4:3 (640x480) lalu host meregangkannya ke bentuk layar (common/aspect.h). Kamera game selalu
// memakai aspek 4:3 (atau 16:9 bila flag widescreen kamera [this+0x64] menyala): pemanggil 0x1CE1A0, 0x1CE450, 0x1CE4E0 mendorong
// 0x3FAAAAAB / 0x3FE38E39 sebagai argumen aspek ke 0x2239F0 (matriks perspektif: fov, aspek, near, far).
// Hook di awal 0x2239F0 (tools/game_hooks.toml) mengganti aspek itu dengan bentuk keluaran, jadi regangan layar tertib kembali
// (fov vertikal tetap, sisi kiri/kanan lapangan lebih luas). Aspek selain 4:3 dan 16:9 (kamera bayangan, pantulan, dll.) tidak disentuh.
// HUD 2D tetap digambar di 640x480, jadi ikut meregang (itu arti INTERFACE WIDTH). Belum diuji di HP.
#include <cmath>
#include <cstdint>

#include "common/aspect.h"
#include "common/options.h"
#include "cpu/x86_context.h"

namespace game {
void WidenAspect() {}
}  // namespace game

// masuk fungsi: [esp] = alamat kembali, [esp+4] = fov, [esp+8] = aspek, [esp+0xC] = near, [esp+0x10] = far
void NbaProjAspect(X86Context& ctx, uint8_t* base) {
    float* aspect = reinterpret_cast<float*>(base + ctx.esp + 8);
    const float v = *aspect;
    const bool classic = std::fabs(v - 4.0f / 3.0f) < 0.005f || std::fabs(v - 16.0f / 9.0f) < 0.005f;
    if (!classic) return;
    const float want = game::Aspect();
    if (want > 1.34f && want < 4.0f) *aspect = want;  // 4:3 asli dibiarkan; batas atas menahan nilai aneh
}
