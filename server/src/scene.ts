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

const offering = new Map([[0x5406, 4104]]);
const descent = new Map([
  [0x5457, 4105],
  [0x5458, 1100],
]);
const chains = { before, after, offering, descent };

// Only these chains have been checked against playing through the same events.
// Events can keep running briefly on the old map while changing locations.
export function event(c: Console) {
  const word = (at: number) => c.view.getUint32(at, true);
  const resources = word(STATE);
  if (!resources || resources > 0x023fc000) return 0;
  const task = word(resources + 0x3734);
  if (!task || task > 0x023ffff4 || !c.memory[task + 3]) return 0;
  return c.view.getUint16(task + 8, true);
}

function story(c: Console, step: number, subStep: number) {
  return (
    c.view.getUint32(STATE + 0x5cb0, true) === 1 &&
    c.view.getUint32(STATE + 0x5cb4, true) === step &&
    c.view.getUint32(STATE + 0x5cb8, true) === subStep
  );
}

export function opening(c: Console): Opening | undefined {
  if (c.memory[OVERLAY] !== 1 || c.receiveParty) return;
  const place = c.view.getUint16(PLACE, true);
  const id = event(c);
  // The player's yes/no prompt runs before this event starts.
  if (offering.get(id) === place && story(c, 1, 2)) return "offering";
  if (descent.get(id) === place && story(c, 2, 1)) return "descent";
  if (!story(c, 1, 1)) return;
  if (before.get(id) === place) return "before";
  if (after.get(id) === place) return "after";
}

/** Run the original event scripts on a private copy. Nothing reaches the
 * player or the journal unless the entire transition is safe to commit. */
export async function finishOpening(source: Console, stage: Opening, active: () => boolean) {
  if (opening(source) !== stage) return;
  const c = source.copy();
  const writes = c.saveWrites;
  const chain = chains[stage];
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
    if (stage === "before") {
      if (place === 1112 && c.memory[OVERLAY] === 0 && readVitals(c)?.battle) return c;
    } else if (!id && c.game.party_field_ready()) {
      if (stage === "after" && place === 4105) return c;
      if (stage === "offering" && place === 4104 && story(c, 2, 1)) return c;
      // The first landing changes GetStoryProgress, leaving chapter, step and substep alone.
      if (
        stage === "descent" &&
        place === 1100 &&
        story(c, 2, 1) &&
        c.view.getUint32(STATE + 0x5cbc, true) === 3
      )
        return c;
      return;
    }
  }
}
