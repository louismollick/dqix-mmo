import { expect, test } from "bun:test";
import { BREAK, type Dialogue, SILENT, SPACE } from "@dqix/wire/dialogue";
import { type DialogueAction, FRAME_MS } from "@dqix/wire/messages";
import { DialoguePlayer } from "./dialogue.ts";

const first: Dialogue = {
  page: { revision: "one", glyphs: [0, 0, SPACE, 0, BREAK, 0], end: "next" },
  ahead: [{ revision: "two", glyphs: [0, 0], end: "close" }],
  speaker: [],
  controls: [],
  muted: false,
  layer: "background",
  frame: 5,
  position: 0,
  waiting: false,
  limit: 6,
};
function setup() {
  const actions: DialogueAction[] = [],
    queue: DialogueAction[] = [];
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
    page: { revision: "hold", glyphs: [0, SILENT, 0], end: "timer" },
    controls: [{ at: 1, kind: "jingle" }],
    ahead: [],
    limit: 1,
  };
  player.show(d, 5, 0);
  player.tick(0);
  tap();
  tap();
  player.tick(9999);
  expect(player.speech?.letters).toHaveLength(1);
  player.show({ ...d, limit: 3, frame: 600, position: 2, controls: [] }, 600, 10000);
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
        x: 150,
        y: 50,
        width: 80,
        step: 16,
        cursor: 1,
        wrap: true,
        cancel: false,
        options: [
          { id: "left", glyphs: [0] },
          { id: "right", glyphs: [0] },
        ],
      },
    },
    6,
    0,
  );
  player.tick(0);
  expect(player.speech?.cursor?.to).toBe(72);
  tap(128);
  expect(player.speech?.cursor?.to).toBe(56);
  tap(2);
  const point = { x: 170, y: 80 };
  tap(0, point);
  expect(actions).toHaveLength(0);
  tap(0, point);
  expect(actions).toMatchObject([{ type: "choose", option: "right" }]);
});
