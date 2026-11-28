import type { GuestCard, RoomPlayer } from "@dqix-mmo/protocol";
import type { DqixModule } from "../engine/engine";
import { ram } from "./ram";

const CARD_SIZE = 232;
const EVERY = 60; // frames
/** The Hero's treasure map list: count (u8), then 28-byte records. */
const MAP_COUNT = 0x020f98cc;
const MAP_LIST = 0x020f98ce;
const MAP_SIZE = 28;

/**
 * Canvassing: while the Hero is in the Quester's Rest, our guest card goes to
 * the Map room and everyone else's cards go into our game, which files them
 * as canvassed guests (they show up in the lounge with their message and
 * treasure map). The engine checks each card and refuses duplicates and our own.
 *
 * Call `tick` every frame from the game's frame hook.
 */
export class Canvassing {
  private readonly buf: number;
  private readonly offered = new Set<GuestCard>();

  constructor(private readonly m: DqixModule) {
    this.buf = m._malloc(CARD_SIZE);
  }

  tick(frame: number, players: Iterable<RoomPlayer>, send: (card: GuestCard) => void) {
    const m = this.m;
    if (frame % EVERY !== 0 || !m._dqix_in_questers_rest()) return;
    if (m._dqix_canvass_card(this.buf, shareableMap(m))) {
      send(toBase64(m.HEAPU8.subarray(this.buf, this.buf + CARD_SIZE)));
    }
    for (const p of players) {
      if (!p.card || this.offered.has(p.card)) continue;
      this.offered.add(p.card);
      const card = fromBase64(p.card);
      if (card.length !== CARD_SIZE) continue;
      m.HEAPU8.set(card, this.buf);
      m._dqix_canvass_inject(this.buf);
    }
  }
}

/**
 * Which treasure map we hand out: the first cleared one (only cleared maps
 * can be shared, as in the original), or -1 for none.
 * TODO: let the player pick, like Erinn asks in the original.
 */
function shareableMap(m: DqixModule): number {
  const r = ram(m);
  const n = Math.min(r.u8(MAP_COUNT), 99);
  for (let i = 0; i < n; i++) if ((r.u8(MAP_LIST + i * MAP_SIZE) & 7) === 4) return i;
  return -1;
}

const toBase64 = (b: Uint8Array) => btoa(String.fromCharCode(...b));
const fromBase64 = (s: string) => Uint8Array.from(atob(s), (c) => c.charCodeAt(0));
