"""From the audit directory run battles.py NEW_DIRECTORY START_CARDS FIELD_FRAMES.
Project only controls, starting state and external clocks into playback inputs.
Keep all random values after the initial seeds on the comparison side.
"""
import base64
import json
import os
import sys
from pathlib import Path

from field_draws import external

destination, starts, frames = map(Path, sys.argv[1:])
trial = Path(os.environ["DQIX_BATTLE_TRIAL"])
review = Path(os.environ["DQIX_REVIEW_TRIAL"])


def read(path):
    return json.loads(Path(path).read_text())


def encode(path):
    return base64.b64encode(Path(path).read_bytes()).decode()


def seconds(frame):
    return (frame - 1) * 560190 // 0x1ff6210


# Boot, first saved field frame, first movement update, contact, return.
timing = {
    "ivor": (917, 8, 14, 1158, 1920),
    "leaf": (997, 8, 14, 1026, 3140),
    "guard": (997, 0, 8, 272, 7560),
    "toxic": (997, 8, 14, 1026, 2990),
    "guest": (1416, 0, 1, 700, 2508),
}
clocks = {**read("ref-clock.json"), **read("guest-clock.json")}
reloads = read("reload-clock.json")
settlement = read(review / "settlement.json")


def project(name):
    boot, begin, first, end, last = timing[name]
    audit = read(name + ".audit.json")
    commands = read(trial / (name + ".json"))["input"]
    controls = read(("guest0" if name == "guest" else name) + "-path.json")["controls"]
    tick, cycles = audit["starts"][0]
    rolls = audit["rolls"]
    field = [r for r in rolls if r[1] == "field"]
    # Ambient field updates share the generator with gathering, contact and loot.
    # Record counts between rule calls, so the player must produce every seed itself.
    ambient = [0]
    for t, _, value, _, _, caller in field:
        if name != "guest" and t < end:
            continue  # The solo approach advances its own generators through contact.
        if caller in external:
            ambient[-1] += 1
        elif caller.startswith(("UpdateFieldItemSpots_", "RollSurpriseSide_", "RollScriptedBattleId_", "RollBattleDrops_")):
            ambient.append(0)
        else:
            raise ValueError("Unclassified field draw")
    skip = 0 if name in ("guard", "guest") else 2
    before = clocks["load2" if name == "guest" else name + "Boot"]
    time = clocks[name]
    seats = []
    cards = []
    for i in range(4 if name == "guest" else 1):
        key = name + str(i) if name == "guest" else name
        home = read(key + "-reload.json")
        duration = 2500 - [0, 0, 148, 347][i]
        start = 1486 if i else 1416
        seats.append(dict(
            start=encode(starts / (key + "-start.sav")),
            elapsed=seconds(boot + last) - seconds(boot + begin) if name != "guest" else
                seconds(start + duration + (0 if i else 8)) - seconds(start),
            visit=seconds(start + duration) - seconds(start) if name == "guest" else 0,
            boot=home["boot"],
            reload={k: reloads[key + "Boot"][k] + reloads[key][k] for k in ("day", "gather")},
        ))
        cards.append([encode(key + "-reference.sav"), encode(key + "-reload.sav")])
    camera = [r for r in rolls if r[3] == "camera"]
    assert all(r[5].startswith("StartActorTargetCamera_") for r in camera)
    lineup = [r for r in rolls if r[3] == "setup" and r[1] == "public"
              and r[5] in ("func_ov000_021637fc", "func_ov000_02163894")]
    final = [r for r in rolls if r[1] == "battle" and r[3] == "setup"]
    assert all(r[5].startswith("AimBattleCameraAtParty_") for r in final)
    turns = commands["commands"]
    assert len(turns) == len(audit["battles"])
    contact = audit["contacts"][0].copy()
    group = contact.pop("group")
    del contact["time"]
    if name == "guest":
        approach = dict(contact=contact)
        strides = []
    else:
        raw = read(frames / (name + ".json"))
        approach = dict(spawnMs=raw[first]["spawnMs"])
        strides = raw[first + 1:end:2]
        assert len(strides) * 2 == end - first
    inputs = dict(
        name=name, seats=seats, buttons=controls if name == "guest" else controls[first:end + 1:2],
        prior=before["gather"] + time["gather"][:skip],
        time={k: time[k][skip:] for k in ("day", "gather")},
        seeds=dict(**audit["initial"], cycles=cycles), **approach,
        commands=turns, choices=commands.get("allocations", []), ambient=ambient,
        lineup=len(lineup), final=len(final),
        camera=[sum(r[4] == i+1 for r in camera) for i in range(len(turns))],
    )
    expected = dict(
        strides=strides, contact=contact, group=group, cards=cards, field=[r[2] for r in field], formation=audit["encounters"][0],
        picker=[[r[2],r[5]] for r in rolls if r[3]=="pick" or r[5].startswith(("RollSurpriseSide","RollScriptedBattleId"))],
        setup=[[r[2],r[5]] for r in rolls if r[5].startswith("InitEnemyCombatStats_")],
        lineup=[r[2] for r in lineup], camera=[r[2] for r in camera], final=[r[2] for r in final],
        turns=[[[r[2],r[5]] for r in rolls if r[3]=="turn" and r[4]==i+1] for i in range(len(turns))],
        actions=read(name+".actions.json"), settlement=settlement[name],
    )
    return inputs, expected


runs = [project(name) for name in timing]
destination.mkdir()
for i, part in enumerate(["inputs", "observed"]):
    (destination / ("battles." + part + ".json")).write_text(json.dumps([run[i] for run in runs]))
