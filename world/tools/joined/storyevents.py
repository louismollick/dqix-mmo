"""From the private audit directory run storyevents.py NEW_DIRECTORY CHAPTER_LOG.
Decode ordered quest effects, scene effects and cues from original calls and script offsets.
"""
import os, json, sys, struct
from pathlib import Path
destination = Path(sys.argv[1])
destination.mkdir()
out = {}


def decode_effects(log, quest=0, prompts=()):
    starts = []
    for r in log:
        if r[1] == -4 and r[2] == 119:
            launch = next((e for e in log if e[0] >= r[0] and e[1] == r[3] and (e[2] == 200)))
            starts.append([launch[0], -10, launch[1], 0, 0, 0, 0])
    log = sorted(log + starts + [[t, -18, quest, 0, 0, 0, 0] for t in prompts], key=lambda r: r[0])
    result = []
    deferred = []
    for t, k, x, v, z, packed, d, *rest in log:
        if k == -7:
            result.append(dict(type='message', npc=x, key=v, offset=z))
        if k == -18:
            result.append(dict(type='question', quest=x))
        if k == -9:
            result.append(dict(type='travel', map=x, mode=v, entry=z, event=packed))
        if k == -10:
            result.append(dict(type='start', id=x))
        if k == -4:
            if x == 125:
                result.append(dict(type='accepted', id=v))
            if x == 127 or (x == 157 and z == 2):
                result.append(dict(type='completed', id=v))
            if x in (114, 115, 116, 117, 119, 120, 148, 157):
                deferred.append((x, v, z, packed, d))
            if x == 197:
                result.append(dict(type='progress', value=v))
            if x in [149, 150]:
                result.append(dict(type='visible', id=z, on=x == 150))
            if x == 189:
                result.append(dict(type='selectItem'))
        if k == -6 and x in (114, 115, 116, 117, 119, 120, 148, 157):
            j, v, z, packed, d = deferred.pop(0)
            assert x == j
            if x in (114, 115, 116, 117, 157):
                result.append(dict(type='inventory', id=v if x != 157 else packed >> 16, delta=(-1 if x in (115, 117) else 1) * (z if x in (116, 117) else 1)))
            if x == 119:
                assert any((r[1] == -10 and r[2] == v and (r[0] >= t) for r in log))
            if x == 120:
                result.append(dict(type='battle', script=v))
            if x == 148:
                result.append(dict(type='chapter', chapter=z, step=packed >> 16, subStep=d))
    assert not deferred
    return result


def route(key):
    data = json.load(open(key + '.json'))
    result = {}
    timed = json.load(open('prompts/' + key + '.json'))
    for step in data['route']:
        if key == 'q41' and step['label'] == 'got':
            break
        reference = next((z for z in timed['route'] if z['label'] == step['label']))
        assert reference['controls'] == step['controls'] and [r for r in reference['log'] if r[1] != -8] == step['log'], (key, step['label'])
        prompts = [t for options, choice, t in reference['choices'] if 'accept' in options]
        result[step['label']] = decode_effects(reference['log'], timed['quest'], prompts)
    if key == 'q41':
        result['finish'] = decode_effects([r for r in json.load(open('clean1.json'))['log'] if r[0] > 0])
        cold = [r for r in json.load(open('clean2.json'))['log'] if r[0] > 0]
    else:
        cold = json.load(open('prompts/' + key + '-cold.json'))
    result['cold'] = decode_effects(cold)
    return result
for n in [1, 2, 5, 6, 16, 20, 21, 22, 30, 37, 47, 144, 41]:
    out[n] = route('q%d' % n)
log = json.load(open(sys.argv[2]))
observed = json.load(open('chapter.audit.json'))['calls']
for tick, name, *params in observed:
    if name.startswith('StartEventScriptEntry') and params[0] == 200:
        event = next((r[1] for r in log if r[0] == tick and r[1] > 0 and (r[2] == params[0])))
        assert any((r[1] == -4 and r[2] == 119 and (r[3] == event) for r in log))
    if name.startswith('SetZoneEntry'):
        action = next((r for r in reversed(log) if r[0] < tick and r[1] == -4 and (r[2] == 119)))
        log.append([tick, -9, params[1], action[2], params[2], action[3], 0])
chapter = decode_effects(log)
out['chapter'] = chapter
print(len(chapter), sum((len(v) for k, l in out.items() if k != 'chapter' for v in l.values())))
(destination / 'storyeffects.json').write_text(json.dumps(out))
scripts = Path(os.environ['DQIX_STORY_TRIAL'])
scenes = []


def num(a):
    return struct.unpack('<f', struct.pack('<I', a['bits'] & 4294967295))[0] if a['tag'] == 1 else a['bits']
for run in json.load(open(scripts / 'scripts.json')):
    f = (scripts / ('script-%d.bin' % run['id'])).read_bytes()
    at = int.from_bytes(f[8:12], 'little')
    rows = []
    for t in run['ticks']:
        effects = []
        for c in t['calls']:
            n = c['id']
            args = c['args']
            v = [a['bits'] for a in args]
            if n in [840, 507, 833, 512, 405, 724, 829, 236, 234, 538, 595]:
                continue
            if n == 566:
                assert v == [0, 0]
                event = dict(type='stage', actor=v[1], npc=None)
            elif n in (206, 207, 208, 209):
                event = dict(type={206: 'place', 207: 'move', 208: 'turn', 209: 'turn'}[n], actor=v[0], target=[int(num(a) * 4096) for a in args[1:4]], duration=v[4] if len(v) > 4 else 0)
            elif n == 400:
                event = dict(type='message', id=v[0])
            elif n == 547:
                event = dict(type='task', kind=n, args=v)
            else:
                event = dict(type='presentation', command=c)
            effects.append(event)
        if t['pcs'] and struct.unpack_from('<I', f, at + t['pcs'][-1])[0] == 23:
            effects.append(dict(type='wait', ticks=1))
        rows.append(effects)
    scenes.append(rows)
print(sum((len(r) for seq in scenes for r in seq)))
(destination / 'sceneeffects.json').write_text(json.dumps({r['id']: x for r, x in zip(json.load(open(scripts / 'scripts.json')), scenes)}))
cues = {}
for run, seq in zip(json.load(open(scripts / 'scripts.json')), scenes):
    f = (scripts / ('script-%d.bin' % run['id'])).read_bytes()
    at = int.from_bytes(f[8:12], 'little')
    rows = []
    cast = {}
    sounds = set()
    for t, events in zip(run['ticks'], seq):
        row = []
        for c in t['calls']:
            n = c['id']
            args = c['args']
            v = [a['bits'] for a in args]
            if n in [840, 507, 833, 512, 405, 724, 829, 236, 234, 538, 595, 547]:
                continue
            if n == 566:
                assert v == [0, 0]
                cast[0] = dict(kind=0, object=0, npc=None, slot=0)
            if n == 202:
                i, j, k = v
                obj = 159 - j if j < 0 else j
                cast[i] = dict(kind=k, object=obj, npc=obj if k in [2, 6] else None, slot=i)
            if n == 205:
                assert v[0] == v[1]
            if n == 712:
                handle = next((i for i in range(16) if i not in sounds))
                sounds.add(handle)
            if n == 723:
                sounds.remove(v[0])

            def arg(a):
                if a['tag'] == 2:
                    return f[at + a['bits']:].split(b'\x00')[0].decode('latin1')
                if a['tag'] == 3:
                    assert n == 712
                    return handle
                return num(a)
            ids = [0] if n == 566 else v[:2] if n == 235 else v[:1] if n in [205, 206, 207, 208, 210, 211, 213, 219, 220, 222, 224, 238, 570, 571] else []
            row.append(dict(command=n, args=list(map(arg, args)), participants=[cast[i] for i in ids if i in cast]))
        rows.append(row)
    assert not sounds
    cues[run['id']] = rows
(destination / 'cues.json').write_text(json.dumps(cues))
print('cues', sum((len(t) for ticks in cues.values() for t in ticks)))
(destination / 'worn.json').write_text(json.dumps(route('w20')))
(destination / 'staged-effects.json').write_text(json.dumps({'q' + str(k): v for k, v in out.items() if k != 'chapter'}))
