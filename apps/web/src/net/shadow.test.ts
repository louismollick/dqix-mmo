import { RESUME_MS, SHADOW_GONE } from "@dqix-mmo/protocol/shadow";
import { expect, test, vi } from "vitest";
import type { DqixModule } from "../engine/engine";

vi.mock("../report", () => ({ report: () => {} }));
/** The page's WebSocket to the shadow host, driven by the test. */
class FakeSocket {
  static readonly OPEN = 1;
  static last: FakeSocket;
  onopen: (() => void) | null = null;
  onmessage: ((e: { data: string }) => void) | null = null;
  onclose: ((e: { code: number }) => void) | null = null;
  readyState = 0;
  binaryType = "";
  /** What the page sent: its hello (parsed), then the journal's pieces (their one byte each). */
  sent: unknown[] = [];
  constructor(readonly url: string) {
    FakeSocket.last = this;
  }
  open() {
    this.readyState = 1;
    this.onopen?.();
  }
  send(d: string | Uint8Array) {
    this.sent.push(typeof d === "string" ? JSON.parse(d) : d[0]);
  }
  closed: number | null = null;
  close(code = 1005) {
    this.closed = code;
  }
}
vi.stubGlobal("WebSocket", FakeSocket);
const listeners = new Map<string, (e: { persisted: boolean }) => void>();
vi.stubGlobal("addEventListener", (k: string, f: (e: { persisted: boolean }) => void) => listeners.set(k, f));
vi.stubGlobal("removeEventListener", (k: string) => listeners.delete(k));
const stored = new Map<string, string>();
vi.stubGlobal("sessionStorage", {
  getItem: (k: string) => stored.get(k) ?? null,
  setItem: (k: string, v: string) => stored.set(k, v),
  removeItem: (k: string) => stored.delete(k),
  clear: () => stored.clear(),
});
const { ShadowSaver } = await import("./shadow");

const saver = () =>
  new ShadowSaver("hero", "lease", "ws://shadow", "ticket", null, {
    rtc: 0,
    utcOffset: 0,
    dqvcWeek: 0,
    language: 1,
    at: 0,
  });
const say = (m: object) => FakeSocket.last.onmessage?.({ data: JSON.stringify(m) });

test("the shadow host's progress keeps it saving", () => {
  const s = saver();
  say({ t: "progress", frame: 600, pending: 0, got: 0 });
  expect(s.stopped).toBeNull();
  expect(s.checked).toBe(600);
});

test("a message this page doesn't know stops saving: a newer host's stop never looks like saving", () => {
  const s = saver();
  say({ t: "paused", why: "a newer shadow host" });
  expect(s.stopped).toMatch(/doesn't know/);
});

test("a message that isn't JSON stops saving too", () => {
  const s = saver();
  FakeSocket.last.onmessage?.({ data: "{not json" });
  expect(s.stopped).toMatch(/doesn't know/);
});

test("caught stops it", () => {
  const s = saver();
  say({ t: "caught", frame: 10 });
  expect(s.stopped).toMatch(/stopped matching/);
});

test("outdated reloads the page for the newer site, 3 times in a row at most", () => {
  vi.useFakeTimers();
  const reload = vi.fn();
  vi.stubGlobal("location", { reload });
  sessionStorage.clear();
  for (let i = 0; i < 3; i++) {
    const s = saver();
    say({ t: "outdated" });
    vi.runAllTimers();
    expect(s.stopped).toBeNull();
  }
  expect(reload).toHaveBeenCalledTimes(3);
  // a fourth: the site and the server's copy still don't match: it says so instead
  const s = saver();
  say({ t: "outdated" });
  vi.runAllTimers();
  expect(reload).toHaveBeenCalledTimes(3);
  expect(s.stopped).toMatch(/another version/);
  // once a session's versions agree, the count starts over
  say({ t: "progress", frame: 1, pending: 0, got: 0 });
  saver();
  say({ t: "outdated" });
  vi.runAllTimers();
  expect(reload).toHaveBeenCalledTimes(4);
  vi.useRealTimers();
});

/** A game whose journal's pieces are one byte each, numbered 1, 2, 3... */
function game() {
  const heap = new Uint8Array(8);
  let n = 0;
  return {
    _dqix_journal_take: () => {
      heap[0] = ++n;
      return 1;
    },
    _dqix_journal_taken: () => 0,
    _dqix_frame: () => 0,
    HEAPU8: heap,
    HEAPU32: new Uint32Array(2),
  } as unknown as DqixModule;
}

test("a dropped connection: the page goes back to the server's copy and sends again what it hadn't got", () => {
  vi.useFakeTimers();
  const s = saver();
  const m = game();
  const first = FakeSocket.last;
  first.open();
  for (const f of [6, 12, 18]) s.frame(m, f);
  say({ t: "progress", frame: 120, pending: 0, got: 1 });
  first.onclose?.({ code: 1006 }); // (a phone's tab suspended, say)
  expect(s.stopped).toBeNull();
  expect(s.failing).toBe(true); // (GameView: "Not saved to the server yet: retrying")
  s.frame(m, 24); // the game plays on meanwhile: kept for the next socket
  vi.advanceTimersByTime(2000);
  const back = FakeSocket.last;
  expect(back).not.toBe(first);
  back.open();
  expect(back.sent).toEqual([{ t: "resume", from: 1 }, 2, 3, 4]);
  say({ t: "progress", frame: 240, pending: 0, got: 4 });
  expect(s.failing).toBe(false);
  s.frame(m, 30);
  expect(back.sent.at(-1)).toBe(5);
  vi.useRealTimers();
});

test("the server's copy gone (it ended, or the drop lasted too long): it stops", () => {
  vi.useFakeTimers();
  const gone = saver();
  FakeSocket.last.open();
  FakeSocket.last.onclose?.({ code: 1006 });
  vi.advanceTimersByTime(2000);
  FakeSocket.last.onclose?.({ code: SHADOW_GONE });
  expect(gone.stopped).toMatch(/Lost the connection/);

  const long = saver();
  FakeSocket.last.open();
  FakeSocket.last.onclose?.({ code: 1006 });
  for (let t = 0; t <= RESUME_MS; t += 2000) {
    vi.advanceTimersByTime(2000);
    FakeSocket.last.onclose?.({ code: 1006 }); // (no network)
  }
  expect(long.stopped).toMatch(/Lost the connection/);
  vi.useRealTimers();
});

test("a page going away closes its socket with 1000 (its session ends at once), unless it's kept to come back to", () => {
  const s = saver();
  const ws = FakeSocket.last;
  ws.open();
  listeners.get("pagehide")?.({ persisted: true }); // (the back/forward cache)
  expect(ws.closed).toBeNull();
  listeners.get("pagehide")?.({ persisted: false });
  expect(ws.closed).toBe(1000);
  ws.onclose?.({ code: 1000 });
  expect(s.stopped).toBeNull(); // (not a drop: the page is going)
});
