// NBA Street V3, tahap 1: log penguasaan bola (hook) dan status jeda.
// Kode FIFA Street 2 dibuang; fungsi kosong supaya pemanggilnya tetap bisa dikompilasi.
#include <cstdint>
#include "cpu/x86_context.h"

namespace game {
bool ReplayHudUp() { return false; }
void SilentMeansAttack(int64_t) {}
bool PlayActive() { return true; }
bool HighlightUp(int64_t) { return false; }
void PauseOff(const char*) {}
bool MatchPaused() { return false; }
void PauseNoteStart() {}
void PauseObservePad(bool, bool, bool, bool) {}
int PauseDepth() { return 0; }
void ResetPossessionRole() {}
}  // namespace game

void PossMoveA(X86Context&, uint8_t*) {}
void PossJuggle(X86Context&, uint8_t*) {}
void PossHudUpdate(X86Context&, uint8_t*) {}
