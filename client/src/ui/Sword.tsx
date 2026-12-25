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

/** The spin: edge-on, opening, the blade face-on, closing. */
const SWORD: readonly (readonly string[])[] = [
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
/** A frame's room in the page's strip: its 16 pixels and a clear column, so a neighbour never bleeds in at a fractional scroll. */
const CELL = 17;
/** One turn in the DS main menu takes 42 display frames. */
const FRAME_MS = 1000 / 59.8261;
const SPIN_MS = 42 * FRAME_MS;

/** A frame's pixels, a rect per run of one shade in a row (SVG user units: one per pixel). */
function swordRects(frame: number): { x: number; y: number; w: number; fill: string }[] {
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

/** The sword's frames side by side, made once (every cursor shows the same, and React skips them on a render). */
const SWORD_STRIP = SWORD.flatMap((_, i) =>
  swordRects(i).map((r) => (
    <rect key={`${i}:${r.x},${r.y}`} x={i * CELL + r.x} y={r.y} width={r.w} height={1} fill={r.fill} />
  )),
);

export function Sword({ menu = false }: { menu?: boolean }) {
  return (
    <span
      aria-hidden
      className={`sword inline-block shrink-0 overflow-hidden ${menu ? "menu-sword" : "h-[0.75em] w-[calc(0.75em*17/9)]"}`}
    >
      <svg
        aria-hidden
        viewBox={`0 0 ${SWORD.length * CELL} 9`}
        shapeRendering="crispEdges"
        className="block h-full w-[600%]"
        style={{ animationDuration: `${SPIN_MS}ms` }}
      >
        {SWORD_STRIP}
      </svg>
    </span>
  );
}
