import { expect, test } from "bun:test";
import { type ClientMessage, stickButtons } from "@dqix/wire/messages";
import { parseMessage } from "../src/input.ts";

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
  menuLook: {
    type: "menuLook",
    revision: request.revision,
    id: 2,
    member: 1,
    piece: { slot: "head", item: 1 },
  },
  battleMenu: { type: "battleMenu", ...request, page: "misc" },
  flee: { type: "flee", ...request },
  submitTurn: {
    type: "submitTurn",
    ...request,
    commands: [{ member: 0, kind: "item", id: 1, slot: 2, target: 3 }],
    coOp: { id: 2, target: 1 },
  },
} satisfies { [M in ClientMessage as M["type"]]: M };

test("the server reads each client message type", () => {
  for (const message of Object.values(examples)) {
    expect(parseMessage(JSON.stringify(message))).toEqual(message);
  }
});
