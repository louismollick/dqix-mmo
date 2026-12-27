import type { ListRow, NativeList } from "@dqix/wire/picture";
import type { Console } from "./console.ts";

type Cell = [x: number, y: number];
const blank: Cell = [-256, -256];

// Text windows can fill by column or by row. Script grids always fill by
// row but can have holes and script callbacks instead of cursor movement.
function grid(
  cells: Cell[],
  columns: number,
  height: number,
  across: boolean,
  wrapX: boolean,
  wrapY: boolean,
  callbacks = 0,
) {
  function at(x: number, y: number) {
    if (x < 0 || x >= columns || y < 0 || y >= height) return -1;
    const i = across ? y * columns + x : x * height + y;
    return cells[i] && cells[i][0] !== blank[0] ? i : -1;
  }
  return cells.map(([x, y], i): ListRow => {
    const col = across ? i % columns : Math.floor(i / height);
    const row = across ? Math.floor(i / columns) : i % height;
    function move(dx: number, dy: number, block: number) {
      if (callbacks & block) return -1;
      let next = at(col + dx, row + dy);
      if (next < 0 && (dx ? wrapX : wrapY)) {
        next = i;
        for (let j = 1; ; j++) {
          const other = at(col - j * dx, row - j * dy);
          if (other < 0) break;
          next = other;
        }
      }
      return next === i ? -1 : next;
    }
    return [x, y, move(0, -1, 1), move(0, 1, 2), move(-1, 0, 4), move(1, 0, 8)];
  });
}

function page(c: Console, start: number) {
  const { view: v, memory: m } = c;
  const w = (p: number) => v.getUint32(p, true),
    h = (p: number) => v.getInt16(p, true);
  const owner = w(start + 8),
    win = w(start + 12),
    layout = w(start + 16),
    index = w(start + 24);
  if (owner === win) {
    // A script can hide the grid, change pages or activate another grid
    // before polling for input again. Its old sprite may still be visible.
    if (
      v.getUint8(owner + 12) & 16 ||
      h(layout + 0x1b0) !== h(owner + 6) ||
      h(owner + 0x5c) !== w(start + 20)
    )
      return;
    const height = h(owner + 36),
      columns = h(owner + 38),
      count = columns * height;
    if (count < 2 || count > 36 || height < 1 || columns < 1) return;
    const cells = Array.from(
      { length: count },
      (_, i): Cell => [h(start + 40 + 4 * i), h(start + 42 + 4 * i)],
    );
    const wrap = !!m[owner + 0x60];
    const callbacks = [0x4c, 0x4e, 0x56, 0x54].reduce(
      (bits, offset, i) => bits + (h(owner + offset) ? 1 << i : 0),
      0,
    );
    return {
      paged: h(owner + 0x5e) > 1,
      cursor: index,
      rows: grid(cells, columns, height, true, wrap && h(owner + 0x5e) === 1, wrap, callbacks),
    };
  }
  const x = h(win + (layout ? 10 : 0xac)) * 8 - 16,
    y = h(win + (layout ? 12 : 0xae)) * 8 - 3;
  if (layout) {
    // The window includes labels too. Only follow the native links
    // between selectable entries, stopping at a disabled end or page.
    const count = v.getUint8(win + 19),
      total = h(layout + 8);
    if (count < 2 || count > 128 || total < 2 || total > 1024) return;
    if (
      w(win) < 0x02000000 ||
      w(win) + 2 * count > 0x02400000 ||
      w(layout + 4) < 0x02000000 ||
      w(layout + 4) + 48 * total > 0x02400000
    )
      return;
    const ids = new Set(Array.from({ length: count }, (_, i) => h(w(win) + 2 * i)));
    const entries: number[] = [];
    for (let i = 0; i < total; i++) {
      const e = w(layout + 4) + i * 48;
      if (
        ids.has(h(e + 4)) &&
        !(v.getUint8(e + 42) & 3) &&
        m[e + 18] !== 1 &&
        (w(e + 24) || w(e + 28) || w(e + 32) || w(e + 36))
      )
        entries.push(e);
    }
    if (entries.length < 2 || entries.length > 36) return;
    const rows = entries.map((e): ListRow => {
      function move(d: number) {
        const next = entries.indexOf(w(e + 24 + d * 4));
        if (next >= 0 || (d >= 2 && w(start + 20))) return next;
        let to = e;
        for (let i = 0; i < entries.length; i++) {
          const other = w(to + 24 + (d ^ 1) * 4);
          if (!entries.includes(other)) return to === e ? -1 : entries.indexOf(to);
          to = other;
        }
        return -1;
      }
      return [x + h(e + 6), y + h(e + 8), move(0), move(1), move(2), move(3)];
    });
    const touch = entries.map((e): [number, number, number, number] => [
      x + 16 + h(e + 6) + h(e + 40),
      y + 3 + h(e + 8),
      h(e + 10),
      h(e + 12),
    ]);
    return { paged: !!w(start + 20), touch, cursor: entries.findIndex((e) => h(e + 4) === index), rows };
  }
  const key = owner + 84,
    columns = w(key + 8),
    height = w(key + 12),
    size = columns * height;
  const first = w(key + 20) * size,
    count = Math.min(size, w(key) - first);
  if (!m[owner + 0x95] || w(win + 0x9c) !== 3 || count < 2 || size > 18) return;
  const cells = Array.from(
    { length: count },
    (_, i): Cell =>
      h(win + 84 + i * 2) && h(win + 120 + i * 2)
        ? [x + h(win + 12 + i * 2), y + h(win + 48 + i * 2)]
        : blank,
  );
  return {
    ...(m[owner + 0x94] && {
      touch: cells.map(([cx, cy], i): [number, number, number, number] => [
        cx + 16,
        cy + 3,
        h(win + 84 + i * 2) + 1,
        h(win + 120 + i * 2) + 1,
      ]),
    }),
    paged: w(key + 4) > 1,
    cursor: index - first,
    rows: grid(
      cells,
      columns,
      height,
      w(key + 36) === key + 8,
      w(key + 4) === 1 && !!m[key + 60],
      !!m[key + 61],
    ),
  };
}

// The sprite upload can trail the logical selection. Never move a sprite
// unless it is a visible 16px cursor at one of the known positions.
export function readList(c: Console, scope: string) {
  const v = c.view,
    start = c.game.gList.value;
  const expires = v.getUint32(start + 188, true);
  if (
    Number(v.getBigUint64(c.game.gHost.value, true) / 560190n) >= expires ||
    v.getUint32(c.game.gInput.value + 48, true)
  )
    return;
  const result = page(c, start);
  if (!result) return;
  const { rows, cursor } = result;
  if (!rows[cursor] || rows[cursor][0] === blank[0]) return;
  let drawn = -1,
    second = false;
  for (let p = 0x07000000; p < 0x07000800; p += 8) {
    const a = v.getUint16(p, true),
      b = v.getUint16(p + 2, true);
    if (a & 0xc200 || b & 0x8000) continue;
    // Some service windows tile the arrow as four consecutive sprites.
    if (
      !(b & 0x4000) &&
      ((p & 0x3ff) > 0x3e0 ||
        ![1, 2, 3].every(
          (i) =>
            v.getUint16(p + 8 * i, true) === a + (i >> 1) * 8 &&
            v.getUint16(p + 8 * i + 2, true) === b + (i & 1) * 8,
        ))
    )
      continue;
    const slot = rows.findIndex(([x, y]) => x === (b << 23) >> 23 && y === (a & 255));
    if (slot >= 0) {
      const other = p >= 0x07000400;
      if (drawn >= 0 && (drawn !== slot || other !== second)) return;
      second = other;
      drawn = slot;
    }
  }
  if (drawn < 0) return;
  const generation = v.getUint32(start + 4, true);
  const revision = `${Bun.hash(scope + JSON.stringify(rows)).toString(36)}-${generation}`;
  const list: NativeList = { revision, ...result, drawn, second, pick: !!v.getUint32(start + 28, true) };
  return { list, generation, index: v.getInt32(start + 24, true) };
}
