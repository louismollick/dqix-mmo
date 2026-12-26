import { reproject } from "@dqix/wire/ghost";
import { FRAME_MS } from "@dqix/wire/messages";
import type { Update } from "@dqix/wire/stream";

// In the field, each new pose turns at most 1/16 revolution every other tick.
const STEP = Math.PI / 8;
const TOLERANCE = 0.003; // one quantized angle either side of the target
const difference = (angle: number) => Math.atan2(Math.sin(angle), Math.cos(angle));

/** The field model starts with a camera and a rotation around the upright axis.
 * Leave other model formats entirely to the server. */
function model({ scene, drawing, frame, movie }: Update) {
  if (
    !frame ||
    movie ||
    !scene.hero ||
    scene.skip ||
    !scene.place ||
    scene.vitals?.battle ||
    scene.overlays[0] === 2
  )
    return;
  const source = drawing.subarray(...scene.hero);
  if (source.length < 71 || source[2] !== 0x1016 || source[21] !== 0xc17 || source[58] !== 0xc19) return;
  const words = new Int32Array(source.buffer, source.byteOffset, source.length);
  if (
    words[60] ||
    words[62] ||
    words[64] ||
    words[66] ||
    words[63] !== 4096 ||
    words[59] !== words[67] ||
    words[61] !== -(words[65] ?? 0)
  )
    return;
  const camera = Math.atan2(words[28] ?? 0, words[22] ?? 0);
  return { begin: scene.hero[0], source, words, camera, facing: Math.atan2(words[65] ?? 0, words[59] ?? 0) };
}

/** Rotate only the Hero's view about their feet. The same transform must
 * reach equipment and bones already expressed in camera coordinates. */
function rotate(update: Update, hero: NonNullable<ReturnType<typeof model>>, angle: number) {
  const { source, words } = hero;
  const target = source.slice(0, 34);
  const camera = new Int32Array(target.buffer);
  const c = Math.cos(angle);
  const s = Math.sin(angle);
  const x = words[68] ?? 0;
  const z = words[70] ?? 0;
  for (let i = 0; i < 3; i++) {
    const a = words[22 + i] ?? 0;
    const b = words[28 + i] ?? 0;
    const right = Math.round(c * a - s * b);
    const forward = Math.round(s * a + c * b);
    camera[22 + i] = right;
    camera[28 + i] = forward;
    camera[31 + i] = (words[31 + i] ?? 0) + Math.round(((a - right) * x + (b - forward) * z) / 4096);
  }
  // Only the blended bones need the virtual camera. Use the actual camera
  // for the lights and shadow, and turn each matching root (body and gear).
  const projected = reproject(target, source);
  const yaw = hero.facing + angle;
  const cos = Math.round(4096 * Math.cos(yaw));
  const sin = Math.round(4096 * Math.sin(yaw));
  const matches = (at: number, ref: number) =>
    source.subarray(at, at + 12).every((value, i) => value === source[ref + i]);
  for (let i = 0; i < source.length; ) {
    const header = source[i] ?? 0;
    if (header === 0xc17 && matches(i + 1, 22)) projected.set(source.subarray(22, 34), i + 1);
    if (header === 0xc19 && matches(i + 1, 59)) projected.set([cos, 0, -sin, 0, 4096, 0, sin, 0, cos], i + 1);
    i += 1 + (header >>> 8);
  }
  const drawing = update.drawing.slice();
  drawing.set(projected, hero.begin);
  return { drawing, lists: update.lists };
}

/** Begin turning on a D-pad edge. Never extrapolate travel, even on a
 * straight path: the next server tick might hit a wall or another actor. */
export class FieldTurn {
  #current?: Update;
  #turn:
    | {
        from: number;
        shown: number;
        arc: number;
        camera: number;
        at: number;
        number: number;
        answered?: number;
      }
    | undefined;

  input(buttons: number, number: number, now: number) {
    const current = this.#current;
    if (!current || !buttons || buttons & ~0xf0 || (buttons & 48) === 48 || (buttons & 192) === 192) return;
    const hero = model(current);
    if (!hero) return;
    const right = Number(!!(buttons & 16)) - Number(!!(buttons & 32));
    const down = Number(!!(buttons & 128)) - Number(!!(buttons & 64));
    const { camera } = hero;
    const from = this.#turn?.shown ?? hero.facing;
    let arc = difference(Math.atan2(right, down) - camera - from);
    if (Math.abs(arc) < TOLERANCE && !this.#turn) return;
    // Reversals turn through north. At either pole the rounded pose
    // doesn't tell us which way the game will turn.
    if (Math.abs(Math.abs(arc) - Math.PI) < TOLERANCE) {
      if (Math.abs(Math.sin(from)) < TOLERANCE) {
        this.#turn = undefined;
        return;
      }
      arc = from > 0 ? Math.PI : -Math.PI;
    }
    this.#turn = { from, shown: from, arc, camera, at: now, number };
    return this.show(current, now);
  }

  show(update: Update, now: number) {
    if (this.#current?.scene.place !== update.scene.place || this.#current.scene.map !== update.scene.map)
      this.#turn = undefined;
    this.#current = update;
    const turn = this.#turn;
    if (!turn) return;
    const hero = model(update);
    // The picture can trail the receipt by five ticks. On a quick reversal
    // the old pose may already face the new direction before either turn.
    if (update.input >= turn.number) turn.answered ??= update.frame;
    if (
      !hero ||
      hero.camera !== turn.camera ||
      now - turn.at > 600 ||
      (turn.answered !== undefined &&
        update.frame - turn.answered >= 5 &&
        (Math.abs(difference(turn.from + turn.arc - hero.facing)) < TOLERANCE ||
          Math.abs(difference(turn.from - hero.facing)) < TOLERANCE))
    ) {
      this.#turn = undefined;
      return;
    }
    const steps = 1 + Math.max(0, Math.floor((now - turn.at) / (2 * FRAME_MS)));
    turn.shown = difference(turn.from + Math.sign(turn.arc) * Math.min(Math.abs(turn.arc), STEP * steps));
    const angle = difference(turn.shown - hero.facing);
    if (Math.abs(angle) >= TOLERANCE) return rotate(update, hero, angle);
  }
}
