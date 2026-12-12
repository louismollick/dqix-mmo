import { afterAll, beforeAll, expect, test } from "bun:test";
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { SAVE_SIZE, SLOT, seal } from "@dqix-mmo/protocol/save";
import { type ShadowMessage, TITLE_WAIT_S } from "@dqix-mmo/protocol/shadow";
import { clockOk, type PageSocket, Session, type SessionConfig, weekOk } from "./session";

/** A save the title can load, with a Hero at `level`. */
function save(level: number): Uint8Array<ArrayBuffer> {
  const s = new Uint8Array(SAVE_SIZE);
  for (const o of [0, SLOT]) {
    s[o + 21] = 1;
    s.set([18, 57, 57], o + 136 + 320);
    s[o + 136 + 2] = level;
    seal(s, o);
  }
  return s;
}
const b64 = (b: Uint8Array) => Buffer.from(b).toString("base64");

// A stand-in for the server's /api/shadow calls.
const calls: { what: string; level?: number; frame?: string | null }[] = [];
const api = Bun.serve({
  port: 0,
  async fetch(req) {
    const url = new URL(req.url);
    if (req.headers.get("X-Shadow-Secret") !== "s") return new Response(null, { status: 403 });
    if (url.pathname === "/api/shadow/save" && req.method === "GET") return new Response(save(5));
    if (url.pathname === "/api/shadow/save" && req.method === "PUT") {
      calls.push({ what: "save", level: new Uint8Array(await req.arrayBuffer())[136 + 2] ?? 0 });
      return new Response(null, { status: 204 });
    }
    if (url.pathname === "/api/shadow/caught") {
      calls.push({ what: "caught", frame: url.searchParams.get("frame") });
      return new Response(null, { status: 204 });
    }
    return new Response(null, { status: 404 });
  },
});
let work: string;
beforeAll(() => {
  work = mkdtempSync(join(tmpdir(), "shadow-test-"));
});
afterAll(() => {
  api.stop(true);
  rmSync(work, { recursive: true, force: true });
});

/** A page's socket: what the session sent it, and whether it closed it. */
function socket() {
  const got: ShadowMessage[] = [];
  const s = { got, closed: false, page: null as unknown as PageSocket };
  s.page = { send: (m) => got.push(m), close: () => (s.closed = true) };
  return s;
}

/** A session whose "engine" keeps the journal it gets, then reports these lines. */
function session(lines: string[], after = "", more: Partial<SessionConfig> = {}) {
  const report = join(work, `${crypto.randomUUID()}.txt`);
  const kept = join(work, `${crypto.randomUUID()}.bin`);
  writeFileSync(report, `${lines.join("\n")}\n`);
  const first = socket();
  const logged: string[] = [];
  let resolve = () => {};
  const finished = new Promise<void>((r) => (resolve = r));
  const s = new Session(
    { player: "p", hero: "h", lease: "l", exp: Date.now() + 60_000 },
    "ticket",
    {
      api: `http://localhost:${api.port}`,
      secret: "s",
      engine: ["sh", "-c", after ? `cat ${report}; ${after}` : `cat > ${kept}; cat ${report}`, "engine"],
      rom: "rom.nds",
      extract: "extract",
      work,
      version: "test-engine",
      log: (line) => logged.push(line),
      ...more,
    },
    first.page,
    resolve,
  );
  return { s, got: first.got, page: first.page, first, finished, kept, logged };
}
const start = {
  t: "start",
  engine: "test-engine",
  rtc: Math.round(Date.now() / 1000),
  utcOffset: 0,
  dqvcWeek: dqvcWeek(),
  language: 1,
} as const;

test("an honest session: the journal goes to the engine, its saves are stored in order", async () => {
  calls.length = 0;
  const { s, got, page, finished, kept, logged } = session([
    "ok 120",
    `save 240 ${b64(save(6))}`,
    "ok 240",
    `save 360 ${b64(save(7))}`,
    "end 400",
  ]);
  s.journal(new Uint8Array([1, 2, 3]), page); // before the engine runs: kept for it
  await s.start(start);
  s.journal(new Uint8Array([4, 5]), page);
  s.leave("the page's socket closed (1001)");
  await finished;
  expect([...readFileSync(kept)]).toEqual([1, 2, 3, 4, 5]);
  // one line: how long, how far, what was saved, and why it ended
  expect(logged).toHaveLength(1);
  expect(logged[0]).toMatch(
    /^solo hero=h player=p ended after \d+ s, frame 240, saves 2 written 2 stored \(last \d+ s ago\): the page's socket closed \(1001\)$/,
  );
  expect(calls).toEqual([
    { what: "save", level: 6 },
    { what: "save", level: 7 },
  ]);
  expect(got).toContainEqual({ t: "progress", frame: 240, pending: 0, got: 2 });
});

test("a page whose socket dropped comes back: what it sends again goes to the engine once, and it plays on", async () => {
  const { s, page, first, finished, kept, logged } = session(["ok 120", "end 200"]);
  await s.start(start);
  for (const b of [1, 2, 3]) s.journal(new Uint8Array([b]), page);
  s.socketClosed(page, 1006); // (a phone's tab suspended: the host saw the connection drop)
  const back = socket();
  expect(s.resume(back.page, 1)).toBe(true); // (the page had heard it had piece 0 only)
  expect(back.got).toEqual([{ t: "progress", frame: 0, pending: 0, got: 3 }]);
  for (const b of [2, 3, 4]) s.journal(new Uint8Array([b]), back.page);
  s.journal(new Uint8Array([9]), page); // the old socket's, late: not taken
  // another drop, this time with the host still seeing the old socket open: the new one takes over
  const again = socket();
  expect(s.resume(again.page, 4)).toBe(true);
  expect(back.closed).toBe(true);
  s.journal(new Uint8Array([5]), again.page);
  s.socketClosed(back.page, 1000); // (the one it closed: nothing changes)
  s.socketClosed(again.page, 1000); // the page stopped: done
  await finished;
  expect([...readFileSync(kept)]).toEqual([1, 2, 3, 4, 5]);
  expect(first.closed).toBe(false);
  expect(again.got).toEqual([{ t: "progress", frame: 0, pending: 0, got: 4 }]); // (then it left)
  expect(logged.filter((l) => l.endsWith("its page came back at frame 0"))).toHaveLength(2);
  expect(logged.at(-1)).toEndWith(": the page's socket closed (1000)");
});

test("a page that doesn't come back in time: the session ends as if it left, and can't be resumed", async () => {
  calls.length = 0;
  const { s, page, finished, logged } = session([`save 240 ${b64(save(6))}`, "end 300"], "", {
    resumeMs: 50,
  });
  await s.start(start);
  s.journal(new Uint8Array([1]), page);
  s.socketClosed(page, 1006);
  await finished;
  expect(calls).toEqual([{ what: "save", level: 6 }]); // (its last save stored, as any page's that left)
  expect(logged.at(-1)).toEndWith(": the page's socket closed (1006), and it didn't come back");
  expect(s.resume(socket().page, 1)).toBe(false);
});

test("a resume missing pieces of the journal is refused", async () => {
  const { s, page, finished } = session(["end 0"]);
  await s.start(start);
  s.journal(new Uint8Array([1]), page);
  s.socketClosed(page, 1006);
  expect(s.resume(socket().page, 2)).toBe(false);
  s.leave("test over");
  await finished;
});

test("a cheat: the saves made before it are stored, then the server voids the lease, then the page is told", async () => {
  calls.length = 0;
  const { s, got, finished, logged } = session(
    ["ok 2400", `save 2410 ${b64(save(8))}`, "mismatch 2520 0123456789abcdef fedcba9876543210"],
    "sleep 30", // the engine runs on until the shadow kills it, as the real one does
  );
  await s.start(start);
  await finished;
  expect(calls).toEqual([
    { what: "save", level: 8 },
    { what: "caught", frame: "2520" },
  ]);
  expect(got.at(-1)).toEqual({ t: "caught", frame: 2520 });
  expect(logged[0]).toEndWith(": caught at frame 2520");
});

test("a difference before any fingerprint agreed is a game the shadow can't follow, not a cheat", async () => {
  calls.length = 0;
  const { s, got, finished } = session(["mismatch 120 0123456789abcdef fedcba9876543210"]);
  await s.start(start);
  s.leave("the page's socket closed (1001)");
  await finished;
  expect(calls).toEqual([]);
  expect(got.at(-1)).toEqual({
    t: "error",
    message: "the server's copy doesn't run this version of the game",
  });
});

test("the game runs in the page's language", async () => {
  const env = join(work, `${crypto.randomUUID()}.env`);
  const { s, finished } = session([], `env > ${env}; echo 'end 0'`);
  await s.start({ ...start, language: 2 });
  await finished;
  expect(readFileSync(env, "utf8")).toContain("DQIX_LANGUAGE=2");
});

test("a game on another engine isn't checked: its page is told it's outdated", async () => {
  calls.length = 0;
  const { s, got, finished, logged } = session(["end 0"]);
  await s.start({ ...start, engine: "another" });
  await finished;
  expect(got).toEqual([{ t: "outdated" }]);
  expect(logged[0]).toEndWith("frame 0, saves 0 written 0 stored: the page runs another version of the game");
  expect(calls).toEqual([]);
});

test("a game whose clock isn't the time now isn't checked", async () => {
  calls.length = 0;
  const { s, got, finished } = session(["end 0"]);
  await s.start({ ...start, rtc: start.rtc + 86_400 });
  await finished;
  expect(got).toEqual([{ t: "error", message: "the game's clock isn't the time now" }]);
  expect(calls).toEqual([]);
});

test("a game's clock: now, or booted on the title screen up to TITLE_WAIT_S before its Hero was picked", () => {
  const now = Date.UTC(2026, 11, 2, 12);
  const off = -5 * 3600;
  const rtc = now / 1000 + off; // the game's clock now: local time as if it were UTC
  expect(clockOk(rtc, off, now)).toBe(true);
  expect(clockOk(rtc - 10 * 60, off, now)).toBe(false); // a Visit's clock is now
  expect(clockOk(rtc - 10 * 60, off, now, TITLE_WAIT_S)).toBe(true);
  expect(clockOk(rtc - TITLE_WAIT_S - 10 * 60, off, now, TITLE_WAIT_S)).toBe(false);
  expect(clockOk(rtc + 10 * 60, off, now, TITLE_WAIT_S)).toBe(false); // never ahead
  // DQVC's week: the one it booted in
  expect(weekOk(dqvcWeek(now), now)).toBe(true);
  expect(weekOk(dqvcWeek(now) - 1, now)).toBe(false);
});
