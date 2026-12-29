import { cellPosition } from "@dqix/rom/battle-placement";
import { mul } from "@dqix/rom/contact";
import type { BattleAssets } from "./assets.ts";
import { type Instruction, shotDelay } from "./bact.ts";
import {
  direction,
  formation,
  lineupCamera,
  lookAt,
  orbitPosition,
  perspective,
  type Vector,
} from "./lineup.ts";
import { enemyIdle } from "./opening.ts";
import type { BattlePlayback, Fighter } from "./player.ts";
import { clipDuration, strikePose } from "./strike.ts";

type Size = { width: number; height: number; shadow: number };

function shake(amplitude: number, remaining: number, updates: number, signs: number) {
  for (let i = 0; i <= updates && amplitude > 0; i++) {
    remaining -= 33;
    amplitude = remaining > 0 ? amplitude - Math.trunc((33 * amplitude) / remaining) : 0;
  }
  return amplitude > 0
    ? ([signs & 1 ? -amplitude : amplitude, signs & 2 ? -amplitude : amplitude] as const)
    : ([0, 0] as const);
}

export function monsterShotDelay(program: Instruction[], self: boolean) {
  if (self && program.some((c) => c.op === 12 && c.args[0] === 5)) return shotDelay(program);
  if (program.some((c) => c.op === 85) && program.some((c) => c.op === 12 && c.args[0] === 11)) return 5;
}

// A spell frames the caster for one complete clip, then places the
// target at the centre of the field and starts the high orbit.
export function enemySpell(
  state: BattlePlayback,
  tick: number,
  source: Fighter,
  target: Fighter,
  assets: BattleAssets,
  delay: number,
  onGrid: boolean,
  program: Instruction[],
  sizes: Map<number, Size>,
  signs: number,
) {
  const step = state.clock?.step;
  const { motion } = state;
  if (!step || !motion) return;
  const animation = program.find((c) => c.op === 3 && c.args[0] === 7)?.args[1];
  const kit = assets.actor(source.rig);
  const self = source === target;
  const length = self
    ? Infinity
    : typeof animation === "string"
      ? clipDuration(kit, animation, step)
      : undefined;
  const size = sizes.get(source.monster);
  const lineup = state.idle?.formation;
  if (!size || !lineup || length === undefined) return;
  const updates = Math.floor((tick - motion.tick - 1) / 2) - delay;
  if (updates < 0) return;
  const age = updates - length - 1;
  if (age < 0) {
    const charged = program.some((c) => c.op === 114 && c.args[0] === 1);
    const group = formation(state, sizes, lineup.enemies);
    const x = group.places.get(source.id);
    const cell = motion.cells?.find((c) => c.id === source.id);
    if (x === undefined || !cell) return;
    const pos = onGrid ? cellPosition(cell.cell) : { x, y: 0xcc, z: -0x2800 };
    const angle = onGrid && state.previous?.motion?.shot ? 0 : lineupCamera(group, lineup, 0).facing(x);
    const height = Math.max(4096, size.height >> 1);
    const { sin, cos } = direction(15 * 71);
    const damp = (limit: number) => size.shadow - Math.max(0, Math.ceil((size.shadow - limit) / 2));
    const distance =
      Math.max(Math.trunc(((height + 0x800) * cos) / sin), 0x4000 + mul(size.height, 0x1ccc) + damp(0x1800)) -
      (updates + 1) * 20;
    const [dx, dy] = charged ? shake(0x199, 1000, updates, signs) : [0, 0];
    const center: Vector = [pos.x + dx, pos.y + height + dy, pos.z];
    const eye = orbitPosition(
      center,
      { sin: Math.round(Math.sin(angle) * 4096), cos: Math.round(Math.cos(angle) * 4096) },
      distance,
      Math.max(0, height - 0x1800),
    );
    const cue = program.find((c) => c.op === 21);
    const id = cue && program.find((c) => c.op === 30 && c.args[0] === cue.args[0])?.args[1];
    const key = self ? (typeof id === "number" ? assets.effectPath(id) : undefined) : "effect/eb0111.chr";
    return {
      actor: source,
      anchor: { ...pos, angle },
      pose:
        typeof animation === "string"
          ? strikePose(kit, animation, updates, step)
          : state.idle && enemyIdle(state.idle, tick, source.id, kit.clips, !!source.appear),
      camera: [...perspective(15), ...lookAt(eye, center)],
      effect: key
        ? {
            key,
            age: updates,
            first: charged ? 31 : 1,
            scale: mul(266, damp(0x1000)) / 4096,
          }
        : undefined,
    };
  }
  const cue = program.find((c) => c.op === 21);
  const key = program.find((c) => c.op === 20 && c.args[0] === cue?.args[0])?.args[1];
  const command = program.find((c) => c.op === 80);
  const since = state.impact ? Math.floor((tick - state.impact.tick - 1) / 2) : -1;
  const [dx, dy] =
    since >= 0 && command
      ? shake(Math.trunc(Number(command.args[0]) * 4096), Number(command.args[1]), since, signs)
      : [0, 0];
  const center: Vector = [dx, 0xb85 + 0xcc + dy, 0];
  const eye = orbitPosition(center, direction(0x5e38 + (age + 1) * 28), 0xe000 + (age + 1) * 20, 0x3999);
  // The target shot mirrors the orbit about the camera anchor.
  eye[0] = 2 * dx - eye[0];
  return {
    actor: target,
    anchor: { x: 0, y: 0xcc, z: 0, angle: 0 },
    camera: [...perspective(15), ...lookAt(eye, center)],
    effect: typeof key === "string" ? { key, age, scale: 266 / 4096 } : undefined,
  };
}
