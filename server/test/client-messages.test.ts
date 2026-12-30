import { expect, test } from "bun:test";
import type { Command } from "@dqix/wire/battle";
import type { MenuRequest } from "@dqix/wire/menu";
import { type ClientMessage, stickButtons } from "@dqix/wire/messages";
import { parseMessage } from "../src/input.ts";
import { isPlayerAction } from "../src/player.ts";

const id = crypto.randomUUID();
const request = { id: "action1", revision: crypto.randomUUID() };
const prompt = { id: "a-1_1", revision: "a-1" };

// Require a round trip example when the wire adds a message type.
const examples = {
  online: { type: "online" },
  heartbeat: { type: "heartbeat" },
  listen: { type: "listen" },
  leave: { type: "leave" },
  rotate: { type: "rotate" },
  menus: { type: "menus" },
  skip: { type: "skip", stage: "before" },
  input: { type: "input", number: 1, angle: 17, buttons: stickButtons(17) },
  inspect: { type: "inspect", id },
  chat: { type: "chat", text: "Hello", room: "map-1" },
  ask: { type: "ask", kind: "visit", to: { id } },
  answer: { type: "answer", id, accept: true },
  continue: { type: "continue", turn: id },
  privacy: { type: "privacy", audience: "friends" },
  request: { type: "request", id },
  friend: { type: "friend", id, action: "accept" },
  protect: { type: "protect", id, mode: "mute" },
  report: { type: "report", id, reason: "Spam" },
  advance: { type: "advance", ...prompt },
  choose: { type: "choose", ...prompt, option: "yes" },
  pick: { type: "pick", ...prompt, row: 1 },
  createHero: {
    type: "createHero",
    ...request,
    name: [1],
    gender: 0,
    body: 1,
    hair: 2,
    hairColour: 3,
    face: 4,
    skin: 5,
    eyes: 6,
  },
  menu: { type: "menu", ...request, action: { kind: "buy", item: 1, count: 1, recipient: 0, equip: [0] } },
  battleMenu: { type: "battleMenu", ...request, page: "misc" },
  flee: { type: "flee", ...request },
  submitTurn: {
    type: "submitTurn",
    ...request,
    commands: [{ member: 0, kind: "item", id: 1, slot: 2, target: 3 }],
    coOp: { id: 2, target: 1 },
  },
} satisfies { [M in ClientMessage as M["type"]]: M };

const from = { member: 0, index: 0, item: 1 };
const actions = {
  openMenu: { kind: "openMenu" },
  closeMenu: { kind: "closeMenu" },
  buy: examples.menu.action,
  sell: { kind: "sell", from: { member: "wardrobe", item: 1 }, count: 1 },
  leaveShop: { kind: "leaveShop" },
  sortBag: { kind: "sortBag", by: "name" },
  sortGear: { kind: "sortGear", member: 0, slot: "head", by: "equippable" },
  moveGear: { kind: "moveGear", slot: "head", item: 1, cell: 0, to: null },
  discardGear: { kind: "discardGear", slot: "head", item: 1 },
  itemCategory: { kind: "itemCategory", page: "important" },
  nativePage: { kind: "nativePage", page: "records" },
  nativeColour: { kind: "nativeColour", member: 0 },
  nativeSpell: { kind: "nativeSpell", member: 0, action: 1 },
  nativeItem: { kind: "nativeItem", from },
  cast: { kind: "cast", member: 0, action: 1, target: "party" },
  use: { kind: "use", from, target: 0 },
  healAll: { kind: "healAll" },
  transfer: { kind: "transfer", from: { member: "bag", item: 1 }, to: { ...from, item: null } },
  discard: { kind: "discard", from },
  organise: { kind: "organise", member: "all" },
  equip: { kind: "equip", member: 0, slot: "head", item: 1 },
  unequip: { kind: "unequip", member: 0, slot: "head" },
  allocate: { kind: "allocate", member: 0, choices: [{ tree: 1, points: 1 }] },
  setColour: { kind: "setColour", member: 0, colour: 2 },
  mapChoice: { kind: "mapChoice", index: 0, sort: 1, choice: "follow" },
  setProfile: { kind: "setProfile", changes: { style: 1 } },
  setVolume: { kind: "setVolume", music: 3, effects: 2 },
  assignTrick: { kind: "assignTrick", slot: 0, trick: 1 },
  setTactics: { kind: "setTactics", member: 0, tactic: 0 },
  setLineup: { kind: "setLineup", member: 0, row: "back" },
} satisfies { [A in MenuRequest["action"] as A["kind"]]: A };

const commands = {
  attack: { kind: "attack", member: 0, target: 1 },
  defend: { kind: "defend", member: 0 },
  coup: { kind: "coup", member: 0 },
  spell: { kind: "spell", member: 0, id: 1 },
  ability: { kind: "ability", member: 0, id: 1 },
  item: { kind: "item", member: 0, slot: 1, id: 1 },
} satisfies { [C in Command as C["kind"]]: C };

const messages: ClientMessage[] = [
  ...Object.values(examples),
  { type: "input", number: 1, buttons: 0, touch: { x: 255, y: 191 } },
  { type: "chat", text: "Hello", to: { name: "Hero" } },
  { type: "request", code: "ABC123" },
];

function checkFields(
  message: ClientMessage,
  fields: object,
  wrap: (changed: object) => object,
  optional: string[] = [],
) {
  expect(parseMessage(JSON.stringify(message))).toEqual(message);
  for (const [key, value] of Object.entries(fields)) {
    const invalid: unknown[] = [{}, "x".repeat(161)];
    if (!optional.includes(key)) invalid.push(undefined);
    if (typeof value === "number") invalid.push(-1, 0.5, 2 ** 32);
    for (const replacement of invalid) {
      const result = parseMessage(JSON.stringify(wrap({ ...fields, [key]: replacement })));
      const reply =
        (isPlayerAction(message) || message.type === "createHero") &&
        (fields !== message || (key !== "id" && key !== "type"))
          ? { type: "invalidAction" as const, id: message.id }
          : undefined;
      expect(result, `${message.type}.${key}`).toEqual(reply);
    }
  }
}

test("each client message round trips and rejects invalid fields", () => {
  for (const message of messages) {
    checkFields(message, message, (m) => m, ["angle", "touch", "coOp"]);
    expect(parseMessage(JSON.stringify(message) + " ".repeat(1025))).toBeUndefined();
  }
  checkFields(examples.ask, examples.ask.to, (to) => ({ ...examples.ask, to }));
  const touch = { x: 255, y: 191 };
  const input = { type: "input", number: 1, buttons: 0, touch } as const;
  checkFields(input, touch, (touch) => ({ ...input, touch }));
});

test("each menu action round trips and rejects invalid fields", () => {
  for (const action of Object.values(actions))
    checkFields({ ...examples.menu, action }, action, (action) => ({ ...examples.menu, action }));
  checkFields({ ...examples.menu, action: actions.discard }, from, (from) => ({
    ...examples.menu,
    action: { ...actions.discard, from },
  }));
  checkFields({ ...examples.menu, action: actions.transfer }, actions.transfer.to, (to) => ({
    ...examples.menu,
    action: { ...actions.transfer, to },
  }));
});

test("each battle command round trips and rejects invalid fields", () => {
  for (const command of Object.values(commands))
    checkFields(
      { ...examples.submitTurn, commands: [command] },
      command,
      (command) => ({ ...examples.submitTurn, commands: [command] }),
      ["target"],
    );
  checkFields(examples.submitTurn, examples.submitTurn.coOp, (coOp) => ({ ...examples.submitTurn, coOp }), [
    "target",
  ]);
});
