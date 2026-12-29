import assert from "node:assert/strict";
import { BUTTONS } from "../../../server/src/console.ts";
import { required } from "../../src/records.ts";
import { readHeroRules } from "../../src/stats.ts";
import { abbeyOffer, advanceAbbey, confirmAbbey, readAbbey, vocations } from "../../src/vocations.ts";
import { counter } from "../counter.ts";

const { p, visit } = counter(
  4201,
  17,
  "X02Q0",
  /^UpdateAbbeyMenu_|^UpdateAbbeyMessage_|^UpdateAbbeyVocationChange_|^ApplyAbbeyRevocation_|^ApplyVocationChange_|^QueueJingle_/,
);
const data = readAbbey(p.rom, p.modules),
  rules = readHeroRules(p.rom);
let ticks = 0;
for (const choice of ["change", "cancel", "curse", "low", "decline", "revocate"] as const) {
  const rev = choice === "revocate" || choice === "decline" || choice === "low";
  const { c, run, check } = visit((h) => {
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
  let applied = -1,
    selected = -1,
    updates = 0;
  ticks += run(
    (t) => {
      if (rev && t >= 220 && t < 240) return t >= 236 ? BUTTONS.down : 0;
      if (choice === "revocate" && t >= 967 && t < 987) return t >= 983 ? BUTTONS.up : 0;
      return t % 15 ? 0 : choice === "cancel" && t >= 420 ? BUTTONS.b : BUTTONS.a;
    },
    (name, a, b) => {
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
  check("abbey", (hero, pause) => {
    const member = required(hero.order[0]),
      job = required(vocations(hero, data)[0]);
    let proposal = abbeyOffer(
      hero,
      data,
      rev ? { kind: "revocate", member } : { kind: "change", member, job },
    );
    [hero, proposal] = pause(hero, proposal);
    const lines = proposal.messages;
    if (proposal.selection) {
      const result = confirmAbbey(proposal.selection, choice !== "cancel" && choice !== "decline");
      lines.push(...result.messages);
      if (choice === "cancel") lines.push(7);
      if (result.wait) {
        assert.deepEqual(jingles, [result.wait.jingle]);
        assert.equal(applied, member);
        if (!rev) assert.equal(selected, job);
        let pending = result.wait;
        const steps = rev ? Array.from({ length: updates }, () => 0) : waits;
        assert(steps.length > 1);
        for (const [i, ticks] of steps.entries()) {
          [hero, pending] = pause(hero, pending);
          const last = i === steps.length - 1;
          const next = advanceAbbey(hero, rules, data, pending, ticks, rev && last);
          if (!last) {
            assert(next.wait);
            pending = next.wait;
          } else {
            assert.equal(next.wait, null);
            assert.equal(next.events[0]?.kind, rev ? "revoked" : "changed");
            lines.push(...next.messages);
          }
        }
      } else assert.equal(applied, -1);
    } else assert.equal(applied, -1);
    assert.deepEqual(messages, lines);
    return hero;
  });
}
console.log({ ticks });
