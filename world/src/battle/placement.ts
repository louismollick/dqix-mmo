import {
  attackView,
  BattlePrograms,
  framingDelay,
  type Instruction,
  lunge,
  lungeStep,
  resultWait,
  section,
  strikeClock,
  trackedPair,
  trackPoint,
} from "@dqix/rom/battle-motion";
import {
  canSidestep,
  cellPosition,
  enemyLineup,
  type PlacementMember,
  planBattlePlacement,
} from "@dqix/rom/battle-placement";
import { type SidestepPause, sidestep } from "@dqix/rom/battle-walk";
import { type Point, sub } from "@dqix/rom/contact";
import { type Rom, view } from "@dqix/rom/rom";
import { clips } from "@dqix/wire/model/clips";
import type { Battle } from "./battle.ts";
import type { BattleAction } from "./events.ts";
import type { Rules } from "./tables.ts";
import { required } from "./types.ts";

type Rig = { file: number; member: number; part: number } | { gender: number; torso: number; weapon: number };

// Keep just the commands, never the decompressed models, between rounds.
export function battleStrikes(rom: Rom) {
  let programs: BattlePrograms | undefined;
  const strikes = new Map<
    string,
    { strike: Instruction[]; timing: Map<string, { frames: number; speed: number }> }
  >();
  return (rig: Rig) => {
    const key = JSON.stringify(rig);
    const cached = strikes.get(key);
    if (cached) return cached;
    programs ??= new BattlePrograms(rom);
    const { files, actions } =
      "gender" in rig ? programs.party(rig.gender, rig.torso, rig.weapon) : programs.actor(rig);
    const end = actions.findIndex((i) => i.op === 2);
    const strike =
      section(actions, 1) ?? (actions[0]?.op === 16 ? actions.slice(1, end < 0 ? undefined : end) : []);
    const timing = new Map<string, { frames: number; speed: number }>();
    for (const [name, clip] of clips(files))
      timing.set(name, { frames: view(clip.bytes).getUint16(4, true) - 1, speed: clip.speed });
    const data = { strike, timing };
    strikes.set(key, data);
    return data;
  };
}

export type RoundPlacement = (ReturnType<typeof planBattlePlacement> & {
  windup?: { opening: number; impact: number; recover: number };
})[];

// The command phase brings an off-centre formation one column or two
// rows toward the middle without changing its stagger.
function recenter(actors: PlacementMember[]) {
  const shift = (axis: number[]) => Number(Math.min(...axis) < 3) - Number(Math.max(...axis) > 5);
  const offset = shift(actors.map((a) => a.cell % 9)) + 18 * shift(actors.map((a) => Math.floor(a.cell / 9)));
  if (actors.every((a) => a.cell + offset >= 0 && a.cell + offset < 81))
    for (const a of actors) a.cell += offset;
}

// Only the visible movements survive the turn. Contact points are needed
// while planning because the next fighter can be standing in a lunge.
export function placeRound(rules: Rules, b: Battle, events: BattleAction[]): RoundPlacement {
  const { members } = b.party;
  const foes = b.round.actors.slice(members.length);
  const last = b.placement?.at(-1)?.cells;
  const orders = events.map((e) => {
    const target = e.targets[0];
    return {
      actors: e.actors.map((a) => a.id),
      ...(target && { target: target.id, redirected: target.recipient }),
    };
  });
  const rigs = new Map<number, () => Rig>();
  let actors = b.round.actors.flatMap<PlacementMember & { height: number }>((a, i) => {
    const m = members[i];
    // The round retains empty slots. Skip them without renumbering later foes.
    if (!m && !a.enemy) return [];
    const slot = i - members.length;
    const id = m?.id ?? 192 + slot;
    const prior = last?.find((c) => c.id === id);
    const cell =
      prior?.reserved ??
      prior?.destination ??
      prior?.cell ??
      required(rules.cells[m ? 4 * (members.length - 1) + i : 16 + 8 * (foes.length - 1) + slot]);
    const target = orders.find((o) => o.actors.includes(id))?.redirected;
    const base = { id, cell, absent: !a.hp, ...(target !== undefined && { target }) };
    if (m) {
      rigs.set(id, () =>
        m.npc
          ? required(rules.guests.get(m.npc))
          : { gender: m.gender, torso: m.equipment[0]?.item ?? -1, weapon: m.equipment[7]?.item ?? -1 },
      );
      return {
        ...base,
        width: 4096,
        height: m.npc ? 0x1000 : 0x1800,
        point: { x: (members.length - 1) * 0xc00 - i * 0x1800, y: 0xcc, z: 0x2800 },
      };
    }
    const { monster, fled } = required(a.enemy ?? undefined);
    rigs.set(id, () => rules.enemies(1, monster, 0).rig);
    return {
      ...base,
      enemy: true,
      left: !!fled,
      absent: !!fled || !a.hp,
      ...required(rules.extents.get(monster)),
    };
  });
  recenter(actors);
  const lineup = actors.filter((a) => a.enemy && !a.absent);
  const { places } = enemyLineup(
    lineup.map((a) => a.id),
    lineup.map((a) => a.width),
  );
  for (const a of lineup) a.point = { x: required(places.get(a.id)), y: 0xcc, z: -0x2800 };
  let focus: Point | undefined,
    streak = 0;
  let pauses = new Map<number, SidestepPause>();
  return events.map((e, index) => {
    const strike = e.action === 1;
    const frame = planBattlePlacement(actors, {
      orders,
      index,
      reach: strike ? "close" : "stay",
      skipReposition: !strike,
    });
    const source = actors.find((a) => a.id === e.actors[0]?.id),
      target = actors.find((a) => a.id === e.targets[0]?.id);
    const from = frame.cells.find((c) => c.id === source?.id),
      to = frame.cells.find((c) => c.id === target?.id);
    const resting = new Map<number, SidestepPause>();
    const offsets = new Map<number, Point>();
    let goal: PlacementMember["point"];
    let windup: { opening: number; impact: number; recover: number } | undefined;
    if (strike && source && target && from && to) {
      const member = members.find((m) => m.id === source.id);
      const double = !!((rules.param[member?.params[0] ?? -1] ?? 0) & 4);
      const kit = rules.strikes(required(rigs.get(source.id))());
      const start =
          !frame.snap && from.destination === from.cell && source.point
            ? source.point
            : cellPosition(from.destination ?? from.reserved ?? from.cell),
        end = cellPosition(to.cell);
      const motion = lunge(start, end, (source.width >> 1) + (target.width >> 1), kit.strike, double);
      goal = motion.goal;
      const animation = motion.script.animation && kit.timing.get(motion.script.animation);
      const clock = animation && strikeClock(motion.script, animation.frames, animation.speed, 33);
      if (animation && clock) {
        const view = attackView(
          b.viewSeed ?? b.encounter.lead,
          streak,
          frame.snap || !focus,
          source.id,
          target.id,
          from.cell,
        );
        streak = view.streak;
        const wanted = (point: Point) =>
          trackedPair(point, end, source.height, target.height, view.choice).wanted;
        if (view.side !== undefined) focus = undefined;
        const path = rules.walk(from, 33, 0, source.point);
        const opening = path?.length ? path.length + 1 : framingDelay(focus, wanted(start));
        // The idle check waits out a 200 ms blend if another party member
        // is still sidestepping when the result window closes.
        const result = e.targets[0]?.results[0];
        const lines = result && result.flags & 4 && !result.hp ? 2 : 1;
        const hold = resultWait(result?.amount ?? 0, lines) / 2;
        const release = opening + clock.impact + hold;
        let recover = 0;
        for (const [i, c] of frame.cells.entries()) {
          const bystander = required(actors[i]);
          if (
            c.id >= 4 ||
            (frame.snap && !pauses.has(c.id)) ||
            bystander.absent ||
            c === from ||
            c === to ||
            !canSidestep(
              from.destination ?? from.cell,
              to.cell,
              c.destination ?? c.cell,
              bystander.width,
              source.width,
            )
          )
            continue;
          const aim =
            actors.find((a) => a.id === bystander.target && !a.absent) ?? (source.enemy ? source : target);
          const aimed = frame.cells.find((other) => other.id === aim.id);
          const clip = rules.strikes(required(rigs.get(c.id))()).timing.get("sidestep");
          if (!aimed || !clip) continue;
          const targetPath = rules.walk(aimed, 33, 0, aim.point);
          const arrival = rules.walk(c, 33, 0, bystander.point)?.length ?? 0;
          const { point, moving, pause } = sidestep(
            { id: c.id, cell: c.destination ?? c.cell },
            aimed.id,
            clip,
            rules.delays,
            33,
            (i) => targetPath?.[i + arrival]?.point ?? cellPosition(aimed.destination ?? aimed.cell),
            release - arrival,
            pauses.get(c.id),
          );
          // A miss starts the return to idle on the last message update.
          if (moving) recover = Math.ceil(200 / 33) - Number(!result?.amount);
          if (pause) resting.set(c.id, { count: pause.count, delay: Math.max(0, pause.delay - 1) });
          offsets.set(c.id, point);
        }
        windup = { opening: 2 * opening, impact: 2 * clock.impact, recover: 2 * recover };
        // The camera is still catching up when the next action starts.
        // Include setup, the motion, and the wait for the last result.
        const last = release + recover;
        const step = lungeStep(motion, animation.frames * 4096, animation.speed, 33);
        let point = path?.length ? (source.point ?? cellPosition(from.cell)) : start;
        for (let i = -1; i <= last; i++) {
          point = path?.[i - 1]?.point ?? step(point, i - opening - motion.script.delay + 6);
          const target = wanted(point);
          focus = focus ? trackPoint(focus, sub(target, focus), i + 2) : target;
        }
      } else focus = undefined;
    } else focus = undefined;
    pauses = resting;
    actors = frame.cells.map((c, i) => {
      const actor = required(actors[i]);
      const cell = c.destination ?? c.cell;
      const point = actor === source && goal ? goal : (offsets.get(c.id) ?? cellPosition(cell));
      const { reserved: _, destination: __, ...base } = actor;
      return { ...base, cell, point, ...(c.reserved !== undefined && { reserved: c.reserved }) };
    });
    for (const result of [...e.actors, ...e.targets]) {
      const actor = actors.find((a) => a.id === ("recipient" in result ? result.recipient : result.id));
      const final = result.extra.at(-1) ?? result.results.at(-1);
      if (actor && final) actor.absent = !final.hp;
    }
    return windup ? { ...frame, windup } : frame;
  });
}
