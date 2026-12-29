import assert from "node:assert/strict";
import { BUTTONS } from "../../../server/src/console.ts";
import { required } from "../../src/records.ts";
import { levelEntry, readHeroRules } from "../../src/stats.ts";
import { counter } from "../counter.ts";
import { checkPrayer } from "../prayer.ts";
import { party } from "./reference.ts";

const { p, visit, story } = counter(
  4201,
  3,
  "X02Q0",
  /^UpdateChurch_|StringList9GetStringEi|^SetMessageNumber_|^QueueJingle_/,
);
const rules = readHeroRules(p.rom);
let ticks = 0;
for (const choice of [
  "exact",
  "divination",
  "purify",
  "uncurse",
  "resurrect",
  "healthy",
  "poor",
  "decline",
  "cancel",
] as const) {
  const { c, run, snapshot } = visit((h) => {
    const m = h.party(0);
    if (choice === "divination") {
      m.levels[m.vocation] = 37;
      m.xp[m.vocation] = levelEntry(rules, m.vocation, 37).xp + 1;
    } else if (choice === "resurrect") {
      const fallen = h.party(1);
      fallen.setStat("hp", 0);
      fallen.status.set(0);
      fallen.status.set(2);
    } else if (choice === "uncurse") {
      const item = required(
        [...rules.items.values()].find((x) => x.gear && x.gear.slot === 0 && x.flags & (1 << 18)),
      );
      assert(item.gear);
      m.equipment[item.gear.slot] = item.id;
      m.status.set(2);
    } else if (choice !== "healthy") m.status.set(1);
    h.gold = choice === "poor" ? 1 : choice === "exact" ? 5 : 98765;
  });
  const service = choice === "divination" ? 1 : choice === "resurrect" ? 2 : choice === "uncurse" ? 4 : 3;
  const { memory: m, view: v } = c;
  const lines: number[] = [],
    numbers: number[] = [],
    jingles: number[] = [];
  let frame = 0,
    last = -1,
    root = 0,
    mode = 0,
    step = 0,
    selected = false,
    asked = false,
    waits = 0,
    menu = -1;
  const money = () => v.getUint32(party + 0xf6c, true);
  let paid = 0,
    previous = money();
  ticks += run(
    (t) => {
      frame = t;
      if (mode === 2 && step === 1) {
        if (selected) return t % 15 ? 0 : BUTTONS.b;
        if (menu === -1) menu = t;
        const at = t - menu;
        if (at < service * 12) return at % 12 < 4 ? BUTTONS.down : 0;
      }
      if (mode === 5 && step === 2 && !asked) {
        asked = true;
        menu = t;
      }
      if (mode === 5 && step === 2 && t - menu < 12) return t - menu < 4 ? BUTTONS.down : 0;
      if (t % 15) return 0;
      if (((step === 2 && choice === "cancel") || (step === 3 && choice === "decline")) && mode === 6)
        return BUTTONS.b;
      return BUTTONS.a;
    },
    (name, a, b, n) => {
      if (name.startsWith("UpdateChurch_")) {
        root = a;
        mode = required(m[root + 0x588]);
        step = required(m[root + 0x580]);
        if (mode >= 4 && mode <= 7) selected = true;
        // Gear removal may resume the same update several times in one frame.
        if (mode >= 5 && mode <= 7 && step === 5 && frame !== last) {
          waits++;
          last = frame;
        }
        if (money() !== previous) {
          paid = previous - money();
          previous = money();
        }
      }
      if (name.includes("StringList9GetStringEi") && a === root + 0x64 && b >= 1000) lines.push(b);
      if (
        name.startsWith("SetMessageNumber_") &&
        b === 0 &&
        ((mode === 4 && step === 0) || (step === 2 && mode >= 5 && mode <= 7))
      )
        numbers.push(n);
      if (name.startsWith("QueueJingle_")) jingles.push(b);
    },
  );

  const { input, observed } = snapshot();
  checkPrayer(
    story,
    rules,
    { ...input, choice },
    {
      ...observed,
      details: {
        lines,
        numbers: choice === "divination" ? numbers : choice === "healthy" ? [] : numbers.slice(-1),
        jingles,
        paid,
        waits,
      },
    },
  );
}
console.log({ ticks });
