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
