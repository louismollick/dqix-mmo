import type { Opening } from "@dqix/wire/messages";
import type { Console } from "./console.ts";
import { readVitals } from "./vitals.ts";

const STATE = 0x020f33d8;
const PLACE = 0x020fb3f0;
const OVERLAY = 0x01ffd364;

const before = new Map([
  [0x53fc, 1112],
  [0x5403, 1112],
]);
const after = new Map([
  [0x5410, 20101],
  [0x5411, 4100],
  [0x5412, 4101],
  [0x545c, 4105],
]);

// Only these chains have been checked from Hero creation to the first field.
// Events can keep running briefly on the old map while changing locations.
function event(c: Console) {
  const word = (at: number) => c.view.getUint32(at, true);
  const resources = word(STATE);
  if (!resources || resources > 0x023fc000) return 0;
  const task = word(resources + 0x3734);
  if (!task || task > 0x023ffff4 || !c.memory[task + 3]) return 0;
  return c.view.getUint16(task + 8, true);
}

export function opening(c: Console): Opening | undefined {
  if (c.memory[OVERLAY] !== 1 || c.receiveParty) return;
  for (const offset of [0x5cb0, 0x5cb4, 0x5cb8]) if (c.view.getUint32(STATE + offset, true) !== 1) return;
  const place = c.view.getUint16(PLACE, true);
  const id = event(c);
  if (before.get(id) === place) return "before";
  if (after.get(id) === place) return "after";
}

/** Run the original event scripts on a private copy. Nothing reaches the
 * player or the journal unless the entire transition is safe to commit. */
export async function finishOpening(source: Console, stage: Opening, active: () => boolean) {
  if (opening(source) !== stage) return;
  const c = source.copy();
  const writes = c.saveWrites;
  const chain = stage === "before" ? before : after;
  for (let i = 0; i < 12000; i++) {
    if (i % 32 === 0) {
      await new Promise<void>((resolve) => setImmediate(resolve));
      if (!active()) return;
    }
    c.frame({ buttons: 0 }, true);
    if (c.saveWrites !== writes) return;
    const message = c.view.getUint32(0x0210781c, true);
    if (message && c.view.getUint32(message + 0x9a0, true) === 6) return; // a choice
    const id = event(c);
    if (id && !chain.has(id)) return;
    const place = c.view.getUint16(PLACE, true);
    if (
      stage === "before"
        ? place === 1112 && c.memory[OVERLAY] === 0 && readVitals(c)?.battle
        : place === 4105 && !id && c.game.party_field_ready()
    )
      return c;
  }
}
