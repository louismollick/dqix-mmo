import { Hero, slotSize } from "./hero.ts";

function slot(card: Uint8Array, offset: number) {
  if (card[offset + 21] !== 1) return null;
  try {
    return Hero.read(card.subarray(offset, offset + slotSize));
  } catch {
    return null;
  }
}
export function importCard(card: Uint8Array) {
  if (card.length !== slotSize * 2) throw RangeError("Invalid card length");
  const log = slot(card, 0),
    second = slot(card, slotSize);
  const hero = second?.quick ? second : (log ?? second);
  if (!hero) throw Error("No valid return");
  return { hero, log, quick: second?.quick ? second : null, mirrorOnly: !log && !!second && !second.quick };
}
type Spot = { map: number; facing: number; x: number; y: number; z: number };
type SaveRequest = { kind: "church"; map: number } | { kind: "quick"; spot: Spot };
type Boundary = {
  phase: "field" | "church" | "battle" | "scene" | "transition";
  visiting: boolean;
  visible: number;
};
export function canSave(hero: Hero, state: Boundary, kind: SaveRequest["kind"]) {
  return (
    !state.visiting &&
    state.visible === hero.order.length &&
    state.phase === (kind === "quick" ? "field" : "church")
  );
}
export function exportCard(card: Uint8Array, hero: Hero, state: Boundary, request: SaveRequest) {
  const refuse = (reason: "busy" | "mirror" | "older" | "location") => ({ kind: "refused" as const, reason });
  if (!canSave(hero, state, request.kind)) return refuse("busy");
  if (card.length !== slotSize * 2) throw RangeError("Invalid card length");
  const out = new Uint8Array(card);
  const map = request.kind === "quick" ? request.spot.map : request.map;
  if (!Number.isInteger(map) || map < 0 || map > 65535) return refuse("location");
  const saved = Hero.read(hero.seal());
  if (request.kind === "quick") {
    const log = slot(card, 0),
      second = slot(card, slotSize);
    if (!log && second && !second.quick) return refuse("mirror");
    if (log && log.playTime > hero.playTime) return refuse("older");
    const { facing, x, y, z } = request.spot;
    if (
      !Number.isInteger(facing) ||
      facing < -32768 ||
      facing > 32767 ||
      [x, y, z].some((n) => (n | 0) !== n)
    )
      return refuse("location");
    saved.quick = true;
    saved.map = map;
    saved.setPosition(request.spot);
  } else {
    saved.quick = false;
    saved.returnMap = map;
  }
  // Save progress starts with slot 1 and writes only the payload, leaving
  // the two card prefixes and trailing unused storage independent.
  const payload = saved.seal().subarray(16, 0x6ff4);
  out.set(payload, slotSize + 16);
  if (request.kind === "church") out.set(payload, 16);
  return { kind: "saved" as const, slot: request.kind, card: out };
}
