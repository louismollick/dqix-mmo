import { expect, test } from "bun:test";
import { drain } from "./drain";

test("a draining host exits once its last game is done, letting go of idle ones", async () => {
  let t = 0;
  const left: string[] = [];
  const games = new Map<string, { heard: number; leave(why: string): void }>();
  const game = (id: string, heard: number) =>
    games.set(id, { heard, leave: (why) => left.push(`${id}: ${why}`) });
  game("playing", 0);
  game("hidden", 0);
  let sockets = 1;
  let exited = 0;
  const check = drain({
    sessions: () => games.values(),
    empty: () => !games.size && !sockets,
    exit: () => exited++,
    idleMs: 600_000,
    everyMs: 60_000,
    now: () => t,
  });
  expect(exited).toBe(0);
  expect(left).toEqual([]);

  // ten minutes on: the hidden tab is let go (its last save stored as it leaves); the other plays on
  t = 600_000;
  (games.get("playing") as { heard: number }).heard = t;
  check();
  expect(left).toEqual(["hidden: let go: idle while the host drained"]);
  games.delete("hidden"); // (its session ended once its save was stored)
  check();
  expect(exited).toBe(0);

  // the player leaves: the game stores its last save and ends, then its socket closes
  games.delete("playing");
  check();
  expect(exited).toBe(0);
  sockets = 0;
  check();
  expect(exited).toBe(1);
});
