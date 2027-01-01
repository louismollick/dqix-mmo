import { required } from "./records.ts";
import { type Call, type Machine, numberOf, type Value } from "./script.ts";
import type { Participant, Stage } from "./stage.ts";

// Script addresses and references are private. Capture participants and values
// when the cue occurs, before a later command can rebind a slot.
export type Cue = {
  command: number;
  participants: (Participant & { slot: number })[];
  args: (number | string)[];
};
export function cue(file: DataView, s: Stage & Machine, call: Call): Cue {
  const { id, args } = call;
  function resolve(value: Value) {
    if (value.tag === 3) {
      const ref = value.bits;
      value = required(ref < 0 ? s.globals[-ref - 1] : s.frames.at(-1)?.locals[ref]);
    }
    if (value.tag !== 2) return numberOf(value);
    return eventString(file, value.bits);
  }
  const participants: Cue["participants"] = [];
  function participant(index: number) {
    const slot = required(args[index]).bits;
    const p = s.actors[slot] ?? s.slots[slot];
    if (p) participants.push({ slot, kind: p.kind, npc: p.npc, object: p.object });
  }
  if (id === 566) {
    const kind = required(args[0]).bits;
    participant(kind >= 2 && kind <= 7 ? 2 : 1);
  }
  if ((id >= 205 && id <= 227 && id !== 212) || [232, 235, 236, 238, 239, 240, 556, 570, 571].includes(id)) {
    participant(0);
    if (id === 221 || id === 235 || id === 239) participant(1);
  }
  return { command: id, participants, args: args.map(resolve) };
}

export function eventString(file: DataView, offset: number) {
  let name = "";
  for (let at = file.getInt32(8, true) + offset; at < file.byteLength; at++) {
    const byte = file.getUint8(at);
    if (!byte) return name;
    name += String.fromCharCode(byte);
  }
  throw Error("Invalid event string");
}
