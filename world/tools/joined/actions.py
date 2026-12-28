"""Decode action lists from the original end-of-round captures into a new directory."""
import json, struct
from pathlib import Path


def decode(ref):
    data = bytes.fromhex(ref['battle'])
    base = ref['address']

    def get(fmt, pos):
        return struct.unpack_from('<' + fmt, data, pos)

    def links(ptr, off, maxn=400):
        seen = set()
        while ptr and len(seen) < maxn:
            p = ptr - base
            assert 0 <= p < len(data) and p not in seen
            seen.add(p)
            yield p
            ptr = get('I', p + off)[0]

    def results(ptr):
        for p in links(ptr, 32):
            a, b, m, n, hp, mp, mh, mm, s, t = get('IIIhHHHH2xII', p)
            yield dict(flags=a, effect=b, amount=n, hp=hp, mp=mp, maxHp=mh, maxMp=mm, status=s, state=t, messages=[get('H', q)[0] for q in links(m, 4)])

    def actor(p):
        r, e, n, i = get('II4xh2xH', p + 16)
        return dict(id=i, drained=n, results=list(results(r)), extra=list(results(e)))

    def target(p):
        r, e, c, i = get('III2xH', p)
        return dict(id=i, results=list(results(r)), extra=list(results(e)), counter=list(results(c)))
    for i in range(get('I', 36388)[0]):
        code, steal, item, ns, nt, f, src, dst, *msg = get('H2xHhBBxB4xII7H', 33308 + 40 * i)
        actors = [actor(q) for q in links(src, 48)]
        targets = [target(q) for q in links(dst, 32, nt)]
        assert (ns, nt) == (len(actors), len(targets))
        v = dict(action=code, item=item, flags=f, actors=actors, targets=targets, messages=msg)
        if code == 165 and steal:
            v['stolenItem'] = steal
        yield v
if __name__ == '__main__':
    import sys
    out = Path(sys.argv[1])
    out.mkdir()
    for path in sorted(Path('.').glob('*.audit.json')):
        run = json.loads(path.read_text())
        actions = [list(decode(ref)) for ref in run['battles']]
        (out / path.name.replace('.audit.', '.actions.')).write_text(json.dumps(actions))
