import { afterAll, beforeAll, expect, test } from "bun:test";
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { SAVE_SIZE, SLOT, seal } from "@dqix-mmo/protocol/save";
import { type ShadowMessage, TITLE_WAIT_S } from "@dqix-mmo/protocol/shadow";
import { clockOk, Session, weekOk } from "./session";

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

/** A session whose "engine" keeps the journal it gets, then reports these lines. */
function session(lines: string[], after = "") {
  const report = join(work, `${crypto.randomUUID()}.txt`);
  const kept = join(work, `${crypto.randomUUID()}.bin`);
  writeFileSync(report, `${lines.join("\n")}\n`);
  const got: ShadowMessage[] = [];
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
    },
    (m) => got.push(m),
    resolve,
  );
  return { s, got, finished, kept };
}
const start = {
  t: "start",
  engine: "test-engine",
  rtc: Math.round(Date.now() / 1000),
  utcOffset: 0,
  dqvcWeek: dqvcWeek(),
} as const;

test("an honest session: the journal goes to the engine, its saves are stored in order", async () => {
  calls.length = 0;
  const { s, got, finished, kept } = session([
    "ok 120",
    `save 240 ${b64(save(6))}`,
    "ok 240",
    `save 360 ${b64(save(7))}`,
    "end 400",
  ]);
  s.journal(new Uint8Array([1, 2, 3])); // before the engine runs: kept for it
  await s.start(start);
  s.journal(new Uint8Array([4, 5]));
  s.leave();
  await finished;
  expect([...readFileSync(kept)]).toEqual([1, 2, 3, 4, 5]);
  expect(calls).toEqual([
    { what: "save", level: 6 },
    { what: "save", level: 7 },
  ]);
  expect(got).toContainEqual({ t: "progress", frame: 240, pending: 0 });
});

test("a cheat: the saves made before it are stored, then the server voids the lease, then the page is told", async () => {
  calls.length = 0;
  const { s, got, finished } = session(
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
});

test("a difference before any fingerprint agreed is a game the shadow can't follow, not a cheat", async () => {
  calls.length = 0;
  const { s, got, finished } = session(["mismatch 120 0123456789abcdef fedcba9876543210"]);
  await s.start(start);
  s.leave();
  await finished;
  expect(calls).toEqual([]);
  expect(got.at(-1)).toEqual({
    t: "error",
    message: "the server's copy doesn't run this version of the game",
  });
});

test("a game on another engine isn't checked", async () => {
  calls.length = 0;
  const { s, got, finished } = session(["end 0"]);
  await s.start({ ...start, engine: "another" });
  await finished;
  expect(got).toEqual([{ t: "error", message: "the server's copy runs another version of the game" }]);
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
