import { expect, test, vi } from "vitest";

vi.mock("../report", () => ({ report: () => {} }));
/** The page's WebSocket to the shadow host, driven by the test. */
class FakeSocket {
  static last: FakeSocket;
  onopen: (() => void) | null = null;
  onmessage: ((e: { data: string }) => void) | null = null;
  readyState = 0;
  binaryType = "";
  constructor(readonly url: string) {
    FakeSocket.last = this;
  }
  send() {}
  close() {}
}
vi.stubGlobal("WebSocket", FakeSocket);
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
  say({ t: "progress", frame: 600, pending: 0 });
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
  say({ t: "progress", frame: 1, pending: 0 });
  saver();
  say({ t: "outdated" });
  vi.runAllTimers();
  expect(reload).toHaveBeenCalledTimes(4);
  vi.useRealTimers();
});
