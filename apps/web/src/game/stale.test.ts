import { expect, test, vi } from "vitest";

const stored = new Map<string, string>();
vi.stubGlobal("sessionStorage", {
  getItem: (k: string) => stored.get(k) ?? null,
  setItem: (k: string, v: string) => stored.set(k, v),
  removeItem: (k: string) => stored.delete(k),
});
const reload = vi.fn();
vi.stubGlobal("location", { reload });
vi.stubGlobal("navigator", { onLine: true });
class FakeErrorEvent extends Event {}
vi.stubGlobal("ErrorEvent", FakeErrorEvent);
const { newSiteLoaded, reloadForNewSite } = await import("./stale");

test("a build worker whose script didn't load reloads the tab once, then lets the error show", () => {
  const gone = new Event("error");
  expect(reloadForNewSite(gone)).toBe(true);
  expect(reload).toHaveBeenCalledTimes(1);
  expect(reloadForNewSite(gone)).toBe(false); // (the new site's own file fails too: a real error)
  newSiteLoaded(); // the tab has a game: the next deploy may reload it again
  expect(reloadForNewSite(gone)).toBe(true);
  expect(reload).toHaveBeenCalledTimes(2);
});

test("an error inside a worker, or offline, never reloads", () => {
  newSiteLoaded();
  reload.mockClear();
  expect(reloadForNewSite(new FakeErrorEvent("error"))).toBe(false);
  vi.stubGlobal("navigator", { onLine: false });
  expect(reloadForNewSite(new Event("error"))).toBe(false);
  vi.stubGlobal("navigator", { onLine: true });
  expect(reload).not.toHaveBeenCalled();
});
