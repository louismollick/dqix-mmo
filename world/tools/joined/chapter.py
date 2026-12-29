"""From the private audit directory run chapter.py NEW_DIRECTORY START_CARDS."""
import base64
import json
import os
import sys
from pathlib import Path

from field_draws import external

destination, starts = map(Path, sys.argv[1:])
story = Path(os.environ["DQIX_STORY_TRIAL"])
review = Path(os.environ["DQIX_REVIEW_TRIAL"])
trial = Path(os.environ["DQIX_BATTLE_TRIAL"])


def read(path):
    return json.loads(Path(path).read_text())


def encode(path):
    return base64.b64encode(Path(path).read_bytes()).decode()


def seconds(t):
    return (915 + t - 1) * 560190 // 0x1ff6210


def controls(path, start, end):
    return read(path)["controls"][start:end:2]


def clock(path):
    data = read(path)
    return dict(day=data["elapsed"], gather=data["gathered"])


scripts = read(story / "scripts.json")
scenes = {}
ticks = {}
effects = read(review / "sceneeffects.json")
cues = read(review / "cues.json")
for run in scripts:
    key = str(run["id"])
    scenes[key] = dict(
        script=encode(story / ("script-" + key + ".bin")),
        animations={off: encode(story / (config + ".bin")) for off, config in run["animations"].items()},
        continuations=run["continuations"],
        dismiss=[i for i, t in enumerate(run["ticks"]) if t["dismiss"]],
    )
    ticks[key] = [dict(pcs=t["pcs"], calls=t["calls"], effects=effects[key][i], cues=cues[key][i])
                  for i, t in enumerate(run["ticks"])]
first = read("fin2.audit.json")
second = read("chapter.audit.json")
intro = read(story / "boss.json")
follow = read(story / "second.json")
commands = read(trial / "fin2.json")["input"]
clocks = read("ref-clock.json")
reloads = read("reload-clock.json")
settlement = read(review / "settlement.json")
checkpoints = [561, 1787, 7423, 9225, 10632, 14195, 14300, 19143]
inputs = dict(
    start=encode(starts / "fin2-start.sav"), scenes=scenes,
    seeds=first["initial"], intro=controls("fin2-path.json", 16, 562),
    approach=controls("fin2-second.json", 7424, 9226),
    prior=clocks["fin2Boot"]["gather"] + clocks["fin2"]["gather"][:2],
    clocks=[clock(f"all-{t}.json") for t in checkpoints],
    boot=read("fin2-reload.json")["boot"],
    reload={k: reloads["fin2Boot"][k]+reloads["fin2"][k] for k in ("day","gather")},
    commands=commands["commands"], choices=commands.get("allocations", []),
    fights=[], thresholds=[],
)
observed = dict(
    npc=[intro["npc"], follow["npc"]],
    cards=[encode(f"chapter-{t}.sav") for t in checkpoints],
    reload=encode("fin2-reload.sav"), returned=encode("fin2-reference.sav"),
    traces=[intro["trace"],follow["trace"]], story=[intro["after"],follow["after"]],
    effects=read("storyeffects.json")["chapter"], fights=[], thresholds=[], ticks=ticks,
)
for name in ["cap99", "cap39"]:
    path = read(name + "-path.json")
    back = next(r[0] for r in path["log"] if r[0] > 4724 and r[3] == 145)
    inputs["thresholds"].append(dict(
        start=encode(name+"-start.sav"), choices=read(review / (name+".json"))["choices"],
        before=seconds(back)-seconds(1788), after=seconds(len(path["controls"]))-seconds(back),
        clock=clock(name+"-clock.json"),
    ))
    observed["thresholds"].append(dict(settlement=settlement[name], card=encode(name+"-end.sav")))

for name, audit, offset in [("fin2", first, 0), ("chapter", second, 2)]:
    tick, cycles = audit["starts"][offset//2]
    rolls = [r for r in audit["rolls"] if not offset or r[0] >= 7424]
    field = [r for r in rolls if r[1] == "field"]
    for *_, caller in field:
        if caller not in external and (offset or not caller.startswith("RollBattleDrops_")):
            raise ValueError("Unclassified field draw")
    gates = [tick, 14196 if offset else 7424]
    camera = [r for r in rolls if r[3] == "camera"]
    assert all(r[5].startswith("StartActorTargetCamera_") for r in camera)
    final = [r for r in rolls if r[1] == "battle" and r[3] == "setup"]
    assert all(r[5].startswith("AimBattleCameraAtParty_") for r in final)
    counts = [sum(lo <= r[0] < hi for r in field) for lo,hi in zip([0]+gates,gates+[19144])]
    if not offset:
        loot = [i for i, r in enumerate(field) if r[5].startswith("RollBattleDrops_")]
        assert loot == list(range(loot[0], loot[-1]+1))
        counts = [counts[0], loot[0]-counts[0], len(field)-loot[-1]-1]
    turns = list(range(offset+1,len(audit["battles"])+1))
    inputs["fights"].append(dict(
        cycles=cycles, field=counts, final=len(final),
        camera=[sum(r[4] == i for r in camera) for i in turns],
    ))
    observed["fights"].append(dict(
        formation=audit["encounters"][offset//2], field=[r[2] for r in field],
        camera=[r[2] for r in camera], final=[r[2] for r in final],
        turns=[[[r[2],r[5]] for r in rolls if r[3]=="turn" and r[4]==i] for i in turns],
        setup=[[r[2],r[5]] for r in rolls if r[5].startswith("InitEnemyCombatStats_")],
        actions=read(name+".actions.json")[offset:], settlement=settlement[name],
    ))
destination.mkdir()
for part, data in [("inputs",inputs), ("observed",observed)]:
    (destination / ("chapter."+part+".json")).write_text(json.dumps(data))
