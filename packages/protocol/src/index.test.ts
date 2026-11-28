import { expect, test } from "vitest";
import { parseClientMessage } from "./index";

const state = { x: -4744, y: 412, z: 18756, facing: 19302, pkg: 0, anim: 1, step: 3180 };
const look = { name: "Adenine", vocation: 10, level: 91, appearance: new Array(28).fill(255) };
const parse = (m: object) => parseClientMessage(JSON.stringify(m));

test("a Hero's state and look as the game reads them", () => {
  expect(parse({ t: "state", s: state })).toEqual({ t: "state", s: state });
  expect(parse({ t: "look", l: look })).toEqual({ t: "look", l: look });
});

test("refuses what the game can't have", () => {
  expect(parse({ t: "state", s: { ...state, x: 1.5 } })).toBeNull();
  expect(parse({ t: "state", s: { ...state, anim: 300 } })).toBeNull();
  expect(parse({ t: "look", l: { ...look, appearance: [1, 2, 3] } })).toBeNull();
  expect(parse({ t: "look", l: { ...look, appearance: new Array(28).fill(256) } })).toBeNull();
  expect(parse({ t: "look", l: { ...look, level: 0 } })).toBeNull();
});

test("a guest card is exactly 232 bytes", () => {
  const card = (bytes: number) => btoa("x".repeat(bytes));
  expect(parse({ t: "card", card: card(232) })).toEqual({ t: "card", card: card(232) });
  expect(parse({ t: "card", card: card(233) })).toBeNull(); // also 312 characters
  expect(parse({ t: "card", card: card(234) })).toBeNull();
  expect(parse({ t: "card", card: card(231) })).toBeNull();
});
