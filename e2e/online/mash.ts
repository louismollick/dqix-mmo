import { BUTTONS, type Console } from "../../server/src/console.ts";
import { progress } from "../../server/test/action-replay.ts";
import { Session } from "./session.ts";

const { a, b, x, up, down, left, right } = BUTTONS;
// Enter through the worker so the random presses reach its local selectors too.
export const wideStarts: Record<string, number[]> = {
  inn: [a, a, a, a, a],
  confession: [a, a, a],
  divination: [a, down],
  deposit: [a, a, a, a, a],
  withdraw: [a, a, a, a, down, a],
  sell: [down, a, a, a, a, a],
  weapon: [a, a, down, down, down, down, down, a],
  alchemy: [a, a, a, up, a],
  lineup: [x, right, up, a, down, a, right],
  cast: [x, right, a, a, down, a],
  use: [x, a, a, down, a, down, a, a],
  zoom: [x, right, a, a, a],
  flee: [down, down],
  grottoFight: [],
  level: [],
  loss: [],
};
type Step = { key: number; down: number; gap: number } | "restart" | "reconnect";

function opens(c: Console, delay = 0) {
  for (let i = -delay; i < 73; i++) c.frame({ buttons: i >= 0 && i < 3 ? x : 0 });
  return c.game.field_root() > 0;
}

export async function checkField(s: Session) {
  // A map can appear before the original accepts X. If both ignore
  // the press, try once more after the 70 neutral frames.
  for (let attempt = 0; attempt < 2; attempt++) {
    const now = s.ticks;
    const expected = opens(s.c.copy());
    const delayed = expected ? undefined : s.c.copy();
    await s.tap(x, 3, 70);
    s.check();
    if (s.c.fieldMenu?.ready && s.screen?.layout === "menu") {
      if (delayed && (s.xArrival === undefined || !opens(delayed, s.xArrival - now)))
        throw Error("Unexpected X");
      return;
    }
    if (s.c.game.field_root() > 0) throw Error("X stayed in the native menu");
    if (expected) throw Error("Cannot open X");
  }
  throw Error("Original still ignores X");
}

export async function checkBattle(s: Session) {
  const command = s.screen?.partyCommand;
  if (!command) throw Error("Missing battle cursor");
  await s.tap(down, 2, 12);
  if (s.screen?.partyCommand === command) throw Error("Stuck battle cursor");
}

function random(seed: number) {
  let s = Math.imul(seed, 2654435761);
  return (n: number) => {
    s ^= s << 13;
    s ^= s >>> 17;
    s ^= s << 5;
    return (s >>> 0) % n;
  };
}
function sequence(seed: number) {
  const rnd = random(seed),
    steps: Step[] = [];
  const pick = (values: [number, ...number[]]) => values[rnd(values.length)] ?? values[0];
  const n = 2 + rnd(12);
  for (let i = 0; i < n; i++) {
    if (i && rnd(15) === 0) steps.push(rnd(2) ? "restart" : "reconnect");
    const key = i ? pick([a, a, b, b, x, x, up, down, left, right]) : pick([x, x, b]);
    steps.push({ key, down: pick([1, 2, 3, 4, 5, 32, 63]), gap: pick([1, 2, 3, 4, 6, 16, 40]) });
  }
  return steps;
}
export async function mash(c: Console, seed: number, rtt = 112, jitter = 12, prefix: number[] = []) {
  const steps = sequence(seed);
  async function play(path: Step[]) {
    const s = new Session(),
      noise = random(seed);
    try {
      await s.start(c, () => Math.max(0, rtt / 2 + noise(2 * jitter + 1) - jitter));
      await s.run(80);
      for (const key of prefix) await s.tap(key, 3, key === a ? 184 : 38);
      if (prefix.length) s.check();
      for (const step of path) {
        if (typeof step === "string") await s.attach(step === "restart");
        else await s.tap(step.key, step.down, step.gap);
      }
      await s.run(150);
      async function settle() {
        // A predicted page can be dismissed before the original finishes
        // printing it. The receipt comes only when the original catches up.
        for (let i = 0; i < 180 && s.advancing; i++) await s.run(1);
        // The last line of a conversation can still cover the field.
        for (let i = 0; i < 60 && s.ready && (!s.screen?.map || s.screen.dialogue); i++) await s.run(1);
        s.check();
      }
      await settle();
      // Some conversations offer another choice after Cancel. A new
      // answered page proves control even if the player is still talking.
      const answer = s.c.answer?.id;
      const acted = () =>
        (s.ready && !s.screen?.dialogue) ||
        s.screen?.partyCommand ||
        (s.screen?.dialogue && s.c.answer?.id && answer !== s.c.answer.id);
      // A full boss turn or the alchemy animation can take over 1,000 ticks.
      for (let i = 0; i < 32 && !acted(); i++) {
        await s.tap(b, 3, 75);
        await settle();
      }
      // On a ladder the original ignores B and X until the Hero climbs off.
      // Only try a direction online if it really restores X in the original.
      if (!acted() && s.screen?.map && !s.screen.dialogue && !s.c.game.field_root() && !opens(s.c.copy())) {
        for (const key of [up, down]) {
          const raw = s.c.copy();
          for (let i = 0; i < 184; i++) raw.frame({ buttons: i < 64 ? key : 0 });
          if (raw.game.party_field_ready() && opens(raw)) {
            await s.tap(key, 64, 120);
            await settle();
            break;
          }
        }
      }
      if (!acted()) throw Error("Cannot escape");
      if (s.screen?.partyCommand) {
        await checkBattle(s);
      } else if (s.ready && !s.screen?.dialogue) {
        await checkField(s);
      }
      // Include the full compared state in the repeatability check, excluding
      // account IDs and per-connection revision tokens.
      const state = JSON.stringify(progress(s.c), (_, v: unknown) => (typeof v === "bigint" ? String(v) : v));
      return { ticks: s.ticks, actions: s.actions.join(","), hash: Bun.hash(state).toString(16) };
    } catch (error) {
      return { error: String(error), status: s.status, ticks: s.ticks };
    } finally {
      s.game?.db.close();
    }
  }
  const result = await play(steps);
  if (result.error) {
    for (let i = steps.length - 1; i >= 0; i--) {
      const shorter = steps.toSpliced(i, 1);
      if ((await play(shorter)).error === result.error) steps.splice(i, 1);
    }
    const keys = steps.map((v) => {
      if (typeof v === "string") return v;
      const name = Object.entries(BUTTONS).find(([, key]) => v.key === key)?.[0];
      return `${name}[${v.down},${v.gap}]`;
    });
    throw Error(`seed ${seed} ${rtt}ms ±${jitter} ${keys.join(" ")}: ${result.error} ${result.status}`);
  }
  return result;
}
