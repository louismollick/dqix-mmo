import { expect, test } from "bun:test";
import { Driver } from "@dqix/sound/driver";
import type { SoundMessage } from "@dqix/sound/messages";
import { type Dialogue, validDialogue } from "@dqix/wire/facts";
import { FRAME_MS, type MenuAnswer } from "@dqix/wire/messages";
import { DialoguePlayer, HeldButtons, SpeechFont } from "./dialogue.ts";
import { controlsBelow, touchPad } from "./touch.ts";

test("touch controls leave both pages and narrow dialogue clear, then return to the field", () => {
  const field = { layout: "field", skip: undefined } as const;
  const pages = { layout: "pages", skip: undefined } as const;
  for (const width of [667, 844]) {
    expect(controlsBelow(field, width, 390)).toBeFalse();
    expect(controlsBelow({ ...field, dialogue: true }, width, 390)).toBe(width === 667);
    expect(controlsBelow(pages, width, 390)).toBeTrue();
    expect(controlsBelow({ ...pages, layout: "skills" }, width, 390)).toBeTrue();
    expect(controlsBelow({ ...pages, creating: true }, width, 390)).toBeFalse();
    expect(controlsBelow({ ...pages, skip: "before" }, width, 390)).toBeFalse();
    expect(controlsBelow({ ...field, layout: "menu" }, width, 390)).toBeFalse();
  }
});

test("a glyph texture includes its left bearing, with the same advance as ink", () => {
  const face = new SpeechFont(new Uint8Array(16), {
    glyphs: [{ code: "A", text: "A", width: 4, left: 1, ink: 3, columns: [] }],
    family: "font",
    weight: 500,
  });
  const ink = face.line("AA", 14, 0);
  const cell = face.line("AA", 14, 0, "cell");
  expect(ink.letters.map((l) => l?.x)).toEqual([15, 20]);
  expect(cell.letters.map((l) => l?.x)).toEqual([14, 19]);
  expect(cell.width).toBe(ink.width);
});

const first: Dialogue = {
  page: { revision: "one", text: "AA A\nA", end: "next" },
  ahead: [{ revision: "two", text: "AA", end: "close" }],
  muted: false,
  layer: "background",
  frame: 5,
  position: 0,
  waiting: false,
  limit: 6,
};
function setup(voice?: (typing: boolean) => void, effect?: (id: number) => void) {
  const actions: MenuAnswer[] = [],
    queue: MenuAnswer[] = [];
  const player = new DialoguePlayer(
    new Uint8Array(16),
    {
      glyphs: [{ code: "A", text: "A", width: 4, left: 1, ink: 3, columns: [] }],
      family: "font",
      weight: 500,
    },
    queue,
    () => {},
    (a) => actions.push(a),
    () => {},
    voice,
    effect,
  );
  const tap = (buttons = 1, point?: { x: number; y: number }) => {
    expect(player.input(buttons, point, 40)).toBeTrue();
    player.tick(40);
    player.input(0, undefined, 41);
  };
  return { player, actions, queue, tap };
}

test("typing uses the local clock and two quick advances wait for their own page and receipt", () => {
  const { player, actions, queue, tap } = setup();
  player.show(first, 5, 0);
  player.tick(FRAME_MS * 2 + 1);
  expect(player.speech?.letters).toHaveLength(2);
  tap();
  expect(player.speech?.letters.map(({ x, y }) => [x, y])).toEqual([
    [15, 126],
    [20, 126],
    [29, 126],
    [15, 146],
  ]);
  expect(actions).toHaveLength(0);
  tap();
  expect(player.speech?.letters).toHaveLength(1);
  tap();
  tap();
  tap();
  expect(actions).toHaveLength(1);
  expect(queue.map((a) => a.revision)).toEqual(["one", "two"]);
  const next = first.ahead[0],
    sent = actions[0];
  if (!next || !sent) throw Error();
  player.reply({ type: "actionReply", id: sent.id });
  player.show(first, 7, 60);
  expect(actions).toHaveLength(1);
  player.show({ ...first, page: next, frame: 8, limit: 2, ahead: [] }, 8, 70);
  expect(actions.map((a) => a.revision)).toEqual(["one", "two"]);
});

test("finish never reveals across a native hold, jingle or timer", () => {
  const { player, tap, actions } = setup();
  const d: Dialogue = {
    ...first,
    page: { revision: "hold", text: "A\tA", end: "timer" },
    ahead: [],
    limit: 1,
  };
  player.show(d, 5, 0);
  player.tick(0);
  tap();
  tap();
  player.tick(9999);
  expect(player.speech?.letters).toHaveLength(1);
  player.show({ ...d, limit: 3, frame: 600, position: 2 }, 600, 10000);
  player.tick(10020);
  expect(player.speech?.letters).toHaveLength(2);
  tap();
  expect(actions).toHaveLength(0);
});

test("a local prompt uses its default, wrap and cancel policy, and a second tap chooses by id", () => {
  const { player, tap, actions } = setup();
  player.show(
    {
      ...first,
      waiting: true,
      page: { ...first.page, end: "choice" },
      prompt: {
        cursor: 1,
        wrap: true,
        cancel: false,
        options: [
          { id: "left", label: "AA" },
          { id: "right", label: "AA" },
        ],
      },
    },
    6,
    0,
  );
  player.tick(0);
  expect(player.speech?.cursor).toEqual({ x: 214, y: 94, to: 94 });
  tap(128);
  expect(player.speech?.cursor?.to).toBe(78);
  tap(2);
  const point = { x: 230, y: 100 };
  tap(0, point);
  expect(actions).toHaveLength(0);
  tap(0, point);
  expect(actions).toMatchObject([{ type: "choose", option: "right" }]);
});

test("the left shoulder confirms a service choice once while the reply is pending", () => {
  const { player, actions, tap } = setup();
  player.show(
    {
      ...first,
      waiting: true,
      page: { ...first.page, end: "script" },
      prompt: {
        cursor: 0,
        wrap: true,
        cancel: true,
        service: true,
        options: [
          { id: "yes", label: "AA" },
          { id: "no", label: "AA" },
        ],
      },
    },
    6,
    0,
  );
  player.tick(0);
  tap(128);
  tap(512);
  tap(512);
  expect(actions).toMatchObject([{ type: "choose", option: "no" }]);
});

test("a direction and a button in one poll answer the pot and cancel at church", () => {
  for (const service of [false, true]) {
    const { player, actions, tap } = setup();
    player.show(
      {
        ...first,
        waiting: true,
        page: { ...first.page, end: service ? "script" : "choice" },
        prompt: {
          cursor: 0,
          wrap: true,
          cancel: true,
          ...(service && { service: true }),
          options: [
            { id: "yes", label: "AA" },
            { id: "no", label: "AA" },
          ],
        },
      },
      6,
      0,
    );
    tap(128 | 1);
    if (service) {
      expect(actions).toHaveLength(0);
      expect(player.speech?.cursor?.to).toBe(94);
      tap(64 | 2);
    }
    expect(actions).toMatchObject([{ type: "choose", option: service ? "cancel" : "no" }]);
  }
});

test("held dialogue choices wrap once, stop at the edge and leave service prompts alone", () => {
  for (const service of [false, true]) {
    const { player, actions } = setup();
    player.show(
      {
        ...first,
        waiting: true,
        page: { ...first.page, end: service ? "script" : "choice" },
        prompt: {
          cursor: 0,
          wrap: true,
          cancel: true,
          options: Array.from({ length: service ? 2 : 5 }, (_, i) => ({ id: String(i), label: "AA" })),
          ...(service && { service: true }),
        },
      },
      6,
      0,
    );
    player.input(64, undefined, 0);
    const rows: { tick: number; row: number }[] = [];
    for (let tick = 0; tick < 100; tick++) {
      player.tick((tick + 0.5) * FRAME_MS, 64);
      const row = ((player.speech?.cursor?.to ?? 0) - (service ? 78 : 30)) / 16;
      if (row !== rows.at(-1)?.row) rows.push({ tick, row });
    }
    expect(rows).toEqual(
      service
        ? [{ tick: 0, row: 1 }]
        : [
            { tick: 0, row: 4 },
            { tick: 20, row: 3 },
            { tick: 30, row: 2 },
            { tick: 40, row: 1 },
            { tick: 50, row: 0 },
          ],
    );
    expect(actions).toHaveLength(0);
  }
});

test("Down held before, with or after the last press resumes when the page closes", () => {
  for (const sequence of [[128, 129], [129], [1, 129], [1, 129, 128]]) {
    const { player, actions } = setup();
    const held = new HeldButtons();
    player.show({ ...first, page: { ...first.page, end: "close" }, waiting: true, ahead: [] }, 5, 0);
    player.tick(0);
    held.capture(player.ownsInput);
    for (const mask of sequence) {
      const { buttons, point } = held.change(mask);
      expect(player.input(buttons, point, 40)).toBeTrue();
      player.tick(40);
    }
    expect(actions).toHaveLength(1);
    player.show(undefined, 6, 100);
    expect(held.capture(player.ownsInput)).toBe(128);
    expect(held.capture(false)).toBeUndefined();
    expect(held.change(0).buttons).toBe(0);
    expect(held.change(1).buttons).toBe(1);
  }
});

test("releasing a button after opening a window does not press the others again", () => {
  const { player, actions } = setup();
  const held = new HeldButtons();
  const tap = { x: 30, y: 130 };
  held.change(65, tap);
  player.show({ ...first, waiting: true }, 5, 0);
  player.tick(0);
  expect(held.capture(player.ownsInput)).toBe(0);
  const { buttons, point } = held.change(64, tap);
  player.input(buttons, point, 100);
  expect(actions).toHaveLength(0);
  held.change(64 | 0x403, tap);
  expect(held.capture(false)).toBe(64);
  expect(held.change(0x403, tap)).toEqual({ buttons: 0, point: undefined });
  held.change(0);
  expect(held.change(0x403, tap)).toEqual({ buttons: 0x403, point: tap });
});

test("a missing page sound cannot silence a later one after confirmation or a driver reset", () => {
  const sound: SoundMessage[] = [
    { type: "prepare", archive: "se_norm", sequence: 0, offset: 324, bank: 279, player: 15 },
    { type: "startPrepared", player: 15 },
  ];
  for (const mode of ["missing", "same frame", "reset"]) {
    const { player, tap } = setup();
    player.show({ ...first, waiting: true }, 5, 0);
    player.tick(0);
    tap();
    if (mode === "reset") {
      const { state } = new Driver({
        sequences: new Map(),
        banks: new Map(),
        waves: new Map(),
        streams: new Map(),
      });
      expect(player.sound([{ type: "state", state }])).toHaveLength(1);
    } else {
      const page = first.ahead[0];
      if (!page) throw Error();
      player.show({ ...first, page, ahead: [] }, 6, 60);
      expect(player.sound(mode === "missing" ? [] : sound)).toEqual([]);
    }
    expect(player.sound(sound)).toEqual(sound);
  }
});

test("a direction held in the field needs a fresh press in a menu", () => {
  const keys = new HeldButtons();
  keys.change(128);
  keys.beginMenu();
  expect(keys.held).toBe(0);
  keys.change(0);
  keys.change(128);
  expect(keys.held).toBe(128);
});

test("a touch during native typing cannot become a press when the last letter arrives", () => {
  const keys = new HeldButtons();
  for (const bit of [0, 1]) {
    const button = 1 << bit;
    keys.nativeText(true, 10);
    keys.nativeText(false, 14);
    touchPad.press(bit);
    expect(keys.change(touchPad.read().held).buttons).toBe(0);
    keys.nativeText(false, 16);
    expect(keys.change(touchPad.read().held | 64).buttons).toBe(64);
    touchPad.release(bit);
    keys.change(0);
    touchPad.press(bit);
    touchPad.release(bit);
    expect(keys.change(touchPad.read().pressed).buttons).toBe(button);
    keys.change(0);
  }
});

test("battle text accepts a fresh press immediately after native dialogue", () => {
  const keys = new HeldButtons();
  keys.nativeText(true, 10);
  keys.nativeText(undefined, 11);
  expect(keys.change(1).buttons).toBe(1);
});

test("consecutive prompts use the new default even without an intervening empty frame", () => {
  const { player, tap, actions } = setup();
  const prompt = {
    cursor: 0,
    wrap: true,
    cancel: true,
    options: [
      { id: "yes", label: "AA" },
      { id: "no", label: "AA" },
    ],
  };
  const page = { ...first.page, end: "choice" as const };
  player.show({ ...first, page, waiting: true, prompt }, 6, 0);
  tap(128);
  expect(player.speech?.cursor?.to).toBe(94);
  tap();
  const answer = actions.shift();
  if (!answer) throw Error("Missing first answer");
  player.reply({ type: "actionReply", id: answer.id });
  player.show({ ...first, page: { ...page, revision: "next" }, waiting: true, prompt }, 7, 40);
  player.tick(40);
  expect(player.speech?.cursor?.to).toBe(78);
  tap();
  expect(actions).toMatchObject([{ type: "choose", option: "yes" }]);
});

test("a reconnect during the speaker lead-in waits for the remaining ticks", () => {
  const { player } = setup();
  const offer = { ...first, position: -5, page: { ...first.page, speaker: "AAA" } };
  expect(validDialogue(offer)).toBeTrue();
  player.show(offer, first.frame + 4, 0);
  player.tick(FRAME_MS);
  expect(player.speech?.letters).toHaveLength(0);
  player.tick(2.5 * FRAME_MS);
  expect(player.speech?.letters).toHaveLength(1);
});

test("questions measure the longest localized option and reject a tap outside the last row", () => {
  const { player, actions, tap } = setup();
  const offer = {
    ...first,
    page: { ...first.page, end: "choice" as const },
    waiting: true,
    prompt: {
      cursor: 0,
      cancel: false,
      wrap: false,
      options: [
        { id: "first", label: "A" },
        { id: "second", label: "AAAAA" },
      ],
    },
  };
  expect(validDialogue(offer)).toBeTrue();
  expect(validDialogue({ ...offer, prompt: { ...offer.prompt, cursor: 2 } })).toBeFalse();
  expect(
    validDialogue({
      ...offer,
      prompt: { ...offer.prompt, options: [...offer.prompt.options, { id: "cancel", label: "A" }] },
    }),
  ).toBeFalse();
  player.show(offer, 6, 0);
  player.tick(0);
  expect(player.speech?.cursor?.x).toBe(198);
  for (const point of [
    { x: 197, y: 94 },
    { x: 198, y: 110 },
    { x: 254, y: 94 },
  ]) {
    tap(0, point);
    tap(0, point);
  }
  expect(actions).toHaveLength(0);
  tap(0, { x: 198, y: 109 });
  tap(0, { x: 198, y: 109 });
  expect(actions).toMatchObject([{ type: "choose", option: "second" }]);
});

test("speech pulses every four local ticks without repeating missed syllables or voicing a muted page", () => {
  for (const muted of [false, true]) {
    const pulses: boolean[] = [];
    const { player } = setup((typing) => pulses.push(typing));
    const page = { ...first.page, speaker: "A", text: "A".repeat(26) };
    player.show({ ...first, muted, page, limit: 26 }, first.frame, 0);
    for (const i of [1, 2, 3]) player.tick((i + 0.1) * FRAME_MS);
    expect(pulses).toEqual([]);
    for (const i of [4, 4, 5, 6, 8, 21, 26, 27]) player.tick((i + 0.1) * FRAME_MS);
    expect(pulses).toEqual(muted ? [] : [true, true, true, false]);
  }
});

test("inline effects fire once at their glyph, including a skip but excluding a restored prefix", () => {
  const page = {
    ...first.page,
    text: "A\t\tAA\t",
    sounds: [
      { position: 1, id: 101 },
      { position: 2, id: 14 },
      { position: 5, id: 14 },
    ],
  };
  const d = { ...first, page };
  expect(validDialogue(d)).toBeTrue();
  expect(validDialogue({ ...d, page: { ...page, sounds: page.sounds.toReversed() } })).toBeFalse();
  const heard: number[] = [];
  const attach = (position: number) => {
    const { player } = setup(undefined, (id) => heard.push(id));
    player.show({ ...d, position }, d.frame, 0);
    player.tick(0);
    return player;
  };
  const firstView = attach(0);
  firstView.tick(FRAME_MS * 1.1);
  expect(heard).toEqual([]);
  firstView.tick(FRAME_MS * 2.1);
  expect(heard).toEqual([101]);
  firstView.tick(FRAME_MS * 3.1);
  firstView.show({ ...d, position: 3 }, d.frame, FRAME_MS * 3.1);
  firstView.tick(FRAME_MS * 3.1);
  const resumed = attach(3);
  expect(heard).toEqual([101, 14]);
  resumed.input(1, undefined, 10);
  resumed.tick(11);
  resumed.tick(12);
  expect(heard).toEqual([101, 14, 14]);
});
