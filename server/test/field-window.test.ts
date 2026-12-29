import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { ArtReader } from "@dqix/wire/art";
import { GLYPH, SKY, WINDOW } from "@dqix/wire/commands";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { type Textures, textureGlyph } from "@dqix/wire/textures";
import { FieldWindowArt, recordRows } from "../../client/src/render/field-window.ts";
import { FlatChip } from "../../client/src/render/flat.ts";
import { readGlyphs } from "../../client/src/render/fonts.ts";
import { Fonts } from "../../client/src/render/letters.ts";
import { Memory } from "../../client/src/render/memory.ts";
import { SpeechArt } from "../../client/src/render/speech.ts";
import { BUTTONS, loadProgram } from "../src/console.ts";
import { Conversation } from "../src/dialogue.ts";
import { readList } from "../src/lists.ts";
import { openMenu, readMenu, submitMenu } from "../src/menu.ts";
import { shownBy } from "../src/picture.ts";
import { field, hold } from "./encounter.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;

// Compare the drawn windows with texture slots resolved to characters.
function questionCommands(drawing: Uint32Array, textures: Textures) {
  const out: number[] = [];
  for (let i = 0; i < drawing.length; ) {
    const op = drawing[i] ?? 0;
    const end = i + (op >>> 8) + 1;
    if (op === SKY) break;
    if (op === WINDOW || out.length) {
      const command = drawing.slice(i, end);
      if (op === GLYPH) {
        const letter = textureGlyph(textures, command[4] ?? 0);
        if (!letter) throw Error("Missing message letter");
        command[4] = letter.glyph + 256 * letter.font + 1024 * letter.style;
      }
      out.push(...command);
    }
    i = end;
  }
  return out;
}

test
  .skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)
  .each(["volume", "skills", "allocation", "maps", "records", "colour", "tricks"] as const)(
  "%s redraws locally through cursor movement, changes and Back",
  (page) => {
    const program = loadProgram(DQIX_ROM);
    const { rom } = program;
    const fonts = ["s7", "me"].map((file) => ({
      family: "Test",
      weight: 600,
      glyphs: readGlyphs(rom.file(`data/pack_lv5/fi_${file}.bin`), rom.file(`data/pack_lv5/fd_${file}.bin`)),
    }));
    const face = fonts[0];
    if (!face || !fonts[1]) throw Error("Missing fonts");
    const art = new FieldWindowArt(rom, face);
    const speech = new SpeechArt(rom, fonts[1]);
    for (const language of [1, 2, 3, 4, 5] as const) {
      const c = field(program, readFileSync(DQIX_BASE_SAVE), language);
      hold(c, 60);
      c.frame(openMenu);
      for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) hold(c, 1);
      if (page === "colour") {
        const member = readMenu(c)?.members.find((m) => m.selectable);
        if (!member) throw Error("Missing member");
        c.frame(submitMenu({ kind: "nativeColour", member: member.id }));
      } else c.frame(submitMenu({ kind: "nativePage", page: page === "allocation" ? "skills" : page }));
      hold(c, page === "allocation" ? 45 : page === "maps" || page === "records" ? 114 : 36);
      if (page === "allocation") {
        hold(c, 1, BUTTONS.a);
        hold(c, 92);
      }
      function display(local: boolean) {
        const encoder = new Encoder(program.art);
        const decoder = new Decoder(new ArtReader(rom));
        const memory = new Memory();
        const face = new Fonts(fonts);
        const main = new FlatChip(memory, memory.main, face);
        const second = new FlatChip(memory, memory.second, face);
        const conversation = new Conversation("Test");
        return (confirm: boolean) => {
          const list = readList(c, "test")?.list;
          const dialogue = confirm ? conversation.show(c, memory.now + 1) : undefined;
          const shown = shownBy(c, ++memory.now, undefined, local ? { dialogue, list } : undefined);
          delete shown.hold;
          const update = decoder.decode(encoder.encode(shown, [], 0));
          for (const m of update.memory) memory.write(m.address, m.data, m.paint);
          if (update.fieldWindow && "records" in update.fieldWindow) {
            expect(
              shown.covers?.some((s) => s.objects && s.at === 0x07000000 && s.size === 40 * 8),
            ).toBeTrue();
          } else if (update.fieldWindow && "colour" in update.fieldWindow) {
            expect(
              memory.main.backgrounds.bytes.subarray(0x8000 + 336 * 32, 0x8000 + 706 * 32).some(Boolean),
            ).toBeFalse();
            expect(memory.palettes.halves[0x31e / 2]).toBe(0);
          } else if (update.fieldWindow) {
            expect(Bun.deepEquals(art.list(update.fieldWindow), list)).toBeTrue();
            const windows =
              shown.covers?.filter((s) => s.at >= 0x6000000 && s.at < 0x600f000 && s.size >= 32 * 32) ?? [];
            const panes =
              "members" in update.fieldWindow || ("skills" in update.fieldWindow && update.fieldWindow.status)
                ? 2
                : 1;
            expect(windows.length).toBeGreaterThanOrEqual(panes);
            for (const window of windows) {
              const offset = window.at - 0x6000000;
              expect(
                memory.main.backgrounds.bytes.subarray(offset, offset + window.size).some(Boolean),
              ).toBeFalse();
            }
          }
          const canvas = update.fieldWindow ? art.show(update.fieldWindow) : undefined;
          main.speech = canvas;
          let question: number[] = [];
          if (confirm && page === "maps") {
            expect(dialogue?.layer).toBe("world");
          } else if (confirm) {
            const q = update.scene.skillQuestion;
            if (local) {
              expect(q?.choices).toBeDefined();
              expect(questionCommands(update.drawing, update.textures)).toHaveLength(0);
              const textures = speech.field(undefined, update.textures, q);
              question = questionCommands(speech.commands(false), textures);
              if (speech.choiceArrow && canvas) {
                main.speech = { ...canvas, sprites: [speech.choiceArrow] };
              }
            } else question = questionCommands(update.drawing, update.textures);
          }
          const picture = main.draw();
          main.prepareLetters();
          const panel = update.scene.skillPanel;
          if (panel) {
            expect(memory.second.backgrounds.bytes.subarray(0, 0x6000).some(Boolean)).toBeFalse();
          }
          const map = update.scene.mapDetail;
          if (local && update.fieldWindow && "maps" in update.fieldWindow) {
            expect(map?.treasure.length).toBe(3);
            expect(memory.second.sprites.bytes.subarray(0, 0x2d80).some(Boolean)).toBeFalse();
          }
          const stats = update.scene.recordStats;
          if (local && update.fieldWindow && "records" in update.fieldWindow) {
            expect(stats?.details?.counts).toHaveLength(6);
            expect(
              memory.second.backgrounds.bytes.subarray(0x8000, 0x8000 + 509 * 32).some(Boolean),
            ).toBeFalse();
          }
          second.speech = stats
            ? art.recordStats(stats)
            : map
              ? art.mapDetail(map)
              : panel && art.skillPanel(panel);
          const detail = second.draw();
          second.prepareLetters();
          return {
            window: update.fieldWindow,
            question,
            pixels: Bun.hash(picture.front),
            letters: picture.letters,
            panel,
            second: Bun.hash(detail.front),
            entries: detail.letters,
          };
        };
      }
      const draw = display(true),
        reference = display(false);
      const check = (confirm = false) => {
        const local = draw(confirm),
          original = reference(confirm);
        expect(Bun.deepEquals(local.question, original.question)).toBeTrue();
        expect(local.pixels === original.pixels).toBeTrue();
        expect(Bun.deepEquals(local.letters, original.letters)).toBeTrue();
        expect(local.second === original.second).toBeTrue();
        expect(Bun.deepEquals(local.entries, original.entries)).toBeTrue();
        if (local.window && "skills" in local.window) expect(local.panel).toBeDefined();
        return local.window;
      };
      const before = check();
      expect(before?.language).toBe(language);
      if (before && "colour" in before) {
        hold(c, 2, BUTTONS.down);
        const changed = check();
        expect(changed && "colour" in changed && changed.colour === (before.colour + 4) % 16).toBeTrue();
        hold(c, 8);
        const moved = check();
        expect(moved && "colour" in moved && moved.frame === moved.colour).toBeTrue();
        hold(c, 3, BUTTONS.b);
        hold(c, 10);
        expect(check()).toBeUndefined();
        continue;
      }
      const target = before && !("music" in before) && art.list(before)?.touch?.[1];
      if (target) {
        const touch = { x: target[0] + 1, y: target[1] + 1 };
        c.frame({ buttons: 0, touch });
        c.frame({ buttons: 0, touch });
        expect(check()?.touched).toBe(1);
      } else {
        hold(c, 2, BUTTONS.down);
        check();
      }
      hold(c, 8);
      expect(check()?.arrow?.row).toBe(1);
      if (before && "tricks" in before) {
        hold(c, 3, BUTTONS.a);
        hold(c, 9);
        const first = check();
        expect(first && "tricks" in first && first.choices?.page).toBe(0);
        const target = first && art.list(first)?.touch?.[1];
        if (!target) throw Error("Missing trick choice");
        const touch = { x: target[0] + 1, y: target[1] + 1 };
        c.frame({ buttons: 0, touch });
        c.frame({ buttons: 0, touch });
        expect(check()?.touched).toBe(1);
        hold(c, 9);
        hold(c, 3, BUTTONS.right);
        hold(c, 9);
        const second = check();
        expect(second && "tricks" in second && second.choices?.page).toBe(1);
        hold(c, 3, BUTTONS.b);
        hold(c, 9);
        expect(check()?.arrow?.row).toBe(1);
        hold(c, 3, BUTTONS.b);
        hold(c, 10);
        expect(check()).toBeUndefined();
        continue;
      }
      if (before && "records" in before) {
        const dialogue = new Conversation("Test").show(c, 124);
        const { scene, fieldWindow } = shownBy(c, 124, undefined, { dialogue });
        expect(scene.dialogue).toBeDefined();
        if (!fieldWindow || !("records" in fieldWindow)) throw Error("No records menu");
        const rows = recordRows(fieldWindow, scene);
        expect(rows?.cursor).toBe(1);
        expect(rows?.pick).toBeFalse();
        expect(rows?.rows[0]?.[2]).toBe(-1);
        expect(rows?.rows.at(-1)?.[3]).toBe(-1);
        expect(rows?.rows[0]?.[3]).toBe(1);
        for (let i = 0; i < 5; i++) {
          hold(c, 3, BUTTONS.down);
          hold(c, 9);
          check();
        }
        const scrolled = check();
        expect(scrolled && "records" in scrolled && scrolled.above).toBeTrue();
        hold(c, 3, BUTTONS.b);
        hold(c, 32);
        expect(check()).toBeUndefined();
        continue;
      }
      if (before && "maps" in before) {
        hold(c, 3, BUTTONS.left);
        hold(c, 7);
        const last = check();
        expect(last && "maps" in last && last.page === last.pages - 1).toBeTrue();
        hold(c, 3, BUTTONS.right);
        hold(c, 7);
        const first = check();
        expect(first && "maps" in first && first.page === 0).toBeTrue();
        hold(c, 3, BUTTONS.select);
        hold(c, 12);
        const sorted = check();
        expect(sorted && "maps" in sorted && sorted.sort !== before.sort).toBeTrue();
        hold(c, 3, BUTTONS.a);
        hold(c, 12);
        const actions = check();
        expect(actions && "maps" in actions && actions.actions === "active").toBeTrue();
        hold(c, 3, BUTTONS.down);
        hold(c, 9);
        expect(check()?.arrow?.row).toBe(1);
        // Follow the second action into its message, and also cover direct Back.
        if (language === 1) {
          hold(c, 3, BUTTONS.a);
          hold(c, 24);
          const under = check(true);
          expect(under && "maps" in under && under.inactive).toBeTrue();
          continue;
        }
        hold(c, 3, BUTTONS.b);
        hold(c, 14);
        const closed = check();
        expect(closed && "maps" in closed && !closed.actions).toBeTrue();
        hold(c, 3, BUTTONS.b);
        check();
        hold(c, 35);
        expect(check()).toBeUndefined();
        continue;
      }
      if (before && "skills" in before) {
        hold(c, 2, BUTTONS.right);
        const added = check();
        expect(added && "skills" in added && added.remaining === before.remaining - 1).toBeTrue();
        hold(c, 8);
        hold(c, 1, BUTTONS.b);
        const undone = check();
        expect(undone && "skills" in undone && undone.remaining === before.remaining).toBeTrue();
        hold(c, 13);
        for (const key of [BUTTONS.right, BUTTONS.up, BUTTONS.up, BUTTONS.a]) {
          hold(c, 3, key);
          hold(c, 11);
        }
        hold(c, 66);
        const prompt = check(true);
        expect(prompt && "skills" in prompt && prompt.inactive).toBeTrue();
        hold(c, 2, BUTTONS.a);
        expect(check()).toBeDefined();
        hold(c, 6);
        expect(check()).toBeUndefined();
        continue;
      }
      if (before && "music" in before) {
        hold(c, 2, before.effects === 5 ? BUTTONS.left : BUTTONS.right);
        const after = check();
        expect(after && "music" in after && after.effects !== before.effects).toBeTrue();
      } else {
        const after = check();
        expect(after && "members" in after && after.selected === 1).toBeTrue();
      }
      hold(c, 10);
      hold(c, 1, BUTTONS.b);
      expect(check()).toBeDefined();
      hold(c, 5);
      expect(check()).toBeUndefined();
    }
  },
  30000,
);
