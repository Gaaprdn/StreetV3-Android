// NBA Street V3, tahap 1: deteksi pertandingan (selalu di luar pertandingan).
// Kode FIFA Street 2 dibuang; fungsi kosong supaya pemanggilnya tetap bisa dikompilasi.
#include <string>

namespace kernel {
void NoteFileOpen(const std::string&) {}
}  // namespace kernel

namespace game {
bool InMatch() { return false; }
}  // namespace game
