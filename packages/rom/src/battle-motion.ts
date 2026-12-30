import { add, div, mul, normalize, type Point, scale, sub } from "./contact.ts";
import { latin1, type Rom, view } from "./rom.ts";
import { namedArchive, unfold } from "./unfold.ts";

export type Instruction = { op: number; args: (string | number | null)[] };

/** The action and animation directories use Script's two-bit argument tags.
 * These are visual programs. No battle conditions or rules are evaluated here. */
export function instructions(bytes: Uint8Array): Instruction[] {
  const d = view(bytes);
  const u32 = (at: number) => d.getUint32(at, true);
  const strings = u32(4),
    end = strings + u32(8),
    count = u32(0);
  if (strings < 16 || end > bytes.length || count > (strings - 16) / 4) throw Error("Invalid action header");
  let at = 16;
  const code: Instruction[] = [];
  for (let i = 0; i < count; i++) {
    const op = d.getUint16(at, true);
    const n = d.getUint8(at + 2);
    const argsAt = at + ((3 + Math.ceil(n / 4) + 3) & ~3);
    const next = argsAt + n * 4;
    if (next > strings || n > 128) throw Error("Invalid action arguments");
    const args = Array.from({ length: n }, (_, j) => {
      const tag = (d.getUint8(at + 3 + (j >> 2)) >> ((j & 3) * 2)) & 3;
      const p = argsAt + 4 * j;
      const value = d.getInt32(p, true);
      if (tag === 1) return value;
      if (tag === 2) return d.getFloat32(p, true);
      if (tag !== 0) throw Error("Unknown action argument");
      if (value === -1) return "";
      if (value === -2) return null;
      const start = strings + value;
      if (start < strings || start >= end) throw Error("Invalid action string");
      const zero = bytes.indexOf(0, start);
      if (zero < 0 || zero >= end) throw Error("Unterminated action string");
      return latin1(bytes.subarray(start, zero));
    });
    code.push({ op, args });
    at = next;
  }
  return code;
}

export function section(code: Instruction[], id: number) {
  const start = code.findIndex((line) => line.op === 1 && line.args.includes(id));
  if (start < 0) return;
  const end = code.findIndex((line, i) => i > start && line.op === 2);
  return code.slice(start + 1, end < 0 ? undefined : end);
}

// Battle clip names combine the torso and weapon motion classes.
function motionClasses(rom: Rom) {
  const file = unfold(rom.file("data/prm/itemdt.gp2"))[0]?.()[0];
  if (!file) throw Error("Missing item directory");
  const d = view(file),
    count = d.getUint16(0, true);
  const motions = new Map<number, number>();
  for (let i = 0; i < count; i++) {
    const at = 12 + i * 32,
      index = d.getInt32(at, true);
    if (index >= 0)
      motions.set(d.getUint16(at + 24, true), (d.getUint32(16 + 32 * (count + index), true) >>> 12) & 255);
  }
  return motions;
}

function attack(parts: Uint8Array[]) {
  const script = parts.find((b) => b.length >= 18 && b[0] !== 66 && view(b).getUint16(16, true) === 16);
  return script ? instructions(script) : [];
}

// World reads the movement commands from the same package that drives
// the browser's pose. No rendering state or game rules are needed here.
export class BattlePrograms {
  readonly #motions;
  constructor(
    private readonly rom: Rom,
    private readonly partyFile = namedArchive(rom.file("data/pack_lv5/chara_mp.gp2")),
  ) {
    this.#motions = motionClasses(rom);
  }
  party(gender: number, torso?: number, weapon?: number) {
    const motion = (id: number) => String(this.#motions.get(id) ?? 0).padStart(2, "0");
    const prefix = `p${motion(torso ?? 1000)}${motion(weapon ?? -1)}`;
    // Only the stand/run package changes its prefix for female rigs.
    const names = [
      `${gender ? "w" : "m"}${prefix}f`,
      ...["b", "be", "bi", gender ? "bw" : "bm", "s"].map((suffix) => `m${prefix}${suffix}`),
    ];
    const files = names.flatMap((name) => {
      const file = this.partyFile(`${name}.chr`);
      return file ? unfold(file).flatMap((open) => open()) : [];
    });
    const actions = attack(files);
    // A weapon can load an additional swing rather than using either
    // of the ordinary attacks already bundled with its stance.
    for (const { op, args } of actions) {
      if (op !== 33 || args[0] !== 7 || typeof args[1] !== "string") continue;
      const id = this.rom.paths.get(`data/${args[1]}`);
      if (id !== undefined) files.push(...unfold(this.rom.file(id)).flatMap((open) => open()));
    }

    return { files, actions, prefix };
  }
  actor(rig: { file: number; member: number; part: number }) {
    const dir = unfold(this.rom.file(rig.file));
    const parts = dir[rig.member]?.();
    const model = parts?.[rig.part];
    if (!model || !parts) throw Error("Missing combatant");
    const files = parts.length === 1 ? dir.flatMap((open) => open()) : parts;
    // Story companions keep their stance, attack and cast clips in sibling archives.
    if (parts.length === 1) {
      for (const [path, id] of this.rom.paths) {
        if (id !== rig.file || !/^data\/chara_sub\/.+f\.chr$/.test(path)) continue;
        for (const suffix of ["s", "b", "be", "bi", "bm", "bw"]) {
          const entry = this.rom.paths.get(path.replace(/f\.chr$/, `${suffix}.chr`));
          if (entry !== undefined) files.push(...unfold(this.rom.file(entry)).flatMap((open) => open()));
        }
        break;
      }
    }

    return { files, model, actions: attack(files) };
  }
}
const length = (p: Point) => Math.round(Math.hypot(p.x, p.y, p.z));
const fraction = (n: number) => Math.trunc(4096 * (Number.isInteger(n) ? n / 1000 : n));

// Resolve just the opening movement of a basic strike. An action can choose
// different clips for near and far targets, even with the same weapon.
function swing(program: Instruction[], gap: number, doubleStrike = false) {
  const effects = new Map<number, string>();
  let animation: string | undefined,
    approach: { start: number; end: number; gap: number } | undefined,
    effect: string | undefined,
    range: string | undefined;
  let group: number | undefined;
  let progress = 0,
    close: number | undefined;
  const sounds: { group: number; id: number; progress: number }[] = [];
  let delay = 6; // Wait for the newly framed target before running the script.
  let label: number | undefined;
  for (const {
    op,
    args: [a, b, c],
  } of program) {
    if (label !== undefined) {
      if (op === 10 && a === label) label = undefined;
      continue;
    }
    if (op === 9 && typeof a === "number") {
      const limit = Number(c) * 4096;
      if (
        !b ||
        (b === 23 && doubleStrike) ||
        (b === 1 && gap < limit) ||
        (b === 2 && gap > limit) ||
        (b === 3 && gap <= limit) ||
        (b === 4 && gap >= limit)
      )
        label = a;
    }
    if (op === 69) group = Number(b);
    if (op === 70 && group !== undefined) sounds.push({ group, id: Number(a), progress });
    if (op === 26 && a === 7) {
      if (b === undefined) break;
      progress = fraction(Number(b));
    }
    if (op === 61 || op === 7 || op === 17) break;
    if (progress) continue;
    if (op === 77 && typeof a === "number") close = Math.max(0, Math.trunc(a * 4096));
    if (op === 19) delay++;
    if (op === 20 && typeof a === "number" && typeof b === "string") effects.set(a, b);
    if (op === 3 && a === 7 && typeof b === "string") animation = b;
    if (op === 5)
      approach = { start: fraction(Number(a)), end: fraction(Number(b)), gap: Math.trunc(Number(c) * 4096) };
    if (op === 21 && typeof a === "number") {
      effect = effects.get(a);
      range = typeof c === "string" ? c : undefined;
    }
    if (op === 26) break;
  }
  const shoot = program.find((c) => c.op === 25);
  const wait = program.find((c) => c.op === 26 && c.args[0] === 7);
  const result = program.find((c) => c.op === 66);
  const offset = program.find((c) => c.op === 118 && c.args[0] === 1);
  const projectile =
    shoot && wait && result && program.some((c) => c.op === 58)
      ? {
          speed: Math.trunc(Number(shoot.args[1]) * 4096),
          progress: Math.trunc(Number(wait.args[1] ?? 1) * 4096),
          shot: effects.get(100 + Number(shoot.args[0])),
          impact: effects.get(Number(result.args[0])),
          // Position commands use whole effect units (0.16 world units each).
          offset: Math.trunc(Number(offset?.args[1] ?? 0) * 0x28f),
          threshold: Math.trunc(Number(offset?.args[2] ?? 0)),
        }
      : undefined;
  return { animation, approach, effect, range, delay, projectile, progress, sounds, close };
}

// A close-range move can take an extra step before starting the swing.
// Finish on the first braking step after the initial movement (021e6a08).
function moveToTarget(start: Point, target: Point, stop: number) {
  const points: Point[] = [];
  let point = start;
  for (;;) {
    const delta = sub(target, point),
      distance = length(delta);
    const gap = distance - stop;
    if (!distance || gap < 0) break;
    let step = scale(scale(delta, div(gap, distance)), 0x400);
    const speed = length(step);
    if (speed > 0x333) step = scale(step, div(0x333, speed));
    point = add(point, step);
    points.push(point);
    if (gap < 0x28 || (points.length > 1 && speed <= 0x333)) break;
  }
  return points;
}

// The same endpoint becomes the actor's position for subsequent actions.
export function lunge(
  actor: Point,
  enemy: Point,
  radii: number,
  program: Instruction[],
  doubleStrike?: boolean,
) {
  const delta = sub(enemy, actor);
  const gap = length(delta) - radii;
  const script = swing(program, gap, doubleStrike);
  const aim = normalize(delta.x, delta.y, delta.z);
  const steps = script.close === undefined ? [] : moveToTarget(actor, enemy, radii + script.close);
  script.delay += Math.max(0, steps.length - 1);
  const goal = script.approach ? add(actor, scale(aim, gap - script.approach.gap)) : (steps.at(-1) ?? actor);
  return { script, aim, goal, steps };
}

// The original recomputes distance and fixed-point speed from what remains
// each update. Linear interpolation from the start drifts during the lunge.
function approach(point: Point, goal: Point, remaining: number, step: number) {
  if (remaining <= step) return goal;
  const delta = sub(goal, point);
  const distance = length(delta);
  if (!distance) return goal;
  const amount = mul(distance, Math.trunc(Math.fround(step / remaining) * 4096));
  return add(point, scale(delta, div(amount, distance)));
}

// Only the configured part of a clip times the approach. The joint
// animation itself can continue past that interval.
export function lungeStep(
  { steps, script, goal }: ReturnType<typeof lunge>,
  span: number,
  speed: number,
  step: number,
) {
  const move = script.approach;
  const duration = Math.trunc(Math.fround(Math.fround(16.666) * div(span, Math.trunc(speed * 4096))) / 4096);
  const start = move ? Math.max(1, Math.ceil(mul(duration, move.start) / step)) : 0;
  const time = move ? Math.trunc((duration * (move.end - move.start)) / 4096) : 0;
  return (point: Point, age: number) => {
    const at = steps[age + steps.length - 1] ?? point;
    const remaining = time - (age - start) * step;
    return age >= start && remaining > 0 ? approach(at, goal, remaining, step) : at;
  };
}

// Wait-for-motion commands compare the elapsed joint frame with a fraction
// of the last frame. An immediate sound is on the animation start itself.
export function strikeClock(script: ReturnType<typeof swing>, frames: number, speed: number, step: number) {
  const increment = mul(Math.trunc(speed * 4096), Math.trunc((step * 4096) / 17));
  if (!script.progress || script.projectile || increment <= 0 || frames <= 0) return;
  const at = (p: number) => script.delay - 6 + (p ? Math.ceil((frames * p) / increment) + 1 : 0);
  const impact = at(script.progress);
  const sounds = script.sounds.flatMap(({ group, id, progress }) =>
    at(progress) < impact ? [{ group, id, after: at(progress) }] : [],
  );
  return { impact, sounds };
}

// A hit waits for the popup to finish. A miss can end with its message.
// Consecutive lines share one update at the boundary.
export function resultWait(amount: number, lines: number) {
  return Math.max(amount ? 74 : 52, lines * 52 - 2);
}

// Timing and the picture must agree about orbit changes. Only the public
// presentation seed and the current participants enter this draw. Never
// advance the battle generator or consume extra draws while seeking.
export function attackView(
  seed: number,
  streak: number,
  snap: boolean,
  source: number,
  target: number,
  cell: number,
) {
  let state = (seed ^ (source << 16) ^ (target << 8) ^ cell) >>> 0;
  function draw(count: number) {
    state = (Math.imul(state, 1664525) + 1013904223) >>> 0;
    return Math.floor((state / 2 ** 32) * count);
  }
  const choice = draw(100);
  const rotate = snap || (streak > 0 && (streak >= 5 || draw(5 - streak) === 0));
  return { choice, ...(rotate && { side: draw(4) }), streak: rotate ? 0 : streak + 1 };
}

// The centre favours one body when the fighters are far apart. This
// position controls both what is drawn and when the wind-up may begin.
export function trackedPair(
  actor: Point,
  enemy: Point,
  sourceHeight: number,
  targetHeight: number,
  choice: number,
) {
  const centered = targetHeight < 0x2000 && (sourceHeight >= 0x2000 || choice % 2 === 1);
  const delta = sub(enemy, actor);
  const separation = length(delta);
  const axis = separation ? scale(delta, div(4096, separation)) : delta;
  const gap = separation > 0x6000 ? 0x2000 : separation >> 1;
  const offset = scale(axis, gap);
  const wanted = centered ? sub(enemy, offset) : add(actor, offset);
  const height = centered ? targetHeight : sourceHeight;
  wanted.y = Math.min(4096, wanted.y + Math.trunc(height * 0.75));
  return { axis, centered, separation, offset, wanted };
}

// A new orbit holds for five updates. A continuous one waits until
// the centre is within five world units.
export function framingDelay(start: Point | undefined, goal: Point) {
  if (!start) return 6;
  let current = start;
  for (let update = 1; ; update++) {
    const delta = sub(goal, current);
    if (length(delta) < 0x5000) return Math.max(2, update);
    current = trackPoint(current, delta, update);
  }
}

export function trackPoint(current: Point, delta: Point, update: number) {
  const move = scale(delta, 0xcc),
    speed = length(move),
    limit = update * 0xcc;
  return add(current, speed > limit ? scale(move, div(limit, speed)) : move);
}
