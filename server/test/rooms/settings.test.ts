import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { ArtReader } from "@dqix/wire/art";
import type { MenuRequest } from "@dqix/wire/menu";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { count, following, readMap } from "@dqix/world/grotto/maps";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { BrowserMenu } from "../../../client/src/game/field-menu.ts";
import { FlatChip, ON_TOP } from "../../../client/src/render/flat.ts";
import { readGlyphs } from "../../../client/src/render/fonts.ts";
import { Fonts } from "../../../client/src/render/letters.ts";
import { Memory } from "../../../client/src/render/memory.ts";
import { MenuWindows } from "../../../client/src/render/menu-windows.ts";
import { Panel } from "../../../client/src/render/panel.ts";
import { worldChart } from "../../../client/src/render/world-chart.ts";
import { BUTTONS, loadProgram } from "../../src/console.ts";
import { readFieldWindow, readMaps, readRecords } from "../../src/field-window.ts";
import { openMenu, readMenu, submitMenu } from "../../src/menu.ts";
import { loadWorld } from "../../src/next/load.ts";
import { shownBy } from "../../src/picture.ts";
import { field, hold } from "../encounter.ts";
import { book } from "./page-peer.ts";

const { DQIX_ROM = "", DQIX_STORY_TRIAL = "", DQIX_BASE_SAVE = "" } = process.env;
const compare = test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_BASE_SAVE);
compare(
  "skill, trick, colour, sound, record and map windows use the room offer and commit only on confirmation",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL),
      program = loadProgram(DQIX_ROM, ""),
      rom = program.rom;
    const font = {
      family: "Test",
      weight: 600,
      glyphs: readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin")),
    };
    const { a, b, up, down, right, left } = BUTTONS;
    for (const language of [1, 2, 3, 4, 5] as const) {
      const original = field(program, read(DQIX_BASE_SAVE), language);
      hold(original, 60);
      original.frame(openMenu);
      for (let i = 0; i < 60 && !original.fieldMenu?.ready; i++) hold(original, 1);
      const member = required(readMenu(original)?.members[0]).id;
      const card = required(program.writeQuickSave(original.memory));
      using t = book(world, card, language);
      let p = t.attach();
      expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
      const h = () => Hero.read(t.seat().slot);
      for (const page of ["skills", "allocation", "colour", "volume", "tricks", "records", "maps"] as const) {
        const c = original.copy();
        const choice =
          page === "colour"
            ? ({ kind: "nativeColour", member } as const)
            : ({ kind: "nativePage", page: page === "allocation" ? "skills" : page } as const);
        c.frame(submitMenu(choice));
        hold(c, page === "allocation" ? 45 : page === "records" || page === "maps" ? 114 : 36);
        if (page === "allocation") {
          hold(c, 3, a);
          hold(c, 92);
        }
        const expected = required(
          page === "records"
            ? readRecords(c, [])
            : page === "maps"
              ? readMaps(c, [])
              : readFieldWindow(c, []),
        );
        const route = {
          records: [right, down, a],
          maps: [a, up, a],
          skills: [down, down, a],
          allocation: [down, down, a, a],
          colour: [down, a, right, right, a],
          volume: [up, a],
          tricks: [down, down, down, a],
        }[page];
        const sent: MenuRequest[] = [];
        const ui = new BrowserMenu(
          rom,
          font,
          (q) => sent.push(q),
          () => {},
        );
        const open = () => ui.receive({ type: "menuState", state: p.state, afterInput: 0 });
        const press = (...keys: number[]) => {
          for (const key of keys) {
            ui.buttons.change(key);
            ui.input();
            ui.buttons.change(0);
            ui.input();
          }
        };
        open();
        if (page === "maps" || page === "records") press(...route);
        else press(right, up, a, ...route);
        expect(sent.length, page).toBe(0);
        const actual = required(ui.window);
        if ("profile" in actual) throw Error("Unexpected profile");
        // Freeze the cursor on the same animation tick as the original.
        if (expected.arrow && actual.arrow) actual.arrow.phase = expected.arrow.phase;
        expect(Bun.deepEquals(expected, actual), page).toBeTrue();
        function snapshot() {
          const memory = new Memory();
          const shown = shownBy(c, ++memory.now);
          delete shown.hold;
          const update = new Decoder(new ArtReader(rom)).decode(
            new Encoder(program.art).encode(shown, [], 0),
          );
          for (const m of update.memory) memory.write(m.address, m.data, m.paint);
          return memory;
        }
        const memory = snapshot();
        const fonts = new Fonts([font]);
        const main = new FlatChip(memory, memory.main, fonts);
        const reference = main.draw();
        main.prepareLetters();
        // Compare only pixels covered by this page. The underlying scene
        // belongs to the field and the menu that opened it.
        const panel = new Panel(rom, font);
        panel.clear();
        const pages = required(p.state.pages);
        const icons = pages.maps?.orders[0]?.slice(0, 8).map((i) => required(pages.maps?.rows[i]).state);
        new MenuWindows(rom, font, language).overlay(panel, actual, p.state.menu.members[0]?.vocation, icons);
        const drawn = panel.finish();
        let pixels = 0,
          different = 0;
        for (const [i, t] of drawn.layers.entries()) {
          if (page !== "maps" && page !== "records" && (t & 15) >= ON_TOP.BACKDROP) continue;
          pixels++;
          if (reference.bareFront[i] !== drawn.front[i] || reference.bareBack[i] !== drawn.back[i])
            different++;
        }
        expect(pixels).toBeGreaterThan(5000);
        expect(different, page).toBe(0);
        expect(drawn.letters.length).toBeGreaterThan(0);
        expect(
          drawn.letters.every((l) =>
            reference.letters.some(
              (k) => k.x === l.x && k.y === l.y && k.glyph === l.glyph && k.shown === l.shown,
            ),
          ),
          page,
        ).toBeTrue();
        function compareUpper(memory: Memory) {
          const second = new FlatChip(memory, memory.second, fonts);
          const upper = second.draw();
          second.prepareLetters();
          expect(Bun.deepEquals(upper.front, ui.info?.front), `${language} pixels`).toBeTrue();
          expect(Bun.deepEquals(upper.letters, ui.info?.letters), `${language} letters`).toBeTrue();
        }
        if (page === "allocation" || page === "maps" || page === "records") compareUpper(memory);
        if (page === "records") {
          for (const k of [up, down, down, down, down, down, down, down, up]) {
            press(k);
            hold(c, 3, k);
            hold(c, 22);
            const ref = required(readRecords(c, [])),
              v = required(ui.window);
            if (ref.arrow && v.arrow) v.arrow.phase = ref.arrow.phase;
            expect(Bun.deepEquals(v, ref), `${language}/${k}`).toBeTrue();
          }
          const journal = required(pages.records);
          const index = required(journal.index);
          expect(index.monsters.length).toBeGreaterThan(1);
          expect(journal.stats.details?.counts[2]).toBe(index.titles.length);
          expect(index.quests.length).toBeGreaterThan(1);
          expect(index.recipes.length).toBeGreaterThan(1);
          expect(index.clear?.details).toBeDefined();
          press(down, down);
          for (const id of journal.entries) {
            const menu = required(ui.window);
            if (!("records" in menu)) throw Error("Lost records");
            expect(menu.records[menu.highlight]).toBe(id);
            press(a);
            expect(menu.inactive).toBeTrue();
            expect(ui.info?.letters.length).toBeGreaterThan(0);
            expect(ui.picture?.letters.length).toBeGreaterThan(0);
            if (id !== 7) {
              const first = structuredClone(ui.picture?.letters);
              press(right, down);
              expect(Bun.deepEquals(first, ui.picture?.letters), `${language}/${id}`).toBeFalse();
            }
            press(b);
            expect(menu.inactive).toBeUndefined();
            press(down);
          }
          expect(sent.length).toBe(0);
        }
        if (page === "maps") {
          for (const k of [
            right,
            left,
            BUTTONS.select,
            right,
            right,
            right,
            right,
            left,
            left,
            left,
            left,
            BUTTONS.select,
            down,
            a,
            down,
            b,
          ]) {
            press(k);
            hold(c, 3, k);
            hold(c, 22);
            const ref = required(readMaps(c, [])),
              v = required(ui.window);
            if (ref.arrow && v.arrow) v.arrow.phase = ref.arrow.phase;
            expect(Bun.deepEquals(v, ref), `${language}/${k}`).toBeTrue();
            if (k === right && (ref.page === 4 || ref.sort === 0)) compareUpper(snapshot());
          }
        }
        const stale = p.state.revision;
        p.stop();
        p = t.attach();
        expect(p.state.open).toBeFalse();
        expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
        expect(p.send({ kind: "closeMenu" }, stale).reason).toBe("stale");
        const before = h();
        if (page === "skills" || page === "records") {
          press(b);
          expect(ui.window).toBeUndefined();
          continue;
        }
        if (page === "maps") press(a, a, a);
        if (page === "colour") press(down, a);
        if (page === "volume") press(left, down, right, down, a);
        if (page === "tricks") press(a, a);
        if (page === "allocation") press(right, up, a, a);
        const request = required(sent.pop());
        if (page === "colour" || page === "tricks") {
          press(a);
          expect(ui.window).toBeUndefined();
        }
        expect(p.send(request.action, request.revision, request.id).reason).toBe("stale");
        expect(Bun.deepEquals(before.seal(), h().seal())).toBeTrue();
        const reply = p.send(request.action, p.state.revision, crypto.randomUUID());
        expect(reply.reason, page).toBeUndefined();
        const after = h();
        if (page === "allocation")
          expect(after.party(0).remainingSkillPoints).toBe(before.party(0).remainingSkillPoints - 1);
        if (page === "colour") expect(after.party(0).colour).toBe((before.party(0).colour + 4) % 16);
        if (page === "volume")
          expect(after.volume).toEqual({
            music: before.volume.music - 1,
            effects: before.volume.effects + 1,
          });
        if (page === "maps") {
          expect(following(after)).toBe(1);
          expect(readMap(after, 1).kind).toBe("legacy");
          const remove = { kind: "mapChoice", choice: "discard", index: 0, sort: 0 } as const;
          expect(p.send(remove).reason).toBe("choice");
          expect(p.send({ ...remove, index: 1 }).reason).toBeUndefined();
          expect(count(h())).toBe(count(before) - 1);
          expect(following(h())).toBe(0);
        }
        if (page === "tricks") expect(after.tricks[0]).toBe(p.state.pages?.available[0]);
      }
      expect(p.send({ kind: "allocate", member, choices: [{ tree: 0, points: 1 }] }).reason).toBe("choice");
      expect(p.send({ kind: "closeMenu" }).reason).toBeUndefined();
      p.stop();
    }
  },
  30000,
);

compare(
  "profile drafts, invalid choices and one confirmed edit survive only at the room boundary",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL),
      rom = world.places.rom;
    const font = {
      family: "Test",
      weight: 600,
      glyphs: readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin")),
    };
    const { a, b, right, up, down } = BUTTONS;
    for (const language of [1, 2, 3, 4, 5]) {
      using t = book(world, read(DQIX_BASE_SAVE), language);
      let p = t.attach();
      expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
      const before = required(p.state.pages?.profile),
        bytes = () => Hero.read(t.seat().slot).profile;
      const original = bytes().slice();
      const sent: MenuRequest[] = [];
      const ui = new BrowserMenu(
        rom,
        font,
        (q) => sent.push(q),
        () => {},
      );
      ui.receive({ type: "menuState", state: p.state, afterInput: 0 });
      const press = (...keys: number[]) => {
        for (const key of keys) {
          ui.buttons.change(key);
          ui.input();
          ui.buttons.change(0);
          ui.input();
        }
      };
      press(right, up, a, up, up, a);
      expect(ui.window && "profile" in ui.window).toBeTrue();
      expect(ui.picture?.letters.length).toBeGreaterThan(24);
      press(a, right, down, a, b);
      expect(ui.window).toBeUndefined();
      expect(sent).toHaveLength(0);
      press(a, a, down, a, down, a, right, down, right, down, right, down, right, b);
      press(down, a, down, a, down, a, down, a, down, a, a, right, a, up, a, down);
      expect(sent).toHaveLength(0);
      press(a);
      const q = required(sent.pop());
      if (q.action.kind !== "setProfile") throw Error("Missing profile action");
      press(a);
      expect(ui.window).toBeUndefined();
      const edit = q.action.changes;
      expect(edit.style).toBe((before.current.style + 1) % 16);
      expect(edit.greeting?.length).toBe(2);
      expect(edit.location).not.toBe(before.current.location);
      expect(edit.title).not.toBe(before.current.title);
      expect(edit.birthday).toBeUndefined();
      p.stop();
      p = t.attach();
      expect(p.state.open).toBeFalse();
      expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
      expect(p.send(q.action, q.revision, q.id).reason).toBe("stale");
      const change = (changes: typeof edit) => p.send({ kind: "setProfile", changes }).reason;
      expect(change({ location: 42, style: 1 })).toBe("choice");
      expect(change({ title: 1000, style: 1 })).toBe("choice");
      expect(change({ greeting: [254], style: 1 })).toBe("choice");
      expect(change({ birthday: { year: 4095, month: 12, day: 31, shown: true } })).toBe("choice");
      expect(Bun.deepEquals(bytes(), original)).toBeTrue();
      expect(change(edit)).toBeUndefined();
      const current = () => required(p.state.pages?.profile).current;
      expect(Bun.deepEquals(current(), { ...before.current, ...edit })).toBeTrue();
      expect([...bytes().slice(8, 11)]).toEqual([...required(edit.greeting), 0]);
      const birthday = { year: 1960, month: 2, day: 29, shown: false };
      expect(change({ birthday, greeting: [], title: before.vocation })).toBeUndefined();
      expect(required(bytes()[3]) & 0xf0).toBe(0x70);
      expect(bytes()[4]).toBe(9);
      expect(bytes()[8]).toBe(0);
      p.stop();
      p = t.attach();
      expect(p.state.open).toBeFalse();
      expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
      expect(current().birthday).toEqual(birthday);
      expect(current().title).toBe(before.vocation);
      expect(change({ title: required(before.titles[0]) })).toBeUndefined();
      expect(required(bytes()[3]) & 64).toBe(0);
      p.stop();
    }
  },
  30000,
);

compare(
  "Y opens the room's world chart and story, then B returns to the field",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL),
      program = loadProgram(DQIX_ROM, ""),
      rom = program.rom;
    const [small, speech] = ["s7", "me"].map((id) => ({
      family: "Test",
      weight: 600,
      glyphs: readGlyphs(rom.file(`data/pack_lv5/fi_${id}.bin`), rom.file(`data/pack_lv5/fd_${id}.bin`)),
    }));
    const fonts = new Fonts([required(small), required(speech)]);
    for (const language of [1, 2, 3, 4, 5] as const) {
      const c = field(program, read(DQIX_BASE_SAVE), language);
      hold(c, 68);
      const ready = required(shownBy(c, 1, { dialogue: undefined }).scene.readyStory);
      const card = required(program.writeQuickSave(c.memory));
      using t = book(world, card, language);
      let p = t.attach();
      const sent: MenuRequest[] = [];
      const ui = new BrowserMenu(
        rom,
        required(small),
        (q) => sent.push(q),
        () => {},
        required(speech),
      );
      ui.receive({ type: "menuState", state: p.state });
      function press(key: number) {
        ui.buttons.change(key);
        expect(ui.input()).toBeTrue();
        ui.buttons.change(0);
        ui.input();
        const q = required(sent.shift());
        const reply = p.send(q.action, q.revision, q.id);
        expect(reply.reason).toBeUndefined();
        ui.receive({ ...reply, state: p.state });
      }
      press(BUTTONS.y);
      const chart = required(p.state.pages?.chart);
      expect(Bun.deepEquals(chart.story, ready)).toBeTrue();
      expect(ui.page).toBe("summary");
      hold(c, 3, BUTTONS.y);
      hold(c, 95);
      const shown = shownBy(c, 2);
      const memory = new Memory();
      const data = new Decoder(new ArtReader(rom)).decode(new Encoder(program.art).encode(shown, [], 0));
      for (const m of data.memory) memory.write(m.address, m.data, m.paint);
      const main = new FlatChip(memory, memory.main, fonts),
        second = new FlatChip(memory, memory.second, fonts);
      const lower = main.draw(),
        upper = second.draw();
      main.prepareLetters();
      second.prepareLetters();
      expect(Bun.deepEquals(lower.front, ui.picture?.front), `story ${language}`).toBeTrue();
      expect(Bun.deepEquals(lower.letters, ui.picture?.letters), `story letters ${language}`).toBeTrue();
      const weight = (required(memory.second.registers.words[20]) >>> 16) & 31;
      const draw = worldChart(rom, chart, required(p.state.menu.members[0]));
      expect(Bun.deepEquals(upper.front, draw(weight).front), `map ${language}`).toBeTrue();
      expect(Bun.deepEquals(ui.info?.front, draw(16).front)).toBeTrue();
      const wrong = worldChart(rom, { ...chart, visited: [] }, required(p.state.menu.members[0]));
      expect(Bun.deepEquals(upper.front, wrong(weight).front)).toBeFalse();
      press(BUTTONS.b);
      expect(p.state.open).toBeFalse();
      press(BUTTONS.y);
      const stale = p.state.revision;
      p.stop();
      p = t.attach();
      expect(p.state.open).toBeFalse();
      expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
      expect(p.send({ kind: "closeMenu" }, stale).reason).toBe("stale");
      expect(p.state.open).toBeTrue();
      expect(Bun.deepEquals(chart, p.state.pages?.chart)).toBeTrue();
      expect(p.send({ kind: "closeMenu" }).reason).toBeUndefined();
      p.stop();
    }
  },
  30000,
);

function delayed(t: ReturnType<typeof book>, rom: ReturnType<typeof loadWorld>["places"]["rom"]) {
  const p = t.attach(),
    sent: MenuRequest[] = [];
  expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
  const font = {
    family: "Test",
    weight: 600,
    glyphs: readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin")),
  };
  const ui = new BrowserMenu(
    rom,
    font,
    (q) => sent.push(q),
    () => {},
  );
  ui.receive({ type: "menuState", state: p.state, afterInput: 0 });
  function press(...keys: number[]) {
    for (const key of keys) {
      ui.buttons.change(key);
      ui.input();
      ui.buttons.change(0);
      ui.input();
    }
  }
  function tap(x: number, y: number, n = 1) {
    for (let i = 0; i < n; i++) {
      const point = { x, y };
      ui.buttons.change(0, point);
      ui.input(point);
      ui.buttons.change(0);
      ui.input();
    }
  }
  function commit(kind: MenuRequest["action"]["kind"]) {
    const q = required(sent.shift());
    expect(q.action.kind).toBe(kind);
    const reply = p.send(q.action, q.revision, q.id);
    expect(reply.reason).toBeUndefined();
    const update = { ...reply, state: p.state };
    return () => ui.receive(update);
  }
  return { ui, p, press, tap, sent, commit };
}

for (const input of ["buttons", "touch"] as const) {
  compare(
    `a delayed volume change cannot be undone by reopening with ${input}`,
    () => {
      const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
      const { a, b, left, right, up } = BUTTONS;
      for (const language of [1, 2, 3, 4, 5]) {
        using t = book(world, read(DQIX_BASE_SAVE), language);
        const { ui, p, press, tap, sent, commit } = delayed(t, world.places.rom);
        const open = () => (input === "buttons" ? press(a) : tap(45, 108));
        const close = () => (input === "buttons" ? press(b) : tap(41, 170, 2));
        if (input === "buttons") press(right, up, a, up, a, left);
        else {
          tap(93, 44, 2);
          tap(45, 108, 2);
          tap(151, 139);
        }
        close();
        const deliver = commit("setVolume");
        expect(Hero.read(t.seat().slot).volume.music).toBe(2);
        open();
        deliver();
        if (!ui.window) open();
        expect(ui.window).toMatchObject({ music: 2 });
        close();
        commit("setVolume")();
        expect(sent).toHaveLength(0);
        expect(Hero.read(t.seat().slot).volume.music).toBe(2);
        p.stop();
      }
    },
    120000,
  );

  compare(
    `a delayed skill allocation reopens with the committed points using ${input}`,
    () => {
      const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
      const { a, up, right, down } = BUTTONS;
      for (const language of [1, 2, 3, 4, 5]) {
        using t = book(world, read(DQIX_BASE_SAVE), language);
        const { ui, p, press, tap, sent, commit } = delayed(t, world.places.rom);
        function open() {
          if (input === "buttons") press(a, a);
          else {
            tap(45, 66);
            tap(170, 89, 2);
          }
        }
        function spend() {
          if (input === "buttons") press(right, up, a, a);
          else {
            tap(54, 24, 2);
            tap(44, 94, 2);
            tap(210, 160);
          }
        }
        if (input === "buttons") press(right, up, a, down, down);
        else {
          tap(93, 44, 2);
          tap(45, 66);
        }
        open();
        const start = required(ui.window);
        if (!("skills" in start)) throw Error("Expected allocation");
        const tree = required(start.skills[0]).id;
        const remaining = start.remaining;
        function check() {
          const m = Hero.read(t.seat().slot).party(0);
          const shown = required(ui.window);
          if (!("skills" in shown)) throw Error("Expected allocation");
          expect(shown.remaining).toBe(m.remainingSkillPoints);
          expect(shown.skills[0]?.points).toBe(m.skillPoints[tree]);
        }
        check();
        spend();
        const deliver = commit("allocate");
        open();
        deliver();
        if (!ui.window) open();
        check();
        spend();
        commit("allocate")();
        expect(sent).toHaveLength(0);
        open();
        check();
        expect(Hero.read(t.seat().slot).party(0).remainingSkillPoints).toBe(remaining - 2);
        p.stop();
      }
    },
    120000,
  );
}

compare("colour waits for a queued change behind a lineup request", () => {
  const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
  using t = book(world, read(DQIX_BASE_SAVE), 1);
  const { ui, p, press, commit, sent } = delayed(t, world.places.rom);
  const { right, up, down, a } = BUTTONS;
  press(right, up, a, down, a, right, a);
  const lineup = commit("setLineup");
  press(right, a, down, a);
  expect(sent).toHaveLength(0);
  press(a);
  expect(ui.window).toBeUndefined();
  lineup();
  const colour = commit("setColour");
  press(a);
  expect(ui.window).toBeUndefined();
  colour();
  press(a);
  expect(ui.window).toMatchObject({ colour: Hero.read(t.seat().slot).party(0).colour });
  p.stop();
});
compare("a delayed discard receipt cannot replay a map index against the next book", () => {
  const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
  using t = book(world, read(DQIX_BASE_SAVE), 1);
  const { ui, p, press, sent } = delayed(t, world.places.rom);
  const { a, up, down } = BUTTONS;
  const before = required(p.state.pages?.maps);
  expect(before.rows.length).toBeGreaterThan(1);
  press(a, up, a, a, down, a, a);
  const q = required(sent.shift());
  expect(q.action).toEqual({ kind: "mapChoice", choice: "discard", index: 0, sort: 0 });
  const reply = p.send(q.action, q.revision, q.id);
  expect(reply.reason).toBeUndefined();
  // The server has removed the map. The original book is still on the client.
  press(a, a, down, a, a);
  ui.receive({ ...reply, state: p.state });
  for (const r of sent) p.send(r.action, r.revision, r.id);
  expect(count(Hero.read(t.seat().slot))).toBe(before.rows.length - 1);
  expect(sent).toHaveLength(0);
  expect(ui.window).toBeUndefined();
  press(a);
  expect(ui.window && "maps" in ui.window).toBeTrue();
  ui.receive({ type: "menuState", state: p.state, afterInput: 0 });
  expect(ui.window).toBeUndefined();
  p.stop();
});
