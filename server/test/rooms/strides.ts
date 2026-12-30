import { readFileSync } from "node:fs";
import { join } from "node:path";
import { readProgram } from "@dqix/rom/program";
import { Rom, view } from "@dqix/rom/rom";
import { rules as readRules } from "@dqix/world/battle/tables";
import { readPlaces } from "@dqix/world/field/trip";
import { fields } from "@dqix/world/fields";
import { innEquipment } from "@dqix/world/inn";
import { required } from "@dqix/world/records";
import { openDatabase } from "../../src/accounts.ts";
import { Rooms, type SavedRoom } from "../../src/next/store.ts";
import { rules } from "./fixture.ts";

export function loadRules(path: string) {
  const bytes = readFileSync(path),
    rom = new Rom((i, n) => bytes.subarray(i, i + n));
  const data = readPlaces(rom);
  const lib = readRules(
    rom,
    new WebAssembly.Module(readFileSync(new URL("../../../world/build/rules.wasm", import.meta.url))),
    JSON.parse(readFileSync(new URL("../../../world/build/rules.json", import.meta.url), "utf8")),
  );
  const dir = required(process.env.DQIX_STORY_TRIAL);
  const field = fields(data, lib, {
    quests: view(readFileSync(join(dir, "orders.bin"))),
    controls: JSON.parse(readFileSync(join(dir, "controls.json"), "utf8")),
  });
  return {
    data,
    lib,
    loaded: { ...rules, equipment: innEquipment(readProgram(rom)), items: data.items, field },
  };
}

export function fingerprint(room: SavedRoom) {
  return Bun.SHA256.hash(
    JSON.stringify([
      room.revision,
      room.cursor,
      room.seats.map(({ hero, slot, ...s }) => [hero, Bun.SHA256.hash(slot, "hex"), s]),
    ]),
    "hex",
  );
}

if (import.meta.main) {
  const db = openDatabase(required(process.argv[2]));
  const { loaded } = loadRules(required(process.env.DQIX_ROM));
  let kill = false;
  class Fault extends Rooms {
    protected override write<T>(commit: () => T) {
      return super.write(() => {
        const result = commit();
        if (kill) process.kill(process.pid, "SIGKILL");
        return result;
      });
    }
  }
  const store = new Fault(db, loaded);
  let state = required(store.open("a"));
  const { revision } = state;
  if (process.argv[3]) {
    kill = process.argv[3] === "before";
    store.leave("a", { type: "leave", id: "exit", revision });
    process.kill(process.pid, "SIGKILL");
  }
  for (let i = 0; i < 59; i++) {
    const tick = 1973 + i * 34;
    if (i % 10 === 0)
      store.commit(
        revision,
        state.seats.map(({ hero }, seat) => ({
          hero,
          request: {
            type: "walk",
            revision,
            id: `move${i}`,
            steps: 10,
            direction: ((seat + i / 10) % 4) * 6434,
          },
        })),
        tick,
      );
    state = required(store.commit(revision, [], tick)).room;
  }
  // The client has seen this state. Die inside the next full checkpoint.
  const { writeFileSync } = await import("node:fs");
  writeFileSync(1, fingerprint(state));
  kill = true;
  store.commit(revision, [], 5000);
}
