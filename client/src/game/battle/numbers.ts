import { backwards } from "@dqix/rom/backwards";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { get } from "@dqix/wire/model/joints";
import type { Sprites } from "../../render/sprite.ts";
import { battleData } from "./lineup.ts";
import type { BattlePlayback } from "./player.ts";
import { archive } from "./stage.ts";

export function numberSprites(rom: Rom) {
  const start = 0x020e7830;
  const data = backwards(rom.read(rom.u32(0x20), rom.u32(0x2c)), start - rom.u32(0x28));
  const table = view(data);
  const offsets = view(battleData(rom, 0x021eeea4, 25));
  const files = new Map(
    Array.from(archive(rom.file("data/bin/btarc.nsarc")), ({ name, open }) => [name, open]),
  );
  const images = Array.from({ length: 10 }, (_, i) => {
    const at = table.getUint32(20 + 8 * i, true) - start;
    const name = latin1(data.subarray(at, data.indexOf(0, at)));
    const file = files.get(name)?.()[0];
    if (!file) throw Error("Missing battle number sprite");
    return { name, file };
  });

  return (
    sprites: Sprites,
    popup: BattlePlayback["popups"][number],
    head: { x: number; y: number },
    tick: number,
  ) => {
    const updates = Math.floor((tick - popup.tick - 1) / 2);
    const left = 37 - updates;
    if (left >= 35 || left <= 5 || popup.value <= 0) return;
    const alpha = left < 10 ? (left - 5) * 7 : 31;
    const { style, index } = popup;
    const offset = (at: number) => (style < 2 && index < 6 ? offsets.getInt32(at + 4 * index, true) : 0);
    const x = Math.max(16, Math.min(240, head.x + offset(0) + (popup.offset?.x ?? 0)));
    const y = Math.max(16, Math.min(176, head.y + offset(24) + (popup.offset?.y ?? 0) - 20));
    const digits = String(popup.value);
    const digit = get(images, style);
    // Digits pop from left to right, with the rightmost nearest the camera.
    for (let i = digits.length - 1; i >= 0; i--) {
      const age = 34 - left - 3 * i;
      if (age < 0) continue;
      const boost = age < 5 ? table.getInt32(4 * age, true) : 0;
      const scale = 4096 + boost;
      const center = x - 4 * digits.length + 8 * i;
      sprites.draw(
        digit.name,
        digit.file,
        center - (4 * boost) / 4096,
        y - 8 - (8 * boost) / 4096,
        digits.length - i + (5 * boost) / 4096,
        62,
        alpha,
        0x7fff,
        scale,
        Number(digits[i]),
      );
    }
    // The frame settles on a damped spring, starting before it becomes visible.
    let scale = 0x1333,
      velocity = 0x358 - 37;
    for (let i = 0; i < updates; i++) {
      scale += velocity;
      velocity = Math.trunc((velocity + ((4096 - scale) >> 1)) * 0.8);
    }
    const frame = get(images, style + 5);
    sprites.draw(
      frame.name,
      frame.file,
      x - Math.trunc((16 * scale) / 4096),
      y - Math.trunc((8 * scale) / 4096) - 8,
      0,
      62,
      alpha,
      0x7fff,
      scale,
    );
  };
}
