import { afterAll, beforeAll, expect, test } from "bun:test";
import { mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { SAVE_SIZE, SLOT, seal } from "@dqix-mmo/protocol/save";
import type { ShadowVisitOut, ShadowVisitStart } from "@dqix-mmo/protocol/shadow";
import { visitBoot, visitKept } from "@dqix-mmo/protocol/visit-save";
import { VisitShadow } from "./visit";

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

// A stand-in for the server's /api/shadow calls: the saves stored, by ticket.
const stored: { ticket: string | null; save: Uint8Array }[] = [];
const api = Bun.serve({
  port: 0,
  async fetch(req) {
    const url = new URL(req.url);
    if (req.headers.get("X-Shadow-Secret") !== "s") return new Response(null, { status: 403 });
    if (url.pathname === "/api/shadow/save" && req.method === "PUT") {
      const ticket = url.searchParams.get("ticket");
      if (ticket === "void") return new Response("taken", { status: 409 });
      stored.push({ ticket, save: new Uint8Array(await req.arrayBuffer()) });
      return new Response(null, { status: 204 });
    }
    return new Response(null, { status: 404 });
  },
});
let work: string;
beforeAll(() => {
  work = mkdtempSync(join(tmpdir(), "shadow-visit-test-"));
});
afterAll(() => {
  api.stop(true);
  rmSync(work, { recursive: true, force: true });
});

const start = (tickets = ["ta", "tb"]): ShadowVisitStart => ({
  t: "start",
  delay: 4,
  rtc: Math.round(Date.now() / 1000),
  utcOffset: 0,
  wideSide: 43,
  dqvcWeek: dqvcWeek(),
  players: [
    { ticket: tickets[0] ?? "", save: b64(save(5)), engine: "test-engine", language: 1 },
    { ticket: tickets[1] ?? "", save: b64(save(6)), engine: "test-engine", language: 2 },
  ],
});

/**
 * A Visit whose "engine" keeps the buttons it gets (stdin) and its
 * environment, says each console's fingerprint at frame 120, then that
 * console 1 is home (its card: the save it booted), and ends with stdin.
 */
function visit(s: ShadowVisitStart) {
  const kept = join(work, `${crypto.randomUUID()}.bin`);
  const env = join(work, `${crypto.randomUUID()}.env`);
  const script = [
    `env > ${env}`,
    "echo 'hash 0 120 0000000000000001' >&2",
    "echo 'some other line' >&2",
    "echo 'hash 1 120 0000000000000002' >&2",
    "cp start1.sav session/console2.sav",
    "echo 'bot c1 f500: home and saved' >&2",
    `cat > ${kept}`,
  ].join("; ");
  const got: ShadowVisitOut[] = [];
  let resolve = () => {};
  const finished = new Promise<void>((r) => (resolve = r));
  const v = new VisitShadow(
    s,
    {
      api: `http://localhost:${api.port}`,
      secret: "s",
      engine: ["sh", "-c", script, "engine"],
      rom: "rom.nds",
      extract: "extract",
      work,
      version: "test-engine",
    },
    (m) => got.push(m),
    resolve,
  );
  return { v, got, finished, kept, env };
}

test("a Visit: every console from its save, the room's buttons to the engine, fingerprints back, a save stored once home", async () => {
  stored.length = 0;
  const { v, got, finished, kept, env } = visit(start());
  v.start();
  v.input(1, 0, [0, 0, 16]);
  v.input(0, 2, [0xbfffe000]);
  await Bun.sleep(300);
  v.end();
  await finished;
  // the engine: shadow:2, the room's delay and clock, the Visit bot, each console's language
  const e = readFileSync(env, "utf8");
  for (const want of [
    "DQIX_SESSION=shadow:2",
    "DQIX_SHADOW=1",
    "DQIX_DELAY=4",
    "DQIX_VISIT_BOT=1",
    "DQIX_WIDE_CULL=43",
    "DQIX_LANGUAGE=1",
    "DQIX_LANGUAGE_1=2",
  ])
    expect(e).toContain(want);
  // the buttons: session.c relay_thread's records
  const b = readFileSync(kept);
  expect(b.readUInt8(0)).toBe(1);
  expect(b.readUInt32LE(1)).toBe(0);
  expect(b.readUInt16LE(5)).toBe(3);
  expect(b.readUInt32LE(7 + 8)).toBe(16);
  expect(b.readUInt8(19)).toBe(0);
  expect(b.readUInt32LE(20)).toBe(2);
  expect(b.readUInt32LE(26)).toBe(0xbfffe000);
  // every console's fingerprint at 120, once both came
  expect(got).toContainEqual({ t: "fp", f: 120, h: ["0000000000000001", "0000000000000002"] });
  // console 1 home: what its player keeps, with its ticket
  expect(got).toContainEqual({ t: "home", k: 1 }); // (the room stops looking for its page's buttons)
  expect(got).toContainEqual({ t: "saved", k: 1 });
  expect(stored).toHaveLength(1);
  expect(stored[0]?.ticket).toBe("tb");
  expect(stored[0]?.save).toEqual(visitKept(visitBoot(save(6), 1, 2), save(6), 1));
});

test("a player whose lease is void gets nothing stored", async () => {
  stored.length = 0;
  const { v, got, finished } = visit(start(["ta", "void"]));
  v.start();
  await Bun.sleep(300);
  v.end();
  await finished;
  expect(stored).toHaveLength(0);
  expect(got).toContainEqual({ t: "saved", k: 1, error: "the Hero was opened elsewhere, or caught" });
});

test("a Visit on another engine, or whose clock isn't now, isn't run", async () => {
  for (const [s, message] of [
    [
      { ...start(), players: start().players.map((p, k) => ({ ...p, engine: k ? "another" : p.engine })) },
      "player 2's game runs another version than the server's copy",
    ],
    [{ ...start(), rtc: start().rtc + 86_400 }, "the Visit's clock isn't the time now"],
  ] as const) {
    const { v, got, finished } = visit(s);
    v.start();
    await finished;
    expect(got).toEqual([{ t: "error", message }]);
  }
});
