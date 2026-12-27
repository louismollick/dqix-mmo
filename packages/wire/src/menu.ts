import type { MemberVitals } from "./vitals.ts";

export const slots = ["weapon", "shield", "torso", "legs", "head", "arms", "feet", "accessory"] as const;
export type Slot = (typeof slots)[number];
export type Tactic = 0 | 1 | 2 | 3 | 4 | 5;
export type Row = "front" | "back";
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
  keepWhenOrganising: boolean;
};
export type Member = MemberVitals & {
  selectable: boolean;
  appearance: number;
  colour: number;
  held: (Item & { index: number })[];
  base: Stats;
  seeds: Stats;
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
  statusFlags: number;
  reachable: boolean;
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
  bagCapacity: number;
  important: Stack[];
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
  rows: readonly Row[];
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

export const nativePages = [
  "records",
  "important",
  "maps",
  "skills",
  "tricks",
  "profile",
  "volume",
  "save",
  "call",
] as const;
export type NativeChoice =
  | { kind: "nativePage"; page: (typeof nativePages)[number] }
  | { kind: "nativeColour"; member: number }
  | { kind: "nativeSpell"; member: number; action: number }
  | { kind: "nativeItem"; from: Source };
export type MenuAction =
  | Trade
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

export type MenuRefusal =
  | "gold"
  | "limit"
  | "heroOnly"
  | "gender"
  | "revocations"
  | "vocation"
  | "skill"
  | "native"
  | "dead"
  | "mp"
  | "target"
  | "anotherSeat"
  | "busy"
  | "noEffect"
  | "protected"
  | "cursed"
  | "full"
  | "closed"
  | "member"
  | "hero"
  | "choice"
  | "unchanged";

export type MenuRequest = {
  type: "menu";
  id: string;
  revision: string;
  action: MenuAction | { kind: "openMenu" } | { kind: "closeMenu" };
};
export function isTrade(action: MenuRequest["action"]): action is Trade {
  return action.kind === "buy" || action.kind === "sell" || action.kind === "leaveShop";
}
export type MenuState = {
  revision: string;
  language: number;
  open: boolean;
  menu: Menu;
};
// On return from a native page, only presses after this input belong to the browser.
export type MenuUpdate = { type: "menuState"; state: MenuState | null; afterInput?: number; items?: boolean };

// A read, never a journal input. Null means the current outfit.
export type MenuLook = {
  type: "menuLook";
  revision: string;
  id: number;
  member: number;
  piece: { slot: Slot; item: number } | null;
};
export type LookReply = { type: "look"; id: number; model: string | null };
