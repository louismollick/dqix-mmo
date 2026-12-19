"""A language file's pictures (docs/language-files.md, runtime/pics.c): the Japanese game's own pictures for the
words the English game draws as pictures, made from the player's two ROMs.

    python3 tools/lang_pictures.py <USA rom.nds> <Japan rom.nds> <language file> [fonts/labels.bin]

Writes them into the language file, after a line "#pictures" (base64; an older block is replaced). Nothing of
the ROMs goes anywhere else: the file stays the player's.

What it pairs (the US ROM's picture packs with the Japanese ROM's):
- The US game's per-language packs (X.gp2: X_en.pac) with the Japanese pack holding most of the same entry names
  ("jr_sub_chara_en.bncg" is "jr_sub_chara.bncg" there), packs with every language's maps in one (X.gp2: X.pac,
  its English maps unsuffixed) with the Japanese X.pac, and packs both have under the same name with other
  pictures (data/ani/obj_mm.pac: the field's HUD).
- Backgrounds: per English screen map, the cells whose Japanese twin looks different: the English entry and tile
  the cell must still have when drawn (a cell the game writes its text into stays the game's), and the Japanese
  cell's pixels, in the closest bank of the English palette (the game's palette RAM keeps the English one).
  Maps narrower than the screen (a selected button, a menu's highlighted line) the game copies into a screen's
  map itself, a few rows where it wants them: those go as narrow maps, found by their rows (runtime/pics.c).
- Sprites: each English cell's tiles get the Japanese cell's picture at the same place (cells paired by number,
  or by PAIRS where the files differ), in the English palette.
- Tiles of HD text's digit labels stay the game's (HD text draws those).
"""
import base64, os, re, struct, sys, zlib
import numpy as np


# ---------------------------------------------------------------- the ROMs' files
def nitrofs(path):
    """{path: bytes} of a DS ROM's file system"""
    rom = open(path, 'rb').read()
    fnt_off, fnt_len, fat_off, fat_len = struct.unpack_from('<IIII', rom, 0x40)
    fnt, fat = rom[fnt_off:fnt_off + fnt_len], rom[fat_off:fat_off + fat_len]
    files = {}
    def walk(d, prefix):
        p, fid = struct.unpack_from('<IH', fnt, 8 * (d & 0xfff))
        while fnt[p]:
            t = fnt[p]; n = t & 0x7f; name = fnt[p + 1:p + 1 + n].decode('latin1'); p += 1 + n
            if t & 0x80: walk(struct.unpack_from('<H', fnt, p)[0], prefix + name + '/'); p += 2
            else: a, b = struct.unpack_from('<II', fat, 8 * fid); files[prefix + name] = rom[a:b]; fid += 1
    walk(0xf000, '')
    return files

def lz(src):
    """Level-5's compression (GPC2 entries)"""
    h = struct.unpack_from('<I', src)[0]; m, size, i, out = h & 7, h >> 3, 4, bytearray()
    if m == 0: return bytes(src[4:4 + size])
    if m == 1:
        while len(out) < size:
            flags = src[i]; i += 1
            for b in range(8):
                if len(out) >= size: break
                if flags & (0x80 >> b):
                    x = src[i] << 8 | src[i + 1]; i += 2
                    for _ in range((x >> 12) + 3):
                        if len(out) >= size: break
                        out.append(out[-((x & 0xfff) + 1)])
                else: out.append(src[i]); i += 1
        return bytes(out)
    if m in (2, 3):
        bits = 4 if m == 2 else 8; src = bytes(src) + b'\0' * 8
        tree = i; pos = i + (src[i] + 1) * 2; cur, val, vb = 1, 0, 0
        while len(out) < size:
            word = struct.unpack_from('<I', src, pos)[0]; pos += 4
            for b in range(32):
                if len(out) >= size: break
                bit = word >> (31 - b) & 1; n = src[tree + cur]
                child = (cur & ~1) + (n & 0x3f) * 2 + 2 + bit
                if n & (0x80 >> bit):
                    val |= (src[tree + child] & ((1 << bits) - 1)) << vb; vb += bits
                    if vb == 8: out.append(val & 0xff); val = vb = 0
                    cur = 1
                else: cur = child
        return bytes(out)
    if m == 4:
        while len(out) < size:
            f = src[i]; i += 1
            if f & 0x80: out += bytes([src[i]]) * ((f & 0x7f) + 3); i += 1
            else: out += src[i:i + f + 1]; i += f + 1
        return bytes(out[:size])
    raise ValueError(f'compression {m}')

def gpc2(g, name):
    """an entry of a GPC2 archive by its name (entries are known by the name's CRC32), or None"""
    if g[:4] != b'GPC2': return None
    count = struct.unpack_from('<H', g, 4)[0] & 0xfff
    hl, il, first = [struct.unpack_from('<H', g, o)[0] * 4 for o in (6, 8, 10)]
    info, c = lz(g[hl:hl + il]), zlib.crc32(name.encode())
    for k in range(count):
        crc, off, size = struct.unpack_from('<III', info, 12 * k)
        if crc == c: o = (off & 0xffffff) * 4 + first; return lz(g[o:o + (size & 0xffffff)])
    return None

def entries(d):
    """a picture pack's entries {name: chunk}: a Nitro archive, or Level-5's (a 0x40-byte name, then u32 header
    size, data size, offset of the next entry)"""
    if d[:4] == b'NARC':
        p = struct.unpack_from('<H', d, 0xC)[0]; sz, n = struct.unpack_from('<IH', d, p + 4)
        fat = [struct.unpack_from('<II', d, p + 12 + 8 * i) for i in range(n)]
        p += sz; fsz = struct.unpack_from('<I', d, p + 4)[0]; fnt = d[p + 8:p + fsz]; names = []
        q = struct.unpack_from('<I', fnt, 0)[0]
        while q < len(fnt) and fnt[q]:
            l = fnt[q] & 0x7f; names.append(fnt[q + 1:q + 1 + l].decode('latin1')); q += 1 + l + (2 if fnt[q] & 0x80 else 0)
        base = p + fsz + 8
        return {nm: d[base + a:base + b] for nm, (a, b) in zip(names, fat)}
    out, off = {}, 0
    while off + 0x4c <= len(d):
        hsz, size, nxt = struct.unpack_from('<III', d, off + 0x40)
        name = d[off:off + 0x40].split(b'\0')[0].decode('latin1')
        if name: out[name] = d[off + hsz: off + hsz + size]
        if not nxt: break
        off += nxt
    return out

def payload(c):
    """(kind, the bytes the game puts in VRAM / palette RAM)"""
    k = c[:4]
    try:
        if k in (b'CHAR', b'SCRN'): return k.decode(), c[16:16 + struct.unpack_from('<I', c, 12)[0]]
        if k == b'PALT': return 'PALT', c[12:12 + struct.unpack_from('<I', c, 8)[0]]
        if k == b'RGCN': o = c.index(b'RAHC'); return 'RGCN', c[o + 0x20: o + 0x20 + struct.unpack_from('<I', c, o + 0x18)[0]]
        if k == b'RECN': return 'RECN', c
        if k == b'RLCN': o = c.index(b'TTLP'); return 'RLCN', c[o + 0x18: o + 0x18 + struct.unpack_from('<I', c, o + 0x10)[0]]
    except (ValueError, struct.error): pass
    return k.decode('latin1'), None

def pairs(us, jp):
    """[(name, US entries, JP entries with the US names)]"""
    jpk = {}
    for p, d in jp.items():
        if p.endswith('.pac'):
            try: jpk[p] = entries(d)
            except (ValueError, struct.error, IndexError): pass
    res = []
    plain = lambda e: {k.replace('_en.', '.') for k in e}
    for p, g in sorted(us.items()):                     # X.gp2: X_en.pac
        if not p.endswith('.gp2'): continue
        nm = os.path.basename(p)[:-4] + '_en.pac'
        d = gpc2(g, nm)
        if not d:                                        # X.gp2: X.pac, every language's maps in it ("cm_eyecol.bnsc"
            one = p[:-4] + '.pac'                        # the English, "cm_eyecol_de.bnsc"...): character creation's
            d = gpc2(g, os.path.basename(one))
            u = entries(d) if d else {}
            if one in jpk and any(re.search(r'_(de|fr)\.bnsc$', k) for k in u): res.append((os.path.basename(one), u, jpk[one]))
            continue
        u = entries(d)
        blocks = lambda e: {v[i:i + 32] for v in e.values() for i in range(0, len(v) - 31, 32)}
        ub = blocks(u)                                   # (ties: the one with most of the same picture data)
        best = max(jpk, key=lambda q: (len(plain(jpk[q]) & plain(u)), len(plain(jpk[q]) & plain(u)) and len(blocks(jpk[q]) & ub)))
        j = jpk[best] if plain(jpk[best]) & plain(u) else {}
        j = {**{k: j[k.replace('_en.', '.')] for k in u if k not in j and k.replace('_en.', '.') in j}, **j}
        if j: res.append((nm, u, j))
    for p in sorted(us):                                 # the same pack in both, with other pictures
        if p.endswith('.pac') and p in jp and us[p] != jp[p] and p in jpk:
            try: res.append((p, entries(us[p]), jpk[p]))
            except (ValueError, struct.error, IndexError): pass
    return res


# ---------------------------------------------------------------- pictures
def tiles4(b): a = np.frombuffer(b, 'u1'); t = np.zeros(len(a) * 2, 'u1'); t[0::2] = a & 15; t[1::2] = a >> 4; return t.reshape(-1, 8, 8)
def pack4(t): f = t.reshape(-1); return bytes((f[0::2] | (f[1::2] << 4)).astype('u1'))
def rgb(p): a = np.frombuffer(p, '<u2').astype(int); return np.stack([a & 31, (a >> 5) & 31, (a >> 10) & 31], -1)
def flipped(t, e): t = t[:, ::-1] if e & 0x400 else t; return t[::-1] if e & 0x800 else t
def closest(col, opaque, pal):
    """pixels' colours as indexes 1-15 of a 16-colour bank (0 where not opaque), and the error"""
    d = ((col[..., None, :] - pal[None, None, 1:, :]) ** 2).sum(-1)
    return np.where(opaque, d.argmin(-1) + 1, 0).astype('u1'), int(np.where(opaque, d.min(-1), 0).sum())

def fnv64(b):
    h = 14695981039346656037
    for x in b: h ^= x; h = (h * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return h
def digit_keys(path):
    """the tiles (hashes) of HD text's labels with no letters"""
    if not path or not os.path.exists(path): return set()
    d = open(path, 'rb').read(); nl, nk, nt = struct.unpack('<3I', d[4:16]); o = 16 + 84 * nl
    num = {i for i in range(nl) if not re.search('[A-Za-z]', d[16 + 84 * i: 16 + 84 * i + 48].split(b'\0')[0].decode('latin1'))}
    return {struct.unpack_from('<Q', d, o + 12 * k)[0] for k in range(nk) if struct.unpack_from('<H', d, o + 12 * k + 8)[0] in num}

def partner(e, scn, kind, need=0):
    """the CHAR/PALT (or a sprite file's RLCN) a screen map uses: most name words in common ("cm_sex_back_npc" ->
    "cm_sex_npc_pltt"), then a CHAR with all the tiles the map uses, then the fewest other words ("cm_sex_back" ->
    "cm_sex_pltt", not the npc one: another screen's colours), then the biggest"""
    words = lambda n: {w.rstrip('0123456789') for w in n.split('.')[0].split('_')}   # ("cm_figure_man_sel01": its sel_chara)
    c = [k for k in e if payload(e[k])[0] == kind]
    key = lambda k: (len(words(k) & words(scn)), kind != 'CHAR' or len(payload(e[k])[1]) // 32 > need,
                     -len(words(k) - words(scn)), len(payload(e[k])[1]))
    return max(c, key=key) if c else None

# Where the two layouts clash (the English game writes its text where the Japanese picture has words), by map: cells
# (x0, y0, x1, y1; ends exclusive) left English ("keep": HD text's label shows the translation there), cells under
# a kept label whose letters' tails are taken out ("tails"), and Japanese cells showing units of its own text where
# the English game writes something else ("fill": shown as its cell (sx, sy), plain, instead). A map whose Japanese
# twin has another name: "twin", with "only" the cells taken from it.
RULES = {
    # item info: the Japanese price labels take two rows, where the English game writes the price
    'item.bnsc': {'keep': [(21, 3, 31, 13)], 'tails': [(23, 5, 30, 6), (23, 10, 30, 11)]},
    # battle records: the English game writes "98:33" where the Japanese picture has 時間 and 分
    'jr_sub_background_en.bnsc': {'fill': [(4, 6, 12, 8, 2, 7), (4, 11, 12, 13, 2, 7)]},
    # character creation's name page: a map per keyboard, where the Japanese game has kana ones. Only the heading
    # ("Name": なまえ) is the Japanese one's: the keys stay English, the only letters the US game takes for a name
    **{f'cm_name_{kb}.bnsc': {'twin': 'cm_name_hiragana.bnsc', 'only': [(0, 0, 16, 4)]}
       for kb in ('capital', 'small', 'symbol', 'europe')},
}
twin = lambda k: RULES.get(k, {}).get('twin', k)
def inside(rects, i): y, x = divmod(i, 32); return any(x0 <= x < x1 and y0 <= y < y1 for x0, y0, x1, y1, *_ in rects)

def untail(t, above, P, PA):
    """a cell under a label without the letters' tails: in its top 3 rows, the label's darkest colour (the cell
    above's) becomes the commonest other colour of the row"""
    ink = PA[above[above > 0]].sum(-1).min() if (above > 0).any() else -1
    t = t.copy()
    for r in range(3):
        dark = (P[t[r]].sum(-1) <= ink + 6) & (t[r] > 0)
        if dark.any() and (~dark).any():
            v, c = np.unique(t[r][~dark], return_counts=True); t[r][dark] = v[np.argmax(c)]
    return t

def map_cells(nm, k, u, j, digits):
    """(English map bytes, English tiles, [cell], width in tiles) for a screen map, or None"""
    jk = twin(k); a, b = payload(u[k])[1], payload(j[jk])[1]
    w = struct.unpack_from('<H', u[k], 4)[0]
    if a is None or b is None or len(a) != len(b) or not w or len(a) % (64 if w >= 32 else 2 * w): return None
    ue, je = np.frombuffer(a, '<u2'), np.frombuffer(b, '<u2')
    uc, jc = partner(u, k, 'CHAR', int((ue & 0x3ff).max())), partner(j, jk, 'CHAR', int((je & 0x3ff).max()))
    up, jpl = partner(u, k, 'PALT'), partner(j, jk, 'PALT')
    if not (uc and jc and up and jpl): return None
    UC, JC, UPB = payload(u[uc])[1], payload(j[jc])[1], payload(u[up])[1]
    if a == b and UC == JC and UPB == payload(j[jpl])[1]: return None          # (the same picture)
    if struct.unpack_from('<H', u[uc], 4)[0] * 32 != len(UC): return None     # (16-colour tiles only)
    UT, JT, UP, JP = tiles4(UC), tiles4(JC), rgb(UPB), rgb(payload(j[jpl])[1])
    bank16 = lambda P, n: P[np.minimum(np.arange(n * 16, n * 16 + 16), len(P) - 1)]
    rule, cells = RULES.get(k, {}), []
    for i in range(len(ue)):
        eu, ej = int(ue[i]), int(je[i])
        if (eu & 0x3ff) >= len(UT): continue
        ut = UT[eu & 0x3ff]; t = flipped(ut, eu)
        if inside(rule.get('tails', []), i):
            ea = int(ue[i - 32]); nt = untail(t, flipped(UT[ea & 0x3ff], ea), bank16(UP, eu >> 12), bank16(UP, ea >> 12))
            if not np.array_equal(nt, t): cells.append((i, eu >> 12, eu, pack4(ut), pack4(nt)))
            continue
        if inside(rule.get('keep', []), i) or not inside(rule.get('only', [(0, 0, 32, 64)]), i) or fnv64(pack4(ut)) in digits: continue
        for x0, y0, x1, y1, sx, sy in rule.get('fill', []):
            if inside([(x0, y0, x1, y1)], i): ej = int(je[sy * 32 + sx])
        if (ej & 0x3ff) >= len(JT): continue
        jt = flipped(JT[ej & 0x3ff], ej)
        col = bank16(JP, ej >> 12)[jt]
        best = min((closest(col, jt > 0, bank16(UP, n)) + (n,) for n in range(16)), key=lambda r: r[1])
        nt, _, n = best
        if np.array_equal(t > 0, nt > 0) and np.array_equal(bank16(UP, eu >> 12)[t], bank16(UP, n)[nt]): continue   # looks the same
        cells.append((i, n, eu, pack4(ut), pack4(nt)))
    return a, UC, cells, w

# sprites
SZ = {(0, 0): (8, 8), (0, 1): (16, 16), (0, 2): (32, 32), (0, 3): (64, 64), (1, 0): (16, 8), (1, 1): (32, 8), (1, 2): (32, 16),
      (1, 3): (64, 32), (2, 0): (8, 16), (2, 1): (8, 32), (2, 2): (16, 32), (2, 3): (32, 64)}
def ncer(c):
    """cells: [[object]] (positions in the cell, tile in 32-byte units)"""
    ko = c.index(b'KBEC'); n, bt = struct.unpack_from('<HH', c, ko + 8); coff, mapping = struct.unpack_from('<II', c, ko + 12)
    base = ko + 8 + coff; es = 16 if bt == 1 else 8; oam = base + n * es; cells = []
    for i in range(n):
        no, _, oo = struct.unpack_from('<HHI', c, base + i * es); objs = []
        for q in range(no):
            a0, a1, a2 = struct.unpack_from('<HHH', c, oam + oo + 6 * q)
            w, h = SZ[(a0 >> 14, a1 >> 14)]; y, x = a0 & 0xff, a1 & 0x1ff
            objs.append(dict(x=x - 512 if x >= 256 else x, y=y - 256 if y >= 128 else y, w=w, h=h, tile=(a2 & 0x3ff) << (mapping & 7),
                             pal=a2 >> 12, hf=(a1 >> 12) & 1, vf=(a1 >> 13) & 1))
        cells.append(objs)
    return cells
def objpix(o, T):
    """an object's pixels as shown (h, w), and per pixel its (tile, row, column) in the sheet"""
    w, h = o['w'], o['h']; img = np.zeros((h, w), 'u1'); src = np.zeros((h, w, 3), int)
    for ty in range(h // 8):
        for tx in range(w // 8):
            ti = o['tile'] + ty * (w // 8) + tx
            for py in range(8):
                for px in range(8):
                    X, Y = tx * 8 + px, ty * 8 + py
                    if o['hf']: X = w - 1 - X
                    if o['vf']: Y = h - 1 - Y
                    img[Y, X] = T[ti, py, px] if ti < len(T) else 0; src[Y, X] = (ti, py, px)
    return img, src
C0, CW = 256, 640                                     # cells' canvas: origin, size (objects at -256..255, 64 wide)
def draw(cell, T, P):
    """a cell's picture: colours (CW, CW) and where it is opaque, its origin at (C0, C0)"""
    col = np.zeros((CW, CW, 3), int); m = np.zeros((CW, CW), bool)
    for o in reversed(cell):                            # (the first object on top)
        img, _ = objpix(o, T); x, y, op = o['x'] + C0, o['y'] + C0, img > 0
        col[y:y + o['h'], x:x + o['w']][op] = P[np.minimum(o['pal'] * 16 + img[op], len(P) - 1)]; m[y:y + o['h'], x:x + o['w']] |= op
    return col, m
# Sprite files whose cells don't line up: which English cell shows which Japanese one (by eye). Cells left out stay
# English (their words have no picture in the Japanese file).
PAIRS = {
    'obj_sta_en.pac': [(0, 7), (1, 1), (2, 6)],                 # Back, Change Category, Change Character
    'clmm_en.pac': [(i, i) for i in range(15)],
    'obj_pm_en.pac': [(6, 0), (7, 1)],                          # Back to Quester's Rest
    'oqlst_en.pac': [(6, 6), (7, 7)],                           # Story
    'otm_en.pac': [(6, 6), (7, 7), (8, 8)],                     # Show Info, Hide Info, Back
    'obj_tm_en.pac': [], 'obj_pro_en.pac': [], 'oiij_en.pac': [], 'oiir_en.pac': [],
    'oq2_en.pac': [],                                           # ("CLEAR!!" in both)
}
def sheets(nm, u, j):
    """[(English sheet bytes, with the Japanese cells)] of a pack's sprites"""
    kinds = lambda e, m: [k for k in e if e[k][:4] == m]
    ug, uc, ul, jg, jl = kinds(u, b'RGCN'), kinds(u, b'RECN'), kinds(u, b'RLCN'), kinds(j, b'RGCN'), kinds(j, b'RLCN')
    out = []
    if not (ug and uc and ul and jg and jl): return out
    for n, cu in enumerate(uc):
        if cu not in j: continue
        gu = ug[min(n, len(ug) - 1)]; gj = gu if gu in j else jg[min(n, len(jg) - 1)]
        if struct.unpack_from('<I', u[gu], u[gu].index(b'RAHC') + 12)[0] != 3: continue      # (16-colour sheets only)
        ub = payload(u[gu])[1]; UC, JC = ncer(u[cu]), ncer(j[cu])
        UT, JT = tiles4(ub), tiles4(payload(j[gj])[1])
        up = partner(u, cu, 'RLCN'); jpl = up if up in j else partner(j, cu, 'RLCN')
        UP, JP = rgb(payload(u[up])[1]), rgb(payload(j[jpl])[1])
        pr = PAIRS.get(nm, [(i, i) for i in range(len(UC))] if len(UC) == len(JC) else [])
        if not pr or not len(UP) or not len(JP): continue
        NT, owner = UT.copy(), {}
        for ci, cj in pr:
            jcol, jm = draw(JC[cj], JT, JP)
            # where the English picture is: the Japanese one goes there (its left edge, centred on its height). Each
            # game places its cells itself, so a Japanese cell's own offsets don't line up with the English game's
            # (the attributes screen's "Y キャラ変更" stood above "B もどる").
            _, um = draw(UC[ci], UT, UP)
            if um.any() and jm.any():
                (uy, ux), (jy, jx) = np.nonzero(um), np.nonzero(jm)
                dy = int(round((uy.min() + uy.max() - jy.min() - jy.max()) / 2)); dx = int(ux.min() - jx.min())
                jcol, jm = np.roll(jcol, (dy, dx), (0, 1)), np.roll(jm, (dy, dx), (0, 1))
            for o in UC[ci]:
                _, src = objpix(o, UT); x, y = o['x'] + C0, o['y'] + C0
                pal = UP[np.minimum(np.arange(o['pal'] * 16, o['pal'] * 16 + 16), len(UP) - 1)]
                idx, _ = closest(jcol[y:y + o['h'], x:x + o['w']], jm[y:y + o['h'], x:x + o['w']], pal)
                for Y in range(o['h']):
                    for X in range(o['w']):
                        key = tuple(src[Y, X])
                        if key[0] >= len(NT) or owner.get(key, idx[Y, X]) != idx[Y, X]: continue   # (a tile two cells share: the first's)
                        owner[key] = idx[Y, X]; NT[key] = idx[Y, X]
        out.append((ub, pack4(NT)))
    return out

def build(us, jp, labels=None):
    """the pictures file (runtime/pics.c)"""
    digits = digit_keys(labels)
    maps, narrow, sheet_pairs, seen = [], [], [], set()
    bad = (ValueError, struct.error, IndexError, TypeError, KeyError)       # (a pack this doesn't read: left English)
    for nm, u, j in pairs(us, jp):
        for k in u:
            if twin(k) not in j or payload(u[k])[0] != 'SCRN': continue
            try: r = map_cells(nm, k, u, j, digits)
            except bad: continue
            if not r or (r[0], r[1]) in seen: continue
            seen.add((r[0], r[1]))
            if r[3] < 32:                                      # (a map the game copies into a screen's, row by row)
                if r[2]: narrow.append((r[3], r[0], r[2]))
                continue
            same = [m for m in maps if m[0] == r[0]]           # (the same map with other tiles: its cells join the first's)
            if same: same[0][1].extend(r[2])
            elif r[2]: maps.append((r[0], r[2]))
        try: sp = sheets(nm, u, j)
        except bad: sp = []
        for ub, nb in sp:
            if ub in seen: continue
            nb = b''.join(ub[i:i + 32] if fnv64(ub[i:i + 32]) in digits else nb[i:i + 32] for i in range(0, len(ub), 32))
            if nb != ub: seen.add(ub); sheet_pairs.append((ub, nb))
    out = bytearray(b'DQPX' + struct.pack('<IIII', 3, len(maps), len(sheet_pairs), len(narrow)))
    for a, cells in maps:
        out += struct.pack('<II', len(a), len(cells)) + a
        for i, bank, eu, ut, nt in cells: out += struct.pack('<HBBH', i, bank, 0, eu) + ut + nt
    for a, b in sheet_pairs: out += struct.pack('<I', len(a)) + a + b
    for w, a, cells in narrow:
        out += struct.pack('<HHI', w, len(a) // 2 // w, len(cells)) + a
        for i, bank, eu, ut, nt in cells: out += struct.pack('<HBBH', i, bank, 0, eu) + ut + nt
    print(f'{len(maps)} maps ({sum(len(c) for _, c in maps)} cells), {len(narrow)} narrow maps '
          f'({sum(len(c) for _, _, c in narrow)} cells), {len(sheet_pairs)} sprite sheets', file=sys.stderr)
    return bytes(out)

if __name__ == '__main__':
    if len(sys.argv) < 4: sys.exit(__doc__)
    us, jp = nitrofs(sys.argv[1]), nitrofs(sys.argv[2])
    pics = build(us, jp, sys.argv[4] if len(sys.argv) > 4 else os.path.join(os.path.dirname(__file__), '../fonts/labels.bin'))
    text = re.split(r'\n#pictures\r?\n', open(sys.argv[3], encoding='utf-8').read() + '\n')[0].rstrip('\r\n')
    with open(sys.argv[3], 'w', encoding='utf-8') as f: f.write(text + '\n#pictures\n' + base64.encodebytes(pics).decode())
