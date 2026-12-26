import type { ArtIndex } from "@dqix/wire/art";
import { pack } from "@dqix/wire/pose";
import type { Console } from "./console.ts";

// Only sample a visible field drawing. A delayed or unsupported draw
// falls back to the exact commands when any joint fails verification.
const recent = new WeakMap<Console, { full: Uint8Array; pose: Uint32Array }>();
export function motion(c: Console, art: ArtIndex, full: Uint32Array) {
  const old = recent.get(c);
  const bytes = new Uint8Array(full.buffer, full.byteOffset, full.byteLength);
  if (old && !Buffer.compare(bytes, old.full)) return old.pose.slice();
  try {
    const pose = sample(c, art, full);
    // The game reuses the input buffer and Ghosts remap the output's mesh
    // addresses. Keep private copies of both sides of the verified pair.
    if (pose) recent.set(c, { full: bytes.slice(), pose: pose.slice() });
    return pose;
  } catch {
    // Missing assets, unsupported clips and verification failures use full commands.
    return;
  }
}

function sample(c: Console, art: ArtIndex, full: Uint32Array) {
  const word = (p: number) => {
    if (p < 0x02000000 || p >= 0x02400000) throw Error("Missing actor");
    return c.view.getUint32(p, true);
  };
  const ref = (p: number, n: number) => {
    for (const o of c.origins.overlapping(p, p + n)) {
      const key = art.members.get(o.archive);
      if (key && o.start <= p && o.end >= p + n) return `${key}.${o.offset + p - o.start}.${n}`;
    }
    throw Error("Missing asset");
  };
  const model = (row: number) => {
    const data = word(word(row) + 8);
    const p = word(data + 4);
    return ref(p, word(p));
  };
  const clip = (track: number) => {
    const p = word(track + 8);
    return ref(p, word(p - 60) - 68);
  };
  const table = 0x020f33d8;
  const hero = word(table + 0x3ac);
  const row = table + 8 + 4 * hero;
  const current = word(word(word(row) + 8) + 16);
  const other = word(current + 16);
  if (other && word(other + 16)) return;
  return pack(art.rom, full, {
    body: model(row),
    cloth: model(table + 8 + 4 * (12 * hero + 19)),
    clip: clip(current),
    t: word(current),
    second: other ? clip(other) : "",
    u: other ? word(other) : 0,
    weight: other ? word(other + 4) : 0,
  });
}
