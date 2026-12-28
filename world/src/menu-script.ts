import { type Call, enter, instruction, integer, type Machine, writeRef } from "./script.ts";

// RunMenuScript starts at most one queued entry per update. A new entry
// replaces a suspended one. Only the script's globals carry across entries.
export function menuCommands(file: DataView, state: Machine, entry?: number, query?: (id: number) => number) {
  if (entry !== undefined) {
    state.frames.length = 0;
    enter(file, state, entry);
  }
  const commands: Call[] = [];
  if (!state.frames.length) return commands;
  for (let budget = 100000; budget > 0; budget--) {
    const next = instruction(file, state);
    if (next === "return" || next === "wait") return commands;
    if (!next) continue;
    commands.push(next);
    // The menu reports status through the first argument by reference.
    const ref = next.args[0];
    if (query && ref?.tag === 3) writeRef(state, ref, integer(query(next.id)));
  }
  throw Error("Menu script did not yield");
}
