import { BUTTONS } from "../../../server/src/console.ts";
import { required } from "../../src/records.ts";
import { readHeroRules } from "../../src/stats.ts";
import { readAbbey, vocations } from "../../src/vocations.ts";
import { checkAbbey } from "../abbey.ts";
import { counter } from "../counter.ts";

const { p, visit, story } = counter(
  4201,
  17,
  "X02Q0",
  /^UpdateAbbeyMenu_|^UpdateAbbeyMessage_|^UpdateAbbeyVocationChange_|^ApplyAbbeyRevocation_|^ApplyVocationChange_|^QueueJingle_/,
);
const data = readAbbey(p.rom, p.modules),
  rules = readHeroRules(p.rom);
let ticks = 0;
for (const choice of [
  "change",
  "solo",
  "locked",
  "refuse",
  "member",
  "revMember",
  "leave",
  "current",
  "cancel",
  "curse",
  "low",
  "decline",
  "revocate",
] as const) {
  const rev = choice === "revMember" || choice === "revocate" || choice === "decline" || choice === "low";
  const { c, run, snapshot } = visit((h) => {
    if (choice === "solo")
      h.replaceRoster([], [{ id: 0, member: h.party(h.order.indexOf(0)), held: h.held(h.order.indexOf(0)) }]);
    if (choice === "locked" || choice === "refuse") h.flags.set(0x796, false);
    if (choice === "current") h.party(0).vocation = required(vocations(h, data)[0]);
    if (choice === "change") {
      h.questState[0] = 1;
      h.questState[6] = 2;
    }
    if (choice === "curse") h.party(0).status.set(2);
    if (choice === "low")
      for (let i = 0; i < h.order.length; i++) {
        const m = h.party(i);
        m.levels[m.vocation] = 50;
      }
  });
  const { memory: m, view: v } = c;
  const messages: number[] = [],
    waits: number[] = [],
    jingles: number[] = [];
  let tail = 0;
  let applied = -1,
    selected = -1,
    updates = 0;
  ticks += run(
    (t) => {
      if (
        t >=
        (choice === "member"
          ? 270
          : choice === "refuse" || choice === "leave"
            ? 200
            : choice === "current"
              ? 490
              : 5000)
      )
        return t % 15 ? 0 : BUTTONS.b;
      if (choice === "revMember" && messages.length >= 3) return t % 15 ? 0 : BUTTONS.b;
      if (rev && t >= 220 && t < 240) return t >= 236 ? BUTTONS.down : 0;
      if (choice === "revocate" && t >= 967 && t < 987) return t >= 983 ? BUTTONS.up : 0;
      return t % 15 ? 0 : choice === "cancel" && t >= 420 ? BUTTONS.b : BUTTONS.a;
    },
    (name, a, b) => {
      if (name.startsWith("UpdateAbbeyVocationChange_") && [8, 9].includes(required(m[a + 0x1f9]))) tail++;
      if (name.startsWith("UpdateAbbeyMessage_") && !m[a + 0x1fa]) messages.push(v.getInt16(a + 0x1ec, true));
      if (name.startsWith("QueueJingle_")) jingles.push(b);
      if (name.startsWith("UpdateAbbeyVocationChange_") && m[a + 0x1f9] === 7)
        waits.push(v.getInt32(a + 0x1dc, true));
      if (name.startsWith("UpdateAbbeyMenu_") && m[a + 0x1f8] === 4 && m[a + 0x1f9] === 10) updates++;
      if (name.startsWith("Apply")) {
        applied = required(m[a + 0x1f7]);
        if (!rev)
          selected = (
            c.game as typeof c.game & { GetSelectedVocation_ov003_02156034(menu: number): number }
          ).GetSelectedVocation_ov003_02156034(a);
      }
    },
  );
  const { input, observed } = snapshot();
  checkAbbey(
    story,
    rules,
    data,
    { ...input, choice },
    { ...observed, details: { messages, applied, selected, jingles, updates, tail, waits } },
  );
}
console.log({ ticks });
