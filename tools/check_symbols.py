# check_symbols.py <game.toml> : daftar simbol wajib (tahap 3) yang bernilai 0 atau hilang di game.toml hasil build.
# Pakai setelah build.bat: python tools/check_symbols.py config/game.toml
# Keluar 1 bila ada simbol wajib yang 0 dan tidak ada di DIKETAHUI_ABSEN.
import re, sys
WAJIB = ['D3DDevice_BeginPush', 'D3DDevice_EndPush', 'D3DDevice_SetPalette',
         'IDirectSoundBuffer_SetEG', 'IDirectSoundBuffer_Pause',
         'DirectSoundCreate', 'DirectSoundCreateBuffer', 'DirectSoundCreateStream', 'DirectSoundDoWork',
         'IDirectSoundBuffer_Play', 'IDirectSoundBuffer_Stop',
         'IDirectSoundBuffer_SetBufferData', 'IDirectSoundBuffer_SetFrequency',
         'IDirectSoundBuffer_Release', 'IDirectSoundBuffer_GetStatus', 'IDirectSoundBuffer_SetCurrentPosition',
         'CDirectSoundStream_Process', 'CDirectSoundStream_Release',
         'CDirectSoundStream_GetStatus', 'CDirectSoundStream_Flush',
         'D3D_pDevice']
# tidak ada di image NBA (terbukti: tidak ada kode yang menulis method ZPASS 0x17C8/0x17CC atau GET_REPORT 0x1800 di seluruh XBE)
DIKETAHUI_ABSEN = ['D3DDevice_BeginVisibilityTest', 'D3DDevice_EndVisibilityTest', 'D3DDevice_GetVisibilityTestResult']
# DSOUND: tidak di-link game (terbukti dari tabel .XTLID dan vtable stream di default.xbe, lihat CATATAN_BUG.md 2026-12-17)
DIKETAHUI_ABSEN += ['IDirectSoundBuffer_Lock', 'IDirectSoundBuffer_Unlock', 'IDirectSoundBuffer_SetVolume',
                    'CDirectSoundStream_SetVolume', 'CDirectSoundStream_Pause']
val, sec = {}, None
for l in open(sys.argv[1], encoding='utf8'):
    m = re.match(r'\s*\[(\w+)\]\s*$', l)
    if m: sec = m.group(1); continue
    m = re.match(r'\s*([A-Za-z_]\w*)\s*=\s*(0x[0-9A-Fa-f]+|\d+)', l)
    if m and sec in ('symbols', 'data'): val[m.group(1)] = int(m.group(2), 0)
bad = [n for n in WAJIB if val.get(n, 0) == 0]
print('simbol terbaca: %d, bernilai 0: %d' % (len(val), sum(1 for v in val.values() if v == 0)))
for n in WAJIB: print('  %-40s %s' % (n, hex(val[n]) if val.get(n) else '0  <-- KOSONG'))
for n in DIKETAHUI_ABSEN: print('  %-40s %s (absen di image, wajar)' % (n, hex(val.get(n, 0))))
print('WAJIB KOSONG:', bad if bad else 'tidak ada')
sys.exit(1 if bad else 0)
