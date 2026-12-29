import { latin1, view } from "@dqix/rom/rom";
import type { Field } from "@dqix/wire/facts";
import { COLOURS } from "@dqix/wire/ghost";

// Sprite frames consist of separately packed rectangles. Palette padding
// belongs to video memory, not to the sprite file.
export function fieldSprite(bytes: Uint8Array) {
  const d = view(bytes);
  let at = 0;
  const half = () => {
    at += 2;
    return d.getUint16(at - 2, true);
  };
  const word = () => {
    at += 4;
    return d.getUint32(at - 4, true);
  };
  const take = (length: number) => {
    at += length;
    return bytes.subarray(at - length, at);
  };
  const count = half(),
    format = half();
  const frames = Array.from({ length: count }, () => {
    const width = half(),
      height = half();
    const pieces = Array.from({ length: word() }, () => {
      const x = half(),
        y = half(),
        w = half(),
        h = half();
      return { x, y, w, h, pixels: take(((8 << w) * (8 << h)) / (format === 3 ? 2 : 1)) };
    });
    return { width, height, pieces };
  });
  const colours = word();
  const palette = new Uint8Array(Math.max(32, 2 * colours, 2 * (COLOURS[format] ?? 0)));
  palette.set(take(2 * colours));
  take(30);
  const names = Array.from({ length: word() }, () => latin1(take(30)).replace(/\0.*$/s, ""));
  const animations = new Map(
    names.map((key) => {
      const n = word();
      const next = Array.from({ length: n }, word),
        duration = Array.from({ length: n }, word),
        index = Array.from({ length: n }, word);
      return [key, { next, duration, index }];
    }),
  );
  function pose(yaw: number, action: "walk" | "stand" | "sleep", tick: number, speed = 1, compact = false) {
    const facing = (steps: number) => Math.round((yaw * steps) / 0x6488) & (steps - 1);
    // Sleeping NPCs have only five views. Mirror the three right-facing
    // poses on the other side of the camera.
    const flip = action === "sleep" && facing(8) > 4;
    const dir = compact
      ? ["down", "left", "up", "left"][facing(4)]
      : action === "walk"
        ? ["down", "right", "up", "left"][facing(4)]
        : ["down", "r_down", "right", "r_up", "up", "l_up", "left", "l_down"][
            flip ? 8 - facing(8) : facing(8)
          ];
    // Newly loaded sprites start at action 1. A missing directional
    // action leaves that initial pose in place.
    const anim = animations.get(`${action}_${dir}`) ?? animations.get(names[1] ?? "");
    if (!anim) return;
    const duration = (n: number) => Math.trunc(Math.fround(n / (speed || 1))) + 1;
    const period = anim.duration.reduce((sum, n) => sum + duration(n), 0);
    // SetNPCSpriteAnimation leaves the first frame unscaled.
    const first = anim.duration[0] ?? 0;
    let elapsed = tick <= first ? 0 : (tick - first - 1 + duration(first)) % period,
      i = 0;
    for (let n = 0; n < anim.index.length; n++) {
      const length = duration(anim.duration[i] ?? 0);
      if (elapsed < length) break;
      elapsed -= length;
      i = anim.next[i] ?? 0;
    }
    const frame = frames[anim.index[i] ?? 0];
    return frame && { ...frame, flip };
  }
  // The initial frame ages while hidden. The first advance needs both
  // a visible prompt and an expired frame, then uses the old duration.
  function prompt(tick: number, { loaded, start, earlier }: NonNullable<Field["prompt"]>) {
    const anim = animations.get(names[1] ?? "");
    if (!anim?.next.length) return frames[0];
    const period = anim.duration.reduce((sum, n) => sum + n + 1, 0);
    let next = loaded + (anim.duration[0] ?? 0) + 1;
    let i = 0;
    function show(first: number, last: number) {
      if (!anim || last < next) return;
      next = Math.max(first, next);
      next += Math.floor((last - next) / period) * period;
      for (let n = 0; next <= last && n < anim.next.length; n++) {
        next += (anim.duration[i] ?? 0) + 1;
        i = anim.next[i] ?? 0;
      }
    }
    if (earlier) for (let n = 0; n + 1 < earlier.length; n += 2) show(earlier[n] ?? 0, earlier[n + 1] ?? 0);
    show(start, tick);
    return frames[anim.index[i] ?? 0];
  }
  return { format, palette, pose, frames, prompt };
}
