import { expect, test } from "bun:test";
import type { BattleEvent, BattleHit, Combatant } from "@dqix/wire/battle-events";
import { actorShot, instructions, partyCast, shotDelay, timeline } from "./bact.ts";
import { enemyIdle, partyEntrance, partyIdle } from "./opening.ts";
import { animationTime, BattlePlayer, brightness, openingFade, wingTime } from "./player.ts";
import { missedBlow } from "./spell.ts";
import { battleViewport, pick } from "./targets.ts";

function actor(id: number): Combatant {
  return {
    id,
    slot: id,
    x: 0,
    z: 0,
    monster: 0,
    group: 0,
    rig: { file: 0, member: 0, part: 0 },
    name: "",
    hp: 40,
    mp: 8,
    maxHp: 40,
    maxMp: 8,
  };
}
const start: BattleEvent = {
  kind: "begin",
  map: "test",
  period: 2,
  language: 1,
  place: 0,
  seed: 12,
  spawnMs: 33,
  actors: [actor(0), actor(1), actor(192)],
};
const hit: BattleHit = {
  kind: "hit",
  source: 0,
  intended: 192,
  target: 0,
  index: 0,
  impact: 0,
  flags: 0,
  effect: 0,
  amount: 10,
  hp: 30,
  mp: 8,
  maxHp: 40,
  maxMp: 8,
  status: 0,
  state: 0,
};
const action: BattleEvent = { kind: "act", actors: [0, 1], targets: [192], action: 1, item: -1 };
const popup: BattleEvent = { kind: "popup", value: 10, target: 0, style: 0, index: 0 };

test("reflection, equal hits and interrupted lines survive a resume between hits", () => {
  const events: BattleEvent[] = [
    start,
    action,
    { ...hit, kind: "redirect" },
    hit,
    popup,
    { kind: "message", text: "first", key: 1 },
    { ...hit, hp: 20, index: 1 },
    { ...popup, index: 1 },
    { kind: "message", text: "second", key: 2 },
  ];
  const facts = events.map((event, seq) => ({ ...event, tick: Math.min(seq, 2), seq }));
  const live = new BattlePlayer();
  let resumed = new BattlePlayer();
  for (const fact of facts) {
    live.accept(fact);
    resumed.accept(fact);
    if (fact.kind === "redirect") expect(live.state?.actors[0]?.hp).toBe(40);
    if (fact.seq === 5) resumed = new BattlePlayer(JSON.parse(JSON.stringify(resumed.state)));
  }
  expect(live.state).toEqual(resumed.state);
  expect(live.state?.actors.map((a) => a.hp)).toEqual([20, 40, 40]);
  expect(live.state?.popups.map((p) => p.value)).toEqual([10, 10]);
  expect(live.state?.line?.text).toBe("second");
  expect(() => live.accept({ ...hit, seq: 8, tick: 2 })).toThrow();
  expect(() => live.accept({ ...hit, seq: 10, tick: 2 })).toThrow();
  expect(() => live.accept({ ...hit, seq: 9, tick: 1 })).toThrow();
  live.accept({ kind: "clear", seq: 9, tick: 2 });
  expect(live.state?.line).toBeUndefined();
});

test("a replacement selects the same slot but never inherits the occupant's result", () => {
  const player = new BattlePlayer();
  const events: BattleEvent[] = [
    start,
    { kind: "withdraw", id: 192 },
    { kind: "summon", actor: { ...actor(192), id: 200 } },
  ];
  for (const [seq, event] of events.entries()) player.accept({ ...event, seq, tick: seq });
  expect(() => player.accept({ ...hit, target: 192, seq: 3, tick: 3 })).toThrow();
  player.accept({ ...hit, target: 200, seq: 3, tick: 3 });
  expect(player.state?.actors.at(-1)).toMatchObject({ id: 200, slot: 192, hp: 30 });
});

test("picking follows the offered slot even when projected order changes", () => {
  const targets = [
    { x: 20, y: 33, width: 28, height: 45, slot: 193, id: 200 },
    { x: 85, y: 32, width: 28, height: 40, slot: 192, id: 192 },
  ];
  expect(pick(targets, 20, 33, [192, 193])).toBe(193);
  expect(pick(targets, 20, 33, [192])).toBeUndefined();
  expect(pick(targets, 85, 32, [192, 193])).toBe(192);
});

test("BACT pointers stay inside their string pool, impact cues wait for the observed result", () => {
  const data = new Uint8Array(32);
  data.set([1, 0, 0, 0, 28, 0, 0, 0, 4], 0);
  data.set([3, 0, 2, 1, 7, 0, 0, 0, 0, 0, 0, 0, 97, 98, 99, 0], 16);
  const program = instructions(data);
  expect(program).toEqual([{ op: 3, args: [7, "abc"] }]);
  data[24] = 4;
  expect(() => instructions(data)).toThrow();
  program.push({ op: 20, args: [1, "file"] }, { op: 61, args: [] }, { op: 66, args: [1] });
  expect(timeline(program, undefined)).toEqual([{ at: 0, motion: "abc" }]);
  expect(timeline(program, 72).at(-1)).toMatchObject({ at: 72, effect: "file" });
});

test("the first shot waits for queued files but ignores cameras after the result", () => {
  const shot = { op: 12, args: [5] };
  const load = { op: 18, args: ["file"] };
  const wait = { op: 19, args: [] };
  expect(shotDelay([shot])).toBe(1);
  expect(shotDelay([load, load, wait, shot])).toBe(2);
  expect(shotDelay([shot, load, wait])).toBe(1);
  expect(shotDelay([{ op: 7, args: [] }, shot])).toBe(0);
  expect(shotDelay([{ op: 12, args: [10] }])).toBe(0);
  expect(shotDelay([{ op: 32, args: [] }])).toBe(1);
});

test("a single actor's camera stops after the result and the full wait", () => {
  const script = [
    { op: 12, args: [5] },
    { op: 22, args: [4, 0] },
    { op: 22, args: [23, 1] },
    { op: 3, args: [7, "pose"] },
    { op: 7, args: [] },
    { op: 67, args: [] },
    { op: 8, args: [100] },
    { op: 12, args: [10] },
  ];
  expect(actorShot(script, 33, 1)).toEqual({ motion: "pose", drop: 0, scale: 1.8, updates: 1 });
  expect(actorShot(script, 33, 12)?.updates).toBe(6);
  expect(actorShot(script, 50, 12)?.updates).toBe(4);
  expect(actorShot(script.slice(2), 33, 1)).toBeUndefined();
});

test("a party cast cuts on clip completion and waits for the result to start the second effect", () => {
  const code = [
    { op: 20, args: [9, "burst"] },
    { op: 12, args: [5] },
    { op: 3, args: [7, "throw"] },
    { op: 26, args: [7] },
    { op: 12, args: [6] },
    { op: 44, args: [16, 100] },
    { op: 61, args: [] },
    { op: 66, args: [9] },
    { op: 8, args: [50] },
    { op: 44, args: [0, 100] },
  ];
  const sample = (updates: number, resultAge?: number, refresh = false) =>
    partyCast(code, () => 4, 50, updates, resultAge, refresh);
  expect(sample(5)).toMatchObject({ motion: "throw", updates: 5, onTarget: false });
  expect(sample(6)).toMatchObject({ onTarget: true, updates: 1, fade: 0, hidden: false });
  expect(sample(6, undefined, true)?.fade).toBe(8);
  expect(sample(7)).toMatchObject({ fade: 8, hidden: true });
  expect(sample(11)).toMatchObject({ effects: [], fade: 16 });
  expect(sample(11, 0)).toMatchObject({ effects: [{ key: "burst", age: 0 }], fade: 16 });
  expect(sample(12, 1, true)).toMatchObject({ effects: [{ key: "burst", age: 1 }], fade: 8, hidden: false });
});

test("only the first action after commands retains the lineup while its script loads", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ kind: "lineup", turn: 0, enemies: [192], tick: 2, seq: 1 });
  player.accept({ ...action, tick: 4, seq: 2 });
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  resumed.accept({ kind: "motion", entry: 1, tick: 6, seq: 3 });
  expect(resumed.state?.staging?.tick).toBe(2);
  expect(resumed.state?.idle?.order).toEqual([192]);
  resumed.accept({ ...action, tick: 8, seq: 4 });
  expect(resumed.state?.staging).toBeUndefined();
  expect(resumed.state?.idle?.formation?.tick).toBe(2);
  expect(resumed.state?.previous?.motion?.tick).toBe(6);
  resumed.accept({ ...action, tick: 10, seq: 5 });
  expect(resumed.state?.previous?.action?.tick).toBe(8);
  expect(resumed.state?.previous).not.toHaveProperty("previous");
});

test("restoring a strike keeps the reserved cells and the camera choices", () => {
  const player = new BattlePlayer(undefined, (_, n) => n - 1);
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ kind: "lineup", turn: 0, enemies: [192], tick: 2, seq: 1 });
  player.accept({ ...action, tick: 4, seq: 2 });
  const cells = [
    { id: 0, cell: 21, reserved: 40, destination: 12 },
    { id: 192, cell: 3 },
  ];
  player.accept({ kind: "motion", entry: 1, cells, tick: 6, seq: 3 });
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  expect(resumed.state?.motion).toMatchObject({ cells, shot: { choice: 99, side: 3 } });
  expect(resumed.state?.motion).toEqual(player.state?.motion);
  resumed.accept({ ...action, tick: 8, seq: 4 });
  expect(resumed.state?.motion).toBeUndefined();
  resumed.accept({ kind: "motion", entry: 1, cells, tick: 8, seq: 5 });
  expect(resumed.state?.motion?.shot).not.toHaveProperty("side");
});

test("the opening shuffles the party into cumulative delays once, then blends back to idle", () => {
  const rolls = [0, 3, 1, 7, 4];
  const player = new BattlePlayer(undefined, () => rolls.shift() ?? -1);
  player.accept({ ...start, spawnMs: 17, actors: [0, 1, 2, 3].map(actor), tick: 0, seq: 0 });
  player.accept({ kind: "orbit", scale: 4096, initial: [0, 0, 0, 0, 0, 0], tick: 2, seq: 1 });
  player.accept({ kind: "tempo", milliseconds: 17, tick: 2, seq: 2 });
  const { idle, orbit } = structuredClone(player.state) ?? {};
  if (!idle || !orbit) throw Error("Missing party introduction");
  expect(rolls).toEqual([]);
  expect(orbit.delays).toEqual([1, 10, 20, 6]);
  const bytes = Uint8Array.of(0, 0, 0, 0, 3, 0);
  const clips = new Map([
    ["stand", { bytes, speed: 0.25 }],
    ["start", { bytes, speed: 1 }],
  ]);
  const pose = (age: number) => partyEntrance(idle, 2 + age, 1, clips);
  expect(pose(1)).toEqual({ animation: "stand", time: 2048 });
  expect(pose(3)).toMatchObject({ animation: "start", time: 0 });
  expect(pose(9)).toEqual({ animation: "start", time: 8192, standWeight: 348 });
  expect(pose(33)).toEqual({ animation: "stand", time: 0 });
  expect(pose(35)).toEqual({ animation: "stand", time: 1024 });
});

test("without an entrance the weapon stance keeps its phase through tempo changes", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, spawnMs: 17, tick: 0, seq: 0 });
  player.accept({ kind: "tempo", tick: 2, milliseconds: 17, seq: 1 });
  player.accept({ kind: "lineup", turn: 0, enemies: [192], tick: 4, seq: 2 });
  player.accept({ kind: "tempo", tick: 6, milliseconds: 34, seq: 3 });
  const idle = player.state?.idle;
  if (!idle?.uninterrupted) throw Error("Unexpected entrance");
  const clips = new Map([["stand", { bytes: Uint8Array.of(0, 0, 0, 0, 3, 0), speed: 0.25 }]]);
  expect([6, 7, 8, 9, 11].map((t) => partyIdle(idle, t, clips)?.time)).toEqual([
    3072, 5120, 5120, 7168, 1024,
  ]);
});

test("status reactions play on the affected member even when HP is unchanged", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ ...action, actors: [192], targets: [0, 1], tick: 4, seq: 1 });
  for (const id of [0, 1])
    player.accept({
      ...hit,
      source: 192,
      intended: id,
      target: id,
      flags: id ? 1 << 21 : 0,
      amount: 0,
      hp: 40,
      tick: 6 + id * 8,
      seq: 2 + id,
    });
  expect(player.state?.actors[0]?.stance).toBeUndefined();
  expect(player.state?.actors[1]?.stance).toEqual({ tick: 14, damage: true });
});

test("a missed follow-up blends out the previous hit on the same party member", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ ...action, actors: [192], targets: [1, 1], tick: 4, seq: 1 });
  const blow = { ...hit, source: 192, intended: 1, target: 1 };
  player.accept({ ...blow, flags: 2, tick: 8, seq: 2 });
  const resumed = new BattlePlayer(structuredClone(player.state));
  resumed.accept({ ...blow, flags: 16, amount: 0, tick: 18, seq: 3 });
  expect(resumed.state?.actors[1]?.stance).toEqual({ tick: 18, interrupted: 8 });
  expect(resumed.state?.heldHit?.impact.tick).toBe(8);
  expect([0, 1, 2, 10, 20].map((t) => missedBlow(t, 33))).toEqual([0, -204, -22, -112, -112]);
  const next = new BattlePlayer(structuredClone(player.state));
  next.accept({ ...action, actors: [192], targets: [1], tick: 14, seq: 3 });
  next.accept({ ...blow, flags: 16, amount: 0, tick: 18, seq: 4 });
  expect(next.state?.actors[1]?.stance).toEqual({ tick: 8, damage: true });
});

test("only a single-target projectile tracks a monster's shot at the party", () => {
  for (const targets of [[0], [0, 1]]) {
    const player = new BattlePlayer();
    player.accept({ ...start, tick: 0, seq: 0 });
    player.accept({ ...action, actors: [192], targets, tick: 2, seq: 1 });
    player.accept({
      kind: "motion",
      entry: 11,
      cells: [
        { id: 192, cell: 22 },
        { id: 0, cell: 56 },
      ],
      tick: 4,
      seq: 2,
    });
    expect(!!player.state?.motion?.shot).toBe(targets.length === 1);
  }
});

test("the companion finishes blending while the Hero's wings keep the field phase", () => {
  const player = new BattlePlayer(undefined, undefined, 1234);
  const look = {
    gender: 0,
    width: 4096,
    height: 4096,
    face: 0,
    hair: 0,
    hairColour: 0,
    eyes: 0,
    skin: 0,
    arms: 0,
    colour: 0,
    worn: {},
  };
  player.accept({
    ...start,
    actors: [{ ...actor(0), rig: { look, winged: true } }, actor(1)],
    tick: 0,
    seq: 0,
  });
  player.accept({ kind: "tempo", milliseconds: 50, tick: 3, seq: 1 });
  player.accept({ kind: "tempo", milliseconds: 33, tick: 5, seq: 2 });
  const state = structuredClone(player.state);
  if (!state?.idle) throw Error("Missing clocks");
  expect([5, 6, 7, 8].map((t) => wingTime(state, t))).toEqual([2437, 3231, 3231, 4025]);
  const idle = state.idle;
  const clips = new Map([["stand", { bytes: Uint8Array.of(0, 0, 0, 0, 9, 0), speed: 0.1 }]]);
  expect([10, 12, 14, 16].map((t) => partyIdle(idle, t, clips, true)?.time)).toEqual([0, 0, 794, 1588]);
});

test("the entrance fades in each shuffled enemy and stops at full opacity", () => {
  const player = new BattlePlayer(undefined, () => 2);
  player.accept({ ...start, actors: [actor(192), actor(193), actor(194)], tick: 0, seq: 0 });
  player.accept({ kind: "tempo", milliseconds: 50, tick: 3, seq: 1 });
  player.accept({ kind: "tempo", milliseconds: 33, tick: 5, seq: 2 });
  const idle = player.state?.idle;
  if (!idle) throw Error("Missing lineup");
  const clip = { bytes: Uint8Array.of(0, 0, 0, 0, 20, 0), speed: 0.25 };
  const clips = new Map([
    ["stand", clip],
    ["appear", clip],
  ]);
  const alpha = (tick: number) => idle.order.map((id) => enemyIdle(idle, tick, id, clips, true)?.alpha ?? 31);
  expect(alpha(9)).toEqual([0, 0, 0]);
  expect(alpha(11)).toEqual([1, 0, 0]);
  expect(alpha(13)).toEqual([4, 0, 0]);
  expect(alpha(29)).toEqual([28, 13, 0]);
  expect(alpha(39)).toEqual([31, 28, 13]);
  expect(alpha(73)).toEqual([31, 31, 31]);
});

test("returning to commands staggers the idle cycle before the next visible update", () => {
  const draws: string[] = [];
  const player = new BattlePlayer(undefined, (_, count, reason) => {
    draws.push(reason);
    return count - 1;
  });
  player.accept({ ...start, actors: [actor(0), actor(1), actor(192), actor(193)], tick: 0, seq: 0 });
  player.accept({ kind: "tempo", tick: 2, milliseconds: 17, seq: 1 });
  player.accept({ ...action, tick: 4, seq: 2 });
  player.accept({ kind: "lineup", turn: 1, enemies: [192, 193], tick: 8, seq: 3 });
  const idle = player.state?.idle;
  if (!idle) throw Error("Missing lineup");
  const clips = new Map([["stand", { bytes: Uint8Array.of(0, 0, 0, 0, 7, 0), speed: 0.25 }]]);
  const frame = (tick: number) => [192, 193].map((id) => enemyIdle(idle, tick, id, clips, true)?.time);
  expect(frame(9)).toEqual([14336, 2048]);
  expect(frame(11)).toEqual([15360, 3072]);
  expect(frame(10)).toEqual(frame(9));
  expect(draws).toEqual(["shuffle", "shuffle"]);
});

test("stage animation holds a repeated frame and keeps fractional time across speed changes", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ kind: "tempo", tick: 2, milliseconds: 33, seq: 1 });
  const state = player.state;
  if (!state) throw Error("Missing stage clock");
  const frame = (tick: number) => animationTime(state, tick);
  expect([2, 3, 4, 5].map(frame)).toEqual([0, 7951, 7951, 15902]);
  player.accept({ kind: "tempo", tick: 7, milliseconds: 50, seq: 2 });
  expect(frame(7)).toBe(15902);
  expect(frame(8)).toBe(27949);
  player.accept({ kind: "tempo", tick: 9, milliseconds: 3, seq: 3 });
  expect(frame(10)).toBe(28671);
  expect(animationTime(structuredClone(state), 10)).toBe(28671);
});

test("a late display keeps the previous frame until the rebased clock advances", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ kind: "tempo", tick: 2, milliseconds: 33, seq: 1 });
  player.accept({ kind: "tempo", tick: 5, milliseconds: 33, seq: 2 });
  const state = player.state;
  if (!state) throw Error("Missing stage clock");
  expect([5, 6, 7].map((tick) => animationTime(state, tick))).toEqual([7951, 15902, 15902]);
  player.accept({ kind: "tempo", tick: 7, milliseconds: 50, seq: 3 });
  expect(animationTime(state, 8)).toBe(27949);
});

test("an interrupted fade continues from the old light level through slow motion", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ kind: "tempo", tick: 2, milliseconds: 33, seq: 1 });
  player.accept({ kind: "lighting", tick: 4, level: 0, duration: 132, seq: 2 });
  const state = player.state;
  if (!state) throw Error("Missing stage clock");
  expect(brightness(state, 4)).toBe(4096);
  expect(brightness(state, 5)).toBe(4096);
  expect(brightness(state, 7)).toBe(3072);
  player.accept({ kind: "tempo", tick: 8, milliseconds: 3, seq: 3 });
  player.accept({ kind: "lighting", tick: 8, level: 4096, duration: 6, seq: 4 });
  expect(brightness(state, 8)).toBe(3072);
  expect(brightness(state, 9)).toBe(2978);
  expect(brightness(state, 11)).toBe(3537);
  expect(brightness(state, 13)).toBe(4096);
});

test("opening fade starts on the second refresh and keeps its elapsed time through a tempo change", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ kind: "tempo", tick: 2, milliseconds: 50, seq: 1 });
  player.accept({ kind: "reveal", tick: 6, seq: 2 });
  const state = player.state;
  if (!state) throw Error("Missing opening");
  expect(openingFade(state, 7)).toBe(-16);
  player.accept({ kind: "tempo", tick: 8, milliseconds: 33, seq: 3 });
  expect([8, 9, 10, 18, 20].map((t) => openingFade(state, t))).toEqual([-12, -12, -10, -2, 0]);
  expect(openingFade(structuredClone(state), 10)).toBe(-10);
});

test("battle targets and presentation use the same wide-screen rounding and phone letterbox", () => {
  expect(battleViewport(1280, 720, 12)).toMatchObject({ side: 43, columns: 342, scale: 6, x: 0 });
  expect(battleViewport(390, 844, 4)).toMatchObject({ side: 0, columns: 256, scale: 3, y: 275 });
});

test("the old battle line stays on screen for the refresh that clears or replaces it", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ kind: "message", text: "one", key: 1, tick: 1, seq: 1 });
  player.accept({ kind: "message", text: "two", key: 2, tick: 8, seq: 2 });
  expect(player.state?.heldLine).toMatchObject({ tick: 8, line: { text: "one" } });
  player.accept({ kind: "clear", tick: 16, seq: 3 });
  expect(player.state?.line).toBeUndefined();
  expect(player.state?.heldLine).toMatchObject({ tick: 16, line: { text: "two" } });
});

test("a chain only advances on the first damage result and finishes sliding after the round", () => {
  const events: BattleEvent[] = [
    start,
    { ...action, chain: 2 },
    { ...popup, style: 2 },
    popup,
    popup,
    { kind: "roundEnd" },
  ];
  const live = new BattlePlayer();
  let resumed = new BattlePlayer();
  for (const [seq, event] of events.entries()) {
    const fact = { ...event, seq, tick: seq * 2 };
    live.accept(fact);
    if (resumed.state) resumed = new BattlePlayer(JSON.parse(JSON.stringify(resumed.state)));
    resumed.accept(fact);
    expect(resumed.state).toEqual(live.state);
  }
  expect(live.state?.chain).toEqual({ level: 2, previous: 0, tick: 6, hide: 66 });
  live.accept({ kind: "clear", seq: 6, tick: 77 });
  expect(live.state?.chain).toBeUndefined();
});

test("partner orders replace the previous confirmed targets and clear on action", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, seq: 0, tick: 0 });
  const first = [{ member: 0, target: 192 }];
  player.accept({ kind: "orders", choices: first, tick: 2, seq: 1 });
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  for (const p of [player, resumed]) {
    p.accept({ kind: "orders", choices: [...first, { member: 1, target: 192 }], tick: 4, seq: 2 });
    expect(p.state?.orders?.previous).toEqual(first);
    p.accept({ ...action, tick: 6, seq: 3 });
    expect(p.state?.orders).toBeUndefined();
  }
  expect(resumed.state).toEqual(player.state);
});

test("advancing a tutorial after a resume keeps the reward window until it is cleared", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ kind: "roundEnd", tick: 2, seq: 1 });
  const page = { kind: "message", key: null, text: "one" } as const;
  player.accept({ ...page, tick: 4, seq: 2 });
  player.accept({ kind: "awaitAdvance", tick: 8, seq: 3 });
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  resumed.accept({ ...page, text: "two", tick: 12, seq: 4 });
  expect(resumed.state?.line?.continued).toBe(true);
  expect(resumed.state?.line?.waiting).toBeUndefined();
  expect(resumed.state?.heldLine?.line.waiting).toBe(8);
  resumed.accept({ kind: "clear", tick: 16, seq: 5 });
  resumed.accept({ ...page, tick: 20, seq: 6 });
  expect(resumed.state?.line?.continued).toBeUndefined();
});

test("the results camera keeps its chosen living member across a save before rewards", () => {
  const player = new BattlePlayer(undefined, (_, range, why) => {
    if (why === "results") expect(range).toBe(1);
    return 0;
  });
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ ...hit, hp: 0, tick: 2, seq: 1 });
  player.accept({
    kind: "results",
    cells: [
      { id: 0, cell: 58 },
      { id: 1, cell: 59 },
    ],
    tick: 4,
    seq: 2,
  });
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  resumed.accept({ kind: "award", recipient: 1, reward: "xp", amount: 23, tick: 6, seq: 3 });
  expect(resumed.state?.results).toEqual({
    kind: "results",
    facing: 1,
    tick: 4,
    seq: 2,
    cells: [
      { id: 0, cell: 58 },
      { id: 1, cell: 59 },
    ],
  });
  resumed.accept({ kind: "resultsClosed", tick: 10, seq: 4 });
  const seed = resumed.state?.seed;
  resumed.accept({ kind: "results", cells: [], tick: 12, seq: 5 });
  resumed.accept({ kind: "resultsClosed", tick: 16, seq: 6 });
  expect(resumed.state?.seed).toBe(seed);
  expect(resumed.state?.results?.tick).toBe(4);
  expect(resumed.state?.results?.closed).toBe(16);
  expect(resumed.state?.results?.facing).toBe(1);
});

test("poison waves keep their birth clock and seed across actions and a resume", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, actors: [{ ...actor(0), status: 2 }, actor(1), actor(192)], tick: 8, seq: 0 });
  player.accept({ kind: "lineup", turn: 0, enemies: [192], tick: 12, seq: 1 });
  const cue = structuredClone(player.state?.poison);
  expect(cue).toEqual({ tick: 20, seed: 12 });
  player.accept({ ...action, tick: 46, seq: 2 });
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  expect(resumed.state?.poison).toEqual(cue);
  resumed.accept({ ...hit, tick: 56, seq: 3 });
  resumed.accept({ kind: "lineup", turn: 1, enemies: [192], tick: 74, seq: 4 });
  expect(resumed.state?.poison).toBeUndefined();
});

test("victory fades the whole compositor out on the second refresh of each update", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 4, seq: 0 });
  player.accept({ kind: "tempo", milliseconds: 33, tick: 6, seq: 1 });
  player.accept({ kind: "reveal", tick: 8, seq: 2 });
  player.accept({ kind: "end", outcome: "victory", tick: 50, seq: 3 });
  const state = new BattlePlayer(JSON.parse(JSON.stringify(player.state))).state;
  if (!state) throw Error("Missing end");
  expect([51, 53, 54, 55, 66, 68, 70].map((t) => openingFade(state, t))).toEqual([
    0, 0, -2, -2, -14, -16, -16,
  ]);
});

test("recovery waits for its result without restarting the fighter's motion", () => {
  const script = [
    { op: 20, args: [1, "light"] },
    { op: 12, args: [5] },
    { op: 8, args: [70] },
    { op: 61, args: [] },
    { op: 66, args: [1] },
  ];
  const sample = (n: number, age?: number) => partyCast(script, () => undefined, 33, n, age, false);
  expect(sample(1)).toMatchObject({ recovery: true, updates: 1, effects: [] });
  expect(sample(5)).toMatchObject({ effects: [] });
  expect(sample(9, 2)).toMatchObject({ updates: 9, effects: [{ key: "light", age: 2 }] });
});

test("command menus preserve the last heading and hold the damage pose only during round end", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 8, seq: 0 });
  player.accept({ kind: "lineup", turn: 0, enemies: [192], tick: 12, seq: 1 });
  player.accept({ ...action, actors: [192], targets: [0], tick: 46, seq: 2 });
  player.accept({
    kind: "motion",
    entry: 1,
    cells: [
      { id: 0, cell: 50 },
      { id: 192, cell: 22, reserved: 31 },
    ],
    tick: 48,
    seq: 3,
  });
  player.accept({ ...hit, source: 192, intended: 0, flags: 2, tick: 56, seq: 4 });
  player.accept({ ...action, actors: [0], targets: [0], tick: 72, seq: 5 });
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  expect(resumed.state?.actors[0]?.heading).toBeNumber();
  expect(resumed.state?.actors[2]?.heading).not.toBe(resumed.state?.actors[0]?.heading);
  resumed.accept({ ...hit, amount: -4, tick: 80, seq: 6 });
  resumed.accept({ kind: "roundEnd", tick: 98, seq: 7 });
  resumed.accept({ kind: "lineup", turn: 1, enemies: [192], tick: 104, seq: 8 });
  expect(resumed.state?.actors[0]?.stance).toEqual({ tick: 62, damage: true });
  expect(resumed.state?.actors[1]?.stance).toEqual({ tick: 18 });
  expect(resumed.state?.actors[0]?.heading).toBe(player.state?.actors[0]?.heading);
});

test("guard, formation and a queued spell survive a resume between two casters", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, actors: [actor(0), actor(192), actor(193)], tick: 8, seq: 0 });
  player.accept({ kind: "lineup", turn: 0, enemies: [193, 192], tick: 12, seq: 1 });
  player.accept({ ...action, actors: [0], targets: [0], action: 3, tick: 24, seq: 2 });
  player.accept({ kind: "motion", entry: 3, tick: 26, seq: 3 });
  player.accept({ ...action, actors: [192], targets: [0], tick: 64, seq: 4 });
  player.accept({ ...hit, source: 192, intended: 0, flags: 2, tick: 92, seq: 5 });
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  resumed.accept({ ...action, actors: [193], targets: [0], tick: 124, seq: 6 });
  expect(resumed.state?.actors[0]?.stance).toEqual({ tick: 26, guard: true });
  expect(resumed.state?.idle?.formation?.enemies).toEqual([193, 192]);
  expect(resumed.state?.previous?.impact?.source).toBe(192);
});

test("confusion keeps rotating through repeated hits and restarts only after clearing", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 4, seq: 0 });
  const apply = (seq: number, status: number) =>
    player.accept({ ...hit, target: 192, tick: 8 + 4 * seq, seq, status });
  apply(1, 32);
  apply(2, 32);
  expect(player.state?.actors[2]?.confusedSince).toBe(12);
  apply(3, 0);
  expect(player.state?.actors[2]?.confusedSince).toBeUndefined();
  apply(4, 32);
  expect(player.state?.actors[2]?.confusedSince).toBe(24);
});

test("the second strike holds the first reaction for one refresh and keeps its own number apart", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ ...action, tick: 6, seq: 1 });
  player.accept({ ...hit, status: 0x20, tick: 10, seq: 2 });
  player.accept({ ...popup, tick: 10, seq: 3 });
  player.accept({ ...hit, status: 1, hp: 0, tick: 36, seq: 4 });
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  resumed.accept({ ...popup, tick: 36, seq: 5 });
  expect(resumed.state?.actors[0]?.hp).toBe(0);
  expect(resumed.state?.heldHit?.impact.hp).toBe(30);
  expect(resumed.state?.heldHit?.confusedSince).toBe(10);
  expect(resumed.state?.popups[1]?.offset).toEqual({ x: 24, y: -4 });
  resumed.accept({ kind: "clear", tick: 80, seq: 6 });
  expect(resumed.state?.heldHit).toBeUndefined();
  expect(resumed.state?.popups[0]?.offset).toEqual({ x: 24, y: -4 });
});

test("returning from a lunge retains the reserved position through a second actor's move", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ kind: "tempo", milliseconds: 33, tick: 2, seq: 1 });
  player.accept({ ...action, actors: [0], targets: [192], tick: 4, seq: 2 });
  const origin = { id: 0, cell: 40, reserved: 39 };
  player.accept({ kind: "motion", entry: 1, cells: [origin, { id: 192, cell: 21 }], tick: 6, seq: 3 });
  player.accept({ ...action, actors: [192], targets: [192], tick: 186, seq: 4 });
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  resumed.accept({ kind: "motion", entry: 161, tick: 188, seq: 5 });
  expect(resumed.state?.motion?.afterStrike).toBe(true);
  expect(resumed.state?.actors[0]?.stance).toEqual({
    tick: 22,
    strike: { origin, cell: 21, monster: 0, entry: 1 },
  });
});

test("a single-target cast starts on its magic fade and keeps the camera while waiting for impact", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ ...action, actors: [0], targets: [192], action: 9, tick: 4, seq: 1 });
  player.accept({
    kind: "motion",
    entry: 9,
    cells: [
      { id: 0, cell: 21 },
      { id: 192, cell: 5 },
    ],
    tick: 6,
    seq: 2,
  });
  player.accept({ kind: "lighting", level: 0x999, duration: 300, tick: 28, seq: 3 });
  expect(player.state?.motion?.cast).toBeUndefined();
  player.accept({ kind: "lighting", level: 0x4cc, duration: 1000, tick: 28, seq: 4 });
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  resumed.accept({ ...hit, target: 192, tick: 98, seq: 5 });
  expect(resumed.state?.motion?.cast).toBe(28);
  expect(resumed.state?.motion?.shot).toBeDefined();
  expect(resumed.state?.motion?.shot).toEqual(player.state?.motion?.shot);
});

test("skill allocations retain the cursor on Back and reset for the next party member", () => {
  let player = new BattlePlayer();
  let seq = 0;
  function accept(tick: number, event: BattleEvent) {
    player.accept({ tick, seq: seq++, ...event });
  }
  accept(0, start);
  accept(10, { kind: "skillStart", selectionTicks: 14 });
  const panel = { language: 1, member: 0, skill: 4, points: 2 };
  const entry = { kind: "skillMenu", panel, vocation: 3 } as const;
  const allocation = {
    language: 1,
    selected: 1,
    remaining: 5,
    skills: [{ id: 4, points: 2, added: 1, maxed: false }],
  };
  accept(40, entry);
  accept(72, { ...entry, allocation });
  const confirm = { ...entry, allocation, confirm: { spend: true, selected: 0 } };
  accept(90, confirm);
  accept(100, { ...confirm, confirm: { spend: true, selected: 1 } });
  player = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  accept(110, { ...entry, allocation });
  expect(player.state?.skills).toMatchObject({
    start: 10,
    selectionTicks: 14,
    ready: 40,
    opened: 72,
    confirm: 90,
    returned: 110,
    pauses: 2,
    previous: { confirm: { selected: 1 } },
    menu: { allocation },
  });
  accept(120, { ...entry, allocation, confirm: { spend: false, selected: 0 } });
  accept(140, { kind: "skillEnd" });
  expect(player.state?.skills?.end).toBe(140);
  accept(170, { kind: "skillStart", selectionTicks: 66 });
  expect(player.state?.skills).toEqual({ start: 170, selectionTicks: 66 });
  accept(200, { ...entry, panel: { ...panel, member: 1 } });
  expect(player.state?.skills?.menu?.panel.member).toBe(1);
  expect(player.state?.skills?.opened).toBeUndefined();
});

test("accolade acknowledgements skip a reveal, turn the page and close only after the last award", () => {
  const player = new BattlePlayer();
  player.accept({ ...start, tick: 0, seq: 0 });
  player.accept({ kind: "accolades", member: 1, ids: [3, 5], tick: 10, seq: 1 });
  player.accept({ kind: "accoladeAdvance", skip: true, tick: 66, seq: 2 });
  expect(player.state?.accolades?.pages).toEqual([{ start: 56, skip: 66 }]);
  const resumed = new BattlePlayer(JSON.parse(JSON.stringify(player.state)));
  for (const p of [player, resumed]) {
    p.accept({ kind: "accoladeAdvance", skip: false, tick: 102, seq: 3 });
    expect(p.state?.accolades?.pages).toEqual([{ start: 56, skip: 66 }, { start: 106 }]);
    expect(p.state?.accolades?.end).toBeUndefined();
    p.accept({ kind: "accoladeAdvance", skip: false, tick: 254, seq: 4 });
    expect(p.state?.accolades?.end).toBe(254);
  }
  expect(resumed.state).toEqual(player.state);
});
