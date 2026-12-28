import { kerning, readFont } from "@dqix/rom/glyph";
import { readProgram } from "@dqix/rom/program";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { type Appearance, choices } from "@dqix/wire/messages";
import { type Hero, Member } from "./hero.ts";
import { register } from "./party.ts";
import { type FieldRandom, next } from "./random.ts";
import { type HeroRules, refreshStats } from "./stats.ts";

export function readCreator(rom: Rom, modules = readProgram(rom)) {
  const overlay = modules.find((m) => m.name === "ov009");
  if (!overlay) throw Error("Missing creator");
  const data = view(overlay.bytes),
    base = overlay.base;
  const glyphs = (face: string) =>
    readFont(rom.file(`data/pack_lv5/fi_${face}.bin`), rom.file(`data/pack_lv5/fd_${face}.bin`));
  const small = glyphs("s7"),
    saved = glyphs("me"),
    kern = kerning(rom.file("data/pack_lv5/fi_s7.bin"));
  const keys = rom.file("data/bin/keyboard_cm.bin"),
    layout = view(keys),
    pool = layout.getUint32(4, true);
  const names = new Map<number, { glyph: number; width: number }>();
  for (let i = 0; i < layout.getUint32(20, true); i++) {
    const row = 24 + 40 * i;
    if (layout.getInt32(row + 32, true)) continue;
    for (const offset of [20, 24]) {
      const value = layout.getInt32(row + offset, true);
      if (value < 0) continue;
      const at = pool + value,
        code = latin1(keys.subarray(at, keys.indexOf(0, at)));
      const id = small.findIndex((x) => x.code === code),
        key = small[id];
      if (key)
        names.set(id, {
          glyph: code === " " ? 255 : saved.findIndex((x) => x.code === code),
          width: key.width + 1,
        });
    }
  }
  function glyphsFor(ids: number[]) {
    if (!ids.length || ids.length > 8) return;
    const name = [];
    let width = -1;
    for (const [i, id] of ids.entries()) {
      const letter = names.get(id);
      if (!letter || letter.glyph <= 0 || letter.glyph > 255) return;
      const spacing = kern.get((ids[i - 1] ?? 255) + 256 * id) ?? 0;
      if (width + letter.width + (i === 7 ? spacing : 0) >= 48) return;
      width += spacing + letter.width;
      name.push(letter.glyph);
    }
    if (name.some((g) => g !== 255)) return name;
  }
  // Both models use the creator's item catalogue and the same body scales.
  const item = (address: number) => data.getInt16(address - base, true);
  function look(a: Appearance, job: number) {
    for (const key of Object.keys(choices) as (keyof Appearance)[]) {
      if (!Number.isInteger(a[key]) || a[key] < 0 || a[key] >= choices[key]) return;
    }
    const m = new Member(new Uint8Array(572));
    m.record[0] = 63;
    m.levels.fill(1);
    m.vocationEquipment.fill(-1);
    m.tactic = 5;
    const style = (n: number, first: number) => (n === 0 ? first : n <= first ? n - 1 : n);
    for (let i = 0; i < 10; i++) m.equipment[i] = item(0x0218aa40 + 2 * i);
    m.equipment[2] = 9020 + style(a.face, a.gender ? 1 : 4);
    m.equipment[3] = 9000 + style(a.hair, a.gender ? 6 : 0);
    const b = view(m.appearance);
    b.setUint8(20, a.gender + 2 * a.skin + 16 * a.eyes);
    b.setUint8(21, a.hairColour);
    b.setUint32(24, data.getUint32(0x0218aa70 - base + 4 * (a.gender * 5 + a.body), true), true);
    if (job) {
      const address = [0, 0x218ab78, 0x218ab94, 0x218ab7a, 0x218ab7c, 0x218ab98, 0x218ab7e][job];
      if (!address) return;
      m.equipment[7] = item(address);
      m.equipment[0] = item(0x0218ab80);
      m.equipment[1] = item(0x0218ab82);
      m.equipment[5] = item(0x0218ab92);
      b.setInt16(22, item(0x0218ab84), true);
    } else {
      m.record[1] = data.getUint8(0x0218a9b4 - base + a.eyes);
      m.equipment[0] = item(0x0218ab86);
      m.equipment[1] = item(0x0218ab8a);
      m.equipment[5] = item(0x0218ab8c);
      b.setInt16(22, item(0x0218ab8e), true);
    }
    return m;
  }
  return { look, glyphsFor };
}
type Creator = ReturnType<typeof readCreator>;
type Selection = Appearance & { name: number[] };
export function createHero(data: Creator, choice: Selection) {
  const name = data.glyphsFor(choice.name),
    m = data.look(choice, 0);
  if (!m || !name) return;
  m.nameGlyphs.set(name);
  m.setStat("hp", 1);
  m.setStat("maxHp", 1);
  return m;
}
export function createCompanion(
  h: Hero,
  data: Creator,
  rules: HeroRules,
  r: FieldRandom,
  choice: Selection & { job: number },
) {
  const job = choice.job;
  if (!Number.isInteger(job) || job < 1 || job > 6) return { kind: "refused" as const, reason: "vocation" };
  if (h.standbyCount >= 8 + h.extraStandbySlots || h.standbyCount + h.order.length >= 13)
    return { kind: "refused" as const, reason: "full" };
  const name = data.glyphsFor(choice.name),
    m = data.look(choice, job);
  if (!m || !name) return { kind: "refused" as const, reason: "choice" };
  m.nameGlyphs.set(name);
  m.record[1] = Math.min(15, Math.trunc(next(r) * 16));
  m.vocation = job;
  m.takenVocations.set(job);
  for (const s of rules.spells) if (s.job === job && s.level === 1) m.spells.set(s.id);
  refreshStats(m, rules);
  m.setStat("hp", m.stat("maxHp"));
  m.setStat("mp", m.stat("maxMp"));
  return { kind: "created" as const, standby: register(h, m) };
}
