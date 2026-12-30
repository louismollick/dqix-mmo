import type { Look } from "./appearance.ts";
import type { Allocation, RecordStats, StorySummary } from "./facts.ts";
import type { Profile, ProfileOffer } from "./profile.ts";
import type { MemberVitals } from "./vitals.ts";

export const slots = ["weapon", "shield", "torso", "legs", "head", "arms", "feet", "accessory"] as const;
export type Slot = (typeof slots)[number];
export const tactics = [0, 1, 2, 3, 4, 5] as const;
type Tactic = (typeof tactics)[number];
export const lineupRows = ["front", "back"] as const;
type Row = (typeof lineupRows)[number];
type Stats = Record<
  | "strength"
  | "agility"
  | "resilience"
  | "deftness"
  | "charm"
  | "magicalMending"
  | "magicalMight"
  | "hp"
  | "mp",
  number
>;
type Preview = Omit<Stats, "strength" | "resilience" | "charm"> &
  Record<"attack" | "defence" | "block" | "evasion" | "mpAbsorption" | "critical", number>;
type Targets = { targets: number[]; disabled: MenuRefusal | null };
type Stack = { item: number; count: number };
type Item = {
  places: number[];
  drops: number[];
  item: number;
  use: ({ party: boolean } & Targets) | null;
  discardable: boolean;
  confirmTwice: boolean;
};
export type Member = MemberVitals & {
  selectable: boolean;
  appearance: Omit<Look, "worn">;
  colour: number;
  held: (Item & { index: number })[];
  total: Stats & Preview;
  female: boolean;
  style: number;
  vocations: {
    id: number;
    level: number;
    experience: number;
    revocations: number;
    spells: number[];
    skills: { id: number; points: number }[];
    stats: Stats | null;
  }[];
  abilities: (number[] | null)[];
  traits: (number[] | null)[];
  actions: (Targets & {
    id: number;
    cost: number;
    ability: boolean;
    scope: "living" | "fallen" | "party" | "self" | "native";
  })[];
  equipment: { slot: Slot; item: number | null; vocations: number; cursed: boolean }[];
  tactic: Tactic | null;
  row: Row;
};
export type Stock = {
  item: number;
  price: number;
  capacity: number;
  slot: Slot | null;
  vocations: number;
  choices: { member: number; refusal: MenuRefusal | null; preview: Preview | null; award: boolean }[];
};
export type Merchant = {
  id: number;
  script: number;
  stock: Stock[];
  sales: Record<number, { price: number; warning: boolean }>;
};
export type Trade =
  | { kind: "buy"; item: number; count: number; recipient: number | "bag"; equip: number[] }
  | { kind: "sell"; from: Source | { member: "wardrobe"; item: number }; count: number }
  | { kind: "leaveShop" };
export type Menu = {
  shop?: Merchant;
  bank: number;
  medals: number;
  minutes: number;
  gold: number;
  members: Member[];
  bag: (Stack & Item)[];
  lastItems: "everyday" | "important" | "maps";
  important: (Stack & Pick<Item, "places" | "drops">)[];
  wardrobe: {
    slot: Slot;
    capacity: number;
    stacks: (Stack & {
      cell: number;
      vocations: number;
      discard: number;
      cursed: boolean;
      choices: { member: number; refusal: MenuRefusal | null; preview: Preview | null }[];
    })[];
  }[];
  tactics: { id: Tactic; gameString: number }[];
  maps: boolean;
  records: boolean;
  skills: boolean;
  callToArms: boolean;
};

export type Source = { member: "bag"; item: number } | { member: number; index: number; item: number };
type Destination = "bag" | { member: number; index: number; item: number | null };
export type InventoryAction =
  | { kind: "transfer"; from: Source; to: Destination }
  | { kind: "discard"; from: Source }
  | { kind: "organise"; member: number | "all" };

export type Use =
  | { kind: "cast"; member: number; action: number; target: number | "party" }
  | { kind: "use"; from: Source; target: number | "party" }
  | { kind: "healAll" };

// Display order differs from the seven saved gesture slots.
export const trickSlots = [0, 2, 1, 3, 4, 5, 6] as const;
export const nativePages = ["records", "maps", "skills", "tricks", "profile", "volume", "call"] as const;
export type NativeChoice =
  | { kind: "nativePage"; page: (typeof nativePages)[number] }
  | { kind: "nativeColour"; member: number }
  | { kind: "nativeSpell"; member: number; action: number }
  | { kind: "nativeItem"; from: Source };
export type RecordIndex = {
  monsters: [id: number, defeats: number, complete: boolean][];
  wardrobe: number[];
  inventory: number[];
  recipes: { result: number; ingredients: { item: number; count: number }[] }[];
  titles: number[];
  quests: [id: number, stage: number][];
  pals: [name: string, minutes: number][];
  clear?: RecordStats;
};
export type RecordBook = { entries: number[]; stats: RecordStats; index?: RecordIndex };
export type MapBook = {
  unknown: string;
  hiddenRate: string;
  rows: {
    name: string;
    level: string;
    state: number;
    following: boolean;
    image: string;
    discovered: string | null;
    cleared: string | null;
    turns?: number;
    treasure: ({ item: number; rate: number } | null)[];
  }[];
  orders: number[][];
};
export type MapChoice = {
  kind: "mapChoice";
  sort: number;
  index: number;
  choice: "keep" | "discard" | "follow";
};
export type PageAction =
  | { kind: "setProfile"; changes: Partial<Profile> }
  | MapChoice
  | { kind: "allocate"; member: number; choices: { tree: number; points: number }[] }
  | { kind: "setColour"; member: number; colour: number }
  | { kind: "setVolume"; music: number; effects: number }
  | { kind: "assignTrick"; slot: number; trick: number };
export type MenuAction =
  | PageAction
  | Trade
  | { kind: "itemCategory"; page: "everyday" | "important" }
  | { kind: "sortBag"; by: "type" | "name" }
  | { kind: "sortGear"; member: number; slot: Slot; by: "type" | "name" | "equippable" }
  | { kind: "moveGear"; slot: Slot; item: number; cell: number; to: number | null }
  | { kind: "discardGear"; slot: Slot; item: number }
  | NativeChoice
  | Use
  | InventoryAction
  | { kind: "equip"; member: number; slot: Slot; item: number }
  | { kind: "unequip"; member: number; slot: Slot }
  | { kind: "setTactics"; member: number; tactic: Tactic }
  | { kind: "setLineup"; member: number; row: Row };

export const menuRefusals = [
  "gold",
  "limit",
  "heroOnly",
  "gender",
  "revocations",
  "vocation",
  "skill",
  "native",
  "dead",
  "mp",
  "target",
  "anotherSeat",
  "busy",
  "noEffect",
  "protected",
  "cursed",
  "full",
  "closed",
  "member",
  "hero",
  "choice",
  "unchanged",
] as const;
export type MenuRefusal = (typeof menuRefusals)[number];

export type MenuRequest = {
  type: "menu";
  id: string;
  revision: string;
  action: MenuAction | { kind: "openMenu" } | { kind: "closeMenu" };
};
export function isTrade(action: MenuRequest["action"]): action is Trade {
  return action.kind === "buy" || action.kind === "sell" || action.kind === "leaveShop";
}
// Full offers on the room server include the facts needed for local drafts.
// Only the confirmed decision is sent back to the room.
export type WorldChart = {
  story: StorySummary;
  visited: number[];
  leader?: { x: number; y: number };
  ship?: { x: number; y: number };
};
export type MenuPages = {
  chart?: WorldChart;
  profile?: ProfileOffer;
  maps?: MapBook;
  records?: RecordBook;
  allocations: { member: number; allocation: Allocation; icons: number[] }[];
  tricks: number[];
  available: number[];
  music: number;
  effects: number;
};
export type MenuState = {
  canRead?: true;
  pages?: MenuPages;
  revision: string;
  language: number;
  open: boolean;
  menu: Menu;
};

export type Piece = { slot: Slot; item: number } | null;
