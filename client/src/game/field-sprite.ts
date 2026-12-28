import { latin1, view } from "@dqix/rom/rom";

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
  const palette = new Uint8Array(colours <= 16 ? 32 : 512);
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
  function pose(yaw: number, moving: boolean, tick: number) {
    const facing = (steps: number) => Math.round((yaw * steps) / 0x6488) & (steps - 1);
    const dir = moving
      ? ["down", "right", "up", "left"][facing(4)]
      : ["down", "r_down", "right", "r_up", "up", "l_up", "left", "l_down"][facing(8)];
    const anim = animations.get(`${moving ? "walk" : "stand"}_${dir}`) ?? animations.get("stand_down");
    if (!anim) return;
    const period = anim.duration.reduce((sum, n) => sum + n + 1, 0);
    let elapsed = tick % period,
      i = 0;
    for (let n = 0; n < anim.index.length; n++) {
      const length = (anim.duration[i] ?? 0) + 1;
      if (elapsed < length) break;
      elapsed -= length;
      i = anim.next[i] ?? 0;
    }
    return frames[anim.index[i] ?? 0];
  }
  return { format, palette, pose, frames };
}
