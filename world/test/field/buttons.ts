// Thirty field updates per second. Vary holds, pauses and taps independently
// so a press can straddle a turn. Save menu taps for later in the walk.
export function buttons(seed: number, route: number) {
  let n = seed ^ Math.imul(route + 1, 0x9e3779b1);
  function pick(limit: number) {
    n ^= n << 13;
    n ^= n >>> 17;
    n ^= n << 5;
    return (n >>> 0) % limit;
  }
  const keys = new Uint16Array(600);
  for (let i = 0; i < keys.length; ) {
    const dir = [0, 0, 16, 32, 64, 128, 80, 96, 144, 160][pick(10)] ?? 0;
    const end = i + 2 + pick(pick(4) ? 42 : 7);
    keys.fill(dir, i, end);
    i = end;
  }
  for (const key of [1, 2]) {
    for (let i = pick(24); i < keys.length; i += 12 + pick(key === 1 ? 50 : 81)) {
      const end = Math.min(keys.length, i + 1 + pick(key === 1 ? 5 : 10));
      for (let j = i; j < end; j++) keys[j] = (keys[j] ?? 0) | key;
    }
  }
  if (pick(4)) {
    const key = pick(2) ? 1024 : 2048;
    const start = 430 + pick(166);
    for (let i = start; i < start + 3; i++) keys[i] = (keys[i] ?? 0) | key;
  }
  return Array.from(keys);
}
