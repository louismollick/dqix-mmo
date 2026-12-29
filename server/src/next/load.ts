import { readFileSync } from "node:fs";
import { join } from "node:path";
import { readProgram } from "@dqix/rom/program";
import { Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { ArtIndex } from "@dqix/wire/art";
import { rules } from "@dqix/world/battle/tables";
import { readField } from "@dqix/world/field";
import { commands } from "@dqix/world/field/archive";
import { reduce } from "@dqix/world/field/map";
import { readPlaces } from "@dqix/world/field/trip";
import { fields } from "@dqix/world/fields";
import { innEquipment } from "@dqix/world/inn";
import { readVocations } from "@dqix/world/progression";
import { required } from "@dqix/world/records";
import { readAbbey } from "@dqix/world/vocations";
import type { RoomRules } from "./store.ts";
import { messageFont } from "./talk.ts";

export function loadWorld(path: string, story: string) {
  const bytes = readFileSync(path);
  const rom = new Rom((start, length) => bytes.subarray(start, start + length));
  const modules = readProgram(rom);
  const overlay = required(modules.find((m) => m.name === "ov017"));
  const at = 0x021d64a0 - overlay.base;
  const icons = overlay.bytes.slice(at, at + 16);
  // RunMapListScript writes the home orbit angle used by both the
  // follow camera and camera-relative walking, including indoor maps.
  const steering = new Map<number, number>();
  for (const row of commands(required(unfold(rom.file("data/map/maplist9.bin"))[0]?.()[0])))
    if (row.op === 103) steering.set(row.number(0), reduce(row.fixed(13)));
  const places = { ...readPlaces(rom, modules), steering, icons };
  const build = new URL("../../../world/build/", import.meta.url);
  const battle = rules(
    rom,
    new WebAssembly.Module(readFileSync(new URL("rules.wasm", build))),
    JSON.parse(readFileSync(new URL("rules.json", build), "utf8")),
  );
  const field = fields(places, battle, {
    quests: view(readFileSync(join(story, "orders.bin"))),
    controls: JSON.parse(readFileSync(join(story, "controls.json"), "utf8")),
  });
  const font = messageFont(rom);
  const letters = font.glyphs.map((g) => g.code);
  const room: RoomRules = {
    field,
    letters,
    items: places.items,
    equipment: innEquipment(modules),
    // The test-only rooms without a Trip use this default. In play the
    // current service selects its own merchant.
    shop: required(field.desks?.shops.values().next().value),
  };
  return {
    room,
    font,
    places,
    battle,
    actions: readField(rom, battle.hero),
    trees: readVocations(rom),
    abbey: readAbbey(rom, modules),
    art: new ArtIndex(rom),
  };
}
export type World = ReturnType<typeof loadWorld>;
