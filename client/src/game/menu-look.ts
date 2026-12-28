import type { Rom } from "@dqix/rom/rom";
import type { Look } from "@dqix/wire/appearance";
import type { Member, Piece } from "@dqix/wire/menu";
import type { DisplayGhost } from "@dqix/wire/stream";
import { Appearances } from "./appearance.ts";
import { portrait } from "./portrait.ts";

export class MenuLooks {
  #cache = new Map<string, DisplayGhost>();
  #appearances: Appearances | undefined;
  #member: number | undefined;
  angle = 0;
  #target = 0;
  #last = 0;
  rotate(step: number) {
    this.#target -= (step * Math.PI) / 16;
  }
  turn(now: number, held: number) {
    const elapsed = Math.max(0, Math.min(50, now - this.#last));
    this.#last = now;
    const distance = (elapsed * Math.PI) / 960;
    if (held) this.#target -= (held & 512 ? -1 : 1) * distance;
    if (this.angle === this.#target) return false;
    this.angle += Math.max(-distance, Math.min(distance, this.#target - this.angle));
    return true;
  }
  constructor(private rom: Rom) {}
  show(m: Member, piece: Piece) {
    if (m.id !== this.#member) this.angle = this.#target = 0;
    this.#member = m.id;
    const worn: Look["worn"] = {};
    for (const { slot, item } of m.equipment) if (item !== null && slot !== "accessory") worn[slot] = item;
    if (piece) worn[piece.slot] = piece.item;
    const look = { ...m.appearance, worn };
    const key = JSON.stringify(look);
    const cached = this.#cache.get(key);
    if (cached) return cached;
    this.#appearances ??= new Appearances(this.rom);
    const drawing = portrait(this.#appearances.resolve(look));
    if (this.#cache.size >= 32) this.#cache.delete(this.#cache.keys().next().value ?? "");
    this.#cache.set(key, drawing);
    return drawing;
  }
}
