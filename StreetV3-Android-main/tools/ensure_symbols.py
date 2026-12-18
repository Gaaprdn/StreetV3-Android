# ensure_symbols.py <game.toml> <host_symbols.txt>
# Kode host memakai SYM(Nama) untuk nama-nama di [symbols] dan [data]. xbe_symbols hanya menulis nama yang ada di
# database SDK; nama yang ditambahkan tangan untuk game ini (D3DDevice_Reset, SetPalette, BeginPush, ...) tidak
# ada di XBE baru. Skrip ini menambahkan nama yang hilang dengan nilai 0 ("tidak ada di image") supaya kode host
# tetap bisa dikompilasi. Nilai 0 berarti fungsi itu tidak dikenali dan harus dicari tangan untuk game ini.
import re, sys
# alamat yang dicari tangan di default.xbe NBA Street V3 (nilai 0 = tidak ada)
OVERRIDES = {
    # isi hanya dengan alamat yang sudah diverifikasi di default.xbe NBA Street V3
    'IDirectSoundBuffer_SetEG': '0x366049',  # menulis NULL+0x40 saat boot (crash 2026-12-17)
    'D3DDevice_SetPalette': '0x353A60',  # menulis SET_TEXTURE_PALETTE (0x1B20), tabel di CDevice+0xF98
    'IDirectSoundBuffer_Pause': '0x3660FD',  # dipanggil dengan 1 (jeda) / 0 (lanjut)
    # tahap 3 (2026-12-17), dibaca dari disassembly seksi D3D default.xbe NBA (D3D__pDevice = [0x362518]):
    'D3DDevice_BeginPush': '0x356EB0',  # (Count) ret 4: flush state (0x35D780), Count+1, jmp 0x357380. Dipanggil game di 0x21BC51/0x22616C/0x22633D/0x22644C
    'D3DDevice_EndPush': '0x356ED0',  # (pEnd) ret 4: mov [dev], pEnd
    'D3DDevice_BeginVisibilityTest': '0x353BB0',  # () tanpa argumen: tulis 0x817C8 (CLEAR_REPORT_VALUE=1, ZPASS_PIXEL_COUNT_ENABLE=1)
    'D3DDevice_EndVisibilityTest': '0x353C50',  # (Index) ret 4: slot laporan 0x353BE0, tulis 0x817CC (ZPASS=0, GET_REPORT=0x1000000|ofs)
    'D3DDevice_GetVisibilityTestResult': '0x352CE0',  # (Index, pResult, pTimeStamp) ret 0xC, 0x88760828 bila belum siap
    'D3DDevice_IsBusy': '0x353B80',  # () tanpa argumen: bandingkan [reg+0x3240] dengan [reg+0x3244], lalu tes [reg+0x400700]. DUGAAN
    'D3D_FvfShader': '0x364BB0',  # data: Direct3D_CreateDevice 0x35914B menyimpannya ke CDevice+0x794 (VertexShader)
}
toml, names = sys.argv[1], sys.argv[2]
want = {}
for l in open(names, encoding='utf8'):
    l = l.strip()
    if not l or l.startswith('#'): continue
    sec, name = l.split()
    want.setdefault(sec, []).append(name)
lines = open(toml, encoding='utf8').read().split('\n')
have, cur = {}, None
for l in lines:
    m = re.match(r'\s*\[(\w+)\]\s*$', l)
    if m: cur = m.group(1); have.setdefault(cur, set()); continue
    k = re.match(r'\s*([A-Za-z_]\w*)\s*=', l)
    if k and cur: have[cur].add(k.group(1))
fixed = []
for i, l in enumerate(lines):
    m = re.match(r'(\s*)([A-Za-z_]\w*)(\s*=\s*)(0|0x0+)\s*(#.*)?$', l)
    if m and m.group(2) in OVERRIDES:
        lines[i] = '%s%s%s%s  # override tangan (ensure_symbols.py)' % (m.group(1), m.group(2), m.group(3), OVERRIDES[m.group(2)])
        fixed.append(m.group(2))
added = []
for sec, ns in want.items():
    miss = [n for n in ns if n not in have.get(sec, set())]
    if not miss: continue
    add = ['# ditambahkan ensure_symbols.py: tidak ditemukan di XBE ini (0)'] + [f'{n} = {OVERRIDES.get(n, 0)}' for n in miss]
    idx = next((i for i, l in enumerate(lines) if re.match(r'\s*\[%s\]\s*$' % sec, l)), None)
    if idx is None:
        lines += ['', f'[{sec}]'] + add
    else:
        end = next((i for i in range(idx + 1, len(lines)) if re.match(r'\s*\[', lines[i])), len(lines))
        lines[end:end] = add + ['']
    added += [(sec, n) for n in miss]
open(toml, 'w', encoding='utf8').write('\n'.join(lines))

# xbe_symbols menimpa config/game.toml, jadi [[hook]] ditaruh di tools/game_hooks.toml dan ditambahkan di sini.
import os
hp = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'game_hooks.toml')
if os.path.exists(hp):
    cur = open(toml, encoding='utf8').read()
    have_at = set(m.group(1).lower() for m in re.finditer(r'(?m)^\s*at\s*=\s*(0x[0-9A-Fa-f]+)', cur))
    blocks = re.split(r'(?m)^(?=\[\[hook\]\])', open(hp, encoding='utf8').read())
    add = []
    for b in blocks:
        if not b.startswith('[[hook]]'): continue
        m = re.search(r'(?m)^\s*at\s*=\s*(0x[0-9A-Fa-f]+)', b)
        if m and m.group(1).lower() not in have_at:
            add.append(b.rstrip() + '\n')
    if add:
        open(toml, 'a', encoding='utf8').write('\n# hook dari tools/game_hooks.toml\n' + '\n'.join(add))
    print('ensure_symbols: %d hook ditambahkan' % len(add))
print('ensure_symbols: %d nama ditambahkan, %d nilai 0 diganti override' % (len(added), len(fixed)))
for n in fixed: print('   (ganti 0)', n)
for s, n in added: print('  ', s, n)
