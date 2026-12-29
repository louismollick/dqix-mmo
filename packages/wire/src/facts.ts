import type { Blocker, Piece, Point, Pose } from "@dqix/rom/walk";
import type { SoundMessage } from "@dqix/sound/messages";
import type { Look } from "./appearance.ts";
import {
  lineupRows,
  type Member,
  type Menu,
  type MenuRefusal,
  menuRefusals,
  type Slot,
  slots,
  tactics,
} from "./menu.ts";
import type { ActionReply } from "./messages.ts";

type WindowSelection = {
  touched?: number;
  language: number;
  arrow?: { row: number; phase: number };
  input?: { revision: string; cursor: number };
};
export type ColourChoice = WindowSelection & { colour: number; frame: number; opening?: true };
export type Volume = WindowSelection & { music: number; effects: number };
export type SkillQuestion = {
  language: number;
  text: string;
  visible: number;
  choices?: { visible: number; touched?: number; arrow?: { row: number; phase: number } };
};
export type SkillPanel = {
  language: number;
  member: number;
  skill: number;
  points: number;
  icon?: number;
};
export type SkillPoints = WindowSelection & {
  members: { name: string; hp: number; hpMax: number; points: number }[];
  selected: number;
  inactive?: true;
};
export type Allocation = WindowSelection & {
  status?: { name: string; level: number; revocations: number; stats: number[] };
  skills: { id: number; points: number; added: number; maxed: boolean }[];
  selected: number;
  remaining: number;
  inactive?: true;
};
export type MapDetail = {
  language: number;
  name: string;
  level: string;
  treasure: { name: string; rate: string }[];
  turns?: string;
  discovered: string;
  cleared: string;
  wireless?: true;
};
export type MapList = WindowSelection & {
  maps: { name: string; level: string }[];
  sort: number;
  actions?: "opening" | "active";
  page: number;
  pages: number;
  inactive?: true;
};
export type RecordStats = {
  language: number;
  details?: {
    hero: string;
    female: boolean;
    title: number;
    times: number[];
    counts: (number | null)[];
    completion: number[];
  };
};
export type RecordsMenu = WindowSelection & {
  records: number[];
  highlight: number;
  inactive?: true;
  above: boolean;
  below: boolean;
};
export type PartyTricks = WindowSelection & {
  tricks: number[];
  opening?: true;
  pinned?: number;
  inactive?: true;
  choices?: { page: number; ids: number[] };
};
export type FieldWindow =
  | PartyTricks
  | Volume
  | ColourChoice
  | SkillPoints
  | Allocation
  | MapList
  | RecordsMenu;

export type StorySummary = {
  language: number;
  chapter: number;
  count: number;
  hero: string;
  leader: string;
  female: boolean;
};

// A number retains a row by member or item ID in the previous revision.
// Sending the order also covers a sort, the last copy sold, and empty lists.
export type Rows<T> = (number | T)[];
export type Gear = Menu["wardrobe"][number]["stacks"][number];
export type PackedGear = [
  item: number,
  count: number,
  cell: number,
  vocations: number,
  discard: number,
  cursed: boolean,
  choices: [member: number, refusal: MenuRefusal | null, preview: number[] | null][],
];
export type BagRow = Menu["bag"][number];
export type PackedItem = [
  item: number,
  count: number,
  places: number[],
  drops: number[],
  use: BagRow["use"],
  discardable: boolean,
  confirmTwice: boolean,
];
export type MenuChanges = Partial<Omit<Menu, "members" | "bag" | "wardrobe" | "shop">> & {
  members?: Rows<Member>;
  bag?: Rows<PackedItem>;
  wardrobe?: { slot: Slot; capacity: number; stacks: Rows<PackedGear> }[];
  shop?: Menu["shop"] | null;
};

// One WebSocket is one stream. A reconnect always starts at sequence 1
// without a previous offer. Null withdraws the offer, including its targets.
export type MenuFact = {
  type: "menuOffer";
  sequence: number;
  previous: string | null;
  reply?: ActionReply;
  // Only later presses belong to the browser on return from a native page.
  afterInput?: number;
} & ({ revision: null } | { revision: string; open: boolean; language: number; changes: MenuChanges });

export type Hold = { hold: true; frame: number; input: number; sound: SoundMessage[] };

export type FieldActor = Point & {
  /** Public identity scoped to the room and spawn generation. */
  id: string;
  yaw: number;
  height: number;
  opacity?: number;
  floating?: boolean;
  alwaysVisible?: boolean;
  halo?: true | (Point & { yaw: number });
  wings?: { flying: boolean; start: number };
  activity: {
    kind: "idle" | "run" | "walk" | "climb" | "ride" | "gesture" | "script";
    start: number;
    speed: number;
    gesture?: number;
    motion?: number;
    motionSet?: string;
    named?: boolean;
    phase?: "enter" | "loop" | "exit";
    reverse?: boolean;
    once?: boolean;
    transition?: { from: "idle" | "run" | "walk" | number; start: number; end: number; once?: boolean };
    ladder?: { alpha: number; ground?: number };
    rate?: number;
  };
  body:
    | { kind: "hero" | "companion" | "guest" | "visitor"; look: Look }
    | { kind: "ghost"; look: Look; steering: number; closeup?: Field["closeup"] }
    | { kind: "npc"; style: string; tint?: number; compact?: boolean; scale?: number; sleepYaw?: number }
    | { kind: "monster"; species: number; variant?: number; scale: number; missingData?: true }
    | { kind: "ride" | "object"; model: number };
};

export type Placement = Point & {
  group: number;
  entry: number;
  yaw: number;
  scale: Point;
  alpha?: number;
  state?: number;
};

export type Field = {
  tick: number;
  place: {
    id: number;
    map: string;
    minimap: string;
    /** Initial follow target if the stream opens during movement. */
    focus?: Point;
    /** Party slots sharing the same marked entrance, including hidden followers. */
    atDoor?: number[];
    /** Centre of the independently scrolling map and the party's chosen inks, by slot. */
    chart?: {
      x: number;
      y: number;
      colours: number[];
      dock?: { x: number; z: number };
      /** Marker on the first display, before a prior pose is available. */
      initial?: { x: number; y: number };
    };
    sky: boolean;
    shadowAlpha: number;
    /** Last outdoor daylight sample, retained by indoor lighting. */
    daylight?: { id: number; time: number };
    /** Active zone time, in 17 ms units with twelve fractional bits. */
    elapsed: number;
    entry?: number;
    swayTicks?: number;
    gathering?: {
      spots: (Point & { order: number })[];
      updates: number;
      /** Field steps that took longer or shorter than the usual 33 ms. */
      irregular: [step: number, milliseconds: number][];
    };
    weather?: { name: string; start: number; sheltered: boolean };
    // Only disclosed cells. The browser never derives unexplored contents from a seed.
    floor?: {
      instance?: string;
      level: number;
      environment: number;
      /** First outside column, only when the edge is in view. */
      eastEdge?: number;
      cells: { index: number; variant: number; rotation: number }[];
      stairs: (Point & { up: boolean; group: number; yaw: number })[];
      revealed: { index: number; variant: number }[];
    };
    time: number;
    props: Placement[];
    containers?: (Point & { barrel: boolean })[];
    chests: (Point & { id: number; yaw: number; lid: number; blue: boolean; closed: boolean })[];
  };
  flight?: {
    cars: [Point & { yaw: number }, Point & { yaw: number }, Point & { yaw: number }];
    sway: number;
    canLand: boolean;
  };
  ship?: Point & {
    yaw: number;
    scale: number;
    sway: number;
    aboard: boolean;
    /** A detached wake keeps its launch position as the ship moves on. */
    wake: { start: number; at?: Point & { yaw: number } }[];
  };
  actors: FieldActor[];
  leader: string;
  travel?: number;
  walkingEffect?: { kind: number; start: number; repeated: boolean };
  /** Authoritative control yaw, independent of the browser camera. */
  steering: number;
  /** Zoom at the last change of direction and its field tick. */
  closeup?: { start: number; approach: boolean; from: number };
  menu: boolean;
  tricks?: number[];
  notice?: { kind: "floor" | "pickup"; text: string };
  prompt?: { kind: number; icon: number; target: string | Point; start: number; phase: number };
  contacts?: {
    /** Marching order can differ from the slots in draw order. */
    followers?: string[];
    pieces: Piece[];
    pose: Pose;
    blockers: Blocker[];
    accepted: number;
    step: boolean;
    paused: boolean;
  };
};

// A missing key retains the prior value. Null removes an optional key.
// Lists are replaced together, except for a roster with the same IDs in order.
type Changes<T> = T extends readonly unknown[]
  ? T
  : T extends object
    ? {
        [K in keyof T]?: Changes<T[K]> | (undefined extends T[K] ? null : never);
      }
    : T;
export type FieldChange =
  | [after: number, elapsed: number]
  | { start: Field }
  | { after: number; changes: Changes<Omit<Field, "actors">> & { actors?: Changes<FieldActor>[] } };

// An actor ID persists through a slot change. A new summon gets a new ID.
export type BattleActor = {
  id: number;
  slot: number;
  group: number;
  name: string;
  hp: number;
  mp: number;
  maxHp: number;
  maxMp: number;
  model: number;
  look?: Look;
  owner?: number;
};
// Sequence numbers distinguish repeated hits and lines within an encounter.
// Publish post-hit vitals when the result becomes visible, even on a redirect.
export type BattleFact = { tick: number; seq: number } & (
  | { kind: "begin"; place: number; seed: number; actors: BattleActor[] }
  | { kind: "act"; action: number; item: number; actors: number[]; targets: number[] }
  | { kind: "motion"; actor: number; entry: number; file: number }
  | {
      kind: "hit";
      source: number;
      intended: number;
      target: number;
      flags: number;
      effect: number;
      amount: number;
      hp: number;
      mp: number;
      maxHp: number;
      maxMp: number;
      status: number;
      state: number;
    }
  | { kind: "message"; key: number; text: string }
  | { kind: "clear" }
  | { kind: "summon"; actor: BattleActor }
  | { kind: "withdraw"; id: number }
  | {
      kind: "award";
      recipient: number;
      reward: "xp" | "gold" | "level" | "skill" | "item";
      amount: number;
      item?: number;
    }
  | { kind: "end"; outcome: "victory" | "defeat" | "escaped" | "script" }
);

export type Page = {
  revision: string;
  /** Formatted text in message spelling. Newline breaks a line, tab spends one silent tick. */
  text: string;
  speaker?: string;
  end: "next" | "close" | "choice" | "script" | "timer";
};
export type Prompt = {
  options: { id: string; label: string }[];
  cancel: boolean;
  cursor: number;
  wrap: boolean;
  service?: true;
};
export type Dialogue = {
  page: Page;
  ahead: Page[];
  muted: boolean;
  layer: "background" | "world";
  /** The native clock at the start of this uninterrupted run of letters. */
  frame: number;
  position: number;
  limit: number;
  waiting: boolean;
  /** The name can appear one tick before the body of the message. */
  opening?: true;
  more?: true;
  /** A question accepts input before its frame, labels and cursor are visible. */
  questionPhase?: "opening" | "frame";
  cursorPhase?: number;
  /** Kept on screen after acceptance, never an offer. */
  leaving?: Prompt;
  shopGreeting?: boolean;
  prompt?: Prompt;
};

const int = Number.isSafeInteger;
const bool = (v: unknown) => typeof v === "boolean";
const list = <T>(a: T[], valid: (value: T) => boolean) => Array.isArray(a) && a.every(valid);
const ints = (v: number[]) => list(v, int);
const refusal = (r: MenuRefusal | null) => r === null || menuRefusals.includes(r);
const stats = (s: NonNullable<Member["vocations"][number]["stats"]>) =>
  ints([
    s.strength,
    s.agility,
    s.resilience,
    s.deftness,
    s.charm,
    s.magicalMending,
    s.magicalMight,
    s.hp,
    s.mp,
  ]);
export const previewKeys = [
  "attack",
  "defence",
  "deftness",
  "agility",
  "magicalMight",
  "magicalMending",
  "hp",
  "mp",
  "mpAbsorption",
  "block",
  "evasion",
  "critical",
] as const;
const preview = (p: NonNullable<Gear["choices"][number]["preview"]>) =>
  previewKeys.every((k) => Number.isFinite(p[k]));
const targets = (v: NonNullable<BagRow["use"]> | Member["actions"][number]) =>
  ints(v.targets) && refusal(v.disabled);
const item = (v: Omit<BagRow, "count">) =>
  int(v.item) &&
  ints(v.places) &&
  ints(v.drops) &&
  bool(v.discardable) &&
  bool(v.confirmTwice) &&
  (v.use === null || (bool(v.use.party) && targets(v.use)));
const choice = (v: Gear["choices"][number]) =>
  int(v.member) && refusal(v.refusal) && (v.preview === null || preview(v.preview));
function appearance(a: Member["appearance"]) {
  return ints([a.gender, a.width, a.height, a.face, a.hair, a.hairColour, a.eyes, a.skin, a.arms, a.colour]);
}
function member(m: Member) {
  return (
    appearance(m.appearance) &&
    ints([m.id, m.colour, m.style, m.vocation, m.level, m.hp, m.hpMax, m.mp, m.mpMax]) &&
    typeof m.name === "string" &&
    bool(m.hero) &&
    bool(m.selectable) &&
    bool(m.female) &&
    lineupRows.includes(m.row) &&
    (m.tactic === null || tactics.includes(m.tactic)) &&
    stats(m.total) &&
    preview(m.total) &&
    list(m.held, (h) => int(h.index) && item(h)) &&
    list(
      m.vocations,
      (v) =>
        ints([v.id, v.level, v.experience, v.revocations]) &&
        ints(v.spells) &&
        list(v.skills, (s) => int(s.id) && int(s.points)) &&
        (v.stats === null || stats(v.stats)),
    ) &&
    [m.abilities, m.traits].every((groups) => list(groups, (g) => g === null || ints(g))) &&
    list(
      m.actions,
      (a) =>
        int(a.id) &&
        int(a.cost) &&
        bool(a.ability) &&
        ["living", "fallen", "party", "self", "native"].includes(a.scope) &&
        targets(a),
    ) &&
    list(
      m.equipment,
      (e) => slots.includes(e.slot) && (e.item === null || int(e.item)) && int(e.vocations) && bool(e.cursed),
    )
  );
}

// Check the complete candidate before making it available for navigation.
export function validMenu(m: Partial<Menu>): m is Menu {
  const s = m.shop;
  return (
    [m.bank, m.medals, m.minutes, m.gold].every(int) &&
    [m.records, m.maps, m.skills, m.callToArms].every(bool) &&
    !!m.tactics &&
    !!m.members &&
    !!m.bag &&
    (m.lastItems === "everyday" || m.lastItems === "important" || m.lastItems === "maps") &&
    !!m.important &&
    m.important.length <= 94 &&
    list(
      m.important,
      (b) =>
        !!b &&
        int(b.item) &&
        b.item > 0 &&
        b.item <= 0x7fff &&
        int(b.count) &&
        b.count > 0 &&
        b.count <= 99 &&
        ints(b.places) &&
        ints(b.drops),
    ) &&
    new Set(m.important.map((b) => b.item)).size === m.important.length &&
    !!m.wardrobe &&
    list(m.tactics, (t) => tactics.includes(t.id) && int(t.gameString)) &&
    list(m.members, member) &&
    list(m.bag, (b) => int(b.count) && item(b)) &&
    m.wardrobe.length === slots.length &&
    m.wardrobe.every(
      (g, i) =>
        g.slot === slots[i] &&
        int(g.capacity) &&
        list(
          g.stacks,
          (r) =>
            ints([r.item, r.count, r.cell, r.vocations, r.discard]) &&
            bool(r.cursed) &&
            list(r.choices, choice),
        ),
    ) &&
    (s === undefined ||
      (int(s.id) &&
        int(s.script) &&
        list(
          s.stock,
          (r) =>
            ints([r.item, r.price, r.capacity, r.vocations]) &&
            (r.slot === null || slots.includes(r.slot)) &&
            list(r.choices, (c) => bool(c.award) && choice(c)),
        ) &&
        typeof s.sales === "object" &&
        !Array.isArray(s.sales) &&
        Object.entries(s.sales).every(([id, v]) => int(Number(id)) && int(v.price) && bool(v.warning))))
  );
}

export function validEnvelope(f: MenuFact) {
  return (
    int(f.sequence) &&
    f.sequence > 0 &&
    (f.previous === null || (typeof f.previous === "string" && f.previous.length === 36)) &&
    (f.revision === null ||
      (typeof f.revision === "string" &&
        f.revision.length === 36 &&
        bool(f.open) &&
        int(f.language) &&
        typeof f.changes === "object" &&
        !!f.changes &&
        !Array.isArray(f.changes))) &&
    (f.afterInput === undefined ||
      (int(f.afterInput) && f.afterInput >= 0 && !f.reply && f.revision !== null && f.open)) &&
    (f.reply === undefined ||
      (f.reply.type === "actionReply" &&
        typeof f.reply.id === "string" &&
        /^[a-zA-Z0-9_-]{1,64}$/.test(f.reply.id) &&
        (f.reply.reason === undefined ||
          f.reply.reason === "stale" ||
          menuRefusals.some((r) => r === f.reply?.reason))))
  );
}

function validPage(page: Page) {
  return (
    !!page &&
    typeof page === "object" &&
    !("glyphs" in page) &&
    typeof page.revision === "string" &&
    page.revision.length > 0 &&
    page.revision.length <= 128 &&
    typeof page.text === "string" &&
    page.text.length <= 5120 &&
    (page.speaker === undefined || (typeof page.speaker === "string" && page.speaker.length <= 512)) &&
    ["next", "close", "choice", "script", "timer"].includes(page.end)
  );
}
export function validFieldWindow(v: FieldWindow) {
  const within = (n: number, min: number, max: number) => int(n) && n >= min && n <= max;
  if (!v || typeof v !== "object" || !within(v.language, 1, 5)) return false;
  if ("inactive" in v && v.inactive !== true) return false;
  let last = 2;
  if ("members" in v) {
    if (
      !Array.isArray(v.members) ||
      !within(v.members.length, 1, 4) ||
      !v.members.every(
        (m) =>
          m &&
          typeof m.name === "string" &&
          m.name.length <= 12 &&
          within(m.hp, 0, 65535) &&
          within(m.hpMax, 0, 65535) &&
          within(m.points, 0, 65535),
      )
    )
      return false;
    last = v.members.length - 1;
    if (!within(v.selected, 0, last)) return false;
  } else if ("tricks" in v) {
    if (!Array.isArray(v.tricks) || v.tricks.length !== 7 || !v.tricks.every((id) => within(id, 0, 31)))
      return false;
    if (v.opening !== undefined && v.opening !== true) return false;
    if (v.pinned !== undefined && !within(v.pinned, 0, 6)) return false;
    last = v.choices ? 15 : 7;
    if (
      v.choices !== undefined &&
      (!v.choices ||
        !within(v.choices.page, 0, 1) ||
        !Array.isArray(v.choices.ids) ||
        v.choices.ids.length !== 16 ||
        !v.choices.ids.every((id) => within(id, -1, 31)))
    )
      return false;
  } else if ("records" in v) {
    if (
      !Array.isArray(v.records) ||
      !within(v.records.length, 1, 6) ||
      !v.records.every((id) => within(id, 0, 7)) ||
      !within(v.highlight, 0, v.records.length - 1) ||
      typeof v.above !== "boolean" ||
      typeof v.below !== "boolean" ||
      v.input !== undefined
    )
      return false;
    last = v.records.length - 1;
  } else if ("maps" in v) {
    if (
      !Array.isArray(v.maps) ||
      !within(v.maps.length, 1, 8) ||
      !within(v.sort, 0, 2) ||
      (v.actions !== undefined && v.actions !== "opening" && v.actions !== "active") ||
      !within(v.pages, 1, 13) ||
      !within(v.page, 0, v.pages - 1) ||
      !v.maps.every(
        (m) =>
          m &&
          typeof m.name === "string" &&
          m.name.length <= 64 &&
          typeof m.level === "string" &&
          m.level.length <= 8,
      )
    )
      return false;
    last = v.actions === "active" ? 1 : 7;
  } else if ("skills" in v) {
    last = 5;
    const { status } = v;
    if (
      status !== undefined &&
      (!status ||
        typeof status.name !== "string" ||
        status.name.length > 12 ||
        !within(status.level, 0, 99) ||
        !within(status.revocations, 0, 10) ||
        !Array.isArray(status.stats) ||
        status.stats.length !== 7 ||
        !status.stats.every((n) => within(n, 0, 65535)))
    )
      return false;
    if (
      !Array.isArray(v.skills) ||
      v.skills.length !== last ||
      !within(v.selected, 0, last) ||
      !within(v.remaining, 0, 65535) ||
      !v.skills.every(
        (s) =>
          s &&
          within(s.id, 0, 255) &&
          within(s.points, 0, 65535) &&
          within(s.added, 0, 65535) &&
          typeof s.maxed === "boolean",
      )
    )
      return false;
  } else if ("colour" in v) {
    return (
      within(v.colour, 0, 15) &&
      within(v.frame, 0, 15) &&
      (v.opening === undefined || v.opening === true) &&
      v.arrow === undefined &&
      v.input === undefined
    );
  } else if (!within(v.music, 1, 5) || !within(v.effects, 1, 5)) return false;
  return (
    (v.touched === undefined || within(v.touched, 0, last)) &&
    (v.arrow === undefined || (!!v.arrow && within(v.arrow.phase, 0, 7) && within(v.arrow.row, 0, last))) &&
    (v.input === undefined ||
      (!!v.input &&
        !!v.arrow &&
        within(v.input.cursor, 0, last) &&
        typeof v.input.revision === "string" &&
        v.input.revision.length <= 128))
  );
}

export function validSkillQuestion(q: SkillQuestion) {
  const within = (v: number, n: number) => int(v) && v >= 0 && v <= n;
  if (
    !q ||
    !within(q.language, 5) ||
    !q.language ||
    typeof q.text !== "string" ||
    q.text.length > 5120 ||
    !within(q.visible, 320)
  )
    return false;
  const c = q.choices;
  return (
    c === undefined ||
    (!!c &&
      within(c.visible, 128) &&
      (c.touched === undefined || within(c.touched, 1)) &&
      (c.arrow === undefined || (!!c.arrow && within(c.arrow.row, 1) && within(c.arrow.phase, 7))))
  );
}

export function validRecordStats(v: RecordStats) {
  if (!v || !int(v.language) || v.language < 1 || v.language > 5) return false;
  const d = v.details;
  const score = (n: number) => int(n) && n >= 0 && n <= 0xffffff;
  return (
    d === undefined ||
    (!!d &&
      typeof d.hero === "string" &&
      d.hero.length <= 12 &&
      bool(d.female) &&
      score(d.title) &&
      list(d.times, score) &&
      d.times.length === 2 &&
      list(d.counts, (n) => n === null || score(n)) &&
      d.counts.length === 6 &&
      list(d.completion, score) &&
      (d.completion.length === 3 || d.completion.length === 4))
  );
}

export function validMapDetail(v: MapDetail) {
  const text = (value: string, limit: number) => typeof value === "string" && value.length < limit;
  return (
    !!v &&
    int(v.language) &&
    v.language >= 1 &&
    v.language <= 5 &&
    text(v.name, 64) &&
    text(v.level, 8) &&
    text(v.discovered, 48) &&
    text(v.cleared, 48) &&
    (v.wireless === undefined || v.wireless === true) &&
    (v.turns === undefined || text(v.turns, 8)) &&
    Array.isArray(v.treasure) &&
    v.treasure.length === 3 &&
    v.treasure.every((t) => t && text(t.name, 72) && text(t.rate, 8))
  );
}

export function validSkillPanel(v: SkillPanel) {
  return (
    !!v &&
    int(v.language) &&
    v.language >= 1 &&
    v.language <= 5 &&
    int(v.member) &&
    v.member >= 0 &&
    v.member <= 3 &&
    int(v.skill) &&
    v.skill > 0 &&
    v.skill <= 63 &&
    int(v.points) &&
    v.points >= 0 &&
    v.points <= 255 &&
    (v.icon === undefined || (int(v.icon) && v.icon >= 0 && v.icon < 64))
  );
}

export function validStory(s: StorySummary) {
  return (
    !!s &&
    Object.keys(s).length === 6 &&
    int(s.language) &&
    s.language >= 1 &&
    s.language <= 5 &&
    int(s.chapter) &&
    s.chapter >= -32768 &&
    s.chapter <= 32767 &&
    int(s.count) &&
    s.count >= 0 &&
    s.count <= 7 &&
    typeof s.hero === "string" &&
    s.hero.length <= 12 &&
    typeof s.leader === "string" &&
    s.leader.length <= 12 &&
    bool(s.female)
  );
}

export function validDialogue(d: Dialogue) {
  const p = d?.prompt;
  return (
    !!d &&
    validPage(d.page) &&
    list(d.ahead, validPage) &&
    bool(d.muted) &&
    (d.layer === "background" || d.layer === "world") &&
    int(d.frame) &&
    d.frame >= 0 &&
    int(d.position) &&
    d.position >= -320 &&
    d.position <= 320 &&
    int(d.limit) &&
    d.limit >= 0 &&
    d.limit <= 320 &&
    bool(d.waiting) &&
    (d.opening === undefined || d.opening === true) &&
    (d.more === undefined || d.more === true) &&
    (d.shopGreeting === undefined || bool(d.shopGreeting)) &&
    (d.questionPhase === undefined || d.questionPhase === "opening" || d.questionPhase === "frame") &&
    !(p && d.leaving) &&
    (d.cursorPhase === undefined || (int(d.cursorPhase) && d.cursorPhase >= 0 && d.cursorPhase < 6)) &&
    validPrompt(d.leaving) &&
    validPrompt(p)
  );
}
function validPrompt(p: Prompt | undefined) {
  return (
    p === undefined ||
    (!!p &&
      typeof p === "object" &&
      !("x" in p || "y" in p || "width" in p || "step" in p) &&
      bool(p.cancel) &&
      bool(p.wrap) &&
      (p.service === undefined || p.service === true) &&
      list(
        p.options,
        (o) =>
          !!o &&
          typeof o.id === "string" &&
          o.id.length > 0 &&
          o.id.length <= 128 &&
          o.id !== "cancel" &&
          typeof o.label === "string" &&
          o.label.length > 0 &&
          o.label.length <= 2048,
      ) &&
      p.options.length >= 2 &&
      p.options.length <= 6 &&
      int(p.cursor) &&
      p.cursor >= 0 &&
      p.cursor < p.options.length)
  );
}
