import { latin1, type Rom, view } from "@dqix/rom/rom";
import { string } from "@dqix/rom/strings";
import { indexedArchive, unfold } from "@dqix/rom/unfold";
import { localized, rows } from "../tables.ts";
import { required } from "./types.ts";

export function guestDirectory(rom: Rom, main: { bytes: Uint8Array; base: number }) {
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
  return guests;
}
// Models are identified by their position in the player's archive. The
// field directory can name a different (roaming) model for the same species.
export function battleDirectory(rom: Rom) {
  const file = required(rom.paths.get("data/pack_lv5/enemy.gp2"));
  const directory = indexedArchive(rom.file(file));
  const rigs = new Map<number, { file: number; member: number; part: number }>();
  function catalog(language: number) {
    const bytes = localized(rom, "data/prm/mon_data", language, "nat"),
      table = view(bytes);
    const pool = 4 + 28 * (table.getUint16(0, true) & 4095);
    const species = new Map<number, { name: string; plural: string; path: string; grammar: number }>();
    for (let at = 4; at < pool; at += 28) {
      const text = (offset: number) => string(bytes, pool + table.getUint32(at + offset, true));
      species.set(table.getUint16(at + 8, true), {
        name: text(0),
        plural: text(20),
        path: `${text(4)}.mon`,
        grammar: table.getUint32(at + 24, true),
      });
    }
    return (monster: number) => {
      const { name, plural, path, grammar } = required(species.get(monster));
      let rig = rigs.get(monster);
      if (!rig) {
        const member = required(directory.index(path));
        const part = unfold(required(directory.open(path)))
          .flatMap((open) => open())
          .findIndex((p) => p.length >= 4 && view(p).getUint32(0, true) === 0x30444d42);
        if (part < 0) throw Error("Missing battle model");
        rig = { file, member, part };
        rigs.set(monster, rig);
      }
      return { name, plural, rig, grammar };
    };
  }
  const languages = new Map<number, ReturnType<typeof catalog>>();
  return (language: number, monster: number, letter: number) => {
    let read = languages.get(language);
    if (!read) {
      read = catalog(language);
      languages.set(language, read);
    }
    const { name, plural, rig, grammar } = read(monster);
    return { grammar, plural, name: letter ? `${name} ${String.fromCharCode(64 + letter)}` : name, rig };
  };
}
