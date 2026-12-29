import { readFileSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import { Console } from "../../../server/src/console.ts";
import { required } from "../../src/records.ts";
import { instrument, observe } from "../../test/kit/instrument.ts";
import { program, state } from "../../test/kit/reference.ts";

// Keep entry/exit order and the enclosing tick. The picker passes its origin as argument four.
const watch =
  /^(UpdateBattleEnd|CallScriptNative|StartMessage_|IsQuestBattleScriptIdle|SetZoneEntry_|func_0200fbb4|AwardAccolades|LearnVocationSpells|LearnSpell_|ApplySkillPointAllocation_|AddItemToPartyMember_|CollectLearnedSpellIds_|AdvanceLevel|SetScriptRefInt|CalculateExperienceShare|ReadLevelEntries_|RunTriggerAction_|DeferTriggerAction_|SetQuestState|QueueQuestBattleScriptEntry_|StartEventScriptEntry_|StageBattleAction|LearnSkillEntry_|AddItemToBag|FindBattleEndMemberRecord_|SetDefeatedMonsterListEntries|GetDefeatedMonsterListEntries|func_ov000_0215ce80|_Z19GetCurrentTimestampv|RollSurpriseSide|RollScriptedBattleId|PickBattleEncounter|func_ov000_0215d414|StartActorTargetCamera|ProcessCombatTurn|EndBattleRound_)/;
export function recorder() {
  const p = program();
  const build = process.env.DQIX_BUILD ?? join(import.meta.dir, "../../../game/build");
  const { code, names } = instrument(readFileSync(join(build, "game.wasm")), watch, true, true);
  p.code = code;
  return { p, names };
}
export function inspect(c: Console, names: ReturnType<typeof recorder>["names"], frame: () => number) {
  const v = c.view,
    w = (a: number) => v.getUint32(a, true),
    big = (a: number) => v.getBigUint64(a, true).toString(16);
  const initial = { public: big(0x2108ddc), field: w(0x20eef30) };
  let turn = 0,
    current = 0,
    camera = 0,
    active = false,
    reward = false,
    prepare = false,
    pick = false;
  const starts: [number, string][] = [],
    contacts: { bias: number; time: number; origin?: number; lead?: number; group?: number }[] = [],
    encounters: unknown[] = [],
    rolls: [number, string, number | string, string, number, string][] = [],
    before: string[] = [],
    battles: { address: number; battle: string }[] = [],
    calls: [number, string, ...number[]][] = [];
  const ready = new Set<number>();
  let lastPhase = "",
    quest = false;
  const game = c.game as typeof c.game & { trace: WebAssembly.Global; observer: WebAssembly.Table };
  observe(game.observer, (i, a, b, d, kind) => {
    const name = names[i] ?? "";
    if (kind === -4 && name.startsWith("PickBattleEncounter")) {
      Object.assign(required(contacts.at(-1)), { origin: a });
      return;
    }
    if (kind !== -2 && kind !== -3) return;
    const enter = kind === -2;
    const t = frame();
    const early = (pattern: string) => name.startsWith(pattern);
    const push = (...args: number[]) => calls.push([t, name, ...args]);
    if (enter && early("UpdateBattleEnd") && name.includes("Phase") && lastPhase !== name) {
      lastPhase = name;
      quest = name.startsWith("UpdateBattleEndQuest");
      push(a, ...Array.from({ length: 5 }, (_, i) => w(a + 0x5758 + 4 * i)));
    }
    if (early("UpdateBattleEndQuestPhase")) {
      const manager = 0x2109418;
      for (let i = 0; i < v.getUint8(manager); i++) {
        const flags = v.getUint16(manager + 4 + i * 16, true),
          id = flags & 511;
        if (flags & 32768 && !ready.has(id)) {
          ready.add(id);
          if (!enter) calls.push([t, name, id, flags]);
        }
      }
    }
    if (enter && early("CallScriptNative") && w(a + 4) === 49) {
      push(
        w(b + 4),
        ...Array.from({ length: d - 1 }, (_, i) =>
          w(b + 8 + i * 8) === 1 ? v.getFloat32(b + 12 + i * 8, true) : v.getInt32(b + 12 + i * 8, true),
        ),
      );
    }
    if ((enter && early("StartMessage_0204500c")) || (!enter && early("IsQuestBattleScriptIdle")))
      push(a, b, d);
    if (enter && /^(SetZoneEntry_0200fcfc|func_0200fbb4)/.test(name))
      push(a, v.getUint16(b, true), ...Array.from(c.memory.slice(b + 2, b + 12)));
    if (enter && early("AwardAccolades"))
      push(...Array.from({ length: d }, (_, i) => v.getInt16(b + 2 * i, true)));
    if (
      enter &&
      /^(LearnVocationSpells|LearnSpell_|ApplySkillPointAllocation_|AddItemToPartyMember_|CollectLearnedSpellIds_|AdvanceLevel)/.test(
        name,
      )
    )
      push(a, b, d);
    if (enter && quest && early("SetScriptRefInt")) push(b);
    if (
      enter &&
      /^(CalculateExperienceShare|ReadLevelEntries_|RunTriggerAction_|DeferTriggerAction_|SetQuestState|QueueQuestBattleScriptEntry_|StartEventScriptEntry_|StageBattleAction|LearnSkillEntry_|AddItemToBag|FindBattleEndMemberRecord_)/.test(
        name,
      )
    )
      push(a, b, d);
    if (
      (early("SetDefeatedMonsterListEntries") && enter) ||
      (early("GetDefeatedMonsterListEntries") && !enter)
    )
      push(v.getUint16(b, true), w(d));

    if (name.startsWith("func_ov000_0215ce80")) {
      prepare = enter;
      current = a;
    }
    if (prepare && enter && name === "_Z19GetCurrentTimestampv")
      starts.push([t, v.getBigUint64(c.game.gHost.value, true).toString()]);
    if (enter && name.startsWith("RollSurpriseSide")) contacts.push({ bias: a, time: t });
    if (enter && name.startsWith("RollScriptedBattleId"))
      Object.assign(required(contacts.at(-1)), { origin: b, lead: d });
    if (name.startsWith("PickBattleEncounter")) {
      pick = enter;
      if (enter) Object.assign(required(contacts.at(-1)), { group: d, lead: b });
    }
    if (!enter && name === "func_ov000_0215d414")
      encounters.push({
        groups: Array.from({ length: 3 }, (_, i) => ({
          monster: v.getUint16(b + 4 + 2 * i, true),
          count: c.memory[b + 12 + i],
        })).filter((x) => x.count),
        lead: v.getUint16(b + 10, true),
        surprise: c.memory[a + 0x8e49],
        public: big(0x2108ddc),
      });
    if (name.startsWith("UpdateBattleEndRewardsPhase")) reward = enter;
    if (name.startsWith("StartActorTargetCamera")) camera += enter ? 1 : -1;
    if (name === "ProcessCombatTurn" && enter) {
      turn++;
      current = a;
      active = true;
    }
    if (name.startsWith("EndBattleRound_") && !enter && active) {
      battles.push({ address: a, battle: Buffer.from(c.memory.subarray(a, a + 0x8e98)).toString("hex") });
      active = false;
    }
    if (name.includes("NextRandom")) {
      if (enter) {
        before.push(big(a));
        return;
      }
      const prior = before.pop(),
        next = big(a);
      if (next === prior) return;
      if (before.length) before[before.length - 1] = next;
      rolls.push([
        t,
        a === current ? "battle" : a === 0x2108ddc ? "public" : a.toString(16),
        next,
        camera ? "camera" : active ? "turn" : pick ? "pick" : reward ? "reward" : "setup",
        turn,
        required(names[d]),
      ]);
    }
    if (name === "rand" && !enter)
      rolls.push([t, "field", w(0x20eef30), reward ? "reward" : "field", turn, required(names[d])]);
  });
  game.trace.value = 1;
  return () => {
    game.trace.value = 0;
    return { initial, starts, contacts, encounters, rolls, battles, calls };
  };
}

// Keep the comparison independent of world movement and monster readers.
function fieldFrame(c: Console) {
  const w = (at: number) => c.view.getInt32(at, true);
  const h = (at: number) => c.view.getInt16(at, true);
  const object = (id: number) => w(state + 8 + id * 4);
  const pose = (at: number) => [w(at + 68), w(at + 72), w(at + 76), w(at + 84), h(at + 174), h(at + 178)];
  const leader = object(w(state + 0x3ac));
  const monsters = [];
  for (let i = 0; i < 12; i++) {
    const at = object(112 + i);
    if (at && h(at + 2) >= 0)
      monsters.push([i, h(at + 2), h(at + 0x168), ...pose(at), w(at + 0x130), w(at + 0x14c), h(at + 0x164)]);
  }
  return {
    pose: [...pose(leader), c.view.getUint8(leader + 190), h(leader + 184)],
    monsters,
    spawnMs: w(0x20fdd44 + 8),
    seed: w(0x20eef30) >>> 0,
  };
}

// For solo runs the private input supplies every button, including any final neutral frames.
if (import.meta.main) {
  const [input, output, mode] = process.argv.slice(2);
  if (!input || !output) throw Error("Supply INPUT.json and a new OUTPUT.audit.json");
  const route: { save: string; buttons: number[]; field: number; public: string } = JSON.parse(
    readFileSync(input, "utf8"),
  );
  const { p, names } = recorder();
  const c = new Console(p, { save: Buffer.from(route.save, "base64"), bootTime: 1230768000 });
  for (let t = 0; !c.game.party_ready(0); t++) {
    if (t >= 2400) throw Error("Field did not load");
    c.frame({ buttons: !c.view.getInt16(0x20fb3f0, true) && t % 24 < 4 ? 1 : 0 });
  }
  c.view.setBigUint64(0x2108ddc, BigInt(`0x${route.public}`), true);
  c.view.setUint32(0x20eef30, route.field, true);
  if (mode === "--field") {
    const frames = [fieldFrame(c)];
    for (const buttons of route.buttons) {
      c.frame({ buttons });
      frames.push(fieldFrame(c));
    }
    writeFileSync(output, JSON.stringify(frames), { flag: "wx" });
    process.exit(0);
  }
  let frame = 0;
  const finish = inspect(c, names, () => frame);
  for (const buttons of route.buttons) {
    c.frame({ buttons });
    frame++;
  }
  writeFileSync(output, JSON.stringify(finish()), { flag: "wx" });
}
