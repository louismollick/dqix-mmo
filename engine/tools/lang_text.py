"""A language file's text (docs/language-files.md): the Japanese game's own lines, paired with the US game's,
made from the player's two ROMs.

    python3 engine/tools/lang_text.py <USA rom.nds> <Japan rom.nds> <out file> [--keep <older language file>]...

--keep: lines this tool can't pair from the ROMs are taken from older language files, the first that has the line
(hand-paired lines the Japanese game keeps in its program code, and lines translated by an AI, flagged `ai`). A
line paired here wins over theirs. Then run lang_pictures.py on the out file for the pictures.

How the lines are paired (every US text file `X_en.*` with the Japanese file holding the same text):
- Tables by id (the same id holds the same line in both games): `.nat` tables, the system files' text records,
  battle messages, item and monster names, map names, profile words, tips.
- Scripts (dialogue, cutscenes, menus' message files): the US file and its Japanese twin (the same name: a
  scenario's `X.gp2: NNN_en.bin` is `X.msg: NNN.bin`) have the same code with the text's offsets in it. Where
  the code is the same word for word, each text offset pairs with the one at the same place. Where it isn't
  (records added or dropped in the translation), the code is aligned (difflib) and offsets in runs of 3 or more
  agreeing words pair. Lines still unpaired are looked for in the town's other versions (the same NPC's file
  in C01L0, C01Q0...), then in any Japanese script whose code is most like it, kept only when the two lines
  look alike (speaker, names, numbers, pages).
- An English line seen with several Japanese ones (a line the US game reuses) takes the most common.
"""
import collections, difflib, os, re, struct, sys, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lang_pictures import nitrofs, lz, gpc2  # noqa: E402

# ---------------------------------------------------------------- the ROMs' files
def narc(d):
    """{name or index: bytes} of a Nitro archive, or None"""
    if d[:4] != b'NARC': return None
    try:
        p = struct.unpack_from('<H', d, 0xC)[0]; sz, n = struct.unpack_from('<IH', d, p + 4)
        fat = [struct.unpack_from('<II', d, p + 12 + 8 * i) for i in range(n)]
        p += sz; fsz = struct.unpack_from('<I', d, p + 4)[0]; fnt = d[p + 8:p + fsz]; names = []
        q = struct.unpack_from('<I', fnt, 0)[0]
        if len(fnt) > 8 and q < len(fnt):
            while q < len(fnt) and fnt[q]:
                l = fnt[q] & 0x7f; names.append(fnt[q + 1:q + 1 + l].decode('latin1')); q += 1 + l + (2 if fnt[q] & 0x80 else 0)
        base = p + fsz + 8
        return {(names[i] if i < len(names) else i): d[base + a:base + b] for i, (a, b) in enumerate(fat)}
    except (struct.error, IndexError):
        return None

def gpc2_entries(g):
    """[(crc, bytes)] of a GPC2 archive"""
    count = struct.unpack_from('<H', g, 4)[0] & 0xfff
    hl, il, first = [struct.unpack_from('<H', g, o)[0] * 4 for o in (6, 8, 10)]
    info = lz(g[hl:hl + il]); out = []
    for k in range(count):
        crc, off, size = struct.unpack_from('<III', info, 12 * k)
        o = (off & 0xffffff) * 4 + first
        try: out.append((crc, lz(g[o:o + (size & 0xffffff)])))
        except (ValueError, IndexError, struct.error): pass
    return out

def blz(d):
    """Nintendo's backwards LZ (the ARM9 program and its overlays)"""
    if len(d) < 8: return bytes(d)
    enc_hdr, extra = struct.unpack_from('<II', d, len(d) - 8)
    hdr, enc = enc_hdr >> 24, enc_hdr & 0xFFFFFF
    if hdr < 8 or enc > len(d): return bytes(d)
    out = bytearray(d) + bytearray(extra); src, dst, end = len(d) - hdr, len(out), len(d) - enc
    while src > end:
        src -= 1; flags = d[src]
        for b in range(8):
            if src <= end: break
            if flags & (0x80 >> b):
                src -= 2; v = d[src] | d[src + 1] << 8
                for _ in range((v >> 12) + 3): dst -= 1; out[dst] = out[dst + (v & 0xFFF) + 3]
            else: src -= 1; dst -= 1; out[dst] = d[src]
    return bytes(out)

def program(path):
    """{name: bytes}: a ROM's ARM9 program and overlays, decompressed"""
    rom = open(path, 'rb').read(); out = {}
    a9o, _, _, a9s = struct.unpack_from('<IIII', rom, 0x20); arm9 = rom[a9o:a9o + a9s]
    out['arm9'] = blz(arm9[:-12] if arm9[-12:-8] == b'\x21\x06\xc0\xde' else arm9)
    ovt_o, ovt_s = struct.unpack_from('<II', rom, 0x50); fat_o = struct.unpack_from('<I', rom, 0x48)[0]
    for i in range(ovt_s // 32):
        oid, _, _, _, _, _, fid, flags = struct.unpack_from('<IIIIIIII', rom, ovt_o + i * 32)
        s, e = struct.unpack_from('<II', rom, fat_o + fid * 8)
        out[f'ov{oid:02d}'] = blz(rom[s:e]) if flags & 0x01000000 else rom[s:e]
    return out

EXTS = ['bin', 'nat', 'pac', 'lia', 'spr', 'dat', 'tbl', 'mes', 'msg']
def us_texts(us):
    """[(archive path, inner name, bytes)]: every English text file of the US ROM (X.gp2's X_en.* and NNN_en.bin)"""
    out = []
    for p, g in sorted(us.items()):
        if not p.endswith('.gp2') or g[:4] != b'GPC2': continue
        base = os.path.basename(p)[:-4]
        names = {zlib.crc32(f'{base}_en.{e}'.encode()): f'{base}_en.{e}' for e in EXTS}
        names.update({zlib.crc32(f'{n:03d}_en.bin'.encode()): f'{n:03d}_en.bin' for n in range(1000)})
        for crc, d in gpc2_entries(g):
            if crc in names and not names[crc].endswith(('.pac', '.spr', '.lia')): out.append((p, names[crc], d))
    return out

# ---------------------------------------------------------------- text formats
def msg_ok(d):
    """a script / message file: header (?, text start, text length, ?), code words, then the text"""
    if not d or len(d) < 32: return False
    _, ts, tl, _ = struct.unpack_from('<IIII', d, 0)
    return 16 <= ts < len(d) and ts + tl <= len(d) and tl > 0 and ts % 4 == 0

def starts(d):
    """(text start, {offset: line}) of a script file"""
    _, ts, tl, _ = struct.unpack_from('<IIII', d, 0); out = {}; o = 0
    for s in d[ts:ts + tl].split(b'\0'): out[o] = s; o += len(s) + 1
    return ts, out

def same_code(u, j):
    """[(en, jp)] when the two scripts' code is the same but for text offsets, else None"""
    uts, us = starts(u); jts, js = starts(j)
    if uts != jts or u[:4] != j[:4]: return None
    utl, jtl = struct.unpack_from('<I', u, 8)[0], struct.unpack_from('<I', j, 8)[0]
    at = lambda d, ts, o: d[ts + o:d.index(b'\0', ts + o)]       # (an offset into a line: its end)
    res = []
    for i in range(16, uts, 4):
        a, b = struct.unpack_from('<I', u, i)[0], struct.unpack_from('<I', j, i)[0]
        if a in us and b in js: res.append((us[a], js[b]))
        elif a != b and a < utl and b < jtl: res.append((at(u, uts, a), at(j, jts, b)))
        elif a != b: return None
    if us.get(0) and js.get(0): res.append((us[0], js[0]))
    return res

def tokens(d):
    """a script's code words (a text offset as -1) and the line each points at"""
    ts, st = starts(d); t, p = [], []
    for i in range(16, ts, 4):
        w = struct.unpack_from('<I', d, i)[0]
        if w in st and st[w]: t.append(-1); p.append(st[w])
        else: t.append(w); p.append(None)
    return t, p

def aligned(ut, up, jt, jp, run=3):
    """[(en, jp)] of text offsets in runs of `run`+ agreeing code words"""
    res = []
    for i, j, k in difflib.SequenceMatcher(None, ut, jt, autojunk=False).get_matching_blocks():
        if k < run: continue
        res += [(up[i + q], jp[j + q]) for q in range(k) if up[i + q] and jp[j + q]]
    return res

def nat(d):
    """{id: line} of an id table (u32 header, (u32 id, u32 offset) pairs, the lines), or None"""
    if not d or len(d) < 20: return None
    n = 0
    while 4 + 8 * (n + 1) <= len(d):
        a, o = struct.unpack_from('<II', d, 4 + 8 * n)
        if a > 0xFFFFF or o > len(d): break
        n += 1
    for k in range(n, 0, -1):
        base, out = 4 + 8 * k, {}
        for i in range(k):
            a, o = struct.unpack_from('<II', d, 4 + 8 * i); q = base + o
            if q >= len(d) or (q > base and d[q - 1] != 0): break
            e = d.find(b'\0', q); out[a] = d[q:e if e >= 0 else len(d)]
        else:
            if out: return out
    return None

def records(d):
    """{(id, k): line}: a system file's text records (op 0x64/0x67 with an id and text offsets)"""
    if not msg_ok(d): return {}
    ts, st = starts(d); out = {}
    for m in re.finditer(rb'[\x64\x67]\x00[\x02-\x08]\x01', d[:ts]):
        o = m.start()
        if (o - 16) % 4: continue
        n = d[o + 2]; args = struct.unpack_from(f'<{n}I', d, o + 4) if o + 4 + 4 * n <= ts else ()
        for k, a in enumerate(args[1:]):
            if a in st and st[a]: out[(args[0], k)] = st[a]
    return out

# ---------------------------------------------------------------- Japanese text -> the file's form
def jp_text(e, j):
    """the Japanese line as the file writes it: furigana dropped, names and numbers as the English tags, the
    speaker as //name//, new lines as \\n"""
    t = j.decode('cp932', 'replace')
    t = re.sub(r'\[([^/\]]*)/[^\]]*\]', r'\1', t)
    t = re.sub(r'○ホ主○○?', '<HERO>', t); t = re.sub(r'○ＰＣ○○?', '<LEADER>', t); t = re.sub(r'○自主○○?', '<ADDRESSEE>', t)
    t = re.sub(r'\[数値(\d+)\]', r'<val_\1>', t); t = re.sub(r'\[文字列(\d+)\]', r'<str_\1>', t)
    t = t.replace('[ACTER]', '<ACTOR>').replace('[TARGET]', '<TARGET>').replace('[VAL]', '<val_1>').replace('[WPN]', '<I_NAME>').replace('[ITEM]', '<I_NAME>')
    t = re.sub(r'<IF_OTOKO(_HOST)?>', lambda m: '<IF_HOST_MALE>' if m.group(1) else '<IF_MALE>', t)
    t = re.sub(r'<ELSE_OTOKO(_HOST)?>', lambda m: '<ELSE_HOST_NOT_MALE>' if m.group(1) else '<ELSE_NOT_MALE>', t)
    t = re.sub(r'<END_OTOKO(_HOST)?>', lambda m: '<ENDIF_HOST_MALE>' if m.group(1) else '<ENDIF_MALE>', t)
    en, jpp = e.decode('latin1').split('<PAGE>'), t.split('<PAGE>')
    if len(en) == len(jpp):
        for i, a in enumerate(en):
            if re.match(r'(?:<[^>]*>)*//', a): jpp[i] = re.sub(r'^((?:<[^>]*>)*)([^<\\「]{1,24}?)「', r'\1//\2//「', jpp[i])
        t = '<PAGE>'.join(jpp)
    for g, r in GAIJI.items(): t = t.replace(g, r)
    return t.replace('\t', ' ').replace('\r', '').strip(' ').replace('\n', '\\n')

# the Japanese font's own pictures, drawn in the place of rare kanji (the overlay's font has the kanji): what they show
GAIJI = {'鵝': 'Lv', '鵯': '→', '㌢': '◀', '㌔': '▶', '㍉': 'E'}

def en_text(e): return e.decode('latin1').replace('\n', '\\n')

# ---------------------------------------------------------------- pairing
class Pairs:
    """English line -> Japanese lines seen with it, by how sure the pairing is (lower tier: surer)"""
    def __init__(self): self.d = collections.defaultdict(collections.Counter); self.how = {}
    def add(self, e, j, tier, how):
        if not e or not j or b'\t' in e or not sane(e, j) or (tier >= 2 and not consistent(e, j)): return
        self.d[e][(tier, j)] += 1; self.how.setdefault((e, j), how)
    def best(self):
        """{en: (jp, how)}: the surest tier's most common line"""
        out = {}
        for e, c in self.d.items():
            top = min(t for t, _ in c)
            (t, j), _ = max(((k, n) for k, n in c.items() if k[0] == top), key=lambda kn: kn[1])
            out[e] = (j, self.how[(e, j)])
        return out

def sane(e, j):
    """a pair of about the same amount of text, the English with words in it (not a tag alone: <tri-R>)"""
    el = len(re.sub(rb'[^A-Za-z]', b'', re.sub(rb'<[^>]*>', b'', e)))
    t = re.sub(r'\[([^/\]]*)/[^\]]*\]', r'\1', j.decode('cp932', 'replace'))          # (furigana: the kanji)
    jl = len(re.sub(r'<[^>]*>|\[[^\]]*\]|[\s　]', '', t))
    return el >= 2 and jl <= 2 * el + 12 and not (el > 40 and jl < el / 10)

def consistent(e, j):
    """a line paired by its place alone looks like its English: as many pages, numbers, and Hero/leader names"""
    t = j.decode('cp932', 'replace')
    return (e.count(b'<PAGE>') == t.count('<PAGE>') and len(re.findall(rb'<val_\d', e)) == len(re.findall(r'\[数値\d', t))
            and e.count(b'<HERO>') + e.count(b'<LEADER>') == t.count('○ホ主○') + t.count('○ＰＣ○'))

# ---------------------------------------------------------------- tables the general rules don't read
def nat16(d):
    """{id: (singular, plural)}: item names (u32 header: count in its low 12 bits; (singular, plural, ?, id)
    records of 16 bytes; then the text)"""
    n = struct.unpack_from('<I', d)[0] & 0xfff; base = 4 + 16 * n
    if base >= len(d): return None
    out = {}
    for i in range(n):
        o1, o2, _, a = struct.unpack_from('<4I', d, 4 + 16 * i)
        txt = lambda o: d[base + o:d.index(b'\0', base + o)] if base + o < len(d) else b''
        out[a] = (txt(o1), txt(o2))
    return out

def table8(d):
    """{id: line}: battle messages (8-byte header, id 0's offset, then (id, offset) pairs, then the text)"""
    ents = [(0, struct.unpack_from('<I', d, 8)[0])]; p = 12
    while p + 8 <= len(d):
        a, o = struct.unpack_from('<II', d, p)
        if a <= ents[-1][0] or a > 100000 or o > len(d): break
        ents.append((a, o)); p += 8
    base = 12 + 8 * (len(ents) - 1)
    return {a: d[base + o:d.index(b'\0', base + o)] for a, o in ents if base + o < len(d)}

MODEL = rb'[zb]\d{3}[a-z]'
def models(d):
    """{model code: names}: monster names, each before its model code (z123a, a boss's b004a): the US one's
    singular and plural (a boss: its name), the Japanese one's name"""
    ss = d.split(b'\0'); m = {}; last = -1
    for i, s in enumerate(ss):
        if re.fullmatch(MODEL, s):
            m.setdefault(s, tuple(x for x in ss[max(last + 1, i - 2):i] if x)); last = i
    return m

def recs67(d):
    """{id: [lines]}: a tips file's records (op 0x67: id, then text offsets)"""
    base = struct.unpack_from('<I', d, 4)[0]; o = 16; out = {}
    while o + 4 <= base:
        if d[o:o + 4] == b'\xff' * 4: break
        op, n, _ = struct.unpack_from('<HBB', d, o)
        if o + 4 + 4 * n > base: break
        args = struct.unpack_from(f'<{n}I', d, o + 4); o += 4 + 4 * n
        if op == 0x67 and n >= 2:
            ls = []
            for a in args[1:]:
                e = d.find(b'\0', base + a); ls.append(d[base + a:e] if e >= 0 else b'')
            out[args[0]] = ls
    return out

def maplist(d):
    """[lines] of the region names (maplist9.bin), in record order"""
    base = struct.unpack_from('<I', d, 4)[0]; o = 16; out = []
    while o + 4 <= base:
        if d[o:o + 4] == b'\xff' * 4: break
        op, n, _ = struct.unpack_from('<HBB', d, o); o += 4
        if op == 0x67: o += 8
        args = struct.unpack_from(f'<{n}I', d, o); o += 4 * n
        if op == 0x67:
            for a in args:
                if base + a < len(d) and (not a or d[base + a - 1] == 0): out.append(d[base + a:d.find(b'\0', base + a)])
                else: out.append(None)
    return out

def build(us_rom, jp_rom, log=print):
    us, jp = nitrofs(us_rom), nitrofs(jp_rom)
    texts = us_texts(us)
    log(f'US text files: {len(texts)}')
    P = Pairs()
    narcs = {}
    def members(p):
        if p not in narcs: narcs[p] = narc(jp[p]) if p in jp else None
        return narcs[p] or {}
    # every Japanese file and NARC member: by base name (lower case), the scripts with their code, the id tables
    blobs = []
    for p, d in jp.items():
        if not p.startswith('data/'): continue
        blobs += [(f'{p}:{nm}', m) for nm, m in members(p).items()] if d[:4] == b'NARC' else [(p, d)]
    by_base = collections.defaultdict(list)
    for nm, d in blobs: by_base[os.path.basename(nm.split(':')[-1] if ':' in nm else nm).rsplit('.', 1)[0].lower()].append((nm, d))
    jmsg = []                                              # (name, bytes, code tokens): scripts outside scenario/event packs
    for nm, d in blobs:
        if msg_ok(d) and not ('/scenario/' in nm and '.msg:' in nm) and '/event' not in nm and '/evspt' not in nm:
            try: jmsg.append((nm, d, tokens(d)[0]))
            except struct.error: pass
    jtab = [(nm, t) for nm, d in blobs for t in [nat(d) if not msg_ok(d) else None] if t and len(t) >= 2]
    log(f'Japanese files: {len(blobs)} ({len(jmsg)} scripts, {len(jtab)} id tables)')

    def twin_scripts(arc, nm, u):
        """the Japanese twins of a US script: the same name (in the same folder first), else the most alike code"""
        d, f = os.path.split(arc); base = f[:-4]
        if nm[:3].isdigit():                               # a scenario script: X.msg's NNN.bin
            j = members(f'{d}/{base}.msg').get(nm.replace('_en', ''))
            return [j] if j else []
        if nm.startswith('ev'):                            # a cutscene: evN.pac's member with the same header
            return [m for m in members(f'{d}/{base}.pac').values() if m[:8] == u[:8]]
        same = sorted(by_base.get(nm.rsplit('_en', 1)[0].lower(), []), key=lambda x: not x[0].startswith(d))
        same = [m for _, m in same if msg_ok(m)]
        if same: return same[:1]
        # else the most alike code, from a file of a like name (sta_skl: sta_skill, ttldata: titledata) unless the
        # code is very alike (record tables all look alike: those by their lines, below)
        rec, ut, best = bool(records(u)), tokens(u)[0], []
        base = nm.rsplit('_en', 1)[0].lower()
        for jn, j, jt in jmsg:
            if not (0.6 < len(jt) / max(1, len(ut)) < 1.6): continue
            name = difflib.SequenceMatcher(None, base, os.path.basename(jn.split(':')[-1]).rsplit('.', 1)[0].lower()).ratio()
            if rec and name < 0.7: continue
            sm = difflib.SequenceMatcher(None, ut, jt, autojunk=False)
            if name < 0.7 and (sm.real_quick_ratio() < 0.85 or sm.quick_ratio() < 0.85): continue
            r = sm.ratio()
            if r >= 0.85 or name >= 0.7: best.append((name >= 0.7, r, jn, j))
        best.sort(key=lambda x: x[:2], reverse=True)
        return [j for *_, j in best[:1]]

    unpaired = []
    for arc, nm, u in texts:
        if msg_ok(u):
            twins = twin_scripts(arc, nm, u)
            got = set()
            for j in twins:                                # 1. the same code
                if not msg_ok(j): continue
                pr = same_code(u, j)
                if pr is not None:
                    for a, b in pr: P.add(a, b, 1, f'same code {arc}:{nm}'); got.add(a)
                    break
            ru = records(u)                                 # 2. text records by id
            for j in twins:
                rj = records(j)
                if ru and rj and len(set(ru) & set(rj)) >= max(1, len(ru) // 2):
                    for k, a in ru.items():
                        if k in rj: P.add(a, rj[k], 1, f'record id {arc}:{nm}'); got.add(a)
            ut, up = tokens(u)
            if any(s and s not in got for s in up):         # 3. aligned code
                for j in twins:
                    if not msg_ok(j): continue
                    jt, jpp = tokens(j)
                    for a, b in aligned(ut, up, jt, jpp): P.add(a, b, 2, f'aligned {arc}:{nm}'); got.add(a)
            if any(s and s not in got and re.search(rb'[a-z]{3}', s) for s in up): unpaired.append((arc, nm, u))
            continue
        t = nat(u)                                          # 4. id tables: the Japanese table with most of the same ids
        if not t: continue
        base = nm.rsplit('_en', 1)[0].lower()
        best = None
        for jn, jt in jtab:
            c = len(set(t) & set(jt)) / max(len(t), len(jt))
            if c < 0.5: continue
            # lines of alike length (item descriptions: itemsetumei, not the item names of the same ids), then the
            # name most alike (mon_trv1: mons_trv1, not mons_trv2)
            common = [i for i in t if i in jt and t[i] and jt[i]]
            sized = sum(1 for i in common if 0.3 < len(jt[i]) / len(t[i]) < 3) / max(1, len(common))
            jb = os.path.basename(jn).split('.')[0].lower()
            num = lambda x: (re.findall(r'\d+', x) or ['-'])[-1].lstrip('0') or '0'
            name = difflib.SequenceMatcher(None, base, jb).ratio()
            sc = (round(c, 1), round(sized, 1), num(base) == num(jb), name)   # (str_s02: str_shop_2)
            if not best or sc > best[0]: best = (sc, jn, jt)
        if best:
            for i, a in t.items():
                if i in best[2]: P.add(a, best[2][i], 1, f'table id {arc}:{nm} ~ {best[1]}')
    log(f'paired lines so far: {len(P.d)}; scripts with lines left: {len(unpaired)}')

    # 5. record tables with no Japanese file of their name: the one whose records hold the lines paired so far
    best_now = {e: max(c, key=lambda k: (-k[0], c[k]))[1] for e, c in P.d.items()}
    jrec = [(jn, r) for jn, d in blobs for r in [records(d)] if r]
    for arc, nm, u in texts:
        if not msg_ok(u) or nm[:3].isdigit() or nm.startswith('ev'): continue
        ru = records(u)
        if not ru or by_base.get(nm.rsplit('_en', 1)[0].lower()): continue
        best = None
        for jn, rj in jrec:
            known = [k for k in ru if k in rj and ru[k] in best_now]
            if len(known) < 3: continue
            ok = sum(1 for k in known if best_now[ru[k]] == rj[k]) / len(known)
            if ok >= 0.8 and (not best or ok > best[0]): best = (ok, jn, rj)
        if best:
            for k, a in ru.items():
                if k in best[2]: P.add(a, best[2][k], 2, f'record id {arc}:{nm} ~ {best[1]}')

    # 6. tables the rules above don't read
    U = {nm: u for _, nm, u in texts}
    try:
        a, b = nat16(U['itemname_en.nat']), nat(jp['data/prm/itemname.nat'])
        for i, names in a.items():
            for e in names:
                if i in b: P.add(e, b[i], 1, 'item names')
    except (KeyError, struct.error, ValueError): pass
    try:
        a, b = table8(U['actmsg_en.nat']), table8(jp['data/prm/actmsg.nat'])
        for i, e in a.items():
            if i in b: P.add(e, b[i], 1, 'battle messages')
    except (KeyError, struct.error, ValueError): pass
    try:
        a, b = models(U['mon_data_en.nat']), models(jp['data/prm/mons_data2.nat'])
        for k, names in a.items():
            if k in b and b[k]:
                for e in names: P.add(e, b[k][-1], 1, 'monster names')
    except (KeyError, struct.error, ValueError): pass
    for p, g in us.items():                                 # tips and Stella's hints: data/scenario/cmt*.gp2 (entries by CRC only)
        if not (p.startswith('data/scenario/cmt') and p.endswith('.gp2')) or p[:-4] + '.bin' not in jp: continue
        try:
            ents = [d for _, d in gpc2_entries(g)]
            en = max(ents, key=lambda d: d.count(b' the ') + d.count(b' you '))
            ru, rj = recs67(en), recs67(jp[p[:-4] + '.bin'])
        except (struct.error, ValueError): continue
        for k in ru:
            if k in rj:
                for a, b in zip(ru[k], rj[k]): P.add(a, b, 1, f'tips {p}')
    try:                                                    # region names
        a, b = maplist(us['data/map/maplist9.bin']), maplist(jp['data/map/maplist9.bin'])
        for e, j in zip(a, b):
            if e and j and re.search(rb'[a-z]{2}', e): P.add(e, j, 1, 'region names')
    except (KeyError, struct.error, ValueError): pass
    log(f'paired lines so far: {len(P.d)}')

    # 7. scripts with lines left: the town's other versions (C01L0, C01Q0...), then the Japanese script most like it
    have = set(P.d)
    for arc, nm, u in unpaired:
        ut, up = tokens(u)
        if not {s for s in up if s and s not in have}: continue
        d, f = os.path.split(arc)
        if nm[:3].isdigit():
            for p in sorted(x for x in jp if x.startswith(f'{d}/{f[:3]}') and x.endswith('.msg')):
                j = members(p).get(nm.replace('_en', ''))
                if j and msg_ok(j):
                    jt, jpp = tokens(j)
                    for a, b in aligned(ut, up, jt, jpp):
                        if a not in have: P.add(a, b, 3, f'sibling {p}:{nm}')
    have = set(P.d)
    bl = []
    for nm, d in blobs:
        if msg_ok(d):
            try: bl.append((nm, tokens(d)))
            except struct.error: pass
    grams = collections.defaultdict(set)
    for i, (_, (t, _)) in enumerate(bl):
        for k in range(len(t) - 3): grams[tuple(t[k:k + 4])].add(i)
    spk = speakers(P)
    for arc, nm, u in unpaired:
        ut, up = tokens(u)
        left = {s for s in up if s and s not in have and re.search(rb'[a-z]{3}', s)}
        if not left: continue
        votes = collections.Counter()
        for k in range(len(ut) - 3):
            g = grams.get(tuple(ut[k:k + 4]))
            if g and len(g) < 200:
                for i in g: votes[i] += 1
        for i, _ in votes.most_common(3):
            name, (jt, jpp) = bl[i]
            for a, b in aligned(ut, up, jt, jpp, run=6):
                if a in left and plausible(a, b, spk): P.add(a, b, 4, f'most alike {name}')
    log(f'paired lines: {len(P.d)}')
    return P

Q = '「'.encode('cp932')
def speakers(P):
    """{English speaker: Japanese speaker} from the lines paired so far"""
    c = collections.Counter()
    for e, js in P.d.items():
        m1 = re.match(rb'(?:<[^>]*>)*//([^/]+)//', e)
        if not m1: continue
        for (_, j), n in js.items():
            m2 = re.match(rb'(?:<[^>]*>)*([^<\\]{1,24}?)' + Q, j)
            if m2: c[(m1.group(1), m2.group(1))] += n
    out = {}
    for (a, b), _ in c.most_common(): out.setdefault(a, b)
    return out

def plausible(e, j, spk):
    """a line found by likeness alone: a dialogue line with the same speaker, names, numbers and pages"""
    t = j.decode('cp932', 'replace')
    if len(e) < 15 or not re.search(rb'[a-z]{3} [a-z]{2}', e): return False
    if not re.search(rb'//[^/]+//', e) and not (len(e) >= 30 and re.search(rb'[.!?]', e) and re.search(r'[。！？]', t)): return False
    m1 = re.match(rb'(?:<[^>]*>)*//([^/]+)//', e); m2 = re.match(rb'(?:<[^>]*>)*([^<\\]{1,24}?)' + Q, j)
    if bool(m1) != bool(m2): return False
    if m1 and spk.get(m1.group(1)) != m2.group(1).strip(): return False
    if e.count(b'<HERO>') + e.count(b'<LEADER>') != t.count('○ホ主○') + t.count('○ＰＣ○'): return False
    if len(re.findall(rb'<val_\d', e)) != len(re.findall(r'\[数値\d', t)): return False
    return e.count(b'<PAGE>') == t.count('<PAGE>')

# ---------------------------------------------------------------- the file
HEAD = ('#dqix-language 1\n#name 日本語\n#font jp.ttf\n'
        '# From the Japanese DS game "Dragon Quest IX: Hoshizora no Mamoribito", paired line by line with the US game.\n'
        '# Lines flagged "ai" were translated by an AI, not taken from the Japanese game (US-only text, or words the Japanese game draws as pictures).\n')

def read_file(path):
    """[(en, tr, flags)] of a language file's lines (before #pictures)"""
    out = []
    for l in open(path, encoding='utf-8'):
        if l.startswith('#pictures'): break
        if l.startswith('#') or '\t' not in l: continue
        p = l.rstrip('\n').split('\t'); out.append((p[0], p[1], p[2] if len(p) > 2 else ''))
    return out

def inline_tag(t):
    """a tag that is part of the text (a letter: <1> <,> <:U>; a colour; <Cap>), not of its layout (the overlay's
    rule, runtime/langpack.c inline_tag: menus are looked up a unit at a time, between layout tags)"""
    return t.startswith('PLTT') or t == 'Cap' or (len(t) <= 3 and '=' not in t and '/' not in t and t != 'N')

def _units(s):
    """the text between layout tags (<N=2>Stornway</N>, <XY=10,4>MP Required:), as the overlay cuts a menu string
    (tags with a value inside, <PLTT=<val_3>>, are layout: left out)"""
    s = re.sub(r'<[^<>]*<[^<>]*>[^<>]*>', '', s)
    out, cur = [], ''
    for part in re.split(r'(<[^<>]*>)', s):
        if part.startswith('<') and part.endswith('>') and not inline_tag(part[1:-1]): out.append(cur); cur = ''
        else: cur += part
    out.append(cur)
    return out

def main(argv):
    if len(argv) < 3: sys.exit(__doc__)
    us_rom, jp_rom, out = argv[:3]
    keeps = [argv[i + 1] for i, a in enumerate(argv) if a == '--keep']
    P = build(us_rom, jp_rom, log=lambda s: print(s, file=sys.stderr))
    lines, hows = {}, {}
    for e, (j, how) in P.best().items():
        en, tr = en_text(e), jp_text(e, j)
        if tr != en: lines[en] = (tr, ''); hows[en] = how
    # a menu string's units (the overlay looks a menu up a unit at a time): where both have the same units
    for en, (tr, fl) in list(lines.items()):
        if not re.search(r'<(N=|XY=|X=|XR=|TITLE|LINE=|CURSOR=)', en): continue
        ue, uj = _units(en), _units(tr)
        if len(ue) < 2 or len(ue) != len(uj): continue
        for a, b in zip(ue, uj):                          # (a unit's lines, each: ":\nAttack" is "Attack")
            la = [x.strip() for x in a.split('\\n') if re.search(r'[A-Za-z]{2}', x)]
            lb = [x.strip() for x in b.split('\\n') if x.strip(' 　:：/／')]
            if len(la) != len(lb): continue
            for a2, b2 in zip(la, lb):
                if a2 not in lines: lines[a2] = (b2, fl)
    kept = 0
    for keep in keeps:
        for en, tr, fl in read_file(keep):
            if en not in lines and re.search(r'[A-Za-z]{2}', en) and tr != en: lines[en] = (tr, fl); kept += 1
    with open(out, 'w', encoding='utf-8') as f:
        f.write(HEAD)
        for en, (tr, fl) in lines.items(): f.write(f'{en}\t{tr}' + (f'\t{fl}' if fl else '') + '\n')
    if '--how' in argv:                                     # (each line's source, for checking the pairing)
        with open(argv[argv.index('--how') + 1], 'w', encoding='utf-8') as f:
            for en, how in hows.items(): f.write(f'{en}\t{how}\n')
    print(f'{len(lines)} lines ({kept} from {", ".join(keeps) or "no older file"})', file=sys.stderr)

if __name__ == '__main__': main(sys.argv[1:])
