import { latin1, type Rom, view } from "@dqix/rom/rom";
import { get } from "@dqix/wire/model/joints";
import type { Sprites } from "../../render/sprite.ts";
import { battleData } from "./lineup.ts";
import type { BattlePlayback } from "./player.ts";
import { archive } from "./stage.ts";

// Localized labels, decimal separators and offsets all come from the overlay.
export function chainSprites(rom: Rom) {
  const data = battleData(rom, 0x021836d0);
  const positions = view(data);
  const suffix = latin1(data.subarray(0x2184184 - 0x21836d0, 0x218420e - 0x21836d0))
    .split("\0")
    .filter(Boolean);
  const at = 0x218420e - 0x21836d0;
  const format = latin1(data.subarray(at, data.indexOf(0, at)));
  const files = new Map(
    Array.from(archive(rom.file("data/bin/btarc.nsarc")), ({ name, open }) => [name, open]),
  );
  const labels = suffix.map((part) => {
    const name = format.replace("%s", part);
    const file = files.get(name)?.()[0];
    if (!file) throw Error("Missing combo sprite");
    return { name, file };
  });
  return (sprites: Sprites, chain: NonNullable<BattlePlayback["chain"]>, language: number, tick: number) => {
    const { level, previous, hide } = chain;
    const age = Math.floor((tick - chain.tick - 1) / 2);
    const leaving = hide === undefined ? 0 : Math.max(0, Math.floor((tick - hide - 1) / 2));
    if (age < 0 || leaving >= 5) return;
    const draw = (index: number, x: number, y: number, z: number, alpha = 31) => {
      const { name, file } = get(labels, index);
      sprites.draw(name, file, x, y, z, index < 3 ? 62 : 0, alpha);
    };
    const x = (index: number) => positions.getInt8(5 + index * 2);
    const y = (index: number) => positions.getInt8(6 + index * 2);
    const exit = Math.trunc(64 * (leaving / 5) ** 2);
    const slide = (n: number) => Math.trunc(-64 * (Math.max(0, 6 - n) / 6) ** 2);
    const left = (level === 1 ? slide(age) : 0) - exit;
    const digit = (level === 1 ? slide(age) : Math.trunc(slide(age) / 4)) - exit;
    const double = (level === 3 && age >= 6) || previous === 3;
    const bounce = Math.max(0, 3 - Math.abs(5 - age));
    const label = 10 + 3 * (language - 1);
    draw(3, left + 2, 31, 15);
    draw(level - 1, digit + 11, 8, 14);
    const crossfade = level > 1 && previous > 0 && age < 6;
    if (crossfade) draw(previous - 1, left + 11, 8, 13, Math.trunc(((6 - age) * 31) / 6));
    draw(label + (double ? 2 : 1), left + 28, 20 - bounce, crossfade ? 12 : 13);
    if (language === 5) {
      const index = double ? 28 : 27;
      draw(index - 2, left + x(index), y(index) - bounce, crossfade ? 11 : 12);
    }
    if (level > 1 || age > 5) {
      const base = positions.getUint8(language - 1);
      const offset = slide(age - 5) - exit;
      const number = base + (level === 3 ? 6 : 5);
      draw(label, offset + 3, 33, 1);
      draw(4, offset + x(base + 4), y(base + 4), 0);
      draw(level === 3 ? 9 : level + (language === 1 ? 4 : 6), offset + x(number), y(number), -1);
    }
  };
}
