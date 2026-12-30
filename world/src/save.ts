import { Hero, slotSize } from "./hero.ts";
import type { Scene } from "./story.ts";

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
type RoomState = {
  masks: Hero["roomMasks"];
  nearest: { id: number; point: NonNullable<Hero["nearestNpcPosition"]> } | null;
};
type SaveRequest =
  | { kind: "church"; map: number }
  | { kind: "quick"; spot: Spot; room?: RoomState; writer?: "portable" | "menu" }
  | { kind: "alchemy" };
export type SaveState = {
  map: number | null;
  scene: Scene;
  fight: boolean;
  visit: "solo" | "joining" | "host" | "guest";
  controlled: boolean;
  visible: number;
};

// A church writes the owner's log even during a Visit. A portable return
// needs a settled solo field with every active companion on the map.
export function canSave(hero: Hero, state: SaveState, kind: SaveRequest["kind"]) {
  const { map, scene, fight, visit, controlled, visible } = state;
  if (map === null || !Number.isInteger(map) || map < 1 || map > 65535 || fight || visit === "joining")
    return false;
  if (kind !== "quick") return scene.type === "service" && scene.name === kind;
  return (
    scene.type === "field" &&
    controlled &&
    visit === "solo" &&
    visible === hero.order.length &&
    visible + hero.standbyCount <= 13
  );
}
export function exportCard(card: Uint8Array, hero: Hero, state: SaveState, request: SaveRequest) {
  if (!canSave(hero, state, request.kind)) return { kind: "refused", reason: "busy" } as const;
  return writeCard(card, hero, state.map, request);
}

// Event option 0xa uses the same fixed return point as the alchemy counter.
export function scriptCard(card: Uint8Array, log: string) {
  const result = writeCard(card, Hero.read(Buffer.from(log, "base64")), null, { kind: "alchemy" });
  if (result.kind !== "saved") throw Error("Invalid event save");
  return result.card;
}

function writeCard(card: Uint8Array, hero: Hero, current: number | null, request: SaveRequest) {
  const refuse = (reason: "mirror" | "older" | "location") => ({ kind: "refused" as const, reason });
  if (card.length !== slotSize * 2) throw RangeError("Invalid card length");
  const out = new Uint8Array(card);
  // Save option 8 forces the local alchemy counter's return map.
  const map = request.kind === "quick" ? request.spot.map : request.kind === "alchemy" ? 0x6d : request.map;
  if (!Number.isInteger(map) || map < 0 || map > 65535) return refuse("location");
  const saved = Hero.read(hero.seal());
  if (request.kind === "quick") {
    const log = slot(card, 0),
      second = slot(card, slotSize);
    if (!log && (card[21] === 1 || (second && !second.quick))) return refuse("mirror");
    if (map !== current) return refuse("location");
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
    if (request.room) {
      const { masks, nearest } = request.room;
      saved.roomMasks = masks;
      if (nearest) saved.setNearestNpc(nearest.id, nearest.point);
      else saved.clearNearestNpc();
    }
  } else {
    saved.keepQuickReturn(card.subarray(slotSize));
    saved.quick = false;
    saved.returnMap = map;
  }
  // The card retains the selected map only when resuming inside a grotto.
  if (map < 40001 || map > 41505) {
    const maps = saved.treasureMaps;
    for (let i = 0; i < Math.min(99, maps[0] ?? 0); i++) {
      const offset = 2 + i * 28;
      maps[offset] = (maps[offset] ?? 0) & ~32;
    }
  }
  // The portable writer changes only the body. UpdateSaveProgress reads
  // 0x6fe4 bytes into scratch, then writes that length starting 16 bytes
  // later. In the field the extra 16 bytes after scratch are zero.
  const body = saved.seal().subarray(16, 0x6fe4);
  out.set(body, slotSize + 16);
  if (request.kind !== "quick") {
    out.set(body, 16);
    out.fill(0, 0x6fe4, 0x6ff4);
  }
  if (request.kind !== "quick" || request.writer === "menu")
    out.fill(0, slotSize + 0x6fe4, slotSize + 0x6ff4);
  return {
    kind: "saved" as const,
    slot: request.kind === "alchemy" ? ("church" as const) : request.kind,
    card: out,
  };
}
