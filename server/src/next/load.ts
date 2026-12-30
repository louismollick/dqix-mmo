import { readFileSync } from "node:fs";
import { join } from "node:path";
import { isDeepStrictEqual } from "node:util";
import { readProgram } from "@dqix/rom/program";
import { latin1, Rom, view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import { ArtIndex } from "@dqix/wire/art";
import { rules } from "@dqix/world/battle/tables";
import { readControls } from "@dqix/world/dialogue";
import { readField } from "@dqix/world/field";
import { commands } from "@dqix/world/field/archive";
import { reduce } from "@dqix/world/field/map";
import { fields } from "@dqix/world/fields";
import { innEquipment } from "@dqix/world/inn";
import { itemFile } from "@dqix/world/items";
import { readOpening } from "@dqix/world/opening";
import { readVocations } from "@dqix/world/progression";
import { required } from "@dqix/world/records";
import { readStarters } from "@dqix/world/starting";
import { localized, rows } from "@dqix/world/tables";
import { readTricks } from "@dqix/world/tricks";
import { readAbbey } from "@dqix/world/vocations";
import { germanNouns } from "./battle-lines.ts";
import { battleDirectory } from "./encounter.ts";
import type { RoomRules } from "./store.ts";
import { messageFont } from "./talk.ts";

// Read the manuals once. Holding one changes the skill lists without
// permanently granting a skill to the character.
function menuTables(rom: Rom, main: { bytes: Uint8Array; base: number }) {
  const file = itemFile(rom),
    manuals = new Map<number, number>();
  for (let i = 0; i < file.getUint16(0, true); i++) {
    const row = 12 + 32 * i,
      id = file.getUint16(row + 24, true);
    if (id >= 0x56f9 && id <= 0x5712) manuals.set(file.getUint16(row + 20, true), id);
  }
  const palette = view(rom.file("data/bin/percol.bin"));
  return {
    manuals,
    colour: (id: number) => palette.getUint16(36 + 76 * id + 15 * 4, true),
    zone: (i: number) => view(main.bytes).getInt8(0x020e6ddc - main.base + i),
    trick: view(main.bytes).getInt16(0x020e87c0 - main.base + 46, true),
  };
}

// Only the action clock is needed. The worker already owns the icon art.
function promptDurations(rom: Rom) {
  const files = unfold(rom.file("data/bin/icon.nsarc"));
  const durations = new Map<number, number[]>();
  return (icon: number) => {
    const index = icon === 2 ? 18 : icon === 3 ? 22 : icon === 15 ? 20 : icon === 16 ? 19 : 21;
    const saved = durations.get(index);
    if (saved) return saved;
    const v = view(required(files[index]?.()[0]));
    let at = 4;
    function word() {
      at += 4;
      return v.getUint32(at - 4, true);
    }
    const divisor = v.getUint16(2, true) === 3 ? 2 : 1;
    for (let n = v.getUint16(0, true); n; n--) {
      at += 4;
      for (let piece = word(); piece; piece--) {
        const w = v.getUint16(at + 4, true),
          h = v.getUint16(at + 6, true);
        at += 8 + ((8 << w) * (8 << h)) / divisor;
      }
    }
    const colours = word();
    at += 2 * colours + 30;
    const actions = word();
    at += 30 * actions;
    const first = word();
    at += 12 * first;
    const count = word();
    at += 4 * count;
    const ticks = Array.from({ length: count }, word);
    durations.set(index, ticks);
    return ticks;
  };
}
export function loadWorld(path: string, story?: string) {
  const bytes = readFileSync(path);
  const rom = new Rom((start, length) => bytes.subarray(start, start + length));
  const modules = readProgram(rom);
  const main = required(modules.find((m) => m.name === "main"));
  // The guest table pairs each story actor id with a character model.
  const guestPath = 0x020f22e0 - main.base;
  const table = latin1(main.bytes.subarray(guestPath, main.bytes.indexOf(0, guestPath)));
  const guests = new Map<number, { file: number; member: number; part: number }>();
  for (const row of rows(localized(rom, table.slice(0, -4), 1))) {
    if (row.args.length !== 19) continue;
    const file = rom.paths.get(`data/chara_sub/s${String(row.arg(1)).padStart(3, "0")}f.chr`);
    if (file === undefined) continue;
    for (const [member, open] of unfold(rom.file(file)).entries()) {
      const part = open().findIndex((p) => p.length >= 4 && view(p).getUint32(0, true) === 0x30444d42);
      if (part >= 0) {
        guests.set(row.arg(0), { file, member, part });
        break;
      }
    }
  }
  const overlay = required(modules.find((m) => m.name === "ov017"));
  const allocation = required(modules.find((m) => m.name === "ov013"));
  const skillIcons = allocation.bytes.subarray(0x02187dc8 - allocation.base);
  const combat = required(modules.find((m) => m.name === "ov000"));
  // PlacePartyInFormation and its monster counterpart index by group size.
  const cells = combat.bytes.subarray(0x02183108 - combat.base, 0x02183158 - combat.base);
  const at = 0x021d64a0 - overlay.base;
  const icons = overlay.bytes.slice(at, at + 16);
  // RunMapListScript writes the home orbit angle used by both the
  // follow camera and camera-relative walking, including indoor maps.
  const steering = new Map<number, number>();
  for (const row of commands(required(unfold(rom.file("data/map/maplist9.bin"))[0]?.()[0])))
    if (row.op === 103) steering.set(row.number(0), reduce(row.fixed(13)));
  const initial = readOpening(rom, 1, modules);
  const minimap = namedArchive(rom.file("data/pack_lv5/minimap.gp2"));
  const places = { minimap, ...initial.places, steering, icons, promptDurations: promptDurations(rom) };
  const build = new URL("../../../world/build/", import.meta.url);
  const battle = rules(
    rom,
    new WebAssembly.Module(readFileSync(new URL("rules.wasm", build))),
    JSON.parse(readFileSync(new URL("rules.json", build), "utf8")),
  );
  const orders = rom.file("data/scenario/questorder3.bin");
  const controls = readControls(main);
  // Only comparison runs supply the independent recordings.
  if (
    story &&
    (Buffer.compare(orders, readFileSync(join(story, "orders.bin"))) ||
      !isDeepStrictEqual(controls, JSON.parse(readFileSync(join(story, "controls.json"), "utf8"))))
  )
    throw Error("Story tables differ from the recording");
  const field = fields(places, battle, { quests: view(orders), controls });
  const outline = required(modules.find((m) => m.name === "ov004"));
  const storyFlags = Array.from({ length: 7 }, (_, i) =>
    view(outline.bytes).getInt32(0x02170138 - outline.base + 4 * i, true),
  );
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
  const openings = new Map([[1, initial]]);
  return {
    opening(language: number) {
      let data = openings.get(language);
      if (!data) {
        data = { ...initial, starters: readStarters(rom, language, modules) };
        openings.set(language, data);
      }
      return data;
    },
    room,
    guests,
    enemies: battleDirectory(rom),
    germanNoun: germanNouns(main),
    cells,
    font,
    places,
    battle,
    menu: menuTables(rom, main),
    storyFlags,
    trickOrder: readTricks(rom, modules),
    actions: readField(rom, battle.hero),
    trees: readVocations(rom, modules),
    skillIcons: skillIcons.slice(
      0,
      skillIcons.findIndex((id) => id >= 128),
    ),
    abbey: readAbbey(rom, modules),
    art: new ArtIndex(rom),
  };
}
export type World = ReturnType<typeof loadWorld>;
