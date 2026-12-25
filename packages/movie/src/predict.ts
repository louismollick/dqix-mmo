import { type Bits, get } from "./bits.ts";

export const chroma = 256 * 192;
export const predicted = 9;

/** Predict from pixels already reconstructed above and to the left. */
export function predict(bits: Bits, p: Uint8Array, at: number, n: number, mode: number) {
  if (mode === predicted) return;
  if (mode === 2) {
    plane(p, at, n, bits.signed());
    return;
  }
  if (mode === 3) {
    const left = (at & (at < chroma ? 255 : 127)) !== 0;
    const top = at >= (at < chroma ? 0 : chroma) + 256;
    let sum = 0;
    for (let i = 0; i < n; i++) {
      if (left) sum += get(p, at - 1 + 256 * i);
      if (top) sum += get(p, at - 256 + i);
    }
    const count = (Number(left) + Number(top)) * n;
    const dc = count ? Math.round(sum / count) : 128;
    for (let y = 0; y < n; y++, at += 256) p.fill(dc, at, at + n);
    return;
  }
  if (mode < 2) {
    for (let y = 0; y < n; y++, at += 256) {
      if (mode === 0) p.copyWithin(at, at - 256, at - 256 + n);
      else p.fill(get(p, at - 1), at, at + n);
    }
    return;
  }
  // Index the neighbours around the corner, with one axis going
  // backwards. Modes 4 and 5 are transposes of 8 and 6.
  const flip = mode === 4 || mode === 5;
  const edge = (i: number) => {
    const j = flip ? -i : i;
    if (j === 0) return get(p, at - 257);
    if (j > 0) return get(p, at - 257 + j);
    return get(p, at - 257 - 256 * Math.max(-n, j));
  };
  for (let y = 0; y < n; y++) {
    for (let x = 0; x < n; x++) {
      const a = flip ? y : x,
        b = flip ? x : y;
      const z = mode === 4 || mode === 8 ? 2 * a + b + 2 : 2 * a - b;
      const dst = at + y * 256 + x;
      if (mode !== 7 && z >= 0 && !(z & 1)) {
        p[dst] = (edge(z >> 1) + edge((z >> 1) + 1) + 1) >> 1;
      } else {
        const i = mode === 7 ? x - y : z < 0 ? z + 1 : (z + 1) >> 1;
        p[dst] = (edge(i - 1) + 2 * edge(i) + edge(i + 1) + 2) >> 2;
      }
    }
  }
}

// Interpolate the missing bottom and right edges towards a transmitted
// corner, then average the horizontal and vertical ramps at each pixel.
function plane(p: Uint8Array, at: number, n: number, delta: number) {
  const right = get(p, at - 256 + n - 1),
    bottom = get(p, at + (n - 1) * 256 - 1);
  const corner = ((right + bottom + 1) >> 1) + 2 * delta;
  const half = n === 16 ? 1 : 0;
  const scale = n >> half;
  const step = (d: number) => (d + half) >> half;
  const area = scale * scale;
  for (let y = 0; y < n; y++) {
    const left = get(p, at + y * 256 - 1);
    const across = step((right - left) * scale + (y + 1) * step(corner - right));
    for (let x = 0; x < n; x++) {
      const above = get(p, at - 256 + x);
      const down = step((bottom - above) * scale + (x + 1) * step(corner - bottom));
      p[at + y * 256 + x] = Math.round(
        ((left + above) * area + (x + 1) * across + (y + 1) * down) / (2 * area),
      );
    }
  }
}
