/*
 * The cursor: a gold sword spinning on its long axis, drawn after DQIX's own
 * menu cursor (16x9 pixels, 6 frames, about 7 of the DS's 60 a second each).
 * kit.tsx's Cursor draws it in the page, styles.css (.sword) turns its
 * frames, and spinFavicon turns the tab's icon. public/favicon.svg is
 * FACE, for the page before its script runs.
 */

/** Shades, darkest first: a row's digit picks one, "." is clear. */
const SHADES = [
  "#30200a",
  "#4b3209",
  "#62430a",
  "#74510a",
  "#9b740a",
  "#c58d0b",
  "#febc0c",
  "#ffcf2c",
  "#fff64d",
  "#fffed8",
];

/** The spin: edge-on, opening, the blade face-on (FACE), closing. */
export const SWORD: readonly (readonly string[])[] = [
  [
    "................",
    "................",
    ".........122....",
    ".22123212665211.",
    "1861373687764321",
    ".21010100123100.",
    ".........011....",
    "................",
    "................",
  ],
  [
    "................",
    ".....1..........",
    "....181..2111...",
    ".43127321877611.",
    "2861365133355530",
    ".31025301222300.",
    "....151..0000...",
    ".....0..........",
    "................",
  ],
  [
    "................",
    ".....3....31....",
    "....191.316611..",
    ".43128316987661.",
    "2961375788778751",
    ".31025301335550.",
    "....131.022311..",
    ".....0....01....",
    "................",
  ],
  [
    ".....2....21....",
    "....292.21761...",
    ".11.4941898761..",
    "198138399987751.",
    "1752373888777761",
    "142027212344551.",
    ".00.1510123441..",
    "....141.01231...",
    ".....0....01....",
  ],
  [
    "................",
    ".....2....11....",
    "....171.116611..",
    ".43128316987661.",
    "2961395788877751",
    ".31027301335550.",
    "....151.022311..",
    ".....0....01....",
    "................",
  ],
  [
    "................",
    ".....1..........",
    "....171..1111...",
    ".43128311765311.",
    "2861395798777531",
    ".31029301687510.",
    "....181..0111...",
    ".....0..........",
    "................",
  ],
];
/** The frame with the blade face-on: where the spin rests (reduced motion) and the still icon. */
export const FACE = 3;
/** A frame's room in the page's strip: its 16 pixels and a clear column, so a neighbour never bleeds in at a fractional scroll. */
export const CELL = 17;
/** One turn of the spin, in ms (the page's turn is styles.css's .sword: keep them alike). */
export const SPIN_MS = 700;

/** A frame's pixels, a rect per run of one shade in a row (SVG user units: one per pixel). */
export function swordRects(frame: number): { x: number; y: number; w: number; fill: string }[] {
  const out: { x: number; y: number; w: number; fill: string }[] = [];
  SWORD[frame]?.forEach((row, y) => {
    for (let x = 0; x < row.length; ) {
      let w = 1;
      while (row[x + w] === row[x]) w++;
      const fill = SHADES[Number(row[x])];
      if (fill) out.push({ x, y, w, fill });
      x += w;
    }
  });
  return out;
}

/** A frame as an SVG on a 16x16 square (the tab's icon). */
export function swordIcon(frame: number): string {
  const rects = swordRects(frame)
    .map((r) => `<rect x="${r.x}" y="${r.y}" width="${r.w}" height="1" fill="${r.fill}"/>`)
    .join("");
  return `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 -3 16 16" shape-rendering="crispEdges">${rects}</svg>`;
}

/**
 * Spins the tab's icon (the <link rel=icon>) with the cursor. Only with a
 * mouse (a phone shows no tabs while playing; its timer would only cost
 * battery). With reduced motion (asked for even mid-game) it rests on its
 * still icon. A tab in the background gets its timer slowed by the browser,
 * so there the icon turns a frame a second.
 */
export function spinFavicon() {
  const link = document.querySelector<HTMLLinkElement>("link[rel=icon]");
  if (!link || !matchMedia("(hover: hover)").matches) return;
  const still = link.href;
  const reduce = matchMedia("(prefers-reduced-motion: reduce)");
  const urls = SWORD.map((_, i) => `data:image/svg+xml,${encodeURIComponent(swordIcon(i))}`);
  let i = FACE;
  setInterval(() => {
    i = (i + 1) % urls.length;
    const href = reduce.matches ? still : (urls[i] ?? still);
    if (link.href !== href) link.href = href;
  }, SPIN_MS / SWORD.length);
}
