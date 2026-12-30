import type { Rom } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { WINDOW_TILES } from "@dqix/wire/tiles";
import type { BattlePlayback } from "../game/battle/player.ts";
import { FieldWindowArt } from "./field-window.ts";
import { FlatChip } from "./flat.ts";
import type { GameFont } from "./fonts.ts";
import { Fonts } from "./letters.ts";
import { Memory } from "./memory.ts";
import { Panel, pac, tint } from "./panel.ts";

type Session = NonNullable<BattlePlayback["skills"]>;

// The main screen fades on either side of the change to two flat pages.
// The lower screen (battle backdrop and list) stays lit.
export function skillTransition(session: Session, tick: number) {
  const age = tick - session.start;
  const exit = tick - (session.end ?? Infinity);
  if (age < 0 || exit >= 28) return;
  if (exit >= 10) return { pages: false, fade: Math.min(0, -16 + 2 * Math.floor((exit - 12) / 2)) };
  if (session.ready === undefined) return { pages: false, fade: -Math.min(16, 1 + 2 * Math.floor(age / 2)) };
  return {
    pages: true,
    fade: exit >= 8 ? -16 : Math.max(-16, Math.min(0, -16 + 2 * Math.floor((tick - session.ready - 8) / 2))),
  };
}

export class BattleSkills {
  readonly #memory = new Memory();
  readonly #upper;
  readonly #lower;
  readonly #art;
  readonly #jobs;
  readonly #colours;
  readonly #question;
  constructor(rom: Rom, fonts: readonly GameFont[]) {
    const face = fonts[0];
    if (!face) throw Error("Missing allocation font");
    if (!fonts[1]) throw Error("Missing message font");
    this.#question = new Panel(rom, fonts[1], 1, "battle");
    this.#art = new FieldWindowArt(rom, face, true);
    const memory = this.#memory;
    const { main, second, palettes } = memory;
    const fontsForTiles = new Fonts(fonts);
    this.#upper = new FlatChip(memory, main, fontsForTiles);
    this.#lower = new FlatChip(memory, second, fontsForTiles);
    const [, paper] = pac(rom.file("data/ani/bg_skn.pac"));
    const [icons, iconInk] = pac(rom.file("data/ani/obj_sklup_i.pac"));
    const [tiles, ink, map] = pac(rom.file("data/ani/bg_btl3.pac"));
    const file = unfold(rom.file("data/ani/obj_bt3.gp2"))[0]?.()[0];
    const parts = file && pac(file);
    const arrows = parts?.find((b) => b[0] === 82 && b[1] === 71);
    const arrowInk = parts?.find((b) => b[0] === 82 && b[1] === 76);
    if (!paper || !icons || !iconInk || !tiles || !ink || !map || !arrows || !arrowInk)
      throw Error("Missing skill menu art");
    this.#jobs = rom.file(WINDOW_TILES);
    this.#colours = rom.file("data/bin/percol.bin");
    // Match the tile maps used by FieldWindowArt. Entries are on the
    // main chip during battle, with the point list on the second chip.
    memory.write(0x04000304, Uint8Array.of(2, 2));
    memory.spriteLists.halves.fill(512);
    main.registers.words[0] = 0x11110;
    main.registers.halves[4] = 0xf03;
    main.sprites.bytes.set(icons.subarray(48));
    palettes.bytes.set(iconInk.subarray(40), 512);
    palettes.bytes.set(paper.subarray(12));
    second.registers.words[0] = 0x11610;
    second.registers.halves[5] = 0x607;
    second.registers.halves[6] = 0x1e01;
    second.backgrounds.bytes.set(tiles.subarray(16), 0x4000);
    second.backgrounds.bytes.set(map.subarray(16), 0x3000);
    palettes.bytes.set(ink.subarray(12), 1024);
    second.sprites.bytes.set(arrows.subarray(48));
    palettes.bytes.set(arrowInk.subarray(40, 552), 1536);
  }

  draw(state: BattlePlayback, session: Session, tick: number, fade: number) {
    const { menu, previous, opened, end } = session;
    if (!menu) throw Error("Missing skill menu");
    const { panel, vocation } = menu;
    const rig = state.actors.find((a) => a.slot === panel.member)?.rig;
    const colour = rig && "look" in rig ? rig.look.colour : 0;
    const at = 36 + 76 * colour + 15 * 4;
    this.#memory.palettes.bytes.set(this.#colours.subarray(at, at + 2), 32 * panel.member + 26);
    this.#upper.speech = this.#art.skillPanel(panel);
    const upper = this.#upper.draw();
    this.#upper.prepareLetters();
    upper.fade = fade;
    const returning = !menu.confirm && previous?.confirm && tick < menu.tick + 2;
    const confirm = returning ? previous.confirm : menu.confirm;
    const confirmAge = confirm ? tick - (session.confirm ?? tick) : -Infinity;
    const switches = (session.pauses ?? 0) - Number(returning || (confirmAge >= 0 && confirmAge < 2));
    // The cursor advances every other tick. Opening a new window takes
    // two updates with no cursor, then reuses the previous phase.
    const clock = session.selectionTicks + 2 * Math.floor((tick - (opened ?? tick)) / 2) - 4 * (1 + switches);
    const phase = Math.floor(clock / 7) % 6;
    const allocation = menu.allocation;
    if (allocation && opened !== undefined && tick >= opened + 4 && (end === undefined || tick < end + 4)) {
      const age = tick - opened;
      const arrow =
        age >= 6 && tick >= (session.returned ?? 0) + 6 && confirmAge < 2 && tick < (end ?? Infinity) + 2
          ? {
              row:
                tick < menu.tick + 2
                  ? (previous?.allocation?.selected ?? allocation.selected)
                  : allocation.selected,
              phase,
            }
          : undefined;
      const page = this.#art.show({
        ...allocation,
        ...(arrow && { arrow }),
        ...(menu.confirm && { inactive: true }),
      });
      if (page.window)
        for (let y = 13; y < 24; y++)
          for (let x = 1; x < 16; x++) {
            const i = 0x7800 + y * 32 + x;
            page.window.halves[i] =
              confirmAge >= 4 && y >= 15 ? 0 : (y * 32 + x) | (confirmAge >= 2 ? 4096 : 0);
          }
      const sprites = page.sprites.map(({ list }) => ({
        list: Uint16Array.of(list[0] ?? 0, list[1] ?? 0, (list[2] ?? 0) | 0x7000),
      }));
      const tile = 16 + (40 + 4 * vocation) * 32;
      this.#memory.second.sprites.bytes.set(this.#jobs.subarray(tile, tile + 128), 0x2400);
      if (tick < (end ?? Infinity) + 2)
        sprites.push({ list: Uint16Array.of(107, 0x4000 + this.#art.vocationX, 0x400 + 288) });
      this.#lower.speech = { ...page, sprites };
    } else this.#lower.speech = undefined;
    const lower = this.#lower.draw();
    this.#lower.prepareLetters();
    const age = confirmAge;
    if (confirm && age >= 4 && tick < (end ?? Infinity) + 4) {
      const p = this.#question;
      p.clear(false);
      p.picture.front.set(lower.bareFront);
      p.picture.order.set(lower.order);
      p.picture.layers.set(lower.layers);
      p.picture.letters = [...lower.letters];
      const label = this.#art.skillMessages(panel.language);
      // Each tile under the choice window uses the inactive palette.
      // Its round corners leave part of the border below it visible.
      p.window(2, 120, 252, 70, 0x0c0c0c, (x, y, i) =>
        tint(this.#memory.palettes.halves[512 + i + (age >= 8 && x >= 200 && y >= 152 ? 16 : 0)] ?? 0),
      );
      p.text(12, 130, label(confirm.spend ? 1001 : 1000));
      if (age >= 8) {
        p.window(200, 152, 54, 38, 0x0c0c0c);
        p.text(212, 159, label(10));
        p.text(212, 175, label(11));
      }
      if (age >= 6 && tick < (end ?? Infinity) + 2) {
        const selected =
          tick < menu.tick + 2 && previous?.confirm ? previous.confirm.selected : confirm.selected;
        p.obj("data/ani/obj_bt3.gp2", 0, phase * 4, 7, 196, 158 + 16 * selected, 16, 16);
      }
      return { upper, lower: p.finish() };
    }
    return { upper, lower };
  }
}
