import { expect, test } from "vitest";
import { parseVisitClientMessage, VISIT_LIMITS, VISIT_WORDS } from "./visit";

const join = { t: "join", name: "Adenine", host: true, engine: "938c4ffd3345f52b", language: 3 };

test("the longest messages a player sends parse", () => {
  const f = 2 ** 40;
  const most = 0xfffffffe;
  const fill = {
    t: "fill",
    k: VISIT_LIMITS.players - 1,
    f,
    v: Array(VISIT_LIMITS.inputBatch).fill(VISIT_WORDS.gone),
  };
  const inputs = { t: "in", f, v: Array(VISIT_LIMITS.inputBatch).fill(most) };
  expect(parseVisitClientMessage(JSON.stringify(fill))).toEqual(fill);
  expect(parseVisitClientMessage(JSON.stringify(inputs))).toEqual(inputs);
  expect(parseVisitClientMessage(JSON.stringify(join))).toEqual(join);
});

test("a join carries no save: one padded to a save's size is turned away", () => {
  const save = "A".repeat(VISIT_LIMITS.saveBase64);
  expect(parseVisitClientMessage(JSON.stringify({ ...join, save }))).toBeNull();
});
