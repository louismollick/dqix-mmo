// Vertical movement follows logical columns, including gaps above wide
// keys. Up from the top row selects the current page tab.
function moveKey(rows: number[][], key: number, dx: number, dy: number) {
  const y = rows.findIndex((row) => row.includes(key));
  const row = rows[y];
  if (!row) throw Error("Missing cursor row");
  let x = row.indexOf(key);
  if (dy < 0 && y === 0) return -1;
  const target = rows[y + dy];
  if (!target) return key;
  if (dx) {
    do x = (x + dx + row.length) % row.length;
    while ((row[x] ?? -1) < 0);
    return row[x] ?? key;
  }
  const direction = target[x] === -2 ? 1 : -1;
  for (const step of [direction, -direction]) {
    for (let i = x; i >= 0 && i < target.length; i += step) {
      const next = target[i];
      if (next !== undefined && next >= 0) return next;
    }
  }
  return key;
}

export function moveCursor(
  grid: number[][] | { cols: number; count: number },
  key: number,
  tab: number,
  page: number,
  last: number,
  dx: number,
  dy: number,
) {
  if (tab >= 0) return { key, tab: dy > 0 ? -1 : Math.max(0, Math.min(last, tab + dx)) };
  let next: number;
  if (Array.isArray(grid)) next = moveKey(grid, key, dx, dy);
  else {
    const { cols, count } = grid;
    const column = key % cols;
    next = dx ? key - column + ((column + dx + cols) % cols) : key + dy * cols;
    if (next >= count) next = key;
  }
  return next < 0 ? { key, tab: page } : { key: next, tab: -1 };
}
