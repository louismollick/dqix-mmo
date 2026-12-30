import { type Rom, view } from "@dqix/rom/rom";
import { namedArchive } from "@dqix/rom/unfold";
import type { Member, WorldChart } from "@dqix/wire/menu";
import { commands } from "../game/bcfg.ts";
import { FlatChip } from "./flat.ts";
import { Fonts } from "./letters.ts";
import { Memory } from "./memory.ts";
import { pac } from "./panel.ts";

export function worldChart(rom: Rom, chart: WorldChart, leader: Member) {
  const memory = new Memory();
  const { second, palettes, spriteLists } = memory;
  const chip = new FlatChip(memory, second, new Fonts([]));
  const map = namedArchive(rom.file("data/pack_lv5/minimap.gp2"))("O00M0001.obg");
  const [, icons, colours] = pac(rom.file("data/ani/obj_mm_w.pac"));
  if (!map || !icons || !colours) throw Error("Missing world map");
  memory.write(0x04000304, Uint8Array.of(2, 2));
  second.registers.words.set([0x11310, 0, 0x0f000e01, 0x30002]);
  const size = view(map).getUint16(4, true) * 32;
  second.backgrounds.bytes.set(map.subarray(40, 40 + size), 32);
  const screen = view(map.subarray(40 + size));
  for (let i = 0; i < 768; i++) second.backgrounds.halves[0x3800 + i] = 1 + screen.getUint16(2 * i, true);
  palettes.bytes.set(map.subarray(8, 40), 1024);
  palettes.bytes.set(colours.subarray(40), 1536);
  palettes.halves[768 + 16 * (4 + leader.id) + 3] = leader.colour;
  second.sprites.bytes.set(icons.subarray(48));
  spriteLists.halves.fill(512);
  function marker(
    index: number,
    x: number,
    y: number,
    tile: number,
    bank: number,
    priority = 0,
    pulse = false,
  ) {
    spriteLists.halves.set(
      [(y & 255) | (pulse ? 1024 : 0), x & 511, tile | (priority << 10) | (bank << 12), 0],
      512 + index * 4,
    );
  }
  let index = 85;
  commands(rom.file("data/map/w_offset.bin"), (op, arg) => {
    if (op !== 103 || !arg(1)) return;
    if (chart.visited.includes(Math.trunc(arg(0) / 100))) {
      const town = arg(1) === 2;
      marker(
        index,
        Math.round(125 + arg(2)),
        Math.round(93 + arg(3)),
        town ? 350 : 351,
        8,
        town ? 0 : 1,
        town,
      );
    }
    index++;
  });
  if (chart.ship) marker(84, chart.ship.x - 4, chart.ship.y - 4, 352, 8);
  if (chart.leader) marker(68 + leader.id, chart.leader.x - 4, chart.leader.y - 4, 320, 4 + leader.id);
  return (weight: number) => {
    second.registers.words[20] = 0x340 | (weight << 16) | ((16 - weight) << 24);
    const picture = chip.draw();
    chip.prepareLetters();
    return picture;
  };
}
