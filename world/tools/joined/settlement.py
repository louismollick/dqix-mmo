"""From the private audit directory run settlement.py NEW_DIRECTORY START_CARDS.
Keep the tick and call ordinal for each emitted event, including same-tick awards.
"""
import builtins, json, sys
from pathlib import Path
destination = Path(sys.argv[1])
destination.mkdir()
starts = Path(sys.argv[2])


def u(b, o, n=2):
    return int.from_bytes(b[o:o + n], 'little')


def member(b, i):
    return 136 + 572 * (b[7572] + i)


def card(name):
    return Path(name + '.sav').read_bytes()[32768:]


def make(k):
    a = json.load(open(k + '.audit.json'))
    c = [r for r in a['calls'] if k != 'chapter' or r[0] > 7423]
    take = lambda name: [r for r in c if r[1].startswith(name)]
    get = take('SetDefeatedMonsterListEntries')
    id = get[0][2]
    assert all((r[2] == id for r in get))
    panel = take('UpdateBattleEndExperiencePhase')[0]
    xps = panel[3:7]
    gold = panel[7]
    assert take('UpdateBattleEndGoldPhase')[0][7] == gold
    assert get[0][0] < panel[0]
    outcome = []
    for seat in range(4 if k == 'guest' else 1):
        key = k + str(seat) if k == 'guest' else k
        if k == 'chapter':
            prev, post = (card('chapter-7423'), card('chapter-14195'))
        elif k.startswith('cap'):
            prev, post = (card(k + '-start'), card(k + '-settled'))
        elif k == 'count':
            prev, post = (card('count-start'), card('count-audit'))
        elif k == 'quest':
            prev, post = (card('q41-retry'), card('clean0'))
        else:
            prev, post = (card(str(starts / (key + '-start'))), card(key + '-reference'))
        off = 13784 + 4 * (id - 1)
        bits = u(post, off, 4)
        assert bits == get[-1][3], (k, seat, bits, get[-1])
        timed = []
        ordinal = {builtins.id(call): i for i, call in enumerate(c)}

        def emit(call, event):
            timed.append((call[0], ordinal[builtins.id(call)], event))
        emit(get[0], dict(kind='monster', id=id, defeats=bits & 1023, complete=bool(bits & 1024), discovered=u(prev, off) & 1023 == 0, first=bits >> 11 & 127, second=bits >> 18 & 127))
        order = list(prev[7573:7573 + prev[7577]])
        end = take('UpdateBattleEndLevelUpPhase')[0][0]
        ids = list(dict.fromkeys((r[3] for r in take('FindBattleEndMemberRecord') if panel[0] <= r[0] < end and xps[r[3]])))
        if k == 'guest':
            ids = [0]
        for m in ids:
            off = member(prev, order.index(m))
            job = u(prev, off + 80, 4)
            p = off + 28 + 4 * job
            xp = u(post, p, 4) - u(prev, p, 4)
            assert k == 'cap99' and m == 0 and (xp == 1) or xp == xps[seat if k == 'guest' else m], (k, m, xp, xps)
            who = seat if k == 'guest' else m
            xpCall = next((r for r in take('FindBattleEndMemberRecord') if panel[0] <= r[0] < end and r[3] == who))
            emit(xpCall, dict(kind='experience', member=m, xp=xp))
        for r in take('LearnVocationSpellsAboveLevel'):
            if r[0] < end:
                continue
            t = r[0]
            m = [x[3] for x in take('FindBattleEndMemberRecord') if x[0] <= t][-1]
            off = member(prev, order.index(m))
            job = u(prev, off + 80, 4)
            delta = [(i, post[off + 246 + i] - prev[off + 246 + i]) for i in range(27) if post[off + 246 + i] != prev[off + 246 + i]]
            points = u(post, off + 244) - u(prev, off + 244) + sum((n for i, n in delta))
            emit(r, dict(kind='level', member=m, level=post[off + 2 + job], points=points))
            stop = next((x[0] for x in c if x[0] > t and x[1].startswith(('UpdateBattleEndLevelUpPhase', 'UpdateBattleEndGoldPhase'))))
            for x in take('LearnSpell_'):
                if t <= x[0] < stop:
                    emit(x, dict(kind='learnedSpell', member=m, spell=x[3]))
            for tree, n in delta:
                [apply] = [x for x in take('ApplySkillPointAllocation') if t <= x[0] < stop]
                emit(apply, dict(kind='allocated', member=m, tree=tree, points=n))
            for x in take('LearnSkillEntry'):
                if t <= x[0] < stop:
                    emit(x, dict(kind='learnedSkill', member=m, skill=x[3]))
        for item in take('AddItemToPartyMember_'):
            if item[0] < get[0][0]:
                continue
            drop = next((x for x in take('StartMessage_') if take('UpdateBattleEndDropPhase')[0][0] <= x[0] < take('UpdateBattleEndQuestPhase')[0][0]))
            for index, m in enumerate(order):
                for p in range(7578 + 18 * index, 7578 + 18 * index + 16, 2):
                    if u(post, p) != u(prev, p) and 0 < u(post, p) < 32768:
                        assert u(post, p) == item[3]
                        emit(drop, dict(kind='received', recipient=m, item=item[3], count=item[4]))
        numbers = [0] * 4
        for i, r in enumerate(c):
            if r[1].startswith('QueueQuestBattleScriptEntry'):
                quest = r[3]
            if not r[1].startswith('CallScriptNative'):
                continue
            n, *args = r[2:]
            if n == 34:
                numbers[args[0]] = args[1]
            if n == 19:
                seed = next((x[2] for x in a['rolls'] if x[0] == r[0] and x[5] == 'func_0209d3cc'))
                assert c[i + 1][1].startswith('SetScriptRefInt')
                emit(r, dict(kind='questRoll', quest=quest, seed=seed, value=c[i + 1][2]))
            if n == 38:
                emit(r, dict(kind='questItem', quest=quest, item=args[0], count=args[1]))
            if n == 33:
                emit(r, dict(kind='questMessage', quest=quest, message=args[0], numbers=numbers[:]))
            if n == 15:
                assert args[0] == quest
                [updated] = [x for x in c[i + 1:] if x[1].startswith('UpdateBattleEndQuestPhase') and len(x) == 4 and (x[2] == quest)]
                assert updated[3] & 32768
                emit(updated, dict(kind='questReady', quest=quest))
        count = u(prev, 16040) & 511
        for x in take('AwardAccolades'):
            for i in x[2:]:
                p = 15964 + i // 8
                assert post[p] & ~prev[p] & 1 << i % 8
                emit(x, dict(kind='accolade', id=i, first=count == 0))
                count += 1
        timed.sort(key=lambda e: e[:2])
        (destination / (key + '.timed.json')).write_text(json.dumps(timed))
        events = [x[2] for x in timed]
        assert u(post, 11448, 4) - u(prev, 11448, 4) == gold
        outcome.append(dict(events=events, gold=gold))
    return outcome
out = {k: make(k) for k in ['guard', 'guest', 'ivor', 'quest', 'fin2', 'leaf', 'toxic', 'chapter', 'cap99', 'cap39', 'count']}
(destination / 'settlement.json').write_text(json.dumps(out))
print({k: sum((len(r['events']) for r in p)) for k, p in out.items()})
